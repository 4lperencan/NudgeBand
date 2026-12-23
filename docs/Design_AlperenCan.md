# Design: NudgeBand

*Feel what you can't hear*

A wristband that vibrates when it hears a smoke alarm.

How the wristband works inside: the user, the hardware, the software and the case.

| | |
|---|---|
| Name | Alperen Can |
| Student number | 6024483 |
| Project | Start semester final project (Passion Challenge, individual) |
| Learning outcome | LO2: Creating professional IT products (Design) |
| Status | Draft |

| Version | Date | What changed |
|---|---|---|
| 0.1 | 22 December 2026 | First draft: hardware design, pin table, link to the requirements |
| 0.2 | 23 December 2026 | Detection values changed after tests with sound files, reason for FFT added (section 5.1), charging decision added (section 4.3), doorbell learning (section 5.3), loudness limit, stop button rule and first case concept (section 6) added |
| 0.3 | 23 December 2026 | Traceability with files and tests (section 1), wording in section 5.1, use of GenAI added, project name added |
| 0.4 | 23 December 2026 | PCB v1.2 with battery measurement, decisions B1 to B15 |

> **Draft:** text marked **TODO** is still open. Text marked **Not in the code yet** is decided (see the Decisions document), but the code on the computer and the firmware still have the old value.

## Contents
1. From requirements to design
2. User journey
3. System overview
4. Hardware design
5. Software design
6. Case design
7. Open points
8. Use of GenAI

---

## 1. From requirements to design
NudgeBand is the name of my wristband. The requirements R1 to R7 come from my Analysis and Advice document (section 3). Table 1 shows where each requirement is in this design. Table 2 shows the files, tests and status. The choices about vibration, button and battery warning (B1 to B15) are in `docs/Decisions_AlperenCan.md`. This document uses these values.

| Requirement | MoSCoW | Design element | Section |
|---|---|---|---|
| R1 Recognise a smoke alarm and vibrate | Must | Microphone, detection steps, motor driver | 4.2, 5.1 |
| R2 No vibration on normal sounds | Must | Tone check and pattern check | 5.1 |
| R3 At least 6 hours on a battery | Must | 350 mAh battery | 4.3 |
| R4 Switch on and off | Must | Slide switch between battery and XIAO | 4.3 |
| R5 Learn a doorbell | Should | LEARN button, learn state | 4.2, 5.2, 5.3 |
| R6 Own carrier PCB | Should | PCB v1.2 | 4.4 |
| R7 Recognise a crying baby | Could | TinyML model | 5.4 |

*Table 1. Requirements and design elements.*

| Requirement | Code or board file | Tests | Status |
|---|---|---|---|
| R1 | `detector.cpp`, `fft.cpp`, `wristband.cpp`, `main.cpp` | T1; V1, V3, V4, V6 | Works on the computer, not tested on a board |
| R2 | `detector.cpp` | T2; V1 | Works with test sounds, not tested with the wristband |
| R3 | `wristkiCad.kicad_sch` (J2, SW2) | T3; V5 | Battery not ordered, current not measured |
| R4 | `wristkiCad.kicad_sch` (SW2) | T4; V8 | Designed, not tested |
| R5 | `doorbell.cpp`, `wristband.cpp`, `main.cpp` | T5; V2, V3, V6 | Works on the computer, not tested on a board |
| R6 | `pcb/wristkiCad`, `pcb/release-v1.2` | T6; V7, V8 | ERC and DRC passed, not ordered yet |
| R7 | - | T7 | Open |

*Table 2. Traceability from requirements to files and tests. `main.cpp` is in `code/firmware/src`, the other `.cpp` files are in `code/alarm-detector` and `wristkiCad.kicad_sch` is in `pcb/wristkiCad`.*

The tests are in the Validation document. T1 to T7 test the requirements. V1 to V19 are technical tests: V1 smoke alarm sound files (`sound.cpp`), V2 `doorbell_test`, V3 `wristband_test`, V4 calculation time on the board, V5 current, V6 loudness of the microphone at 1, 3 and 5 metres, V7 ERC and DRC, V8 electrical check after soldering. V9 to V19 test the decisions B1 to B15 on the board (rhythm, mute time, doorbell, learn signals, power on, short press, low battery, smoke alarm before doorbell).

---

## 2. User journey
**User:** a deaf or hard-of-hearing student who lives alone in a room in a student house. There is a smoke alarm in the room or in the house.

