![Peak-T2 device](5.Pics/Peak-T2.28_s.png)


# 2.0-inch Touchscreen Mini Terminal based on ESP32

#### Video introduction:

- https://www.bilibili.com/video/BV1934y1e74z?share_source=copy_web

#### Design references:

- https://github.com/peng-zhihui/Peak
- https://github.com/FASTSHIFT/X-TRACK

#### Hardware configuration:

| MCU              | ESP32-PICO-D4                                                       |
| ---------------- | ------------------------------------------------------------------- |
| Display          | ST7789 IPS 2.0-inch LCD, SPI interface, resolution: 240x320         |
| Input devices    | CST026 2.0-inch capacitive touchscreen, resolution: 240x320; rotary encoder |
| Output devices   | One user LED, buzzer                                                |
| Storage          | TF card slot, SPI interface                                         |
| IMU              | MPU6050, I2C interface                                              |
| GPS              | ATGM336H module, UART interface                                     |
| Battery          | Li-ion 3.7V 603450 1200mAh                                          |
| Power management | ME6215C33M5G + MCP73831                                             |
| USB interface    | Type-C connector, CP2102 auto-download circuit                      |

Detailed reference: [1.Hardware](1.Hardware/)




