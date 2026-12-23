# Research notes: own PCB, and what others already built

Date: 13 December 2026 (week 15)
Status: research with web search. Three GitHub repositories were checked to exist (VibHearing, TinyWATCH S3, esphome-xiao-base). **I must open and check every source myself before I use it in a document.**

Research question: *Is it realistic to design my own PCB for the wristband in this project, and what did others already build?*
Method: Library: available product analysis and best/good/bad practices (open-source projects, maker experiences, Espressif design guidelines).

---

## 1. Full custom wristband boards (others)

| Project | What is on it | Files | Revisions / problems |
|---|---|---|---|
| TinyWATCH S3 (Unexpected Maker) | ESP32-S3, I2S MEMS mic (ICS-43434), haptic driver DRV2605L, LiPo charging, fuel gauge | KiCad, GitHub (licence: GitHub shows "other"; the report says CERN-OHL v1.2, to check) | Three prototype versions (P4, P7, P10) before production |
| mutantW V2 | ESP32-S3, RTC, gyro, vibration | KiCad + Gerbers, CC BY-SA | No problems described |
| ZSWatch | nRF5340, I2S mic, PMIC | KiCad, GPL-3.0 | Hardware version 5, version 6 coming |

**Lesson:** even an experienced maker needed several versions of the board.

## 2. XIAO carrier boards (others)

- **0rax/esphome-xiao-base**: carrier for XIAO C3/C6/S3 with OLED and 3 buttons, a cut-out to reach the battery pads. KiCad 9, CERN-OHL-S-2.0. No motor driver, but a good template.
- **XiaoESP32-breakout-board**: LiPo/USB-C input, Grove connectors, MOSFET output. KiCad, GPL-3.0, still in development.
- No finished open XIAO carrier with a vibration motor driver was found.

## 3. Sound alerts for deaf and hard of hearing people (others)

- **VibHearing** (GitHub, GPL-3.0): **very close to my idea.** XIAO ESP32-C3, I2S microphone (MSM261), coin motor via a MOSFET. 16 kHz audio, 256-point FFT, 6 frequency bands, simple detection rules. Status: built and uploaded, but no calibrated recognition and no sound tests published.
- **Edge Impulse / Syntiant wearable**: detects sirens and horns with Machine Learning, motor via a transistor. No accuracy numbers, only a wrist test.
- **Vibrating Alert Bracelet (Marquette)**: gets alerts over Wi-Fi, no microphone.
- **Vibhear (Hackaday Prize 2017)**: vibrates on loud noise. Smoke alarm detection was only a plan.
- No open project was found with **published test results for smoke alarm detection**.

**What this means for me:** my idea is not completely new. But I can add something: **tested smoke alarm detection with real results** (a validation report), on an all-in-one wristband. I must mention VibHearing in my research and say what I do differently.

## 4. Common mistakes on a first ESP32-S3 board

- Strapping pins: one maker pulled up GPIO45/46 and the board did not boot. Fix: cutting tracks with a knife.
- Espressif checklist: 3.3 V supply of at least 500 mA; RC circuit on EN (10 kΩ / 1 µF); pull-up on GPIO0; do not pull GPIO45 high; USB on GPIO19/20.
- Antenna: at the board edge, no copper under it, and about 15 mm free space to the case. Hard in a small wristband case.
- LiPo JST-PH plugs: the plus and minus are not the same for every brand. Check with a multimeter.
- Bottom-port microphone: needs a sound hole in the PCB.

## 5. Production time and cost to the Netherlands

- JLCPCB: PCB in about 24 h, assembly (SMT) mostly in 24 to 48 h after that. The time stops while they wait for my answers.
- PCBWay shipping: DHL/UPS 3 to 7 working days; Global Standard 8 to 13 working days. Production starts after their file check.
- VAT: for orders up to € 150, JLCPCB collects VAT at checkout. Since 1 July 2026 there is an extra EU duty (about € 3 per product type) and from 1 Nov 2026 a handling fee (€ 2 per line). DHL may charge a fee if they pay the costs for me.
- Not checked: delays around Christmas.

