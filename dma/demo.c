/* Jayam Srivastava */

#include <string.h>

#include "clock.h"
#include "dma.h"
#include "spi.h"
#include "uart.h"
#include "w25q64.h"

/* reads the same 32 KB with and without DMA and compares the CPU load */

#define SIZE	32768

static uint8_t a[SIZE], b[SIZE];
static volatile int finished, failed;

static void done(int err)
{
	spi_deselect();
	failed = err;
	finished = 1;
}

/* counts how much spare time there is until stop is set or the cycles run out */
__attribute__((noinline))
static uint32_t spare(volatile int *stop, uint32_t cycles)
{
	uint32_t t0 = DWT_CYCCNT;
	uint32_t n = 0;

	while (!*stop && DWT_CYCCNT - t0 < cycles)
		n++;
	return n;
}

static void report(const char *name, uint32_t cycles, uint32_t load)
{
	uart_puts(name);
	uart_dec(cycles / (HCLK / 1000000));
	uart_puts(" us, cpu load ");
	uart_dec(load / 10);
	uart_putc('.');
	uart_putc('0' + load % 10);
	uart_puts(" %\n");
}

static void compare(void)
{
	static volatile int never;
	uint32_t t0, cycles, busy, idle, load;

	t0 = DWT_CYCCNT;
	w25q_read(0, a, SIZE);
	report("polling: ", DWT_CYCCNT - t0, 1000);

	memset(b, 0, SIZE);
	finished = 0;
	t0 = DWT_CYCCNT;
	w25q_read_start(0);
	spi_dma_read(b, SIZE, done);
	busy = spare(&finished, HCLK);
	cycles = DWT_CYCCNT - t0;
	if (!finished || failed) {
		uart_puts("dma failed\n");
		return;
	}

	idle = spare(&never, cycles);
	load = busy < idle ? 1000 - busy * 1000 / idle : 0;
	report("dma:     ", cycles, load);
	uart_puts(memcmp(a, b, SIZE) ? "data differs\n" : "data matches\n");
}

int main(void)
{
	clock_init();
	uart_init(115200);
	spi_init(SPI_DIV4);

	DEMCR |= BIT(24);
	DWT_CTRL |= BIT(0);

	uart_puts("\n");
	while (w25q_id() != W25Q_ID) {
		uart_puts("no flash chip found\n");
		delay_ms(1000);
	}

	for (;;) {
		compare();
		delay_ms(2000);
	}
}
