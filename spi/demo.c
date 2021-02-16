/* Jayam Srivastava */

#include <string.h>

#include "clock.h"
#include "spi.h"
#include "uart.h"
#include "w25q64.h"

/* the last sector gets erased and rewritten, the message crosses a page */
#define SPOT	(W25Q_SIZE - W25Q_SECTOR + 250)

int main(void)
{
	static const uint8_t msg[] = "written over spi2";
	uint8_t back[sizeof msg];
	uint32_t id;

	clock_init();
	uart_init(115200);
	spi_init(SPI_DIV32);

	id = w25q_id();
	uart_puts("\nid ");
	uart_hex(id >> 16);
	uart_putc(' ');
	uart_hex(id >> 8);
	uart_putc(' ');
	uart_hex(id);
	uart_puts("\n");

	if (id != W25Q_ID) {
		uart_puts("expected EF 40 17, check the wiring\n");
	} else if (w25q_erase(SPOT) || w25q_write(SPOT, msg, sizeof msg)) {
		uart_puts("flash stayed busy\n");
	} else {
		w25q_read(SPOT, back, sizeof back);
		if (memcmp(msg, back, sizeof msg) == 0) {
			uart_puts("read back: ");
			uart_puts((char *)back);
			uart_puts("\n");
		} else {
			uart_puts("read back does not match\n");
		}
	}

	/* keep a short transfer going so there is something to capture */
	for (;;) {
		w25q_id();
		delay_ms(10);
	}
}
