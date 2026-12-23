# Research notes: how to fit everything in a wristband (design A)

Date: 13 December 2026 (week 15)
Status: first research, found with web search. **I must open and check every source myself before I use it in a document.** Sizes and current values come from shops and maker pages, so I must check them on the real parts.

Research question: *How can I build design A (all in one wristband) so that it fits on a wrist and works on a battery?*

Sub-questions:
1. Which parts do I need, and how big are they?
2. How long can a small battery last?
3. How do I make the case and the strap?
4. How do I place the microphone in the case?

---

## 1. Parts and sizes

| Part | Example | Size (about) | Why | Notes |
|---|---|---|---|---|
| Board with microphone | Seeed XIAO ESP32-S3 Sense | 21 x 17.8 mm; 15 mm high with the Sense board | ESP32-S3, digital microphone, LiPo charger | Do not connect the camera (see 2) |
| Battery | LiPo 3.7 V, 200 mAh, type "402030" | 30 x 20 x 4 mm | Small and flat, sold for wearables | Has a protection circuit? Check before buying |
| Vibration motor | 10 mm coin motor (ERM), 3 V | 10 mm round, 2.7 to 3.4 mm thick | Feels like a phone vibration | About 50 to 60 mA running, up to 120 mA when it starts |
| Motor driver | Option 1: small transistor (MOSFET) + diode. Option 2: DRV2605L board (I2C, 123 patterns) | Option 1 is very small | A GPIO pin cannot give 60 to 120 mA | Transistor circuit: no good source found yet |
| Button | Small push button | about 6 x 6 mm | "Learn" (doorbell) and "OK" | |
| Case + strap | 3D printed | see 3 | | |

Rough inside size of the case (my own estimate): about 35 x 26 x 20 mm. This is like a thick sports watch. I can only know the real size after I place the real parts.

**Soldering:** I need to solder a few wires: battery to the battery pads under the XIAO, the motor (or driver) and the button. A pre-soldered XIAO exists, but the battery and motor still need wires.

Sources: Seeed Studio (n.d.-a), Core Electronics (n.d.), Pimoroni (n.d.), Farnell (n.d.), Zaitronics (n.d.), Adafruit (n.d.).

## 2. Battery life

Values from Seeed (3.8 V supply):
- Recording audio + writing to SD card: about 64.5 mA average, 109 mA peak.
- Modem sleep: about 44 mA. Light sleep: about 5 mA. Deep sleep: about 3 mA.

Warning from the Seeed forum: if the camera is connected, the sleep current stays high (50 to 91 mA). The camera power pins are fixed to 3.3 V. **So I leave the camera unplugged.**

My own rough calculation (not from a source, must be measured):
- Always listening at 50 to 65 mA with a 200 mAh battery: about **3 to 4 hours**.
- This is too short for a real product. For a school prototype it is enough for a demo and for tests.

Ideas to make it last longer (later, Could):
- A bigger battery (for example 400 to 500 mAh, but thicker).
- Listen in short windows and sleep in between. A smoke alarm repeats its pattern, so short windows can still catch it.
- Special "wake on sound" microphones exist (for example the Vesper VM1010), but these are not easy to get.

Battery life is an important **limitation** that I must name in my documents. I will measure the real current myself.

Sources: Seeed Studio (n.d.-b), Seeed Studio Forum (n.d.), DigiKey (n.d.).

## 3. Case and strap

Ideas from existing projects:
- There are 3D-printable cases for the XIAO ESP32-S3 Sense that you can wear on the hand (Printables), and a small XIAO ESP32-S3 smartwatch with a 3D printed case (PCBWay). The maker of that watch changed the case more than 15 times. **Plan time for several prints.**
- Most DIY watches use a **standard watch strap** (20 or 22 mm) with **spring bars**. Then I only print the case, and I can buy a cheap strap.
- Another option: print the strap in **TPU** (flexible filament), about 1 to 2 mm thick.
- Walls: about 1.5 to 2 mm. A separate bottom lid with small screws, so I can open it to charge or change parts.
- Material for the case: PETG or PLA. I already made 3D printed parts in ShareSpace.

Options for the strap:
| Option | + | - |
|---|---|---|
| Buy a 20 mm watch strap + spring bars | Strong, comfortable, fast | Must design lugs on the case |
| Print a TPU strap | All my own design | TPU is harder to print |
| Velcro strap through two slots in the case | Very simple, fits every wrist | Looks less finished |

Sources: Printables (n.d.), PCBWay (n.d.), Siraya Tech (n.d.), Hackaday (2024).