**Goal:** notice a smoke alarm in time and leave, while awake at home. For example, the user is in another room, or does not wear hearing aids.

**Limit:** NudgeBand does not promise to wake a sleeping person (decision B6). It is an extra aid when the user is awake. It does not replace a normal alarm or a bed shaker. I did not test it on sleeping people.

| Step | What happens | What the user does | Feeling | What the design must do |
|---|---|---|---|---|
| 1 | The user is at home, without hearing aids, for example in another room. The user wears the wristband and switches it on. | Switches it on. After 1 short vibration the user knows that it listens. | Wants to feel safe | Easy switch, comfortable strap, power on signal (B13) |
| 2 | The wristband listens. | Does normal things at home. | Calm | No false vibrations, enough battery. A warning when the battery is low (B14). |
| 3 | The smoke alarm goes off. The user does not hear it. | Nothing | - | Recognise the alarm within 6 seconds |
| 4 | The wristband vibrates with the rhythm of the smoke alarm: 3 pulses of 0.5 s, then a pause. It does not stop by itself. | Feels the vibration | Surprised, but warned | Strong vibration until the button is pressed (B1, B2) |
| 5 | The user knows there is danger. | Presses the button and leaves. | In control | Stop with one short press |
| 6 | The alarm still sounds after the button press. | Is outside, or has not left yet. | Still warned | After 10 seconds the wristband listens again and vibrates again (B3) |


*Table 3. User journey. Step 1 (power on signal), the rhythm (step 4) and the 10 seconds (step 6) are decided but not in the code yet. The code has the old values.*

---

## 3. System overview
The wristband has everything inside. It needs no phone, no internet and no transmitter at the sound source.

Figure 1 shows the parts and how they connect.

![Block diagram](figures/block_diagram.png)

*Figure 1. Block diagram of the wristband.*

---

## 4. Hardware design

### 4.1 Main parts
| Part | Choice | Task |
|---|---|---|
| U1 | Seeed XIAO ESP32-S3, soldered flat | Runs the C/C++ code. Charges the battery over USB-C. |
| Microphone | INMP441, on 6 short wires to J4 and J5 | Gives digital sound over I2S. |
| J1 | Coin vibration motor, 3 V, 10 x 2.7 mm, max 100 mA | Warns the user. |
| Q1, R1, R2 | BC337 transistor, 1 kΩ, 10 kΩ | Switches the motor. A pin of the XIAO cannot give enough current for it. |
| R3, R4 | Two resistors of 10 kΩ (not the requirements R3 and R4) | Voltage divider that measures the battery voltage for the low battery warning (B14). New in PCB v1.2. |
| D1 | 1N4148 diode | Protects Q1 from the voltage spike of the motor. |
| C1 | 47 µF capacitor | Keeps the 3.3 V stable when the motor starts. |
| SW1 | Push button, 6 x 6 mm | One button for: stop the alarm, short press check (B15) and learn (hold 3 s). Named LEARN on the PCB. |
| SW2 | Slide switch | Turns the battery on and off. |
| J2 | JST-PH 2.0 mm socket | Battery plug. |

*Table 4. Main parts.*

### 4.2 Pin table
| Signal | XIAO pin | GPIO | Connects to | Direction |
|---|---|---|---|---|
| BTN1 | D0 | 1 | SW1 to GND, pressed = low (internal pull-up in software) | Input |
| MOTOR | D1 | 2 | R1 to the base of Q1, high = motor on | Output |
| I2S_SCK | D3 | 4 | J4 pin 1, microphone SCK | Output |
| I2S_WS | D4 | 5 | J4 pin 2, microphone WS | Output |
| I2S_SD | D5 | 6 | J5 pin 1, microphone SD | Input |
| BAT_SENSE | D8 | 7 | Middle point of R3 and R4 (VBAT_SW - R3 - BAT_SENSE - R4 - GND). ADC1, measures half of the battery voltage. | Input (analog) |
| +3.3V | 3V3 | - | J5 pin 2 (microphone), J1 pin 1 (motor), C1 | Power |
| GND | GND | - | All parts, microphone L/R on J4 pin 3 | Power |

*Table 5. Pin table. D2 (GPIO3) is not used, because it is a strapping pin: the chip reads it when it starts. D8 (GPIO7) is new in PCB v1.2. The firmware does not read D8 yet (not in the code yet).*

### 4.3 Power
The battery goes from J2 to SW2, and then over J3 with two wires to the BAT pads under the XIAO. The XIAO makes 3.3 V from it for the microphone and the motor.

