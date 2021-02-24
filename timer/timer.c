/* Jayam Srivastava */

#include "timer.h"
#include "clock.h"

#define CEN	BIT(0)
#define ARPE	BIT(7)
#define UIE	BIT(0)
#define UG	BIT(0)

#define OC_PWM1	(6 << 4)
#define OC_PE	(1 << 3)

static void (*callback[2])(void);

static void set_rate(struct tim *t, uint32_t hz)
{
	uint32_t total = TIMCLK1 / hz;
	uint32_t psc = (total - 1) / 65536;

	RCC->APB1ENR |= BIT(((uint32_t)t - (uint32_t)TIM2) / 0x400);
	(void)RCC->APB1ENR;

	t->CR1 = ARPE;
	t->PSC = psc;
	t->ARR = total / (psc + 1) - 1;
	t->EGR = UG;
	t->SR = 0;
}

void timer_every(struct tim *t, uint32_t hz, void (*fn)(void))
{
	callback[t == TIM7] = fn;
	set_rate(t, hz);
	t->DIER = UIE;
	irq_enable(t == TIM7 ? IRQ_TIM7 : IRQ_TIM6);
	t->CR1 |= CEN;
}

void tim6_isr(void)
{
	TIM6->SR = 0;
	callback[0]();
}

void tim7_isr(void)
{
	TIM7->SR = 0;
	callback[1]();
}

void pwm_init(struct tim *t, int ch, uint32_t hz)
{
	int shift = (ch - 1) % 2 * 8;
	reg *ccmr = &t->CCMR[(ch - 1) / 2];

	set_rate(t, hz);
	t->CCR[ch - 1] = 0;
	*ccmr = (*ccmr & ~(0xffu << shift)) | (OC_PWM1 | OC_PE) << shift;
	t->CCER |= BIT((ch - 1) * 4);
	t->EGR = UG;
	t->CR1 |= CEN;
}

void pwm_duty(struct tim *t, int ch, uint32_t permille)
{
	t->CCR[ch - 1] = (t->ARR + 1) * permille / 1000;
}