## 4. Microphone hole in the case

- The microphone needs a hole in the case right above it, well aligned.
- Rule of thumb: hole depth less than 2 x the hole diameter. A case wall of about 1 mm at the hole (Espressif, n.d.; Infineon, n.d.).
- Put a soft ring (silicone or foam) between the microphone and the case. Then the microphone hears the outside, not the inside of the case, and it gets less vibration from the case (Espressif, n.d.).
- A small dust mesh over the hole is recommended.
- Do not cover the hole with the strap or the hand. Put it on the top or the side of the case.

---

## Build plan (first idea, to discuss)
1. **Breadboard first:** XIAO + motor + button on a breadboard, powered by USB. Make the sound detection work. No case.
2. **Battery:** add the LiPo. Measure the real current and battery life.
3. **Case:** measure the real parts, design the case, print, test, change.
4. **Wear test:** test smoke alarm detection on the wrist, with clothes and movement.

## Where to buy the XIAO ESP32-S3 Sense (the school does not have it)

Prices from the shop pages on 13 Dec 2026 (found with web search, check stock and price on the page before ordering):

| Shop (NL) | Price | Notes |
|---|---|---|
| Kiwi Electronics | € 13.79 excl. VAT; pre-soldered version € 14.49 excl. VAT | Stock information was not clear (one page: in stock, other page: not in stock) |
| Tinytronics | about € 17.75 incl. VAT | Delivery 2 to 4 weeks: too slow for my deadline? |
| OpenELAB | € 17.44 incl. VAT | |

Sources: Kiwi Electronics (n.d.), Tinytronics (n.d.), OpenELAB (n.d.).

**Camera:** the Sense version is always sold with a camera. The microphone and the SD card slot are on the Sense expansion board, not on the camera. So I must keep the expansion board on the XIAO. If I do not use the camera in my code, the sleep current stays low: a forum user measured about 2.8 mA in deep sleep with the camera not used (Seeed Studio Forum, n.d.). Not checked yet: if I can unplug only the camera module from the expansion board to save space. I check this when I have the board.

Backup plans if the board is not available in time:
- Seeed XIAO nRF52840 Sense: also has a microphone (and a motion sensor), no camera. But it is a different chip (Nordic, Bluetooth only, no Wi-Fi). My code would change.
- Plain XIAO ESP32-S3 + a separate small microphone board: more soldering.

### Update: out of stock (13 Dec 2026)
I checked the shops: Kiwi, Tinytronics and OpenELAB are all out of stock. New search (check on the shop page):
- Kiwi Electronics: restock date 17 Dec 2026 (pre-soldered: 18 Dec 2026).
- TME (Poland, electronics distributor): page showed 49 in stock. Check: do they sell to private persons, shipping cost and time to NL.
- Amazon.se showed it in stock. Not checked if it ships to NL.
- The Pi Hut (UK), PiLover (IT): sold out.

Alternative without soldering: **M5StickC Plus2 with Watch Accessories** (M5Stack). ESP32-PICO-V3-02, SPM1423 digital microphone, 200 mAh battery inside, motion sensor, small screen, buzzer, watch strap included. No vibration motor inside: I would need an extra vibration module. Less own hardware work. Sources: M5Stack (n.d.), The Pi Hut (n.d.-b), Berrybase (n.d.).

Idea to not lose time: start the sound detection now on a normal ESP32 from school with an INMP441 microphone on a breadboard. Most of the code (FFT, tone check, pattern check) stays the same on the XIAO; only the microphone setup changes (I2S vs PDM).

## Checklist: ask at ISSD (borrow first, buy the rest)

| Part / tool | Needed for | At ISSD? |
|---|---|---|
| ESP32 development board | Start the sound code now, before the XIAO arrives | ? |
| INMP441 I2S microphone (or other I2S/PDM mic) | Breadboard tests | ? |
| Breadboard + jumper wires | Breadboard tests | ? |
| Coin vibration motor (10 mm) | Motor stage | ? |
| Logic-level N-MOSFET (or NPN transistor) + diode (for example 1N4148) + resistors | Motor driver | ? |
| 6 x 6 mm push buttons | Learn / OK button | ? |
| Multimeter | Check LiPo polarity, measure current | ? |
| Soldering station | Battery, motor, header pins | ? |
| 3D printer (PETG/PLA, maybe TPU) | Case and strap | ? |
| USB current meter (USB power meter) | Measure battery life / current | ? |

Probably buy myself: XIAO ESP32-S3 Sense, LiPo battery 200 mAh, watch strap, (PCB).

