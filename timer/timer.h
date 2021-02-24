/* Jayam Srivastava */

#ifndef TIMER_H
#define TIMER_H

#include "f446.h"

/* t is TIM6 or TIM7, fn runs in the interrupt */
void timer_every(struct tim *t, uint32_t hz, void (*fn)(void));

/* t is TIM2..TIM5, ch is 1..4, the pin has to be set up separately */
void pwm_init(struct tim *t, int ch, uint32_t hz);
void pwm_duty(struct tim *t, int ch, uint32_t permille);

#endif
