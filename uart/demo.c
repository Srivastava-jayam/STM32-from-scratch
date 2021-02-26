/* Jayam Srivastava */

#include "clock.h"
#include "uart.h"

int main(void)
{
	int c;

	clock_init();
	uart_init(115200);

	uart_puts("\npolling, press a key: ");
	c = uart_getc();
	uart_putc(c);

	uart_rx_irq();
	uart_puts("\nnow with interrupts, keep typing\n");

	for (;;) {
		/* stands in for slow work, typed bytes pile up meanwhile */
		delay_ms(2000);

		c = uart_read();
		if (c < 0)
			continue;
		uart_puts("got: ");
		for (; c >= 0; c = uart_read())
			uart_putc(c);
		uart_puts("  dropped: ");
		uart_dec(uart_dropped());
		uart_puts("\n");
	}
}
