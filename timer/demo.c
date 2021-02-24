/* Jayam Srivastava */

#include "clock.h"
#include "gpio.h"
#include "timer.h"

/* 1 kHz PWM on the LED (PA5, TIM2 channel 1), TIM6 fades it up and down */

static void fade(void)
{
	static int duty, step = 2;

	duty += step;
	if (duty == 0 || duty == 1000)
		step = -step;
	pwm_duty(TIM2, 1, duty);
}

int main(void)
{
	clock_init();
	gpio_af(GPIOA, 5, 1);
	pwm_init(TIM2, 1, 1000);
	timer_every(TIM6, 500, fade);

	for (;;)
		;
}
