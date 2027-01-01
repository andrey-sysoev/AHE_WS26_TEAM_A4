#include <stdint.h>
#include "xparameters.h"
#include "xgpio.h"
#include "xtmrctr.h"
#include "xuartlite_l.h"
#include "xil_printf.h"
#include "xstatus.h"
#include "nn_inference.h"

#define GPIO_BASEADDR  XPAR_XGPIO_0_BASEADDR
#define TIMER_BASEADDR XPAR_XTMRCTR_0_BASEADDR
#define TIMER_CHANNEL  0
#define TIMER_FREQ_HZ  XPAR_XTMRCTR_0_CLOCK_FREQUENCY

#if defined(XPAR_XUARTLITE_0_BASEADDR)
#define UART_BASEADDR XPAR_XUARTLITE_0_BASEADDR
#elif defined(XPAR_AXI_UARTLITE_0_BASEADDR)
#define UART_BASEADDR XPAR_AXI_UARTLITE_0_BASEADDR
#elif defined(STDIN_BASEADDR)
#define UART_BASEADDR STDIN_BASEADDR
#else
#error "Find the AXI UART Lite base address in xparameters.h"
#endif

#define CMD_PING 0x50494E47U  /* ASCII PING */
#define CMD_MNST 0x4D4E5354U  /* ASCII MNST */
#define RX_TIMEOUT_TICKS (3U * TIMER_FREQ_HZ)

static uint8_t pixels[INPUT_SIZE];

static const uint8_t digit_segments[10] = {
    0xC0, 0xF9, 0xA4, 0xB0, 0x99,
    0x92, 0x82, 0xF8, 0x80, 0x90
};

static void display_digit(XGpio *gpio, int digit)
{
    if (digit < 0 || digit > 9)
        return;

    XGpio_DiscreteWrite(gpio, 2, 0xFF);
    XGpio_DiscreteWrite(gpio, 1, digit_segments[digit]);
    XGpio_DiscreteWrite(gpio, 2, 0xFE);
}

static void timer_start(XTmrCtr *timer)
{
    XTmrCtr_Reset(timer, TIMER_CHANNEL);
    XTmrCtr_Start(timer, TIMER_CHANNEL);
}

/* Read a byte before the overall frame deadline. */
static int receive_byte(XTmrCtr *timer, uint8_t *value)
{
    while (XUartLite_IsReceiveEmpty(UART_BASEADDR)) {
        if (XTmrCtr_GetValue(timer, TIMER_CHANNEL) >= RX_TIMEOUT_TICKS)
            return 0;
    }

    *value = XUartLite_RecvByte(UART_BASEADDR);
    return 1;
}

/* Return 1 on success, 0 on timeout, -1 on checksum mismatch. */
static int receive_image(XTmrCtr *timer)
{
    uint16_t checksum = 0;
    uint8_t lo, hi;
    int result = 0;

    timer_start(timer);

    for (int i = 0; i < INPUT_SIZE; i++) {
        if (!receive_byte(timer, &pixels[i]))
            goto finished;

        checksum = (uint16_t)(checksum + pixels[i]);
    }

    if (!receive_byte(timer, &lo) || !receive_byte(timer, &hi))
        goto finished;

    uint16_t received_checksum = (uint16_t)(lo | ((uint16_t)hi << 8));
    result = (received_checksum == checksum) ? 1 : -1;

finished:
    XTmrCtr_Stop(timer, TIMER_CHANNEL);
    return result;
}

int main(void)
{
    XGpio Display;
    XTmrCtr Timer;
    uint32_t command = 0;

    if (XGpio_Initialize(&Display, GPIO_BASEADDR) != XST_SUCCESS) {
        xil_printf("ERROR GPIO\r\n");
        return 1;
    }

    XGpio_SetDataDirection(&Display, 1, 0x00);
    XGpio_SetDataDirection(&Display, 2, 0x00);
    XGpio_DiscreteWrite(&Display, 1, 0xFF);
    XGpio_DiscreteWrite(&Display, 2, 0xFF);

    if (XTmrCtr_Initialize(&Timer, TIMER_BASEADDR) != XST_SUCCESS) {
        xil_printf("ERROR TIMER\r\n");
        return 1;
    }

    XTmrCtr_SetOptions(&Timer, TIMER_CHANNEL, 0);
    XTmrCtr_SetResetValue(&Timer, TIMER_CHANNEL, 0);

    xil_printf("MNIST MicroBlaze Demo Ready\r\n");

    while (1) {
        /* Wait for a four-byte command; no interrupts required. */
        command = (command << 8) | XUartLite_RecvByte(UART_BASEADDR);

        if (command == CMD_PING) {
            command = 0;
            xil_printf("PONG\r\n");
            continue;
        }

        if (command != CMD_MNST)
            continue;

        command = 0;
        int rx_status = receive_image(&Timer);

        if (rx_status == 0) {
            xil_printf("ERROR TIMEOUT\r\n");
            continue;
        }

        if (rx_status < 0) {
            xil_printf("ERROR CHECKSUM\r\n");
            continue;
        }

        /* Measure only CPU inference, not UART or display time. */
        timer_start(&Timer);
        int digit = nn_predict(pixels);
        XTmrCtr_Stop(&Timer, TIMER_CHANNEL);
        uint32_t ticks = XTmrCtr_GetValue(&Timer, TIMER_CHANNEL);

        if (digit < 0 || digit > 9) {
            xil_printf("ERROR PREDICTION\r\n");
            continue;
        }

        display_digit(&Display, digit);

        /* Result: digit, inference cycles, timer frequency (Hz). */
        xil_printf("RESULT %d %u %u\r\n",
                   digit, (unsigned int)ticks,
                   (unsigned int)TIMER_FREQ_HZ);
    }
}