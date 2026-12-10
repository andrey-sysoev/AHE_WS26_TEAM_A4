# MNIST Neural Network — Python

This folder contains the Python implementation of handwritten digit recognition model for the AI-Based Handwritten Digit Recognition on Nexys A7-100T.

## Model Architecture

- **Framework:** TensorFlow / Keras
- **Dataset:** MNIST
- **Network:** 784 → 16 (ReLU) → 10
- **Training:** 5 epochs, batch size 128
- **Test accuracy:** 93.56% (10,000 MNIST test images)

## Files

- `train_mnist.py` — Loads MNIST, trains and evaluates the neural network, and saves the results.
- `mnist_model.keras` — Trained neural network model.
- `mnist_training_history.npz` — Training and validation accuracy/loss recorded over five epochs.

## How to Run

Install the required Python packages:

```bash
pip install tensorflow keras numpy
```

Run the training script:

```bash
python train_mnist.py
```
