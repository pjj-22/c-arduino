**Summary**

Basically I took the arduino kit from [here](https://www.amazon.com/ELEGOO-Project-Tutorial-Controller-Projects/dp/B01D8KOZF4) and wanted to actually get a bit more into the weeds of the system interaction instead of working through the arduino functions. So I would build the circuitry and whatnot, test it using the .ino. Then I would convert it to C by basically following these steps:
1. Find associated pinout codes https://docs.arduino.cc/resources/pinouts/A000066-full-pinout.pdf
2. Read through and find associated registers and purposes in the processor datasheet https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-7810-Automotive-Microcontrollers-ATmega328P_Datasheet.pdf
3. Write C code using the above with lots of trial, error, and reading.

**What is in this repo**

docs/English/code is directly from [here](https://www.elegoo.com/blogs/arduino-projects/elegoo-uno-project-super-starter-kit-tutorial). The full zip file is more full with pdfs, images, etc. I just left the .ino files for refernce.

In lessons-in-c, I have each of the lessons named appropriately with a c file within. You build and flash by running

```sh
avr-gcc -mmcu=atmega328p -DF_CPU=16000000UL -Os -o <name>.elf <name>.c
avr-objcopy -O ihex -R .eeprom <name>.elf <name>.hex
avrdude -c arduino -p atmega328p -P /dev/cu.usbmodem1301 -b 115200 -U flash:w:<name>.hex:i
```

/dev/cu.usbmodem1301 is likely specific to my machine. If you are on a unix machine you can find it while plugged in with 

```sh
ls /dev/cu.usbmodem*
```