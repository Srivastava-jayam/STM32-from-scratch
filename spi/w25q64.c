/* Jayam Srivastava */

#include "w25q64.h"
#include "clock.h"
#include "spi.h"

#define PAGE_PROGRAM	0x02
#define READ_DATA	0x03
#define READ_STATUS	0x05
#define WRITE_ENABLE	0x06
#define SECTOR_ERASE	0x20
#define JEDEC_ID	0x9f

#define PAGE		256

static void command(uint8_t cmd, uint32_t addr)
{
	spi_select();
	spi_xfer(cmd);
	spi_xfer(addr >> 16);
	spi_xfer(addr >> 8);
	spi_xfer(addr);
}

static void write_enable(void)
{
	spi_select();
	spi_xfer(WRITE_ENABLE);
	spi_deselect();
}

static int wait_ready(void)
{
	uint32_t t0 = millis();
	int busy;

	spi_select();
	spi_xfer(READ_STATUS);
	do {
		busy = spi_xfer(0xff) & 1;
	} while (busy && millis() - t0 < 500);
	spi_deselect();
	return busy ? -1 : 0;
}

uint32_t w25q_id(void)
{
	uint8_t id[3];

	spi_select();
	spi_xfer(JEDEC_ID);
	spi_read(id, 3);
	spi_deselect();
	return id[0] << 16 | id[1] << 8 | id[2];
}

void w25q_read_start(uint32_t addr)
{
	command(READ_DATA, addr);
}

void w25q_read(uint32_t addr, uint8_t *buf, int n)
{
	w25q_read_start(addr);
	spi_read(buf, n);
	spi_deselect();
}

int w25q_erase(uint32_t addr)
{
	write_enable();
	command(SECTOR_ERASE, addr);
	spi_deselect();
	return wait_ready();
}

int w25q_write(uint32_t addr, const uint8_t *buf, int n)
{
	while (n > 0) {
		int len = PAGE - addr % PAGE;

		if (len > n)
			len = n;
		write_enable();
		command(PAGE_PROGRAM, addr);
		spi_write(buf, len);
		spi_deselect();
		if (wait_ready())
			return -1;
		addr += len;
		buf += len;
		n -= len;
	}
	return 0;
}
