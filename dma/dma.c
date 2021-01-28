/* Jayam Srivastava */

#include "dma.h"

#define CR_EN		BIT(0)
#define CR_TEIE		BIT(2)
#define CR_TCIE		BIT(4)
#define CR_DIR(d)	((d) << 6)
#define CR_MINC		BIT(10)
#define CR_PL_HIGH	(2 << 16)
#define CR_CHSEL(c)	((c) << 25)

#define FLAGS		0x3d
#define FLAG_TE		BIT(3)

static const uint8_t shift[4] = { 0, 6, 16, 22 };
static void (*done[8])(int err);

void dma_stop(int stream)
{
	struct dma_stream *s = &DMA1->S[stream];

	s->CR &= ~CR_EN;
	while (s->CR & CR_EN)
		;
	DMA1->IFCR[stream / 4] = FLAGS << shift[stream % 4];
}

void dma_start(int stream, const struct dma_job *job)
{
	struct dma_stream *s = &DMA1->S[stream];
	uint32_t cr = CR_CHSEL(job->channel) | CR_DIR(job->dir) | CR_PL_HIGH;

	RCC->AHB1ENR |= DMA1EN;
	(void)RCC->AHB1ENR;

	/* a stream with old flags still set will not start */
	dma_stop(stream);

	done[stream] = job->done;
	if (job->done) {
		cr |= CR_TCIE | CR_TEIE;
		irq_enable(stream == 7 ? IRQ_DMA1_S7 : IRQ_DMA1_S0 + stream);
	}
	if (!job->fixed)
		cr |= CR_MINC;

	s->PAR = (uint32_t)job->periph;
	s->M0AR = (uint32_t)job->mem;
	s->NDTR = job->n;
	s->FCR = 0;
	s->CR = cr;
	s->CR |= CR_EN;
}

/* shared by all eight streams, the active vector tells which one fired */
void dma1_isr(void)
{
	int irq = (SCB_ICSR & 0x1ff) - 16;
	int stream = irq == IRQ_DMA1_S7 ? 7 : irq - IRQ_DMA1_S0;
	uint32_t flags = DMA1->ISR[stream / 4] >> shift[stream % 4] & FLAGS;

	DMA1->IFCR[stream / 4] = flags << shift[stream % 4];
	if (done[stream])
		done[stream](flags & FLAG_TE ? -1 : 0);
}
