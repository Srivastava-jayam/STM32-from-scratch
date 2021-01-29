/* Jayam Srivastava */

#include "gpio.h"

/* LED on PA5, holding the blue button (PC13) blinks it faster */

static void wait(int n)
{
	for (volatile int i = 0; i < n; i++)
		;
}

int main(void)
{
	gpio_mode(GPIOA, 5, GPIO_OUT);
	gpio_mode(GPIOC, 13, GPIO_IN);

	for (;;) {
		gpio_toggle(GPIOA, 5);
		wait(gpio_read(GPIOC, 13) ? 800000 : 150000);
	}
}
