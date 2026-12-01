
#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))

#define RCC_BASE       0x40023800UL
#define RCC_AHBENR     REG32(RCC_BASE + 0x1CUL)
#define RCC_APB1ENR    REG32(RCC_BASE + 0x24UL)

#define GPIOA_BASE     0x40020000UL
#define GPIOA_MODER    REG32(GPIOA_BASE + 0x00UL)
#define GPIOA_OTYPER   REG32(GPIOA_BASE + 0x04UL)
#define GPIOA_OSPEEDR  REG32(GPIOA_BASE + 0x08UL)
#define GPIOA_PUPDR    REG32(GPIOA_BASE + 0x0CUL)
#define GPIOA_AFRL     REG32(GPIOA_BASE + 0x20UL)

#define USART2_BASE    0x40004400UL
#define USART2_SR      REG32(USART2_BASE + 0x00UL)
#define USART2_DR      REG32(USART2_BASE + 0x04UL)
#define USART2_BRR     REG32(USART2_BASE + 0x08UL)
#define USART2_CR1     REG32(USART2_BASE + 0x0CUL)
#define USART2_CR2     REG32(USART2_BASE + 0x10UL)
#define USART2_CR3     REG32(USART2_BASE + 0x14UL)

#ifndef UART_CLOCK_HZ
#define UART_CLOCK_HZ 2097000UL
#endif

#define UART_BAUDRATE 115200UL

void uart_init(void)
{
    RCC_AHBENR |= (1UL << 0);

    RCC_APB1ENR |= (1UL << 17);

    (void)RCC_APB1ENR;

    GPIOA_MODER &= ~((3UL << 4) | (3UL << 6));
    GPIOA_MODER |=  ((2UL << 4) | (2UL << 6));

    GPIOA_OTYPER &= ~((1UL << 2) | (1UL << 3));

    GPIOA_OSPEEDR |= ((3UL << 4) | (3UL << 6));

    GPIOA_PUPDR &= ~((3UL << 4) | (3UL << 6));
    GPIOA_PUPDR |=  ((1UL << 4) | (1UL << 6));

    GPIOA_AFRL &= ~((0xFUL << 8) | (0xFUL << 12));
    GPIOA_AFRL |=  ((7UL << 8) | (7UL << 12));

    USART2_CR1 = 0;
    USART2_CR2 = 0;
    USART2_CR3 = 0;

    USART2_BRR = (UART_CLOCK_HZ + UART_BAUDRATE / 2)
                 / UART_BAUDRATE;

    USART2_CR1 =
        (1UL << 13) |
        (1UL << 3)  |
        (1UL << 2);
}

void uart_write_char(char c)
{
    while (!(USART2_SR & (1UL << 7)));

    USART2_DR = (uint8_t)c;
}

void uart_write(const char *str)
{
    while (*str)
    {
        if (*str == '\n')
            uart_write_char('\r');

        uart_write_char(*str++);
    }
}

void uart_write_u8(uint8_t value)
{
    uart_write_char((char)value);
}

char uart_read_char(void)
{
    while (!(USART2_SR & (1UL << 5)));

    return (char)(USART2_DR & 0xFF);
}

int uart_available(void)
{
    return (USART2_SR & (1UL << 5)) != 0;
}


void uart_flush(void)
{
    while (!(USART2_SR & (1UL << 6)));
}

void uart_write_hex(uint32_t value)
{
    static const char hex[] = "0123456789ABCDEF";

    for (int i = 7; i >= 0; i--)
    {
        uart_write_char(hex[(value >> (i * 4)) & 0xF]);
    }
}