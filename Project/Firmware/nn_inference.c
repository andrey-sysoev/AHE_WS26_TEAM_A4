#include <stdint.h>
#include "nn_weights.h"
#include "nn_config.h"

// Recognize one MNIST image (784 pixels, values 0..255)
int nn_predict(const uint8_t input[INPUT_SIZE])
{
    uint8_t hidden[HIDDEN_SIZE];

    // Dense 1 + ReLU + requantization
    for (int j = 0; j < HIDDEN_SIZE; j++) {
        int32_t acc = b1[j];

        for (int i = 0; i < INPUT_SIZE; i++) {
            acc += (int32_t)input[i] * (int32_t)W1[i][j];
        }

        // ReLU
        if (acc < 0) {
            acc = 0;
        }

        // Requantize to UINT8 (use INT64 to avoid overflow)
        int64_t scaled =
            ((int64_t)acc * NN_MULTIPLIER +
             (1LL << (NN_SHIFT - 1))) >> NN_SHIFT;

        if (scaled > 255) {
            scaled = 255;
        }

        hidden[j] = (uint8_t)scaled;
    }

    // Dense 2 + Argmax
    int best_digit = 0;
    int32_t best_score = INT32_MIN;

    for (int j = 0; j < OUTPUT_SIZE; j++) {
        int32_t acc = b2[j];

        for (int i = 0; i < HIDDEN_SIZE; i++) {
            acc += (int32_t)hidden[i] * (int32_t)W2[i][j];
        }

        if (acc > best_score) {
            best_score = acc;
            best_digit = j;
        }
    }

    return best_digit;
}