## Open points
- Order the board soon, because of the deadline and the Christmas break.
- Ask a teacher if the school pays for project parts.
- Can I use a 3D printer and a soldering station at school?
- Transistor circuit for the motor: find a good source.

---

## Sources (APA 7, to check)

Adafruit. (n.d.). *Adafruit DRV2605L haptic controller breakout*. https://learn.adafruit.com/adafruit-drv2605-haptic-controller-breakout

Berrybase. (n.d.). *M5Stack StickC Plus2 with watch accessories*. https://www.berrybase.de/en/m5stack-stickc-plus2-with-watch-accessories-colour-lcd-240x135-esp32-chip-microphone-lego-adapter-wristband

M5Stack. (n.d.). *StickC Plus2 watch kit*. https://docs.m5stack.com/en/accessory/StickC-Plus2_Watch_Kit

The Pi Hut. (n.d.-b). *M5StickC PLUS2 with watch accessories*. https://www.thepihut.com/products/m5stickc-plus2-with-watch-accessories

TME. (n.d.). *XIAO ESP32S3 Sense (Seeed 113991115)*. https://www.tme.eu/gb/details/seeed-113991115/development-kits-for-data-transmission/seeed-studio/xiao-esp32s3-sense/

Core Electronics. (n.d.). *Seeed Studio XIAO ESP32S3 Sense*. https://core-electronics.com.au/seeed-studio-xiao-esp32s3-54467.html

DigiKey. (n.d.). *How to reduce power consumption in always-on voice interface designs*. https://www.digikey.com/en/articles/how-to-reduce-power-consumption-in-always-on-voice-interface-designs

Espressif Systems. (n.d.). *Espressif microphone design guidelines*. https://docs.espressif.com/projects/esp-sr/en/latest/esp32/audio_front_end/Espressif_Microphone_Design_Guidelines.html

Farnell. (n.d.). *10 x 2.7 mm mini vibration motor* [Datasheet]. https://www.farnell.com/datasheets/4020640.pdf

Kiwi Electronics. (n.d.). *Seeed Studio XIAO ESP32S3 Sense*. https://www.kiwi-electronics.com/nl/seeed-studio-xiao-esp32s3-sense-11430

OpenELAB. (n.d.). *Seeed Studio XIAO ESP32S3 Sense*. https://openelab.io/nl/products/seeed-studio-xiao-esp32s3-sense

Tinytronics. (n.d.). *Seeed Studio XIAO ESP32-S3 Sense*. https://www.tinytronics.nl/nl/development-boards/microcontroller-boards/met-wi-fi/seeed-studio-xiao-esp32-s3-sense

Hackaday. (2024, March 14). *Dev board watch takes path of least resistance*. https://hackaday.com/2024/03/14/dev-board-watch-takes-path-of-least-resistance

Infineon Technologies. (n.d.). *AN557: MEMS microphone mechanical and acoustical implementation*. https://www.mouser.com/pdfDocs/Infineon-AN557_MEMS_microphone_mechanical_and_acoustical_implementation-AN-v01_01-EN.pdf

PCBWay. (n.d.). *Tiny ESP32 smart watch*. https://www.pcbway.com/project/shareproject/Tiny_ESP32_Smart_Watch_f1b54040.html

Pimoroni. (n.d.). *Shaftless vibration motor 10x3.4mm*. https://shop.pimoroni.com/en-au/products/shaftless-vibration-motor-10x3-4mm

Printables. (n.d.). *Seeed Studio XIAO ESP32S3 Sense wearable case*. https://printables.com/model/1058035-seeed-studio-xiao-esp32s3-sense-wearable-case

Seeed Studio. (n.d.-a). *Getting started with Seeed Studio XIAO ESP32-S3 series*. https://wiki.seeedstudio.com/xiao_esp32s3_getting_started

Seeed Studio. (n.d.-b). *XIAO ESP32S3 Sense sleep modes*. https://wiki.seeedstudio.com/XIAO_ESP32S3_Consumption/

Seeed Studio Forum. (n.d.). *Xiao esp32s3 sense camera sleep current*. https://forum.seeedstudio.com/t/xiao-esp32s3-sense-camera-sleep-current/271258

Siraya Tech. (n.d.). *3D printed watch*. https://siraya.tech/blogs/news/3d-printed-watch

Zaitronics. (n.d.). *3.7V 200mAh LiPo battery (402030)*. https://zaitronics.com.au/products/3-7v-200mah-lipo-battery-lithium-polymer-402030