Two things follow from this design:
- The battery only charges when SW2 is on.
- SW2 does not turn the wristband off when a USB cable is connected.

**Decision:** I keep this design for PCB v1.1 and PCB v1.2. The user must leave the switch on while charging, and I put this in the user instructions. Reason: changing the circuit just before the order gives a risk of new mistakes. In a next version, the battery should also charge when the switch is off.

**Battery measurement (B14, new in PCB v1.2):** the plain XIAO ESP32-S3 cannot measure its own battery. So R3 and R4 (10 kΩ each) form a voltage divider: VBAT_SW - R3 - BAT_SENSE - R4 - GND, and BAT_SENSE goes to D8 (GPIO7, ADC1). The divider is behind the switch SW2, so it takes no current when the wristband is off. A full battery of 4.2 V becomes 2.1 V at D8. The divider takes about 0.21 mA (4.2 V over 20 kΩ). This is small compared with the 30 to 50 mA estimate for listening.

Rules for the measurement, from the review of the board:
- The ADC needs its highest range (11 or 12 dB attenuation), because 2.1 V is above the default range.
- Measure when the motor is off, and take the average of several samples. The motor pulls the battery voltage down.
- With SW2 off and a USB cable connected, D8 shows the charger voltage and not the battery. The measurement is only valid when SW2 is on.
- Check the polarity of the battery plug before I connect it.
- The voltage limit of the warning is not chosen yet. I measure it with the real battery.

### 4.4 Schematic and PCB
The board has 2 layers and is 40 x 30 mm. It is based on the template esphome-xiao-base by 0rax (CERN-OHL-S-2.0). The full schematic is in `pcb/release-v1.2/Schematic_v1.2.pdf`.

![PCB v1.2 top](../media/2026-12-23_pcb-v1.2-top.png)

*Figure 2. PCB v1.2, top side (KiCad render). R3 and R4 are at the right edge.*

![PCB v1.2 bottom](../media/2026-12-23_pcb-v1.2-bottom.png)

*Figure 3. PCB v1.2, bottom side (KiCad render).*

| Version | Date | Change | Reason |
|---|---|---|---|
| v1.0 | 15 December 2026 | First complete board | - |
| v1.1 | 22 December 2026 | C1 added next to the motor | The motor, the XIAO and the microphone share the 3.3 V line |
| v1.2 | 23 December 2026 | R3 and R4 added, BAT_SENSE to D8 (GPIO7) | The low battery warning (B14) needs a battery measurement |

*Table 6. PCB versions.*

Check of v1.1 in KiCad: ERC 0 errors, DRC 0 errors, 0 unconnected pads.

Check of v1.2 in KiCad (23 December 2026): ERC 0 errors and 0 warnings. DRC 0 errors, 0 unconnected pads and 36 warnings, all about text on the silkscreen. The 12 Gerber files match the board. A review against the JLCPCB limits found no problem. The board is not ordered yet. The order is planned for 27 December 2026 (5 boards). The files are in `pcb/release-v1.2` and `pcb/gerber/gerber.zip`.

Notes from the review for the build and the case:
- At H1 (top right) the BAT_SENSE track is close. Use an M2 screw with a head of at most 4 mm, and no metal washer.
- The vertical resistors are about 8 to 9 mm high. I check this in the case.

---

## 5. Software design

### 5.1 Smoke alarm detection
The software uses signal processing, no Machine Learning. The steps are:
1. Read sound from the microphone over I2S.
2. Calculate the frequencies in the sound (FFT).
3. Tone check: is there one strong, narrow tone in the smoke alarm range?
4. Pattern check: does the tone follow the T3 rhythm (three beeps, then a pause)?
5. If both are true: vibrate.

Figure 4 shows these steps.

![Flowchart](figures/detection_flowchart.png)

*Figure 4. Flowchart of the smoke alarm detection.*

**Why FFT:** FFT and the Goertzel method were compared. Both gave the same result on the 10 test sounds. Goertzel only looks at chosen frequencies. The tone of a doorbell is not known before learning (R5), so all frequencies are needed. That is why I chose FFT.

**Values after the first tests on the computer:**

| Value | Smoke alarm | Limit in the software |
|---|---|---|
| Tone | 2.9 to 3.5 kHz | 2.9 to 3.5 kHz |
| Beep | 0.5 s ± 10 % | 0.4 to 0.8 s |
| Short pause | 0.5 s ± 10 % | 0.2 to 0.6 s |
| Long pause | 1.5 s ± 10 % | At least 1.2 s |

