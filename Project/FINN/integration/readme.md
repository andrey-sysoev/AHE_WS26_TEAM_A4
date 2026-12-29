# FINN Accelerator — FPGA Integration

Hardware integration and performance evaluation of the
FINN-based MNIST classifier on the Nexys A7-100T FPGA.

## Overview

The FINN accelerator is integrated into a MicroBlaze-based
embedded system through a custom AXI4-Lite interface.

## Hardware Architecture

- **FPGA:** Nexys A7-100T (XC7A100T)
- **Processor:** MicroBlaze
- **Interface:** AXI4-Lite
- **Clock frequency:** 100 MHz
- **Dataset:** MNIST

## Repository Structure

| File | Description |
|---|---|
| [finn_accelerator_top.sv](finn_accelerator_top.sv) | Accelerator top-level module |
| [finn_axi_wrapper.v](finn_axi_wrapper.v) | AXI4-Lite interface |
| [main.c](main.c) | Benchmark application |
| [mnist_test_100.h](mnist_test_100.h) | Test images and labels |
| [finn_benchmark.png](finn_benchmark.png) | Benchmark output |

## Benchmark Results

| Metric | Result |
|---|---:|
| Test samples | 100 |
| Correct classifications | 99 |
| Classification accuracy | **99.0%** |
| Average transfer time | 741.83 µs |
| Average post-transfer latency | 12.91 µs |
| Average end-to-end latency | 755.50 µs |

### Hardware Validation

![FINN Hardware Benchmark](finn_benchmark.png)

## Configuration Notes

The paths to the FINN weight and threshold files must
be adjusted to match the local project directory.