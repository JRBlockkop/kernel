#include <stdint.h>
#include "uart.h"

#define SYST_CSR  (*(volatile uint32_t*)0xE000E010)
#define SYST_RVR  (*(volatile uint32_t*)0xE000E014)
#define SYST_CVR  (*(volatile uint32_t*)0xE000E018)
#define SCB_ICSR (*(volatile uint32_t*)0xE000ED04)

#define SYST_CSR_ENABLE     (1U << 0)
#define SYST_CSR_TICKINT    (1U << 1)
#define SYST_CSR_CLKSOURCE  (1U << 2)
#define SYST_CSR_COUNTFLAG  (1U << 16)

#define SYSTICK_RELOAD 4194U

volatile uint32_t system_ticks = 0;

uint64_t uptime_ms(void)
{
    return system_ticks;
}

void systick_init(void)
{
    SYST_CSR = 0;

    system_ticks = 0;

    SYST_RVR = SYSTICK_RELOAD - 1;
    SYST_CVR = 0;

    SYST_CSR =
        (1U << 0) |  // ENABLE
        (1U << 1) |  // TICKINT
        (1U << 2);   // CLKSOURCE

}

void delay_ms(uint32_t ms)
{
    while (ms--)
    {
        while (!(SYST_CSR & (1U << 16)));
    }
}
