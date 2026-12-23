# NudgeBand

**Feel what you can't hear**

A wristband that vibrates when it hears a smoke alarm.

A wristband that listens with a microphone and vibrates when it hears a smoke alarm. It is made for deaf and hard-of-hearing people, so they notice an alarm at home when they are awake, for example in another room or without hearing aids. It does not promise to wake a sleeping person. This is my start semester final project at Fontys ICT, made by Alperen Can.

![3D concept of the wristband](media/2026-12-23_wristband-3d-outside.png)

*3D concept of the wristband, not a photo.*

## How it works

1. The microphone (INMP441) sends the sound to the microcontroller as digital audio (I2S).
2. An FFT calculates which frequencies are in the sound.
3. Tone check: is there one strong, narrow tone between 2.9 and 3.5 kHz?
4. Pattern check: does the tone follow the T3 rhythm (three beeps, then a pause)?
5. If both checks pass, the coin vibration motor vibrates.

Doorbell learning: hold the button for 3 seconds, then play the doorbell once. The software saves how strong each frequency is (a fingerprint). Later it compares the last 0.5 seconds of sound with this fingerprint and vibrates when it matches.

The detection uses signal processing, not machine learning.

## Status

| Part | State |
|---|---|
| Smoke alarm detection | Tested on the computer only: 10 of 10 test sounds correct (3 smoke alarms and 7 other sounds). |
| Doorbell learning | Tested on the computer only: 59 of 60 doorbell checks passed. One very soft ring is missed. |
| Wristband states | Tested on the computer only: 19 of 19 state tests passed. |
| Firmware for the ESP32 | Compiles for both boards. Not tested on a board yet. |
| PCB v1.2 | Designed in KiCad, with two resistors for the battery measurement. ERC and DRC passed. Not ordered yet (planned 27 December 2026). |
| Decisions B1 to B15 | Written in the Decisions and Design documents (vibration, button, low battery warning). Not in the code yet. |
| Case | A 3D concept. The sizes are estimates, not measured yet. |
| Real wristband | Nothing tested on the real wristband yet. |

## Hardware

| Part | Choice |
|---|---|
| Microcontroller | Seeed XIAO ESP32-S3, soldered flat on the board |
| Microphone | INMP441 (I2S), on 6 short wires behind the sound hole |
| Vibration | 3 V coin motor, driven by a BC337 transistor with a 1N4148 diode |
| Input | 6 x 6 mm push button (learn) and slide switch (on/off) |
| Power | LiPo 3.7 V battery with a JST-PH plug, two 10k resistors measure the battery voltage |
| Carrier PCB | My own 2-layer board, 40 x 30 mm |
| Case | 3D printed case with a standard 20 mm watch strap |

![PCB v1.2 top side](media/2026-12-23_pcb-v1.2-top.png)

*PCB v1.2, top side (KiCad render).*

## Run the tests

1. Open this folder in CLion.
2. Run the CMake target `Start_Semester_Final_Project` to test the smoke alarm detection.
3. Run the CMake target `doorbell_test` to test the doorbell learning.
4. Run the CMake target `wristband_test` to test the wristband states.

These programs read sound files from the sample folder in `code/alarm-detector/samples`. The path to this folder is written in the files `sound.cpp`, `doorbell_test.cpp` and `wristband_test.cpp`. If you run the tests on another computer, change this path in these files first.

To build the firmware, open `code/firmware` in PlatformIO and build the environment `esp32dev` or `xiao`.

## 3D model

Download `web/wristband-3d.html` and open it in a browser. You can turn and zoom the model there. The case files are in the `case` folder (`wristband_case.scad` and the STL files in `case/stl`).

## Folders

| Folder | What is inside |
|---|---|
| [docs](docs) | Analysis and Advice, Design, Realisation, Validation, Decisions and the figures |
| [code](code) | Alarm detection and wristband tests (computer) and the firmware |
| [case](case) | OpenSCAD case model and STL print files |
| [web](web) | Interactive 3D page and its source files |
| [pcb](pcb) | KiCad project, Gerbers and release files for the PCB |
| [media](media) | Pictures and renders |
| [notes](notes) | Process log and research notes |

More reading: [Analysis and Advice](docs/Analysis_Advice_AlperenCan.md), [Design](docs/Design_AlperenCan.md), [Decisions](docs/Decisions_AlperenCan.md) and [process log](notes/process-log.md).

## Credits and licences

- PCB based on [esphome-xiao-base](https://github.com/0rax/esphome-xiao-base) by 0rax, licence CERN-OHL-S-2.0.
- KiCad library `kicad-lkbd` by LambdaKB.dev, licence MIT (see [LICENSE](pcb/wristkiCad/libraries/kicad-lkbd/LICENSE)).
- three.js, licence MIT, used in the 3D web page.
- Doorbell sounds from Freesound:
  - Apartment doorbell (two rings) by chimerical, Attribution NonCommercial 4.0.
  - Electronic doorbell (same tone two times) by shanaygroen, Attribution NonCommercial 3.0.
  - Classic doorbell (one ring) by ultradust, Attribution 4.0.
- The other test sounds and their sources are listed in [notes/research-test-sounds.md](notes/research-test-sounds.md).

## Warning

This is a school project and not a certified safety product. Do not use it as the only smoke alarm warning.
