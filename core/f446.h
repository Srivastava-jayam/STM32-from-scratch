/* Jayam Srivastava */

#ifndef F446_H
#define F446_H

#include <stdint.h>

/* addresses and offsets from RM0390, core registers from PM0214 */

typedef volatile uint32_t reg;

struct gpio {
	reg MODER, OTYPER, OSPEEDR, PUPDR, IDR, ODR, BSRR, LCKR, AFR[2];
};

struct rcc {
	reg CR, PLLCFGR, CFGR, CIR;
	reg AHB1RSTR, AHB2RSTR, AHB3RSTR, res0;
	reg APB1RSTR, APB2RSTR, res1[2];
	reg AHB1ENR, AHB2ENR, AHB3ENR, res2;
	reg APB1ENR, APB2ENR;
};

struct pwr {
	reg CR, CSR;
};

struct flash {
	reg ACR, KEYR, OPTKEYR, SR, CR, OPTCR;
};

struct tim {
	reg CR1, CR2, SMCR, DIER, SR, EGR, CCMR[2], CCER;
	reg CNT, PSC, ARR, RCR, CCR[4];
};

struct usart {
	reg SR, DR, BRR, CR1, CR2, CR3, GTPR;
};

struct i2c {
	reg CR1, CR2, OAR1, OAR2, DR, SR1, SR2, CCR, TRISE, FLTR;
};

struct spi {
	reg CR1, CR2, SR, DR;
};

struct dma_stream {
	reg CR, NDTR, PAR, M0AR, M1AR, FCR;
};

struct dma {
	reg ISR[2], IFCR[2];
	struct dma_stream S[8];
};

struct systick {
	reg CTRL, LOAD, VAL, CALIB;
};

#define TIM2	((struct tim *)0x40000000)
#define TIM3	((struct tim *)0x40000400)
#define TIM4	((struct tim *)0x40000800)
#define TIM5	((struct tim *)0x40000c00)
#define TIM6	((struct tim *)0x40001000)
#define TIM7	((struct tim *)0x40001400)
#define SPI2	((struct spi *)0x40003800)
#define USART2	((struct usart *)0x40004400)
#define I2C1	((struct i2c *)0x40005400)
#define PWR	((struct pwr *)0x40007000)
#define GPIOA	((struct gpio *)0x40020000)
#define GPIOB	((struct gpio *)0x40020400)
#define GPIOC	((struct gpio *)0x40020800)
#define RCC	((struct rcc *)0x40023800)
#define FLASH	((struct flash *)0x40023c00)
#define DMA1	((struct dma *)0x40026000)

#define DWT_CTRL	(*(reg *)0xe0001000)
#define DWT_CYCCNT	(*(reg *)0xe0001004)
#define SYSTICK		((struct systick *)0xe000e010)
#define NVIC_ISER	((reg *)0xe000e100)
#define SCB_ICSR	(*(reg *)0xe000ed04)
#define DEMCR		(*(reg *)0xe000edfc)

#define BIT(n)	(1u << (n))

/* RCC enable bits */
#define DMA1EN		BIT(21)
#define SPI2EN		BIT(14)
#define USART2EN	BIT(17)
#define I2C1EN		BIT(21)
#define PWREN		BIT(28)

enum {
	IRQ_DMA1_S0 = 11,
	IRQ_USART2 = 38,
	IRQ_DMA1_S7 = 47,
	IRQ_TIM6 = 54,
	IRQ_TIM7 = 55,
	IRQ_COUNT = 97
};

static inline void irq_enable(int n)
{
	NVIC_ISER[n / 32] = BIT(n % 32);
}

#endif
