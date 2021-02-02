/* Jayam Srivastava */

#include "i2c.h"
#include "clock.h"
#include "gpio.h"

#define SCL	8
#define SDA	9

#define CR1_PE		BIT(0)
#define CR1_START	BIT(8)
#define CR1_STOP	BIT(9)
#define CR1_ACK		BIT(10)
#define CR1_POS		BIT(11)

#define SR1_SB		BIT(0)
#define SR1_ADDR	BIT(1)
#define SR1_BTF		BIT(2)
#define SR1_RXNE	BIT(6)
#define SR1_TXE		BIT(7)
#define SR1_BERR	BIT(8)
#define SR1_ARLO	BIT(9)
#define SR1_AF		BIT(10)

#define SR2_BUSY	BIT(1)
#define CCR_FAST	BIT(15)

#define TIMEOUT_MS	10

static uint32_t speed;

static void half_bit(void)
{
	for (volatile int i = 0; i < 200; i++)
		;
}

/* a slave reset halfway through a byte holds SDA low until it is clocked out */
static void free_bus(void)
{
	gpio_set(GPIOB, SCL);
	gpio_set(GPIOB, SDA);
	gpio_mode(GPIOB, SCL, GPIO_OUT);
	gpio_mode(GPIOB, SDA, GPIO_OUT);
	half_bit();
	if (gpio_read(GPIOB, SDA))
		return;

	for (int i = 0; i < 9 && !gpio_read(GPIOB, SDA); i++) {
		gpio_clear(GPIOB, SCL);
		half_bit();
		gpio_set(GPIOB, SCL);
		half_bit();
	}

	gpio_clear(GPIOB, SCL);
	half_bit();
	gpio_clear(GPIOB, SDA);
	half_bit();
	gpio_set(GPIOB, SCL);
	half_bit();
	gpio_set(GPIOB, SDA);
	half_bit();
}

void i2c_init(uint32_t hz)
{
	speed = hz;

	gpio_open_drain(GPIOB, SCL);
	gpio_open_drain(GPIOB, SDA);
	free_bus();
	gpio_af(GPIOB, SCL, 4);
	gpio_af(GPIOB, SDA, 4);

	RCC->APB1ENR |= I2C1EN;
	RCC->APB1RSTR |= I2C1EN;
	RCC->APB1RSTR &= ~I2C1EN;

	I2C1->CR2 = PCLK1 / 1000000;
	if (hz > 100000) {
		I2C1->CCR = CCR_FAST | (PCLK1 + 3 * hz - 1) / (3 * hz);
		I2C1->TRISE = PCLK1 / 1000000 * 300 / 1000 + 1;
	} else {
		I2C1->CCR = (PCLK1 + 2 * hz - 1) / (2 * hz);
		I2C1->TRISE = PCLK1 / 1000000 + 1;
	}
	I2C1->CR1 = CR1_PE;
}

static int wait_for(uint32_t flag)
{
	uint32_t t0 = millis();

	while (!(I2C1->SR1 & flag)) {
		if (I2C1->SR1 & (SR1_AF | SR1_BERR | SR1_ARLO))
			return -1;
		if (millis() - t0 > TIMEOUT_MS)
			return -1;
	}
	return 0;
}

static int fail(void)
{
	if (I2C1->SR1 & SR1_AF) {
		I2C1->SR1 = ~SR1_AF & 0xffff;
		I2C1->CR1 |= CR1_STOP;
	} else {
		i2c_init(speed);
	}
	return -1;
}

static int begin(void)
{
	uint32_t t0 = millis();

	while (I2C1->CR1 & CR1_STOP || I2C1->SR2 & SR2_BUSY)
		if (millis() - t0 > TIMEOUT_MS)
			return -1;
	I2C1->CR1 &= ~CR1_POS;
	return 0;
}

static int address(uint8_t byte)
{
	I2C1->CR1 |= CR1_START;
	if (wait_for(SR1_SB))
		return -1;
	I2C1->DR = byte;
	return wait_for(SR1_ADDR);
}

static void clear_addr(void)
{
	(void)I2C1->SR1;
	(void)I2C1->SR2;
}

int i2c_write(uint8_t addr, uint8_t reg, uint8_t val)
{
	if (begin() || address(addr << 1))
		return fail();
	clear_addr();
	I2C1->DR = reg;
	if (wait_for(SR1_TXE))
		return fail();
	I2C1->DR = val;
	if (wait_for(SR1_BTF))
		return fail();
	I2C1->CR1 |= CR1_STOP;
	return 0;
}

/* the last two bytes need the nack and stop set early, see "Master receiver" */
int i2c_read(uint8_t addr, uint8_t reg, uint8_t *buf, int n)
{
	if (n < 1)
		return -1;
	if (begin() || address(addr << 1))
		return fail();
	clear_addr();
	I2C1->DR = reg;
	if (wait_for(SR1_BTF))
		return fail();

	I2C1->CR1 |= CR1_ACK;
	if (address(addr << 1 | 1))
		return fail();

	if (n == 1) {
		I2C1->CR1 &= ~CR1_ACK;
		clear_addr();
		I2C1->CR1 |= CR1_STOP;
		if (wait_for(SR1_RXNE))
			return fail();
		buf[0] = I2C1->DR;
		return 0;
	}

	if (n == 2) {
		I2C1->CR1 = (I2C1->CR1 & ~CR1_ACK) | CR1_POS;
		clear_addr();
	} else {
		clear_addr();
		for (; n > 3; n--) {
			if (wait_for(SR1_RXNE))
				return fail();
			*buf++ = I2C1->DR;
		}
		if (wait_for(SR1_BTF))
			return fail();
		I2C1->CR1 &= ~CR1_ACK;
		*buf++ = I2C1->DR;
	}

	if (wait_for(SR1_BTF))
		return fail();
	I2C1->CR1 |= CR1_STOP;
	buf[0] = I2C1->DR;
	buf[1] = I2C1->DR;
	return 0;
}
