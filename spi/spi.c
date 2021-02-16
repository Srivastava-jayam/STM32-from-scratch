/* Jayam Srivastava */

#include "spi.h"
#include "gpio.h"

#define CS	12
#define SCK	13
#define MISO	14
#define MOSI	15

#define CR1_MSTR	BIT(2)
#define CR1_SPE		BIT(6)
#define CR1_SSI		BIT(8)
#define CR1_SSM		BIT(9)

#define SR_RXNE		BIT(0)
#define SR_TXE		BIT(1)
#define SR_BSY		BIT(7)

void spi_init(int div)
{
	RCC->APB1ENR |= SPI2EN;
	(void)RCC->APB1ENR;

	gpio_mode(GPIOB, CS, GPIO_OUT);
	gpio_set(GPIOB, CS);
	gpio_pull(GPIOB, MISO, PULL_UP);
	for (int pin = SCK; pin <= MOSI; pin++) {
		gpio_speed(GPIOB, pin, 2);
		gpio_af(GPIOB, pin, 5);
	}

	SPI2->CR1 = CR1_MSTR | CR1_SSM | CR1_SSI | div << 3;
	SPI2->CR1 |= CR1_SPE;
}

void spi_select(void)
{
	gpio_clear(GPIOB, CS);
}

void spi_deselect(void)
{
	while (SPI2->SR & SR_BSY)
		;
	gpio_set(GPIOB, CS);
}

uint8_t spi_xfer(uint8_t out)
{
	while (!(SPI2->SR & SR_TXE))
		;
	SPI2->DR = out;
	while (!(SPI2->SR & SR_RXNE))
		;
	return SPI2->DR;
}

void spi_read(uint8_t *buf, int n)
{
	while (n--)
		*buf++ = spi_xfer(0xff);
}

void spi_write(const uint8_t *buf, int n)
{
	while (n--)
		spi_xfer(*buf++);
}
