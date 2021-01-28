/* Jayam Srivastava */

#include "f446.h"

extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;

int main(void);

void systick_isr(void);
void usart2_isr(void);
void tim6_isr(void);
void tim7_isr(void);
void dma1_isr(void);

void reset(void)
{
	uint32_t *src = &_sidata;
	uint32_t *dst = &_sdata;

	while (dst < &_edata)
		*dst++ = *src++;
	for (dst = &_sbss; dst < &_ebss; dst++)
		*dst = 0;

	main();
	for (;;)
		;
}

static void hang(void)
{
	for (;;)
		;
}

struct vectors {
	uint32_t *stack;
	void (*core[15])(void);
	void (*irq[IRQ_COUNT])(void);
};

__attribute__((section(".vectors"), used))
const struct vectors vectors = {
	.stack = &_estack,
	.core = {
		reset,
		hang,		/* nmi */
		hang,		/* hard fault */
		hang,		/* mem manage */
		hang,		/* bus fault */
		hang,		/* usage fault */
		0, 0, 0, 0,
		hang,		/* svc */
		hang,		/* debug monitor */
		0,
		hang,		/* pendsv */
		systick_isr,
	},
	.irq = {
		[0 ... 10] = hang,
		[11 ... 17] = dma1_isr,
		[18 ... 37] = hang,
		[IRQ_USART2] = usart2_isr,
		[39 ... 46] = hang,
		[IRQ_DMA1_S7] = dma1_isr,
		[48 ... 53] = hang,
		[IRQ_TIM6] = tim6_isr,
		[IRQ_TIM7] = tim7_isr,
		[56 ... IRQ_COUNT - 1] = hang,
	},
};
