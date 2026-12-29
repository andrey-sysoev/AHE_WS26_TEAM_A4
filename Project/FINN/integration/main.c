#include <stdint.h>
#include "xparameters.h"
#include "xil_io.h"
#include "xil_printf.h"
#include "mnist_test_100.h"

#define NN_BASE 0x00020000U

#define AP_CTRL     (NN_BASE + 0x000U)
#define PIXEL_DATA  (NN_BASE + 0x004U)
#define DIGIT_DATA  (NN_BASE + 0x008U)

#define STATUS_DONE  0x01U
#define STATUS_READY 0x02U

#define TIMER_BASE XPAR_AXI_TIMER_0_BASEADDR

#define TCSR0 (TIMER_BASE + 0x00U)
#define TLR0  (TIMER_BASE + 0x04U)
#define TCR0  (TIMER_BASE + 0x08U)

#define NUM_PIXELS 784
#define NUM_WORDS  392
#define TIMEOUT    10000000U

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

static int wait_status(uint32_t mask)
{
    for (uint32_t timeout = 0;
         timeout < TIMEOUT; timeout++) {

        if (Xil_In32(AP_CTRL) & mask)
            return 1;
    }

    return 0;
}

int main(void)
{
    int correct = 0;
    int mismatches = 0;

    uint64_t total_transfer = 0;
    uint64_t total_post_transfer = 0;
    uint64_t total_e2e = 0;

    xil_printf("\r\nMNIST FINN Benchmark\r\n");

    xil_printf("Accelerator base: 0x%08x\r\n",
               (unsigned int)NN_BASE);

    xil_printf("Timer frequency: 100 MHz\r\n");
    xil_printf("Test images: %d\r\n", TEST_COUNT);
    xil_printf("Pixels per image: %d\r\n", NUM_PIXELS);
    xil_printf("16-bit words per image: %d\r\n\r\n",
               NUM_WORDS);

    for (int n = 0; n < TEST_COUNT; n++) {

        timer_start();

        uint32_t t0 = timer_read();

        Xil_Out32(AP_CTRL, 1U);

        for (int i = 0; i < NUM_WORDS; i++) {

            if (!wait_status(STATUS_READY)) {

                xil_printf(
                    "ERROR: Pixel timeout, image %d, word %d\r\n",
                    n, i
                );

                return 1;
            }

            uint32_t word =
                ((uint32_t)test_images[n][2*i] & 0xFFU) |
                (((uint32_t)test_images[n][2*i+1] & 0xFFU) << 8);

            Xil_Out32(PIXEL_DATA, word);
        }

        uint32_t t1 = timer_read();

        if (!wait_status(STATUS_DONE)) {

            xil_printf(
                "ERROR: FINN timeout, image %d\r\n",
                n
            );

            return 1;
        }

        uint32_t t2 = timer_read();

        uint32_t digit =
            Xil_In32(DIGIT_DATA) & 0xFFU;

        uint32_t t3 = timer_read();

        if (digit > 9U) {

            xil_printf(
                "ERROR: Invalid prediction %u, image %d\r\n",
                (unsigned int)digit, n
            );

            return 1;
        }

        uint32_t transfer_cycles = t1 - t0;
        uint32_t post_transfer_cycles = t2 - t1;
        uint32_t e2e_cycles = t3 - t0;

        total_transfer += transfer_cycles;
        total_post_transfer += post_transfer_cycles;
        total_e2e += e2e_cycles;

        if (digit == expected_labels[n])
            correct++;

        if (digit != expected_predictions[n])
            mismatches++;

        xil_printf(
            "Image %d | True: %d | hls4ml Python: %d | FINN: %d\r\n",
            n,
            expected_labels[n],
            expected_predictions[n],
            (int)digit
        );

        xil_printf("Transfer: %u cycles | ",
                   (unsigned int)transfer_cycles);

        print_time(transfer_cycles);

        xil_printf("\r\nPost-transfer: %u cycles | ",
                   (unsigned int)post_transfer_cycles);

        print_time(post_transfer_cycles);

        xil_printf("\r\nEnd-to-end: %u cycles | ",
                   (unsigned int)e2e_cycles);

        print_time(e2e_cycles);

        xil_printf("\r\n\r\n");
    }

    Xil_Out32(TCSR0, 0x00U);

    xil_printf("--- FINN BENCHMARK RESULTS ---\r\n");

    xil_printf("Correct: %d/%d\r\n",
               correct, TEST_COUNT);

    xil_printf("Accuracy: %d.%02d%%\r\n",
               (correct * 100) / TEST_COUNT,
               ((correct * 10000) / TEST_COUNT) % 100);

    xil_printf("FINN-hls4ml prediction differences: %d\r\n",
               mismatches);

    uint32_t avg_transfer =
        (uint32_t)(total_transfer / TEST_COUNT);

    uint32_t avg_post_transfer =
        (uint32_t)(total_post_transfer / TEST_COUNT);

    uint32_t avg_e2e =
        (uint32_t)(total_e2e / TEST_COUNT);

    xil_printf("Average transfer: %u cycles | ",
               (unsigned int)avg_transfer);

    print_time(avg_transfer);

    xil_printf("\r\nAverage post-transfer: %u cycles | ",
               (unsigned int)avg_post_transfer);

    print_time(avg_post_transfer);

    xil_printf("\r\nAverage end-to-end: %u cycles | ",
               (unsigned int)avg_e2e);

    print_time(avg_e2e);

    xil_printf("\r\n\r\nBenchmark completed.\r\n");

    while (1) {
    }

    return 0;
}