*Table 7. Tone and T3 pattern. The sources are in section 2.2 of the Analysis and Advice document.*

The software limits are wider than the pattern, because echo in a room makes a beep longer and a pause shorter. The first limits were 0.4 to 0.6 s for the beep and the short pause. The first version missed one group of beeps in a recording from a small room, because one beep was too soft. A lower loudness limit also picked up more echo. That is why the time limits were made wider too. Tones shorter than 0.2 s are ignored, because they are often echo. The limits can change again after tests with the real microphone.

The loudness limit is now 100 (the average level of a 16-bit sound block). Quieter sound is not checked for the alarm tone. The final limit must be measured with the real microphone.

**Risk:** the European standard does not require the T3 pattern, so some alarms can have a different rhythm. I want to record a real alarm in the Netherlands and test it.

### 5.2 States
The wristband has one button. During an alarm, a short press stops the vibration. In normal mode, a short press gives one short vibration: "I am on and the motor works" (B15). Holding the button for 3 seconds starts the learn state (B9).

Only a button press that starts during the alarm stops it. A button that was already pressed before the alarm does nothing when it is released. Reason: the user must notice the alarm first.

| State | What the wristband does | Next state |
|---|---|---|
| Off | Nothing. The battery is disconnected. | Listening, when SW2 is switched on and the microphone is ready. One short vibration tells the user (B13). |
| Listening | Listens for the smoke alarm and the learned doorbell. A short press gives one short vibration (B15). Every 10 minutes, a low battery gives 1 long and 1 short vibration (B14). | Alarm, Doorbell or Learning |
| Alarm | Vibration in the rhythm of the smoke alarm (B1). It does not stop by itself (B2). | Muted, after a short press |
| Muted | No vibration for 10 seconds (B3). The alarm check does not run. | Listening. If the alarm still sounds, it goes to Alarm again. |
| Learning | Starts after holding the button for 3 seconds. One short vibration: "I am listening". The user plays the doorbell. One long vibration: "I learned it". No doorbell within 30 seconds: 5 quick vibrations, "it did not work" (B5, B10). | Listening. If the smoke alarm sounds, it goes to Alarm. |
| Doorbell | Two pairs of vibrations (B4). | Listening |

*Table 8. States of the software. The new values are decided, but not in the code yet (see Table 8b).*

Table 8b shows the vibration patterns. "Short" is 0.3 s and "long" is 1 s.

| Signal | Pattern | Decision | In the code? |
|---|---|---|---|
| Smoke alarm | 3 x (0.5 s on, 0.5 s off between), then 1.5 s off, repeat | B1 | Not in the code yet (the code has 0.8 s on, 0.2 s off) |
| Alarm until button | The vibration goes on until the button is pressed | B2 | Yes |
| Mute time after a press | 10 s | B3 | Not in the code yet (the code has 60 s) |
| Doorbell | 2 x 0.4 s, 1 s pause, 2 x 0.4 s (gap inside a pair 0.3 s, to test) | B4 | Not in the code yet (the code has 2 x 0.2 s once) |
| Learn: listening | 1 short | B5 | Not in the code yet |
| Learn: learned | 1 long | B5 | Not in the code yet (the code has 2 short) |
| Learn: failed | 5 quick (0.2 s on, 0.2 s off, to test) | B5 | Not in the code yet (the code has 3 short) |
| Learn: waiting time | 30 s | B10 | Not in the code yet (the code has 15 s) |
| Strength | Always full: the motor is only on or off | B7 | Yes |
| Power on | 1 short, when the microphone is ready | B13 | Not in the code yet |
| Short press in normal mode | 1 short | B15 | Not in the code yet |
| Low battery | 1 long + 1 short, every 10 minutes | B14 | Not in the code yet. The voltage limit is not chosen. |
| Smoke alarm and doorbell together | The smoke alarm wins | B8 | Yes |

*Table 8b. Vibration patterns and times.*

From every state, switching SW2 off goes to Off (when no USB cable is connected).

**Why the alarm does not stop by itself:** the user may not notice the first vibration, or may be confused. The mute time is short (10 seconds), so that the vibration comes back soon when the alarm still sounds. I do not claim that this meets a standard.

**Why the smoke alarm stops the learn state:** the smoke alarm is the most important sound, so it always goes first.

