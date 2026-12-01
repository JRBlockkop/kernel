#include <stdint.h>
#include "systick.h"
#include "uart.h"

static void uint_to_str(uint32_t value, char *buf)
{
    char tmp[10];
    uint32_t i = 0;

    if (!value) {
        buf[0] = '0';
        buf[1] = '\0';
        return;
    }

    while (value) {
        tmp[i++] = '0' + (value % 10);
        value /= 10;
    }

    uint32_t j = 0;

    while (i)
        buf[j++] = tmp[--i];

    buf[j] = '\0';
}

void printk(const char *message)
{
    uint32_t ms = uptime_ms();

    uint32_t seconds = ms / 1000;
    uint32_t milliseconds = ms % 1000;

    char num[12];

    uart_write("[");

    uint_to_str(seconds, num);

    uint32_t len = 0;
    while (num[len]) len++;

    for (uint32_t i = len; i < 6; i++)
        uart_write(" ");

    uart_write(num);
    uart_write(".");

    uint_to_str(milliseconds, num);

    len = 0;
    while (num[len]) len++;

    for (uint32_t i = len; i < 3; i++)
        uart_write("0");

    uart_write(num);
    uart_write("] ");

    uart_write(message);
    uart_write("\r\n");
}