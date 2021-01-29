/* Jayam Srivastava */

#ifndef GPIO_H
#define GPIO_H

#include "f446.h"

enum { GPIO_IN, GPIO_OUT, GPIO_AF, GPIO_ANALOG };
enum { PULL_NONE, PULL_UP, PULL_DOWN };

void gpio_mode(struct gpio *port, int pin, int mode);
void gpio_af(struct gpio *port, int pin, int af);
void gpio_pull(struct gpio *port, int pin, int pull);
void gpio_speed(struct gpio *port, int pin, int speed);
void gpio_open_drain(struct gpio *port, int pin);

static inline void gpio_set(struct gpio *port, int pin)
{
	port->BSRR = BIT(pin);
}

static inline void gpio_clear(struct gpio *port, int pin)
{
	port->BSRR = BIT(pin + 16);
}

static inline void gpio_toggle(struct gpio *port, int pin)
{
	port->BSRR = port->ODR & BIT(pin) ? BIT(pin + 16) : BIT(pin);
}

static inline int gpio_read(struct gpio *port, int pin)
{
	return port->IDR >> pin & 1;
}

#endif
