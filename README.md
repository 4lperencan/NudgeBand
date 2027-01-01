# NudgeBand

**Feel what you can't hear**

A wristband that listens with a microphone and vibrates when it hears a smoke alarm. It is made for deaf and hard-of-hearing people, so they notice an alarm at home when they are awake, for example in another room or without hearing aids. It does not promise to wake a sleeping person. This is my start semester final project at Fontys ICT, made by Alperen Can.

![My case design](docs/figures/2026-12-28_case-outside.png)

*My finished case design in Autodesk Fusion, not a photo.*

## How it works

This is the plan. The pattern check (step 4) is started: it works on my computer with test data, not yet with real sound. The other steps are not written yet.

1. The microphone (INMP441) will send the sound to the microcontroller as digital audio (I2S).
2. An FFT will calculate which frequencies are in the sound.
3. Tone check: is there one strong, narrow tone between 2.9 and 3.5 kHz?
4. Pattern check: does the tone follow the T3 rhythm (three beeps, then a pause)?
5. If both checks pass, the coin vibration motor will vibrate.

Doorbell learning (planned): hold the button for 3 seconds, then play the doorbell once. The software will save how strong each frequency is (a fingerprint). Later it will compare the last 0.5 seconds of sound with this fingerprint and vibrate when it matches.

The detection will use signal processing, not machine learning.

## Status

| Part | State |
|---|---|
| Smoke alarm detection | Started in C. The pattern check measures the beeps and the silences and recognises the T3 rhythm in a test on my computer. The microphone and the tone check are not written yet. |
| Doorbell learning | Not written yet. |
| Wristband states | Not written yet. |
| PCB v1.2 | Designed in KiCad, with two resistors for the battery measurement. ERC and DRC passed. Ordered on 27 December 2026 (JLCPCB, 5 boards). |
| Decisions B1 to B15 | Written in the Decisions and Design documents (vibration, button, low battery warning). The software for these decisions is not written yet. |
| Case | Drawing finished in Autodesk Fusion (base, lid and button cap). Not printed and not tested yet. |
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
| Case | 3D printed case (base, lid and button cap) with a standard 20 mm watch strap |

![PCB v1.2 top side](docs/figures/2026-12-23_pcb-v1.2-top.png)

*PCB v1.2, top side (KiCad render).*

## Case

![Parts of the case](docs/figures/2026-12-28_case-parts.png)

*The three printed parts of the case, with the board inside. The grey blocks have the size of the battery and the XIAO.*

![Switch side of the case](docs/figures/2026-12-28_case-switch-side.png)

*The side with the window for the slide switch.*

I drew the case in Autodesk Fusion, around the 3D file of my PCB. The drawing is finished on 28 December 2026. It has a window for the slide switch, a ring and a sound tube for the microphone, and a separate button cap. The case is not printed and not tested. The switch size is from the datasheet. The files are in the `case` folder: `NudgeBand.f3d` opens in Fusion, and `NudgeBand.step` opens in other 3D programs.

## Folders

| Folder | What is inside |
|---|---|
| [docs](docs) | Analysis and Advice, Research, Design, Realisation, Validation, Decisions and the figures |
| [nudgeband-logic](nudgeband-logic) | Pattern check in C, with tests that run on a computer |
| [case](case) | Case design (Fusion and STEP files) |
| [pcb](pcb) | KiCad project, Gerbers and release files for the PCB |

More reading: [Analysis and Advice](docs/Analysis_Advice_AlperenCan_draft.pdf), [Research](docs/Research_AlperenCan_draft.pdf), [Design](docs/Design_AlperenCan_draft.pdf), [Realisation](docs/Realisation_AlperenCan_draft.pdf), [Validation](docs/Validation_AlperenCan_draft.pdf) and [Decisions](docs/Decisions_AlperenCan_draft.pdf).

## Credits and licences

- Code: MIT, see [LICENSE](LICENSE).
- PCB (folder `pcb`): CERN-OHL-S-2.0, see [pcb/LICENSE](pcb/LICENSE). Source: https://github.com/4lperencan/NudgeBand
- Case (folder `case`): CERN-OHL-S-2.0, see [case/LICENSE](case/LICENSE).
- The PCB is based on [esphome-xiao-base](https://github.com/0rax/esphome-xiao-base) by 0rax, licence CERN-OHL-S-2.0. I changed it in December 2026: other parts, a new schematic and a new board layout for the wristband.
- KiCad library `kicad-lkbd` by LambdaKB.dev, licence MIT (see [LICENSE](pcb/wristkiCad/libraries/kicad-lkbd/LICENSE)).

## Warning

This is a school project and not a certified safety product. Do not use it as the only smoke alarm warning.
