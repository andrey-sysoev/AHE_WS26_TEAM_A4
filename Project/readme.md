# AI-Based Handwritten Digit Recognition on FPGA

Advanced Hardware Engineering — Team A4

## Project Overview

The purpose of this project is the implementation of neural networks 
for handwritten digit recognition on 
the Nexys A7-100T FPGA using hls4ml and FINN.

The project covers neural network training, quantization,
hardware acceleration.

## Repository Structure

| Directory | Description |
|---|---|
| [Documentation](Documentation/) | Project documentation |
| [Python](Python/) | Model training and evaluation |
| [Quantization](Quantization/) | Quantized model and reference data |
| [Firmware](Firmware/) | INT8 inference implementation in C |
| [Hardware](Hardware/) | MicroBlaze hardware architecture |
| [hls4ml](hls4ml/) | hls4ml accelerator and hardware validation |
| [FINN](FINN/) | FINN accelerator and FPGA integration |

## Hardware Platform

- Board: Nexys A7-100T
- FPGA: Xilinx Artix-7
- Embedded processor: MicroBlaze
- Development tools: Vivado and Vitis
- Dataset: MNIST