### X-Trak_fw

This is the initial attempt at porting X-Track. The HAL library is not yet complete and a null-pointer issue appears after the boot animation.

### Arduino_fw

This contains a more complete HAL library and lvgl port. You can use this firmware to run the lvgl demo and test the hardware. It also includes a bike-computer screen I wrote with reference to the X-Track UI, which can be used to test the GPS feature.

If you'd like to use Zhihui Peng's Peak_fw, you can compile and upload it directly. In theory you only need to change the screen resolution (it works even without that change), since the peripheral pinout is the same.

##### Implemented features:

- An lvgl demo function in the main program is commented out — uncomment it if you want to test the lvgl functionality.

  ###### Bike computer:

- Displays current speed, average speed, max speed, distance, and elapsed riding time.

- Displays Beijing time, battery level (not very accurate), and number of GPS satellites.

- Brightness control via the encoder; an alert tone plays when the brightness reaches its limits.

##### Known issues:

- The touchscreen driver was ported from M5Core2 and has not been polished. The touch often becomes unresponsive, recovering after a reboot.
- The HAL::SD library under Arduino_fw has issues, but adding the SD and SPI libraries used by Zhihui Peng's Peak into `lib` makes it work normally.
- The map and menu buttons on the bike-computer screen are placeholders only, and the battery icon doesn't have a refresh function yet.
- I'm supposed to finish the first draft of my thesis by Thursday, yet I've only written one chapter while still tinkering with this thing.
