#### LCEDA (EasyEDA) open-source platform link:

#### https://oshwhub.com/eedadada/fed36bbc19da4527b237982f9cd09f99

The PCB is a 4-layer board. The circuit and layout are essentially identical to Zhihui Peng's original Peak.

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

#### Soldering tips:

- Because of the ESP32-PICO-D4 package, it is recommended to use a stencil together with a hotplate or hot air gun.
- It is recommended to reinforce the rotary encoder pads with a soldering iron. Soldering only on a regular hotplate often leaves them loose (don't ask how I know).

#### Things to watch out for:

- **The battery must be connected when flashing the firmware, otherwise a voltage error will occur during flashing.**
- **You must keep the encoder pressed during flashing to keep the chip powered.**
- A few small components sit next to the battery socket, so be careful which way you pull the battery connector — you don't want to take those tiny parts off with it.
- The chip power-enable resistors on the bottom side of the PCB use 0603 packages, which are admittedly less convenient than 0402 (you can just bridge the pads with solder).
- The GPS module can be left unsoldered if you don't need it, or replaced with another small module of your own. Pay attention to the related pinout — details are in the schematic.
- Likewise, the MPU6050 and the touchscreen can also be omitted. They share the same I2C bus.

#### Component link references:

- Battery: [Bolang Navigation Dashcam Li-ion Battery, large-capacity universal 3.7V LiPo, tire pressure / Bluetooth headset 5V - tmall.com](https://detail.tmall.com/item.htm?id=579820162048&spm=a1z09.2.0.0.5eaf2e8dkwSGBJ&_u=b2bdtj0f1990) — Category: high-temp 80°C / 603450 / 1200 mAh
- Enclosure copper standoffs: [M2*4/5/6/8/9/10/11/12 double-pass surveillance copper standoffs, knurled security copper standoffs (10 pcs) - Taobao (taobao.com)](https://item.taobao.com/item.htm?spm=a1z09.2.0.0.5eaf2e8dkwSGBJ&id=555117890802&_u=b2bdtj0fff40) — Category: double-pass M2*4
- GPS module: [ATGM336H GPS / BeiDou dual-mode module, flight controller, with EEPROM, NEO-M8N replacement - Taobao (taobao.com)](https://item.taobao.com/item.htm?spm=a1z09.2.0.0.5eaf2e8dkwSGBJ&id=595353912203&_u=b2bdtj0f9a41)
- LCD screen: [2-inch LCD, 2.0-inch high-definition IPS LCD, ST7789 driver, SPI/parallel 240x320 - Taobao (taobao.com)](https://item.taobao.com/item.htm?spm=a1z09.2.0.0.5eaf2e8dkwSGBJ&id=653306169973&_u=b2bdtj0faa53)
- Capacitive touchscreen: [2-inch CTP capacitive touchscreen, small 2.0-inch touchscreen, FT6236U / FT6336G / CST026 - Taobao (taobao.com)](https://item.taobao.com/item.htm?spm=a1z09.2.0.0.5eaf2e8dkwSGBJ&id=607113397517&_u=b2bdtj0f8e5c)
- CP2102 can be replaced with CH9102X



![PCB top view](../5.Pics/pcb2.png)



![PCB bottom view](../5.Pics/pcb.png)



![Schematic](../5.Pics/sch.png)

