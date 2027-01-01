<h1 align="center">Advanced Hardware Engineering</h1>

<p align="center">
    Hochschule Hamm-Lippstadt<br>
    Winter Semester 2026/27 — Team A4
</p>

#Handwritten Digit Recognition on FPGA

## Repository Overview

This repository contains laboratory exercises, project
implementations and seminar paper materials developed
during the Advanced Hardware Engineering course.

| Directory | Description |
|---|---|
| [Labs](Labs/) | Laboratory assignments and implementations |
| [Project](Project/) | FPGA-based MNIST classification project |
| [Seminar Paper](Seminar%20Paper/) | Seminar paper materials |

## Project Overview

The project investigates different implementation
approaches for handwritten digit recognition on the
Nexys A7-100T FPGA.

Three inference approaches are implemented and evaluated:

- MicroBlaze software inference
- hls4ml hardware acceleration
- FINN hardware acceleration

The main task of project is to compare differences in classification accuracy,
inference latency, and FPGA resource utilization.

## System Architecture

The interactive demonstration uses a Python graphical
interface to capture handwritten digits. The input image
is resized to 28 × 28 pixels and transmitted to the
MicroBlaze processor through UART.

```mermaid
flowchart TD
    A["Python Drawing GUI"] --> B["Image Preprocessing"]
    B --> C["UART Communication"]
    C --> D["MicroBlaze Processor"]
    D --> E["INT8 Inference"]
    E --> F["Classification Result"]
    F --> G["Seven-Segment Display"]
    F --> H["Python GUI"]
```

The hls4ml and FINN accelerators are evaluated using
separate hardware configurations.

## Neural Network Architecture

The baseline neural network(NN) is a multilayer
perceptron trained on the MNIST dataset.

```mermaid
flowchart LR
    A["Input Layer<br>784 neurons"] --> B["Hidden Layer<br>16 neurons<br>ReLU"]
    B --> C["Output Layer<br>10 neurons"]
    C --> D["Predicted Digit"]
```

| Parameter | Specification |
|---|---|
| Dataset | MNIST |
| Input resolution | 28 × 28 pixels |
| Input features | 784 |
| Hidden neurons | 16 |
| Output classes | 10 |
| Baseline quantization | INT8 |

*Due hardware limitations,FINN was assigned to use a separate experimental low-precision
neural network with 2-bit weights and activations.

## Implementation Approaches

### MicroBlaze Software Inference

The quantized NNis implemented in C and
executed directly on the MicroBlaze soft-core processor.

- Fixed-point arithmetic
- INT8 neural network inference
- AXI Timer performance measurement
- UART communication
- Seven-segment display output

### hls4ml Hardware Acceleration

The NN is converted into a 
hardware accelerator using hls4ml and integrated
into the MicroBlaze system through AXI4-Lite.

### FINN Hardware Acceleration

The FINN accelerator implements a streaming neural
network architecture using quantized layers.

A custom AXI4-Lite wrapper enables communication between
MicroBlaze and the AXI-Stream accelerator.

## Hardware Benchmark Results

| Metric | hls4ml | FINN |
|---|---:|---:|
| Test images | 100 | 100 |
| Classification accuracy | 96% | 99% |
| Average end-to-end latency | 437.30 µs | 755.50 µs |

The latency measurements include the communication
overhead between MicroBlaze and the accelerators.

The two accelerators use different neural network
configurations and quantization approaches.

## Interactive Demonstration

A Python app allows to draw digits 
and transmit them directly to the FPGA.

The classification result is displayed both
in the app and on the FPGA
seven-segment display.

## Project Structure

| Directory | Description |
|---|---|
| [Demo](Demo/) | Interactive handwritten digit recognition |
| [Documentation](Project/Documentation/) | Project documentation |
| [Python](Project/Python/) | Model training and evaluation |
| [Quantization](Project/Quantization/) | Model quantization |
| [Firmware](Project/Firmware/) | MicroBlaze C inference |
| [Hardware](Project/Hardware/) | FPGA hardware architecture |
| [hls4ml](Project/hls4ml/) | hls4ml accelerator |
| [FINN](Project/FINN/) | FINN accelerator |

## Development Environment

| Component | Specification |
|---|---|
| FPGA development board | Nexys A7-100T |
| FPGA device | Xilinx Artix-7 XC7A100T |
| Embedded processor | MicroBlaze |
| System clock | 100 MHz |
| Hardware development | Vivado |
| Embedded development | Vitis |
| Model development | Python, TensorFlow, Keras |
| Hardware acceleration | hls4ml, FINN |
| Communication | UART, AXI4-Lite, AXI-Stream |
