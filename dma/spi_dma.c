/* Jayam Srivastava */

#include "dma.h"

/* from the DMA1 request mapping table, both on channel 0 */
#define RX_STREAM	3
#define TX_STREAM	4

#define RXDMAEN		BIT(0)
#define TXDMAEN		BIT(1)

static uint8_t filler = 0xff;
static void (*finished)(int err);

static void rx_done(int err)
{
	SPI2->CR2 &= ~(RXDMAEN | TXDMAEN);
	dma_stop(TX_STREAM);
	finished(err);
}

void spi_dma_read(uint8_t *buf, int n, void (*done)(int err))
{
	struct dma_job rx = {
		.dir = DMA_READ,
		.periph = &SPI2->DR,
		.mem = buf,
		.n = n,
		.done = rx_done,
	};
	struct dma_job tx = {
		.dir = DMA_WRITE,
		.periph = &SPI2->DR,
		.mem = &filler,
		.fixed = 1,
		.n = n,
	};

	finished = done;
	SPI2->CR2 |= RXDMAEN;
	dma_start(RX_STREAM, &rx);
	dma_start(TX_STREAM, &tx);
	SPI2->CR2 |= TXDMAEN;
}
