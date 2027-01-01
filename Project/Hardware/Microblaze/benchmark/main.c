#include <stdint.h>
#include "xparameters.h"
#include "xtmrctr.h"
#include "xil_printf.h"
#include "xstatus.h"
#include "nn_inference.h"
#include "mnist_test_100.h"

#define TIMER_BASEADDR XPAR_XTMRCTR_0_BASEADDR
#define TIMER_CHANNEL  0
#define TIMER_FREQ_HZ  XPAR_XTMRCTR_0_CLOCK_FREQUENCY

#if TEST_COUNT != 100
#error "Expected 100 MNIST test images"
#endif

static void print_latency(uint32_t cycles)
{
    uint64_t us100 =
        ((uint64_t)cycles * 100000000ULL) / TIMER_FREQ_HZ;

    xil_printf("%u.%02u us",
               (unsigned int)(us100 / 100ULL),
               (unsigned int)(us100 % 100ULL));
}

int main(void)
{
    XTmrCtr Timer;

    int correct = 0;
    uint64_t total_cycles = 0;

    uint32_t min_cycles = UINT32_MAX;
    uint32_t max_cycles = 0;

    if (XTmrCtr_Initialize(&Timer, TIMER_BASEADDR)
        != XST_SUCCESS) {

        xil_printf("ERROR: Timer initialization failed\r\n");
        return 1;
    }

    XTmrCtr_SetOptions(&Timer, TIMER_CHANNEL, 0);
    XTmrCtr_SetResetValue(&Timer, TIMER_CHANNEL, 0);

    xil_printf("\r\n");
    xil_printf("MNIST MicroBlaze Software Benchmark\r\n");
    xil_printf("Timer frequency: %u Hz\r\n",
               (unsigned int)TIMER_FREQ_HZ);
    xil_printf("Test images: %d\r\n\r\n", TEST_COUNT);

    for (int n = 0; n < TEST_COUNT; n++) {

        XTmrCtr_Reset(&Timer, TIMER_CHANNEL);
        XTmrCtr_Start(&Timer, TIMER_CHANNEL);

        int prediction = nn_predict(test_images[n]);

        XTmrCtr_Stop(&Timer, TIMER_CHANNEL);

        uint32_t cycles =
            XTmrCtr_GetValue(&Timer, TIMER_CHANNEL);

        total_cycles += cycles;

        if (cycles < min_cycles)
            min_cycles = cycles;

        if (cycles > max_cycles)
            max_cycles = cycles;

        if (prediction == expected_labels[n])
            correct++;

        xil_printf(
            "Image %d | True: %d | MicroBlaze: %d | ",
            n,
            expected_labels[n],
            prediction
        );

        print_latency(cycles);
        xil_printf("\r\n");
    }

    uint32_t avg_cycles =
        (uint32_t)(total_cycles / TEST_COUNT);

    xil_printf("\r\n");
    xil_printf("--- MICROBlaze BENCHMARK RESULTS ---\r\n");

    xil_printf("Test images: %d\r\n", TEST_COUNT);

    xil_printf("Correct: %d/%d\r\n",
               correct, TEST_COUNT);

    xil_printf("Accuracy: %d.%02d%%\r\n",
               (correct * 100) / TEST_COUNT,
               ((correct * 10000) / TEST_COUNT) % 100);

    xil_printf("Average inference cycles: %u\r\n",
               (unsigned int)avg_cycles);

    xil_printf("Average inference latency: ");
    print_latency(avg_cycles);

    xil_printf("\r\nMinimum inference latency: ");
    print_latency(min_cycles);

    xil_printf("\r\nMaximum inference latency: ");
    print_latency(max_cycles);

    xil_printf("\r\n\r\nBenchmark completed.\r\n");

    while (1) {
    }
}
