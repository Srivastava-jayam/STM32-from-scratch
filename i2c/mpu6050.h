/* Jayam Srivastava */

#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>

struct mpu_data {
	int accel[3];	/* mg */
	int gyro[3];	/* tenths of a degree per second */
	int temp;	/* tenths of a degree C */
};

int mpu_id(void);
int mpu_init(void);
int mpu_read(struct mpu_data *d);

#endif
