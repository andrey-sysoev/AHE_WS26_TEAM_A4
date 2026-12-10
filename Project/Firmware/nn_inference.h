#ifndef NN_INFERENCE_H
#define NN_INFERENCE_H

#include <stdint.h>
#include "nn_config.h"

int nn_predict(const uint8_t input[INPUT_SIZE]);

#endif