/* Jayam Srivastava */

#ifndef DMA_H
#define DMA_H

#include "f446.h"

enum { DMA_READ, DMA_WRITE };

struct dma_job {
	int channel;
	int dir;		/* DMA_READ is peripheral to memory */
	reg *periph;
	void *mem;
	int fixed;		/* keep sending the same byte */
	int n;			/* up to 65535 */
	void (*done)(int err);	/* runs in the interrupt, may be 0 */
};

/* byte transfers on DMA1 */
void dma_start(int stream, const struct dma_job *job);
void dma_stop(int stream);

/* fills buf from SPI2, the chip must already be selected */
void spi_dma_read(uint8_t *buf, int n, void (*done)(int err));

#endif
