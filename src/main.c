#include <stdint.h>
#include "systick.h"
#include "gpio.h"
#include "uart.h"

int main(void)
{
    systick_init();

    uart_init();

    uart_write("\x1B[2J\x1B[H");

    while (1)
    {
        uart_write("=");
        delay_ms(1);
    }
}
