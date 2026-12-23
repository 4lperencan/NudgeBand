# Research notes: hardware for a sound alert wristband (idea 6)

Date: 13 December 2026 (week 15)
Status: first research, found with web search. **I must open and check every source myself before I use it in a document.**

Research question: *Which hardware can I use to build a sound alert wristband, and how can it fit on a wrist?*

Sub-questions:
1. Does the I2S microphone need soldering?
2. Which small boards already have a microphone, a battery charger and a vibration motor?
3. How do I drive a vibration motor?
4. Which products already exist (available product analysis)?
5. How can a device recognise a smoke alarm?

---

## 1. Soldering the INMP441 microphone

- The INMP441 module is usually sold with loose header pins. You must solder them to use the module on a breadboard (Random Nerd Tutorials, n.d.).
- Bad solder joints are a known problem: the pins look connected but only work sometimes (Arduino Forum, n.d.).
- With 2.54 mm (100 mil) pins it is not hard, but you need a bit of practice (Lectronz, n.d.).
- Power: 3.3 V from the ESP32. The GPIO pins differ per board. Check the pinout of your own board.

**Conclusion for me:** with the INMP441 I need to solder 6 pins. Options: ask for a soldering station at school, or choose a board with a built-in microphone (see 2).

## 2. Small boards with a built-in microphone

| Board | Microphone | Battery | Vibration | Size | Soldering needed? |
|---|---|---|---|---|---|
| Seeed XIAO ESP32-S3 Sense | Yes, digital PDM mic on the Sense expansion board | LiPo charger on board (100 mA) | No, add a motor | "Thumb size" | Only for battery and motor wires; a pre-soldered version is sold |
| LilyGO T-Watch S3 | Yes, PDM mic | Battery built in (PMIC on board) | Yes, DRV2605 haptic driver | A full smartwatch | No |
| ESP32 + INMP441 (classic) | External I2S mic | Separate | Separate | Larger | Yes, mic pins |

Sources: Seeed Studio (n.d.), CNX Software (2023), Zephyr Project (n.d.).
Note: one shop lists the XIAO without battery charging; Seeed's own wiki says it has a charger. Seeed's wiki is the main source.

## 3. Driving a vibration motor

- A small vibration motor (ERM "pancake" motor) needs more current than a GPIO pin can give. Common ways: a transistor circuit, or a driver chip.
- The DRV2605 is a haptic driver chip from Texas Instruments. It is controlled over I2C and has a library of 123 vibration patterns (Adafruit, n.d.; Espressif Component Registry, n.d.).
- Different patterns can mean different sounds: for example, long buzz = smoke alarm, two short buzzes = doorbell.
- I did not find a good source for the transistor circuit yet. Open point.

## 4. Existing products (available product analysis)

**Bellman Visit** (Bellman & Symfon) is an existing alert system for deaf people:
- Transmitters sit at the doorbell, the smoke alarm, the phone and the baby monitor.
- A "bridge" receives the signal and sends it to a wrist receiver and a phone app.
- The wrist receiver vibrates and shows a symbol (fire, doorbell, phone, baby).
Sources: Deaf Connect (n.d.), Connevans (n.d.), NDCS (n.d.).

**What I learn from this:**
- The existing product puts a **transmitter at each sound source**. It does not listen with a microphone on the wrist.
- You need to buy a transmitter for every device. My idea (one microphone that listens) could be cheaper and simpler to install. This could be my "innovation".
- Price: not checked yet.

## 5. Recognising a smoke alarm

- Many smoke alarms use the "Temporal-3" (T3) pattern: three tones of 0.5 s with 0.5 s pause, then 1.5 s pause, with about ±10 % tolerance (US patents, see sources).
- The tone is often about 3 to 4 kHz, but this is not fixed. One source says NFPA 72 does not set a frequency.
- Common method: a band-pass filter around the tone, then check the on/off pattern over time.
- These sources are patents, not standards. The real standards (UL 217, ANSI S3.41, and the European EN 14604) are not checked yet.

**Conclusion for me:** a smoke alarm is a good first sound to detect: a clear tone plus a fixed pattern. This fits an FFT on the ESP32.

---

## Three possible designs (to choose)

**A. All in one wristband**
XIAO ESP32-S3 Sense + small LiPo battery + vibration motor in a 3D-printed case.
- (+) One device, really wearable.
- (-) The microphone is on the wrist: it hears clothes and movement. Battery life with a microphone always on is unknown.

**B. Listener station + wristband** (like Bellman, but with a microphone)
A station at home (ESP32 + microphone, USB power) listens and recognises the sound. It sends a message with ESP-NOW to a small wristband that only vibrates.
- (+) Better sound (fixed place), better battery life for the wristband. I already know ESP-NOW from ShareSpace.
- (-) Two devices to build.

**C. Ready watch (LilyGO T-Watch S3)**
- (+) No soldering, everything is inside.
- (-) More expensive. Less "own hardware" work, but the embedded software (I2S/PDM, FFT, haptic driver) is still mine.

Choice: **open**. I decide this myself.

---

## Sources (APA 7, to check)

Adafruit. (n.d.). *Adafruit DRV2605L haptic controller breakout*. https://learn.adafruit.com/adafruit-drv2605-haptic-controller-breakout

Arduino Forum. (n.d.). *How to soldering INMP441*. https://forum.arduino.cc/t/how-to-soldering-inmp441/1430378

CNX Software. (2023, June 14). *T-Watch S3 ESP32-S3 smartwatch supports WiFi, Bluetooth LE, and LoRa connectivity*. https://www.cnx-software.com/2023/06/14/t-watch-s3-esp32-s3-smartwatch-supports-wifi-bluetooth-le-and-lora-connectivity/

Connevans. (n.d.). *Bellman Visit pager system bundles*. https://www.connevans.co.uk/catalogue/271/Bellman-Visit-Pager-System-bundles

Deaf Connect. (n.d.). *Bellman Visit wrist receiver*. https://deafconnect.org.au/product/bellman-visit-wrist-receiver

Espressif Component Registry. (n.d.). *espp/drv2605*. https://components.espressif.com/components/espp/drv2605/versions/1.4.0/readme

Lectronz. (n.d.). *INMP441 I2S microphone module*. https://lectronz.com/products/inmp441-i2s-microphone-module

NDCS. (n.d.). *Staying safe with home alerting systems*. https://www.ndcs.org.uk/information-and-support/parenting-and-family-life/families-magazine/technology-articles/staying-safe-with-home-alerting-systems

Random Nerd Tutorials. (n.d.). *ESP32 with INMP441 I2S omnidirectional microphone module (Arduino IDE)*. https://randomnerdtutorials.com/esp32-inmp441-i2s-microphone-arduino/

Seeed Studio. (n.d.). *Getting started with Seeed Studio XIAO ESP32-S3 series*. https://wiki.seeedstudio.com/xiao_esp32s3_getting_started

Zephyr Project. (n.d.). *T-Watch S3*. https://docs.zephyrproject.org/boards/lilygo/twatch_s3/doc/index.html

US patents on smoke alarm (T3) detection, for example US 9,087,447 and US 8,269,625. https://image-ppubs.uspto.gov/dirsearch-public/print/downloadPdf/9087447
