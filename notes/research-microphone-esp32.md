# INMP441 microphone on the ESP32

Search date: 22 December 2026.

**Checked in the Arduino-ESP32 documentation**
- Library: `ESP_I2S.h` (Arduino-ESP32 core 3.x).
- Pins: `setPins(SCK, WS, -1, SD)`. Prototype: 26, 25, -1, 33. XIAO: 4, 5, -1, 6.
- Start: `begin(I2S_MODE_STD, rate, I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT)`.
- Source: https://github.com/espressif/arduino-esp32/blob/master/docs/en/libraries/i2s.rst

**From the INMP441 datasheet (InvenSense, revision 1.1, 21 May 2014)**
- The sound is 24 bit in a 32 bit slot, 64 SCK cycles for each WS frame. To get 16 bit: shift right by 16.
- L/R to GND = left channel.
- Sample rate: 7.8 to 50 kHz, so 22050 Hz is possible (SCK = 1.41 MHz).
- The output is zero for the first 2^18 SCK cycles after power on. At 22050 Hz this is about 0.19 s. Skip the first 0.3 s.
- Frequency response: flat from 60 Hz to 15 kHz, so the alarm tone of about 3 kHz is well inside it.
- Current at 3.3 V: 2.2 mA typical, 2.5 mA maximum.
- Sensitivity: -26 dBFS at 94 dB SPL.
- SD should have a pull-down resistor of 100 kΩ. It empties the line when the microphone does not drive it. The PCB does not have one. Check if the module has it.
- VDD should have a 0.1 µF capacitor close to the pin. Check if the module has it.

**From the product photos (Motorobit, SNS.SES.01.000055)**
- The module has two small parts: a capacitor and a resistor. The text on the resistor looks like "104" = 100 kΩ. These are probably the two parts from the datasheet, so the PCB does not need them. Check on the real module: measure the resistance between SD and GND without power, it should be about 100 kΩ.
- One row of pins is SD, VDD, GND. This is the same order as J5 on the PCB (SD, +, -).
- The sound hole is in the middle of the side with the pins, not on the side with the metal microphone. The hole in the case must be on that side, and the hole must stay open.

**To change in the detection code for the ESP32**
- `toneShare` uses `double`, `cos` and `sin` for every sample. This is probably too slow on the ESP32. Use `float` and calculate the cos/sin values once.
- The loudness limit of 1000 belongs to the test recording and is too high for this microphone. Calculation: a sound of 85 dB gives a loudness of about 410 in 16 bit (94 dB gives about 1160). The alarm at 3 m would be missed. Measure a new, lower limit with the real microphone.
- Keep 22050 Hz first, so the block time stays the same as on the computer.
