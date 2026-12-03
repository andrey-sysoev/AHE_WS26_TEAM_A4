import numpy as np
import keras
from keras import layers

(x_train, y_train), (x_test, y_test) = keras.datasets.mnist.load_data()
# Load MNIST dataset from "https://storage.googleapis.com/tensorflow/tf-keras-datasets/"

x_train = x_train.astype("float32") / 255.0
x_test = x_test.astype("float32") / 255.0
x_train = x_train.reshape(-1, 784)
x_test = x_test.reshape(-1, 784)

keras.utils.set_random_seed(42)

model = keras.Sequential([
    keras.Input(shape=(784,)),
    layers.Dense(16, activation="relu"),
    layers.Dense(10)
])

model.compile(
    optimizer="adam",
    loss=keras.losses.SparseCategoricalCrossentropy(
        from_logits=True
    ),
    metrics=["accuracy"]
)

history = model.fit(
    x_train,
    y_train,
    epochs=5,
    batch_size=128,
    validation_split=0.1
)

np.savez(
    "mnist_training_history.npz",
    loss=history.history["loss"],
    accuracy=history.history["accuracy"],
    val_loss=history.history["val_loss"],
    val_accuracy=history.history["val_accuracy"]
)

loss, accuracy = model.evaluate(x_test, y_test)
print(f"Test accuracy: {accuracy * 100:.2f}%")
model.save("mnist_model.keras")
np.savez(
    "mnist_test_samples.npz",
    images=x_test[:100],
    labels=y_test[:100]
)

print("Model and test samples saved.")
