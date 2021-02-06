/* Jayam Srivastava */

#include "mpu6050.h"
#include "i2c.h"

#define ADDR		0x68
#define SMPLRT_DIV	0x19
#define CONFIG		0x1a
#define ACCEL_XOUT_H	0x3b
#define PWR_MGMT_1	0x6b
#define WHO_AM_I	0x75

int mpu_id(void)
{
	uint8_t id;

	if (i2c_read(ADDR, WHO_AM_I, &id, 1))
		return -1;
	return id;
}

int mpu_init(void)
{
	/* out of sleep, clocked from the X gyro */
	if (i2c_write(ADDR, PWR_MGMT_1, 1))
		return -1;
	/* 44 Hz filter, 100 samples a second */
	if (i2c_write(ADDR, CONFIG, 3))
		return -1;
	return i2c_write(ADDR, SMPLRT_DIV, 9);
}

static int be16(const uint8_t *p)
{
	return (int16_t)(p[0] << 8 | p[1]);
}

int mpu_read(struct mpu_data *d)
{
	uint8_t raw[14];

	if (i2c_read(ADDR, ACCEL_XOUT_H, raw, sizeof raw))
		return -1;
	for (int i = 0; i < 3; i++) {
		d->accel[i] = be16(raw + i * 2) * 1000 / 16384;
		d->gyro[i] = be16(raw + 8 + i * 2) * 10 / 131;
	}
	d->temp = be16(raw + 6) / 34 + 365;
	return 0;
}