## Can a carrier board based on the template work the first time? (checked 13 Dec 2026)
- The template (0rax/esphome-xiao-base) is a 2-layer board of 40 x 30 mm, KiCad 9, with Gerber files for JLCPCB and a release on GitHub. The README shows renders, not photos of a real board, so I do not know if it was tested in real life.
- Licence CERN-OHL-S-2.0: if I change and share the design, I must share my files with the same licence and name the original maker.
- 40 x 30 mm is bigger than my case plan. I will remove the OLED and make the board smaller.
- The circuit I add is simple (MOSFET + diode for the motor, button, JST plug). Simple circuits have a good chance to work the first time, but there is no guarantee.
- Plan to make mistakes survivable: XIAO on header sockets (not soldered), test pads, a 1:1 paper print to check footprints, DRC check, review by a teacher, motor stage first tested on a breadboard. If the board fails: fall back to wires.

## Cost estimate (rough, not checked; real prices from the order screen)
| Item | Estimate |
|---|---|
| PCB, 5 pieces, 2 layers, small (no assembly) | a few euros |
| Shipping DHL to NL | about € 15 to € 30 |
| EU duty + handling fee + VAT 21 % | about € 5 to € 10 |
| **PCB total** | **about € 25 to € 45** |
| XIAO ESP32-S3 Sense | € 14 to € 18 |
| LiPo 200 mAh, coin motor, MOSFET, diode, button, JST plug | about € 10 to € 15 |
| Watch strap (20 mm) or velcro | about € 5 to € 10 |
| **Whole project (with PCB)** | **about € 55 to € 90** |

Without the PCB (wires only) the project costs about € 30 to € 45.

## Conclusion (first version, my decision is still open)
- A full custom ESP32-S3 board is not realistic in 3 weeks: high risk of a second version, antenna and microphone problems in a small case, and 1 to 2 weeks of shipping.
- A simple XIAO carrier board (motor MOSFET + diode, button, JST battery plug) is realistic. Template: 0rax/esphome-xiao-base. Only order it if the design is finished before about 20 December.
- In all cases: build the first prototype with wires or perfboard, so the project does not depend on the PCB delivery.

---

## Sources (to check)

- TinyWATCH S3: https://github.com/TinyWATCH-S3/Official-hardware and https://www.cnx-software.com/2024/07/25/tinywatch-s3-is-an-open-source-customizable-smartwatch-powered-by-esp32-s3-soc/
- mutantW V2: https://www.pcbway.com/project/shareproject/mutantW_V2_DIY_ESP32_S3_Smartwatch_That_You_Can_Wear_Daily_fcfb704c.html
- ZSWatch: https://github.com/jakkra/ZSWatch
- esphome-xiao-base: https://github.com/0rax/esphome-xiao-base
- XiaoESP32-breakout-board: https://github.com/mamarguerat/XiaoESP32-breakout-board
- VibHearing: https://github.com/fbeser/VibHearing
- Edge Impulse wearable: https://docs.edgeimpulse.com/experts/audio-projects/environmental-audio-monitoring-wearable-syntiant-tinyml-part-2
- Vibrating Alert Bracelet: https://zenodo.org/records/3369356
- Vibhear: https://hackaday.com/2017/09/05/hackaday-prize-entry-vibhear
- Strapping pins experience: https://flashgamer.com/blog/comments/esp32-s3-strapping-pins
- Espressif schematic checklist: https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html
- Espressif PCB layout guide: https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/pcb-layout-design.html
- LiPo JST-PH polarity: https://learn.sparkfun.com/tutorials/single-cell-lipo-battery-care/jst-ph-connectors
- JLCPCB lead time: https://jlcpcb.com/help/article/smt-service-lead-time-overview
- JLCPCB customs: https://jlcpcb.com/help/article/Customs,-Duties-and-Taxes and https://jlcpcb.com/help/article/eu-customs-reform-faq
- PCBWay shipping: https://www.pcbway.com/shipping_method_guide.aspx
