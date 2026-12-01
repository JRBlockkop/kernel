#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(void);

void uart_write_char(char c);
void uart_write(const char *str);
void uart_write_u8(uint8_t value);

char uart_read_char(void);
int uart_available(void);

void uart_flush(void);
void uart_write_hex(uint32_t value);

#endif