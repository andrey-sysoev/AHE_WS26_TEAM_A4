# MicroBlaze Hardware Platform

This directory contains the MicroBlaze FPGA hardware
platform.
The system serves as the baseline for performance
comparison with the hls4ml and FINN hardware accelerators.

## Hardware Architecture

The hardware platform was developed in Vivado for the
- **FPGA:** Xilinx Artix-7 XC7A100T
- **System clock:** 100 MHz

### Block Design

![MicroBlaze Hardware Architecture](microblaze_block_design.png)

[Vivado Block Design File](design_1.bd)

## Benchmark Results

[Benchmark source code](benchmark/main.c)

![Benchmark Results](benchmark/microblaze_benchmark.png)

## Resource Utilization

![Resource Utilization](benchmark/microblaze_utilization.png)

## Timing Summary

![Timing Summary](benchmark/microblaze_timing.png)

## Related Directories

- [Firmware](../../Firmware/) — C inference implementation and quantized model weights.
- [Demo](../../Demo/) — interactive handwritten digit recognition via UART.
- [hls4ml](../../hls4ml/) — hls4ml hardware accelerator.
- [FINN](../../FINN/) — FINN hardware accelerator.