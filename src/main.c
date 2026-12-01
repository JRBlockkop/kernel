#include <stdint.h>
#include "systick.h"
#include "gpio.h"
#include "uart.h"
#include "kmesg.h"

int main(void)
{
    uart_init();

    __asm volatile ("cpsie i");

    systick_init();

    printk("Kernel init");

    uart_write("\x1B[2J\x1B[H");

    while (1)
    {
        printk("Kernel lol");
        delay_ms(2);
    }
}
