/* Jayam Srivastava */

#include "uart.h"
#include "clock.h"
#include "gpio.h"

#define SR_ORE		BIT(3)
#define SR_RXNE		BIT(5)
#define SR_TXE		BIT(7)

#define CR1_RE		BIT(2)
#define CR1_TE		BIT(3)
#define CR1_RXNEIE	BIT(5)
#define CR1_UE		BIT(13)

/* 256 so the uint8_t indexes wrap by themselves */
static volatile uint8_t buf[256];
static volatile uint8_t head, tail;
static volatile uint32_t dropped;

void uart_init(uint32_t baud)
{
	RCC->APB1ENR |= USART2EN;
	(void)RCC->APB1ENR;

	gpio_pull(GPIOA, 3, PULL_UP);
	gpio_af(GPIOA, 2, 7);
	gpio_af(GPIOA, 3, 7);

	USART2->BRR = (PCLK1 + baud / 2) / baud;
	USART2->CR1 = CR1_UE | CR1_TE | CR1_RE;
}

void uart_putc(char c)
{
	while (!(USART2->SR & SR_TXE))
		;
	USART2->DR = (uint8_t)c;
}

void uart_puts(const char *s)
{
	while (*s) {
		if (*s == '\n')
			uart_putc('\r');
		uart_putc(*s++);
	}
}

void uart_dec(int32_t n)
{
	char s[12];
	int i = sizeof s - 1;
	uint32_t u = n < 0 ? -(uint32_t)n : (uint32_t)n;

	s[i] = 0;
	do {
		s[--i] = '0' + u % 10;
		u /= 10;
	} while (u);
	if (n < 0)
		s[--i] = '-';
	uart_puts(s + i);
}

void uart_hex(uint8_t b)
{
	const char *digits = "0123456789ABCDEF";

	uart_putc(digits[b >> 4]);
	uart_putc(digits[b & 15]);
}

int uart_getc(void)
{
	while (!(USART2->SR & SR_RXNE))
		;
	return USART2->DR & 0xff;
}

void uart_rx_irq(void)
{
	head = tail = 0;
	USART2->CR1 |= CR1_RXNEIE;
	irq_enable(IRQ_USART2);
}

void usart2_isr(void)
{
	uint32_t sr = USART2->SR;
	uint8_t c = USART2->DR;		/* also clears an overrun */

	if (sr & SR_ORE)
		dropped++;
	if (!(sr & SR_RXNE))
		return;
	if ((uint8_t)(head + 1) == tail) {
		dropped++;
		return;
	}
	buf[head] = c;
	head++;
}

int uart_read(void)
{
	int c;

	if (head == tail)
		return -1;
	c = buf[tail];
	tail++;
	return c;
}

uint32_t uart_dropped(void)
{
	return dropped;
}
