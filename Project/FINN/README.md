# FINN Neural Network Accelerator

## Project

AI-Based Handwritten Digit Recognition on Nexys A7

Team A4
Contributor: Mahmoud Fayad Kazan

This contribution implements FINN as an alternative
to the primary hls4ml neural network accelerator.

## Requirements

- Vivado 2025.1 (tested version)
- Nexys A7-100T
- FPGA part: xc7a100tcsg324-1

FINN, Docker, Ubuntu and Vitis HLS are not required
to import the supplied generated hardware.

## Model

- Tiny Fully Connected network (TFC)
- Weight precision: 2 bits
- Activation precision: 2 bits
- Input: 28 x 28 grayscale image
- Output: predicted digit from 0 to 9
- Software MNIST accuracy: 96.60% on 10,000 images

This is the experimental W2A2 model, not the team's
proposed final 8-bit model.

## Import into an existing Vivado project

Open a backup copy of the MicroBlaze project.

In the Vivado Tcl Console, execute:

    source {C:/path/to/FINN/scripts/import_finn.tcl}

Replace the example path with the actual location
of the downloaded FINN folder.

The script automatically imports all five HLS IP
cores, supporting RTL and memory initialization paths.

The accelerator module is:

    finn_accelerator_top

The import script does not replace the existing
MicroBlaze project top module.

## Accelerator interface

| Port | Width | Direction |
|---|---:|---|
| ap_clk | 1 | Input |
| ap_rst_n | 1 | Input |
| s_axis_tdata | 16 | Input |
| s_axis_tvalid | 1 | Input |
| s_axis_tready | 1 | Output |
| m_axis_tdata | 8 | Output |
| m_axis_tvalid | 1 | Output |
| m_axis_tready | 1 | Input |

Clock target: 100 MHz.
Reset: active low.

## Input format

Each image contains 784 unsigned 8-bit grayscale
pixels in row-major order.

Do not normalize pixels to floating-point values.
The accelerator includes input quantization.

Two consecutive pixels are packed into one
16-bit input word:

    word = pixel[2*i] | (pixel[2*i+1] << 8)

Exactly 392 accepted input transfers are required
for each image.

Input data must remain stable while TVALID is high
and TREADY is low.

A transfer occurs on a rising clock edge when
both TVALID and TREADY are high.

## Output format

One 8-bit classification result per image.
Valid predictions are integers from 0 to 9.

The receiver must assert m_axis_tready to accept
the result when m_axis_tvalid is asserted.

## MicroBlaze integration

The accelerator uses a streaming interface.

It does not directly implement a memory-mapped
AXI4-Lite interface, DMA interface or TLAST signal.

Reuse the team's existing communication adapter
if compatible. Otherwise, implement an appropriate
memory-mapped-to-stream adapter.

For initial testing, send one complete image and
receive its prediction before sending another.

Connect the accelerator to a compatible clock
and active-low reset.

If using IP Integrator, a Verilog module-reference
wrapper or additional IP packaging may be needed
because the accelerator top is SystemVerilog.

Do not assign the accelerator stream signals
directly to external FPGA board pins.

## Independent verification

From an empty working directory, execute:

    vivado -mode batch -source "C:/path/to/FINN/scripts/test_finn.tcl"

This creates a fresh project and runs the
sequential and continuous MNIST simulations.

Expected final output:

    FULL MNIST VERIFICATION PASSED

## Verified experimental results

| Parameter | Result |
|---|---:|
| Software-to-RTL agreement | 100% |
| Prediction comparisons | 200/200 |
| Unique MNIST images tested | 100 |
| RTL classification accuracy | 99% |
| Sequential latency | 16.640 us |
| Continuous average latency | 19.353 us |
| Simulated throughput | 148809.52 FPS |
| Original post-routing LUTs | 3609 |
| Original post-routing FFs | 5677 |
| BRAM18 equivalents | 10 |
| DSP blocks | 0 |
| Original post-routing WNS | +0.294 ns |
| Original post-routing WHS | +0.026 ns |
| Routing errors | 0 |

## Portability verification

All five HLS IP cores were successfully imported
into a new project from a relocated package.

Both MNIST simulation experiments passed again
with identical predictions and performance.

Independent synthesis also passed:

- LUTs: 3756
- FFs: 5681
- BRAM18 equivalents: 10
- DSPs: 0
- Unresolved black boxes: 0

## Limitations

Physical FPGA testing and MicroBlaze integration
remain pending.

Performance figures are from behavioral RTL
simulation, not physical board measurements.

The portable version has passed synthesis but
has not been independently placed and routed.

Board constraints must be supplied by the
integrated MicroBlaze project.

Some original Vitis IP packaging scripts retain
historical paths. They were not observed to
prevent the successful import and synthesis tests.

Do not rerun these original packaging scripts.

## References

FINN:
https://github.com/Xilinx/finn

FINN HLS Library:
https://github.com/Xilinx/finn-hlslib

FINN documentation:
https://finn.readthedocs.io/

Third-party copyright and license notices must
be retained.
