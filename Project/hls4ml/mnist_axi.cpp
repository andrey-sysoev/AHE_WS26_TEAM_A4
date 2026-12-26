#include "ap_fixed.h"
#include "ap_int.h"
#include "myproject.h"
#include "mnist_axi.h"

void mnist_axi(const unsigned int pixels[196], unsigned int *digit) {
#pragma HLS INTERFACE mode=s_axilite port=pixels bundle=CTRL
#pragma HLS INTERFACE mode=s_axilite port=digit  bundle=CTRL
#pragma HLS INTERFACE mode=s_axilite port=return bundle=CTRL

    input_t  x[784];
    result_t y[10];
#pragma HLS ARRAY_PARTITION variable=x complete
#pragma HLS ARRAY_PARTITION variable=y complete

unpack:
    for (int i = 0; i < 196; i++) {
#pragma HLS PIPELINE II=1
        unsigned int w = pixels[i];
        for (int b = 0; b < 4; b++) {
            ap_uint<8> p = (w >> (8 * b)) & 0xFF;
            // q = floor(p * 1024 / 255) without a divider (exact for p = 0..255)
            ap_uint<10> p4 = ((ap_uint<10>)p) << 2;
            ap_uint<10> t = p4 + 1;
            ap_uint<19> tm = ((ap_uint<19>)t << 8) + t;
            ap_uint<11> q = p4 + (tm >> 16);
            input_t v;
            v.range(15, 0) = q;
            x[4 * i + b] = v;
        }
    }

    myproject(x, y);

    unsigned int best = 0;
    result_t best_val = y[0];
argmax:
    for (int k = 1; k < 10; k++) {
#pragma HLS UNROLL
        if (y[k] > best_val) {
            best_val = y[k];
            best = k;
        }
    }
    *digit = best;
}
