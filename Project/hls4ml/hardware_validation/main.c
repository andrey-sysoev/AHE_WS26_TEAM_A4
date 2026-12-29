#include <stdint.h>
#include "xparameters.h"
#include "xil_io.h"
#include "xil_printf.h"
#include "mnist_test_100.h"

#define NN_BASE XPAR_MNIST_AXI_0_BASEADDR

#define AP_CTRL     (NN_BASE + 0x000U)
#define DIGIT_DATA  (NN_BASE + 0x010U)
#define PIXELS_BASE (NN_BASE + 0x400U)

#define TIMER_BASE XPAR_AXI_TIMER_0_BASEADDR
#define TCSR0 (TIMER_BASE + 0x00U)
#define TLR0  (TIMER_BASE + 0x04U)
#define TCR0  (TIMER_BASE + 0x08U)

#define NUM_WORDS 196

static void timer_start(void)
{
    Xil_Out32(TCSR0, 0x00U);
    Xil_Out32(TLR0, 0x00U);
    Xil_Out32(TCSR0, 0x20U);
    Xil_Out32(TCSR0, 0x00U);
    Xil_Out32(TCSR0, 0x80U);
}

static uint32_t timer_read(void)
{
    return Xil_In32(TCR0);
}

static void print_time(uint32_t cycles)
{
    xil_printf("%u.%02u us",
               (unsigned int)(cycles / 100U),
               (unsigned int)(cycles % 100U));
}

int main(void)
{
    int correct = 0;
    int mismatches = 0;

    uint64_t total_inference = 0;
    uint64_t total_e2e = 0;

    xil_printf("\r\nMNIST hls4ml Benchmark\r\n");
    xil_printf("Timer frequency: 100 MHz\r\n\r\n");

    for (int n = 0; n < TEST_COUNT; n++) {

        timer_start();

        uint32_t t0 = timer_read();

        for (int i = 0; i < NUM_WORDS; i++) {
            uint32_t word =
                ((uint32_t)test_images[n][4*i]) |
                ((uint32_t)test_images[n][4*i+1] << 8) |
                ((uint32_t)test_images[n][4*i+2] << 16) |
                ((uint32_t)test_images[n][4*i+3] << 24);

            Xil_Out32(PIXELS_BASE + 4*i, word);
        }

        uint32_t t1 = timer_read();

        Xil_Out32(AP_CTRL, 1U);

        uint32_t done = 0;

        for (uint32_t timeout = 0;
             timeout < 10000000U; timeout++) {

            if (Xil_In32(AP_CTRL) & 0x2U) {
                done = 1;
                break;
            }
        }

        uint32_t t2 = timer_read();

        if (!done) {
            xil_printf("ERROR: Accelerator timeout\r\n");
            return 1;
        }

        uint32_t digit = Xil_In32(DIGIT_DATA);

        uint32_t t3 = timer_read();

        uint32_t inference_cycles = t2 - t1;
        uint32_t e2e_cycles = t3 - t0;

        total_inference += inference_cycles;
        total_e2e += e2e_cycles;

        if (digit == expected_labels[n])
            correct++;

        if (digit != expected_predictions[n])
            mismatches++;

        xil_printf(
            "Image %d | True: %d | Python: %d | HW: %d\r\n",
            n,
            expected_labels[n],
            expected_predictions[n],
            (int)digit
        );

        xil_printf("Inference: %u cycles | ",
                   (unsigned int)inference_cycles);

        print_time(inference_cycles);

        xil_printf("\r\nEnd-to-end: %u cycles | ",
                   (unsigned int)e2e_cycles);

        print_time(e2e_cycles);

        xil_printf("\r\n\r\n");
    }

    xil_printf("--- BENCHMARK RESULTS ---\r\n");

    xil_printf("Correct: %d/%d\r\n",
               correct, TEST_COUNT);

    xil_printf("Accuracy: %d%%\r\n",
               correct * 100 / TEST_COUNT);

    xil_printf("Python-hls4ml mismatches: %d\r\n",
               mismatches);

    uint32_t avg_inference =
        (uint32_t)(total_inference / TEST_COUNT);

    uint32_t avg_e2e =
        (uint32_t)(total_e2e / TEST_COUNT);

    xil_printf("Average inference: %u cycles | ",
               (unsigned int)avg_inference);

    print_time(avg_inference);

    xil_printf("\r\nAverage end-to-end: %u cycles | ",
               (unsigned int)avg_e2e);

    print_time(avg_e2e);

    xil_printf("\r\n");

    while (1) {
    }

    return 0;
}