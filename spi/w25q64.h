/* Jayam Srivastava */

#ifndef W25Q64_H
#define W25Q64_H

#include <stdint.h>

#define W25Q_ID		0xef4017
#define W25Q_SIZE	0x800000
#define W25Q_SECTOR	4096

uint32_t w25q_id(void);

/* sends the read command and leaves the chip selected */
void w25q_read_start(uint32_t addr);
void w25q_read(uint32_t addr, uint8_t *buf, int n);

/* these return -1 if the chip stays busy for too long */
int w25q_erase(uint32_t addr);
int w25q_write(uint32_t addr, const uint8_t *buf, int n);

#endif
