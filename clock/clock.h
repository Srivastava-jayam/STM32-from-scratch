/* Jayam Srivastava */

#ifndef CLOCK_H
#define CLOCK_H

#include <stdint.h>

#define HCLK	180000000u
#define PCLK1	(HCLK / 4)
#define PCLK2	(HCLK / 2)
#define TIMCLK1	(PCLK1 * 2)

void clock_init(void);
void clock_out(void);

uint32_t millis(void);
void delay_ms(uint32_t ms);

#endif
