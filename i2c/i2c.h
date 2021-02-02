/* Jayam Srivastava */

#ifndef I2C_H
#define I2C_H

#include <stdint.h>

/* I2C1 on PB8 (SCL) and PB9 (SDA), up to 400 kHz */
void i2c_init(uint32_t hz);

/* both return 0, or -1 on nack, bus error or timeout */
int i2c_read(uint8_t addr, uint8_t reg, uint8_t *buf, int n);
int i2c_write(uint8_t addr, uint8_t reg, uint8_t val);

#endif
