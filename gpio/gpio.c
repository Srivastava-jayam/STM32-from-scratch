/* Jayam Srivastava */

#include "gpio.h"

/* ports sit 0x400 apart, in the same order as their enable bits */
static void port_on(struct gpio *port)
{
	RCC->AHB1ENR |= BIT(((uint32_t)port - (uint32_t)GPIOA) / 0x400);
	(void)RCC->AHB1ENR;
}

static void set2(reg *r, int pin, int val)
{
	*r = (*r & ~(3u << pin * 2)) | (uint32_t)val << pin * 2;
}

void gpio_mode(struct gpio *port, int pin, int mode)
{
	port_on(port);
	set2(&port->MODER, pin, mode);
}

void gpio_af(struct gpio *port, int pin, int af)
{
	int shift = pin % 8 * 4;
	reg *r = &port->AFR[pin / 8];

	port_on(port);
	*r = (*r & ~(15u << shift)) | (uint32_t)af << shift;
	set2(&port->MODER, pin, GPIO_AF);
}

void gpio_pull(struct gpio *port, int pin, int pull)
{
	port_on(port);
	set2(&port->PUPDR, pin, pull);
}

void gpio_speed(struct gpio *port, int pin, int speed)
{
	port_on(port);
	set2(&port->OSPEEDR, pin, speed);
}

void gpio_open_drain(struct gpio *port, int pin)
{
	port_on(port);
	port->OTYPER |= BIT(pin);
}
