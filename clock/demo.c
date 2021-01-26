/* Jayam Srivastava */

#include "clock.h"
#include "gpio.h"

/*
 * PC9: 36 MHz, needs a scope
 * PC8: 500 Hz from systick, slow enough for the logic analyzer
 * LED: on for half a second, off for half a second
 */
int main(void)
{
	uint32_t now, last = 0;

	clock_init();
	clock_out();
	gpio_mode(GPIOC, 8, GPIO_OUT);
	gpio_mode(GPIOA, 5, GPIO_OUT);

	for (;;) {
		now = millis();
		if (now == last)
			continue;
		last = now;
		gpio_toggle(GPIOC, 8);
		if (now % 500 == 0)
			gpio_toggle(GPIOA, 5);
	}
}
