# MNIST hls4ml Accelerator IP – AXI4-Lite Interface

**IP file:** `hshl_ahe_mnist_axi_1_0.zip` (Vendor `hshl`, Library `ahe`, Name `mnist_axi`, Version 1.0)
**Generated with:** hls4ml 1.3.1 + Vitis HLS 2026.1, part `xc7a100tcsg324-1`, clock 100 MHz (10 ns)
**Network:** 784 → 16 (ReLU) → 10, `ap_fixed<16,6>`, Resource strategy, ReuseFactor 56/80

## Ports
| Port | Description |
|---|---|
| `s_axi_CTRL` | AXI4-Lite slave – connect to MicroBlaze AXI interconnect |
| `ap_clk` | 100 MHz clock |
| `ap_rst_n` | Active-low reset |
| `interrupt` | Optional "done" interrupt (can be left unconnected if polling) |

## Register map (offsets from the IP base address)
| Offset | Name | Description |
|---|---|---|
| `0x000` | AP_CTRL | bit0 `ap_start` (write 1 to start), bit1 `ap_done` (read, clear on read), bit2 `ap_idle`, bit3 `ap_ready` |
| `0x004` | GIE | Global interrupt enable |
| `0x008` | IER | Interrupt enable |
| `0x00C` | ISR | Interrupt status |
| `0x010` | DIGIT_DATA | **Result: predicted digit 0–9** |
| `0x014` | DIGIT_CTRL | bit0 = result valid |
| `0x400`–`0x7FF` | PIXELS | **Input: 196 × 32-bit words** at `0x400 + 4*i` |

## Input format
- 784 pixels (28 × 28, row by row, same order as `mnist_reference_100.npz`), raw values **0–255** (no scaling needed – the IP divides by 255 internally, bit-exact with the Python model).
- Packed **4 pixels per 32-bit word**, little-endian: word `i` = pixel `4i` (bits 7:0), `4i+1` (15:8), `4i+2` (23:16), `4i+3` (31:24).
- On MicroBlaze (little-endian), a `uint8_t img[784]` buffer can be written directly as `uint32_t` words.

## Usage from MicroBlaze (polling)
```c
#include "xmnist_axi.h"   // generated driver (in the IP's drivers folder)

XMnist_axi nn;
XMnist_axi_Initialize(&nn, XPAR_MNIST_AXI_0_BASEADDR);   // name/ID depends on the Vitis platform

uint8_t img[784];                                         // filled from UART
XMnist_axi_Write_pixels_Words(&nn, 0, (word_type *)img, 196);
XMnist_axi_Start(&nn);
while (!XMnist_axi_IsDone(&nn));
uint32_t digit = XMnist_axi_Get_digit(&nn);
```
Without the driver: write 196 words to `BASE + 0x400 + 4*i`, write `1` to `BASE + 0x000`, poll `BASE + 0x000` until bit1 is set, read `BASE + 0x010`.

## Verification
- C++ testbench (`tb_mnist_axi.cpp`) on the 100 reference images: **100 / 100** digits identical to hls4ml C simulation.
- hls4ml vs Keras: 99 / 100 (image 73 differs due to 16-bit fixed point). Accuracy on the 100 images: Keras 95 %, hls4ml 96 %.

## Synthesis estimates (Vitis HLS, 100 MHz)
| | BRAM_18K | DSP | FF | LUT |
|---|---|---|---|---|
| Used | 103 | 230 | 33,462 | 34,655 |
| Available | 270 | 240 | 126,800 | 63,400 |
| Utilization | 38 % | **95 %** | 26 % | 54 % |

Timing: target 10.00 ns, estimated 8.721 ns (meets 100 MHz).
**Note:** DSP use is 95 %. MicroBlaze also needs a few DSPs; if Vivado runs out, the IP will be rebuilt with a larger ReuseFactor (fewer DSPs, slightly more latency).