![State diagram](figures/state_diagram.png)

*Figure 5. State diagram of the software.*

### 5.3 Learning a doorbell (R5)
The software saves a "fingerprint" of the doorbell: how strong each frequency is in 0.5 s of sound. Later it compares the last 0.5 s of sound with this fingerprint. If the similarity is 0.85 or more, it is the learned doorbell. The learned doorbell is saved in the flash memory of the ESP32, so it stays after switching off.

A sound may only be learned when all these points are true:
- It starts suddenly.
- It stays the same for 0.5 s.
- It has a strong tone.
- It is not the smoke alarm tone.

The learn state stops after 30 seconds (B10, not in the code yet: the code has 15 seconds). The old doorbell stays until a new one is learned, so a new doorbell replaces the old one (B12). The wristband learns from one example (B11). After learning, doorbells are ignored for 3 seconds, so the rest of the same ring does not count as a new ring.

| Value | Limit in the software |
|---|---|
| Length of the fingerprint | 0.5 s |
| Lowest frequency used | 250 Hz |
| Similarity to recognise the doorbell | At least 0.85 |
| Loudness to learn a sound | Above 80 |
| Sudden start | At least 4 times louder than the background |
| Same sound for 0.5 s (stability) | At least 0.86 |
| Strong tone | At least 0.45 |
| Loudness to recognise the doorbell | Above 30 |
| Time to learn | 30 s (decided, the code has 15 s) |
| Ignore time after learning | 3 s |

*Table 9. Values for learning a doorbell. Similarity, stability and strong tone are numbers from 0 to 1.*

Known limits:
- The wristband can learn one doorbell only.
- A doorbell with a tone in the smoke alarm range (2.9 to 3.5 kHz) cannot be learned.

### 5.4 Crying baby (Could)
TODO: only after R1 to R4 work.

---

## 6. Case design
**Strap:** a standard 20 mm watch strap with spring bars, so I only have to print the case. The case needs lugs (the parts that hold the spring bars).

**First concept:** the case is 45 x 35.4 x 25 mm, without the strap lugs. It has five printed parts: base, lid, button, switch cap and motor cup. The lid closes with three M2 screws through the holes in the PCB. Figure 6 shows the parts.

| Part of the case | Choice | Reason |
|---|---|---|
| Vibration motor | In a cup against the skin | The user must feel the vibration. |
| Sound hole | On top | The microphone module takes sound from the side with its pins. |
| USB-C | At the side | Charging |
| LEARN button | 0.7 mm below the surface | Against accidental presses |

*Table 10. Choices in the case.*

For the case, the notes of PCB v1.2 count: the M2 screw at H1 has a head of at most 4 mm and no metal washer, and the vertical resistors R3 and R4 are about 8 to 9 mm high. I check both in the case.

![3D parts of the wristband](../media/2026-12-23_wristband-3d-parts-crop.png)

*Figure 6. First 3D concept of the wristband, all parts (from the interactive 3D page).*

---

## 7. Open points
- The current of the wristband is not measured yet, so the battery time is an estimate.
- The values of B1 to B15 are not in the code yet. The code and the Realisation document must follow the design.
- The voltage limit of the low battery warning is not chosen yet. The reading of D8 must be compared with a multimeter.
- Open values of the decisions: the gap inside a doorbell pair (0.3 s), the time of the 5 quick pulses (0.2 s on, 0.2 s off) and the real time from a press to the new vibration.
- PCB v1.2 is not ordered yet. The vertical resistors may be too high for the case.
- The slide switch SK-12D07 is a different model than SW2 on the PCB. Its pin distance and current rating must be checked. If it does not fit, it is connected with wires.
- The pin order and the real size of the microphone module must be checked.
- The exact pattern of most smoke alarms in the Netherlands is not in the manuals. I need real recordings.
- The doorbell learning must be tested with the real microphone and a real doorbell.
- Saving the learned doorbell in flash memory is not tested on a real board yet.
- The sizes of the battery, microphone module, slide switch and capacitor in the case are estimates. I measure the real parts before I print the final case.
- Six hours is the goal for this prototype. A full night is about 8 hours, so a real product needs a bigger battery or less power.

---

## 8. Use of GenAI
GenAI tools helped me with structure, language and grammar, with first drafts and with finding sources. The decisions are mine. The software, tests, 3D case and 3D page were also made with GenAI tools; the Realisation document shows this in detail.

**TODO (Alperen):** read and correct this document, then add: I checked the content.
