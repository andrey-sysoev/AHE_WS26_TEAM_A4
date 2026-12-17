#ifndef MNIST_AXI_H_
#define MNIST_AXI_H_

// AXI4-Lite wrapper around the hls4ml MNIST network (784 -> 16 -> 10).
// pixels: 196 words, each holding 4 pixels (byte 0 = pixel 4*i, byte 3 = pixel 4*i+3), values 0..255
// digit:  predicted digit 0..9
void mnist_axi(const unsigned int pixels[196], unsigned int *digit);

#endif
