/* Jayam Srivastava */

#include "clock.h"
#include "i2c.h"
#include "mpu6050.h"
#include "uart.h"

static void tenths(int n)
{
	if (n < 0) {
		uart_putc('-');
		n = -n;
	}
	uart_dec(n / 10);
	uart_putc('.');
	uart_putc('0' + n % 10);
}

static void connect(void)
{
	int id;

	for (;;) {
		id = mpu_id();
		if (id < 0) {
			uart_puts("no answer from the sensor\n");
		} else {
			uart_puts("id 0x");
			uart_hex(id);
			uart_puts(id == 0x68 ? "\n" : ", expected 0x68\n");
			if (id == 0x68 && mpu_init() == 0)
				return;
		}
		delay_ms(1000);
	}
}

int main(void)
{
	struct mpu_data d;

	clock_init();
	uart_init(115200);
	i2c_init(400000);
	uart_puts("\n");
	connect();

	for (;;) {
		delay_ms(200);
		if (mpu_read(&d)) {
			connect();
			continue;
		}
		uart_puts("mg");
		for (int i = 0; i < 3; i++) {
			uart_putc(' ');
			uart_dec(d.accel[i]);
		}
		uart_puts("  deg/s");
		for (int i = 0; i < 3; i++) {
			uart_putc(' ');
			tenths(d.gyro[i]);
		}
		uart_puts("  C ");
		tenths(d.temp);
		uart_puts("\n");
	}
}
