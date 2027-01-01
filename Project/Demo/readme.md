# Interactive FPGA Demonstration

This directory contains a Python app and
MicroBlaze firmware for interactive handwritten digit
recognition on the Nexys A7-100T FPGA.

## Requirements

- Vivado and Vitis
- Python 3
- Nexys A7-100T

Install the required Python libraries:

```bash
python -m pip install numpy pillow pyserial
```

## Usage

1. Build and run the MicroBlaze firmware in Vitis.
2. Connect the FPGA board via USB.
3. Run `drawing_gui.py`.
4. Select the corresponding COM port and set the baud rate to 9600.
5. Click Connect, draw a digit and click Predict.

The predicted digit is displayed in the Python application
and on the FPGA seven-segment display. 

![Interactive FPGA Demo](demo_result.png)