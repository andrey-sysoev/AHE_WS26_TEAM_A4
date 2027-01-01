import queue
import threading
import time
import tkinter as tk
from tkinter import ttk

import numpy as np
from PIL import Image, ImageDraw, ImageTk
import serial
from serial.tools import list_ports

CANVAS_SIZE = 280
BRUSH_SIZE = 18
IMAGE_SIZE = 28
PIXEL_COUNT = IMAGE_SIZE * IMAGE_SIZE


def prepare_mnist(image):
    """Return a centered 28x28 grayscale image, or None for a blank canvas."""
    bbox = image.getbbox()
    if bbox is None:
        return None

    cropped = image.crop(bbox)
    scale = 20 / max(cropped.size)
    size = tuple(max(1, round(d * scale)) for d in cropped.size)
    cropped = cropped.resize(size, Image.Resampling.LANCZOS)
    array = np.asarray(cropped, dtype=np.float64)
    mass = array.sum()
    if mass == 0:
        return None

    y, x = np.indices(array.shape)
    cx = (x * array).sum() / mass
    cy = (y * array).sum() / mass

    mnist = Image.new("L", (IMAGE_SIZE, IMAGE_SIZE), 0)
    mnist.paste(cropped, (round(13.5 - cx), round(13.5 - cy)))
    return mnist


def make_frame(pixels):
    if len(pixels) != PIXEL_COUNT:
        raise ValueError("Expected exactly 784 pixels")
    checksum = sum(pixels) & 0xFFFF
    return b"MNST" + pixels + checksum.to_bytes(2, "little")


def wait_reply(port, prefix, timeout=5.0):
    """Wait for a complete line, ignoring boot and unrelated status messages."""
    deadline = time.monotonic() + timeout
    buffer = bytearray()

    while time.monotonic() < deadline:
        buffer.extend(port.readline())
        while b"\n" in buffer:
            line, _, remaining = buffer.partition(b"\n")
            buffer = bytearray(remaining)
            line = line.decode("ascii", errors="replace").strip()
            if line.startswith("ERROR "):
                raise RuntimeError(f"FPGA: {line}")
            if line == prefix or line.startswith(prefix + " "):
                return line

        if len(buffer) > 1024:
            buffer.clear()

    raise TimeoutError("No reply. Check firmware, COM port and baud rate.")


def open_connection(name, baud):
    port = serial.Serial(
        name, baudrate=baud, timeout=0.2, write_timeout=3,
        bytesize=serial.EIGHTBITS, parity=serial.PARITY_NONE,
        stopbits=serial.STOPBITS_ONE
    )
    try:
        port.reset_input_buffer()
        port.write(b"PING")
        port.flush()
        if wait_reply(port, "PONG") != "PONG":
            raise RuntimeError("Invalid handshake")
        return port
    except Exception:
        port.close()
        raise


def request_prediction(port, pixels):
    port.reset_input_buffer()
    frame = make_frame(pixels)
    start = time.perf_counter()
    if port.write(frame) != len(frame):
        raise IOError("Incomplete UART write")
    port.flush()

    reply = wait_reply(port, "RESULT")
    elapsed_ms = (time.perf_counter() - start) * 1000
    fields = reply.split()
    if len(fields) != 4:
        raise ValueError("Invalid FPGA response")

    digit, cycles, frequency = map(int, fields[1:])
    if not (0 <= digit <= 9 and cycles >= 0 and frequency > 0):
        raise ValueError("Invalid prediction or timing")

    return digit, cycles * 1_000_000 / frequency, elapsed_ms


