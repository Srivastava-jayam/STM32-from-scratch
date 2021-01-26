/* Jayam Srivastava */

#include "clock.h"
#include "gpio.h"

#define HSEON		BIT(16)
#define HSERDY		BIT(17)
#define HSEBYP		BIT(18)
#define PLLON		BIT(24)
#define PLLRDY		BIT(25)

#define PLLM(n)		(n)
#define PLLN(n)		((n) << 6)
#define PLLP(n)		(((n) / 2 - 1) << 16)
#define PLLSRC_HSE	BIT(22)
#define PLLQ(n)		((n) << 24)
#define PLLR(n)		((n) << 28)

#define SW_PLL		2
#define SWS_MASK	(3 << 2)
#define SWS_PLL		(2 << 2)
#define PPRE1_DIV4	(5 << 10)
#define PPRE2_DIV2	(4 << 13)
#define MCO2_DIV5	(7 << 27)

#define VOS_SCALE1	(3 << 14)
#define ODEN		BIT(16)
#define ODSWEN		BIT(17)
#define ODRDY		BIT(16)
#define ODSWRDY		BIT(17)

#define LATENCY_MASK	15
#define PRFTEN		BIT(8)
#define ICEN		BIT(9)
#define DCEN		BIT(10)

static volatile uint32_t ticks;

void systick_isr(void)
{
	ticks++;
}

uint32_t millis(void)
{
	return ticks;
}

void delay_ms(uint32_t ms)
{
	uint32_t t0 = ticks;

	while (ticks - t0 <= ms)
		;
}

void clock_init(void)
{
	/* 8 MHz comes from the ST-Link as a square wave, hence the bypass */
	RCC->CR |= HSEBYP;
	RCC->CR |= HSEON;
	while (!(RCC->CR & HSERDY))
		;

	RCC->APB1ENR |= PWREN;
	(void)RCC->APB1ENR;
	PWR->CR |= VOS_SCALE1;

	RCC->PLLCFGR = PLLM(4) | PLLN(180) | PLLP(2) | PLLSRC_HSE | PLLQ(8) | PLLR(2);
	RCC->CR |= PLLON;

	/* anything above 168 MHz needs over-drive */
	PWR->CR |= ODEN;
	while (!(PWR->CSR & ODRDY))
		;
	PWR->CR |= ODSWEN;
	while (!(PWR->CSR & ODSWRDY))
		;

	FLASH->ACR = 5 | PRFTEN | ICEN | DCEN;
	while ((FLASH->ACR & LATENCY_MASK) != 5)
		;

	RCC->CFGR = PPRE1_DIV4 | PPRE2_DIV2;
	while (!(RCC->CR & PLLRDY))
		;
	RCC->CFGR |= SW_PLL;
	while ((RCC->CFGR & SWS_MASK) != SWS_PLL)
		;

	SYSTICK->LOAD = HCLK / 1000 - 1;
	SYSTICK->VAL = 0;
	SYSTICK->CTRL = 7;
}

/* SYSCLK / 5 on PC9 */
void clock_out(void)
{
	RCC->CFGR |= MCO2_DIV5;
	gpio_speed(GPIOC, 9, 3);
	gpio_af(GPIOC, 9, 0);
}
