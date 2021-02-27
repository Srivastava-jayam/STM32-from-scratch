# stm32-from-scratch

STM32F446RE drivers written against the registers, without the HAL. For the Nucleo-F446RE board.

Each folder has a driver and a small `demo.c`:

- `gpio` - blinks the LED
- `clock` - sets up 180 MHz
- `timer` - fades the LED with PWM
- `uart` - serial, polling and interrupts
- `i2c` - reads an MPU6050
- `spi` - reads and writes a W25Q64 (erases its last sector)
- `dma` - reads the W25Q64 with and without DMA

## Build

Needs `arm-none-eabi-gcc`, `make` and `openocd`. On Windows use Git Bash.

```
make
make flash DEMO=uart
```

Serial output is on the USB port at 115200 baud.

## Wiring

| Part | Pins |
|------|------|
| MPU6050 | SCL PB8, SDA PB9, 4.7k pull-ups to 3.3 V |
| W25Q64 | CS PB12, CLK PB13, DO PB14, DI PB15 |

Both run from 3.3 V.

## Author

Jayam Srivastava