class MNISTDemo:
    def __init__(self, root):
        self.root = root
        self.root.title("MNIST FPGA Demo")
        self.root.resizable(False, False)
        self.root.configure(bg="#202124")

        self.image = Image.new("L", (CANVAS_SIZE, CANVAS_SIZE), 0)
        self.draw = ImageDraw.Draw(self.image)
        self.last_point = None
        self.pixels = None
        self.port = None
        self.busy = False
        self.responses = queue.Queue()

        tk.Label(root, text="MNIST FPGA Demo", font=("Segoe UI", 22, "bold"),
                 bg="#202124", fg="white").pack(pady=(15, 5))
        tk.Label(root, text="Nexys A7 • MicroBlaze software inference",
                 bg="#202124", fg="#aaaaaa").pack(pady=(0, 12))

        connection = tk.Frame(root, bg="#202124")
        connection.pack(padx=20, pady=5)
        tk.Label(connection, text="COM port", bg="#202124", fg="white").grid(row=0, column=0, padx=4)
        self.port_choice = ttk.Combobox(connection, width=11, state="readonly")
        self.port_choice.grid(row=0, column=1, padx=4)
        self.refresh_button = ttk.Button(connection, text="Refresh", command=self.refresh_ports)
        self.refresh_button.grid(row=0, column=2, padx=4)
        tk.Label(connection, text="Baud", bg="#202124", fg="white").grid(row=0, column=3, padx=4)
        self.baud_choice = ttk.Combobox(connection, values=("9600", "19200", "38400", "57600", "115200"),
                                       width=8, state="readonly")
        self.baud_choice.set("9600")
        self.baud_choice.grid(row=0, column=4, padx=4)
        self.connect_button = ttk.Button(connection, text="Connect", command=self.toggle_connection)
        self.connect_button.grid(row=0, column=5, padx=4)

        frame = tk.Frame(root, bg="#202124")
        frame.pack(padx=20, pady=10)
        self.canvas = tk.Canvas(frame, width=CANVAS_SIZE, height=CANVAS_SIZE, bg="black",
                                highlightthickness=1, highlightbackground="#555555")
        self.canvas.grid(row=0, column=0, padx=10)
        self.canvas.bind("<Button-1>", self.start_drawing)
        self.canvas.bind("<B1-Motion>", self.draw_line)
        self.canvas.bind("<ButtonRelease-1>", self.stop_drawing)

        panel = tk.Frame(frame, bg="#202124", width=195)
        panel.grid(row=0, column=1, padx=20)
        tk.Label(panel, text="MNIST Input (28 × 28)", bg="#202124", fg="white",
                 font=("Segoe UI", 12)).pack(pady=10)
        self.preview = tk.Label(panel, bg="black")
        self.preview.pack()

        tk.Label(panel, text="FPGA Prediction", bg="#202124", fg="white",
                 font=("Segoe UI", 12)).pack(pady=(18, 0))
        self.result = tk.Label(panel, text="-", font=("Segoe UI", 48, "bold"),
                               bg="#202124", fg="#4ade80")
        self.result.pack()
        self.timing = tk.Label(panel, text="Inference: —\nUART round trip: —", width=26,
                               bg="#202124", fg="#b8bec7", justify="center")
        self.timing.pack()

        buttons = tk.Frame(root, bg="#202124")
        buttons.pack(pady=15)
        self.predict_button = ttk.Button(buttons, text="Predict", width=18, command=self.predict)
        self.predict_button.grid(row=0, column=0, padx=10)
        self.clear_button = ttk.Button(buttons, text="Clear", width=18, command=self.clear)
        self.clear_button.grid(row=0, column=1, padx=10)

        self.status = tk.Label(root, text="Connect the FPGA and draw a digit",
                               bg="#202124", fg="#aaaaaa", wraplength=560)
        self.status.pack(padx=10, pady=(0, 15))

        self.update_preview(Image.new("L", (IMAGE_SIZE, IMAGE_SIZE), 0))
        self.refresh_ports()
        self.update_controls()
        self.root.after(50, self.poll_responses)
        self.root.protocol("WM_DELETE_WINDOW", self.close)

    def refresh_ports(self):
        ports = [p.device for p in list_ports.comports()]
        current = self.port_choice.get()
        self.port_choice["values"] = ports
        self.port_choice.set(current if current in ports else
                             "COM18" if "COM18" in ports else
                             ports[0] if ports else "")

    def update_controls(self):
        available = not self.busy
        connected = self.port is not None
        self.port_choice.configure(state="readonly" if available and not connected else "disabled")
        self.baud_choice.configure(state="readonly" if available and not connected else "disabled")
        self.refresh_button.configure(state="normal" if available and not connected else "disabled")
        self.connect_button.configure(state="normal" if available else "disabled",
                                      text="Disconnect" if connected else "Connect")
        self.predict_button.configure(state="normal" if available and connected and
                                      self.pixels is not None else "disabled")
        self.clear_button.configure(state="normal" if available else "disabled")

    def run_io(self, kind, function, *args):
        self.busy = True
        self.update_controls()

        def worker():
            try:
                self.responses.put((kind, function(*args), None))
            except Exception as exc:
                self.responses.put((kind, None, str(exc)))

        threading.Thread(target=worker, daemon=True).start()

    def poll_responses(self):
        try:
            while True:
                kind, value, error = self.responses.get_nowait()
                self.busy = False
                if error:
                    self.status.config(text=error)
                    if kind == "predict":
                        self.result.config(text="-")
                        self.timing.config(text="Inference: —\nUART round trip: —")
                elif kind == "connect":
                    self.port = value
                    self.status.config(text=f"FPGA connected: {self.port.port}")
                elif kind == "predict":
                    digit, inference_us, round_trip_ms = value
                    self.result.config(text=str(digit))
                    self.timing.config(text=f"Inference: {inference_us:.2f} µs\n"
                                            f"UART round trip: {round_trip_ms:.1f} ms")
                    self.status.config(text="Prediction received from MicroBlaze")
                self.update_controls()
        except queue.Empty:
            pass
        self.root.after(50, self.poll_responses)

    def toggle_connection(self):
        if self.port is not None:
            self.port.close()
            self.port = None
            self.status.config(text="Disconnected")
            self.update_controls()
            return

        name = self.port_choice.get()
        if not name:
            self.status.config(text="No serial port selected. Connect the board and refresh.")
            return

        self.status.config(text=f"Connecting to {name}...")
        self.run_io("connect", open_connection, name, int(self.baud_choice.get()))

    def start_drawing(self, event):
        if self.busy:
            return

        self.result.config(text="-")
        self.timing.config(text="Inference: —\nUART round trip: —")
        self.last_point = (event.x, event.y)
        r = BRUSH_SIZE // 2
        coords = (event.x - r, event.y - r, event.x + r, event.y + r)
        self.canvas.create_oval(*coords, fill="white", outline="")
        self.draw.ellipse(coords, fill=255)

    def draw_line(self, event):
        if self.busy or self.last_point is None:
            return

        x, y = self.last_point
        self.canvas.create_line(x, y, event.x, event.y,
                                fill="white", width=BRUSH_SIZE, capstyle=tk.ROUND)
        self.draw.line((x, y, event.x, event.y), fill=255, width=BRUSH_SIZE)
        r = BRUSH_SIZE // 2
        self.draw.ellipse((event.x - r, event.y - r, event.x + r, event.y + r), fill=255)
        self.last_point = (event.x, event.y)

    def stop_drawing(self, event):
        if self.busy:
            return
        self.last_point = None
        self.prepare_image()

    def prepare_image(self):
        mnist = prepare_mnist(self.image)
        if mnist is None:
            self.pixels = None
            self.status.config(text="Draw a digit first")
        else:
            self.pixels = mnist.tobytes()
            self.update_preview(mnist)
            self.status.config(text=f"Image prepared: {len(self.pixels)} pixels")
        self.update_controls()

    def predict(self):
        self.prepare_image()
        if self.port is None or self.pixels is None or self.busy:
            return

        self.result.config(text="-")
        self.timing.config(text="Inference: —\nUART round trip: —")
        self.status.config(text="Sending image to MicroBlaze...")
        self.run_io("predict", request_prediction, self.port, self.pixels)

    def update_preview(self, image):
        enlarged = image.resize((112, 112), Image.Resampling.NEAREST)
        self.preview_image = ImageTk.PhotoImage(enlarged)
        self.preview.config(image=self.preview_image)

    def clear(self):
        self.canvas.delete("all")
        self.image = Image.new("L", (CANVAS_SIZE, CANVAS_SIZE), 0)
        self.draw = ImageDraw.Draw(self.image)
        self.last_point = None
        self.pixels = None
        self.result.config(text="-")
        self.timing.config(text="Inference: —\nUART round trip: —")
        self.status.config(text="Draw a digit from 0 to 9")
        self.update_preview(Image.new("L", (IMAGE_SIZE, IMAGE_SIZE), 0))
        self.update_controls()

    def close(self):
        if self.busy:
            self.status.config(text="Please wait for the UART operation to finish")
            return
        if self.port is not None:
            self.port.close()
        self.root.destroy()


if __name__ == "__main__":
    root = tk.Tk()
    app = MNISTDemo(root)
    root.mainloop()
