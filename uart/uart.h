/* Jayam Srivastava */

#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(uint32_t baud);
void uart_putc(char c);
void uart_puts(const char *s);
void uart_dec(int32_t n);
void uart_hex(uint8_t b);

/* waits for a byte */
int uart_getc(void);

/* after uart_rx_irq() bytes land in a buffer, uart_read() gives -1 when it is empty */
void uart_rx_irq(void);
int uart_read(void);
uint32_t uart_dropped(void);

#endif
