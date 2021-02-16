/* Jayam Srivastava */

#ifndef SPI_H
#define SPI_H

#include <stdint.h>

/* SPI2 mode 0, clock is 45 MHz divided by one of these */
enum { SPI_DIV2, SPI_DIV4, SPI_DIV8, SPI_DIV16, SPI_DIV32, SPI_DIV64 };

void spi_init(int div);
void spi_select(void);
void spi_deselect(void);
uint8_t spi_xfer(uint8_t out);
void spi_read(uint8_t *buf, int n);
void spi_write(const uint8_t *buf, int n);

#endif
