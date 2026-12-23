# Design: Sound Alert Wristband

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
| 0.2 | 23 December 2026 | Detection values changed after tests with sound files, reason for FFT added (section 5.1) |

> **Draft:** text marked **TODO** is still open.

## Contents
1. From requirements to design
2. User journey
3. System overview
4. Hardware design
5. Software design
6. Case design
7. Open points

---

## 1. From requirements to design
The requirements R1 to R7 come from my Analysis and Advice document (section 3). Table 1 shows where each requirement is in this design.

| Requirement | MoSCoW | Design element | Section | Status |
|---|---|---|---|---|
| R1 Recognise a smoke alarm and vibrate | Must | Microphone, detection steps, motor driver | 4.2, 5.1 | Hardware designed, first software works on the computer |
| R2 No vibration on normal sounds | Must | Tone check and pattern check | 5.1 | First software works on the computer |
| R3 At least 6 hours on a battery | Must | 350 mAh battery | 4.3 | Part chosen, current not measured |
| R4 Switch on and off | Must | Slide switch between battery and XIAO | 4.3 | Done |
| R5 Learn a doorbell | Should | LEARN button, learn state | 4.2, 5.2 | Button done, software open |
| R6 Own carrier PCB | Should | PCB v1.1 | 4.4 | Design done, not ordered yet |
| R7 Recognise a crying baby | Could | TinyML model | 5.3 | Open |

*Table 1. Requirements and design elements.*

---

## 2. User journey
**User:** a deaf or hard-of-hearing student who lives alone in a room in a student house. There is a smoke alarm in the room or in the house.

**Goal:** wake up and leave in time when the smoke alarm goes off at night.

| Step | What happens | What the user does | Feeling | What the design must do |
|---|---|---|---|---|
| 1 | The user goes to bed. | Puts the wristband on and switches it on. | Wants to sleep safely | Easy switch, comfortable strap |
| 2 | The user sleeps. The wristband listens. | Nothing | Calm | No false vibrations, enough battery |
| 3 | The smoke alarm goes off. The user does not hear it. | Nothing | - | Recognise the alarm within 6 seconds |
| 4 | The wristband vibrates and does not stop by itself. | Wakes up | Scared, but warned | Long, strong vibration until the button is pressed |
| 5 | The user knows there is danger. | Presses the button and leaves the room. | In control | Stop with one short press |
| 6 | The alarm still sounds after 1 minute. | Presses again, or is already outside. | Still warned | Start to vibrate again |


*Table 2. User journey.*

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
| D1 | 1N4148 diode | Protects Q1 from the voltage spike of the motor. |
| C1 | 47 µF capacitor | Keeps the 3.3 V stable when the motor starts. |
| SW1 | Push button, 6 x 6 mm | LEARN button. |
| SW2 | Slide switch | Turns the battery on and off. |
| J2 | JST-PH 2.0 mm socket | Battery plug. |

*Table 3. Main parts.*

### 4.2 Pin table
| Signal | XIAO pin | GPIO | Connects to | Direction |
|---|---|---|---|---|
| BTN1 | D0 | 1 | SW1 to GND, pressed = low (internal pull-up in software) | Input |
| MOTOR | D1 | 2 | R1 to the base of Q1, high = motor on | Output |
| I2S_SCK | D3 | 4 | J4 pin 1, microphone SCK | Output |
| I2S_WS | D4 | 5 | J4 pin 2, microphone WS | Output |
| I2S_SD | D5 | 6 | J5 pin 1, microphone SD | Input |
| +3.3V | 3V3 | - | J5 pin 2 (microphone), J1 pin 1 (motor), C1 | Power |
| GND | GND | - | All parts, microphone L/R on J4 pin 3 | Power |

*Table 4. Pin table. D2 (GPIO3) is not used, because it is a strapping pin: the chip reads it when it starts.*

### 4.3 Power
The battery goes from J2 to SW2, and then over J3 with two wires to the BAT pads under the XIAO. The XIAO makes 3.3 V from it for the microphone and the motor.

Two things follow from this design:
- The battery only charges when SW2 is on.
- SW2 does not turn the wristband off when a USB cable is connected.

### 4.4 Schematic and PCB
The board has 2 layers and is 40 x 30 mm. It is based on the template esphome-xiao-base by 0rax (CERN-OHL-S-2.0). The full schematic is in `pcb/release-v1.1/Schematic_v1.1.pdf`.

![PCB v1.1 top](../media/2026-12-22_pcb-v1.1-top.png)

*Figure 2. PCB v1.1, top side (KiCad render).*

![PCB v1.1 bottom](../media/2026-12-22_pcb-v1.1-bottom.png)

*Figure 3. PCB v1.1, bottom side (KiCad render).*

| Version | Date | Change | Reason |
|---|---|---|---|
| v1.0 | 15 December 2026 | First complete board | - |
| v1.1 | 22 December 2026 | C1 added next to the motor | The motor, the XIAO and the microphone share the 3.3 V line |

*Table 5. PCB versions.*

Check of v1.1 in KiCad: ERC 0 errors, DRC 0 errors, 0 unconnected pads.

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

**Why FFT:** I compared FFT with the Goertzel method. Both gave the same result on my 10 test sounds. Goertzel only looks at chosen frequencies. The tone of a doorbell is not known before learning (R5), so I need all frequencies. That is why I chose FFT.

**Values after the first tests on the computer:**

| Value | Smoke alarm | Limit in the software |
|---|---|---|
| Tone | 2.9 to 3.5 kHz | 2.9 to 3.5 kHz |
| Beep | 0.5 s ± 10 % | 0.4 to 0.8 s |
| Short pause | 0.5 s ± 10 % | 0.2 to 0.6 s |
| Long pause | 1.5 s ± 10 % | At least 1.2 s |

*Table 6. Tone and T3 pattern. The sources are in section 2.2 of the Analysis and Advice document.*

The software limits are wider than the pattern, because echo in a room makes a beep longer and a pause shorter. My first limits were 0.4 to 0.6 s for the beep and the short pause. The first version missed one group of beeps in a recording from a small room, because one beep was too soft. I lowered the loudness limit, but then the software also heard more echo. That is why I made the time limits wider too. Tones shorter than 0.2 s are ignored, because they are often echo. The limits can change again after tests with the real microphone.

**Risk:** the European standard does not require the T3 pattern, so some alarms can have a different rhythm. I want to record a real alarm in the Netherlands and test it.

### 5.2 States
The wristband has one button. A short press stops a vibration. Holding it for 3 seconds starts the learn state.

| State | What the wristband does | Next state |
|---|---|---|
| Off | Nothing. The battery is disconnected. | Listening, when SW2 is switched on |
| Listening | Listens for the smoke alarm and the learned doorbell. | Alarm, Doorbell or Learning |
| Alarm | Long, strong vibration. It does not stop by itself. | Muted, after a short press |
| Muted | No vibration for 1 minute. | Listening. If the alarm still sounds, it goes to Alarm again. |
| Learning | Starts after holding the button for 3 seconds. One short vibration: "I am listening". The user plays the doorbell. Two short vibrations: "I learned it". No doorbell within 15 seconds: three short vibrations, "it did not work". | Listening. If the smoke alarm sounds, it goes to Alarm. |
| Doorbell | Two short vibrations. | Listening |

*Table 7. States of the software.*

**Why the alarm does not stop by itself:** a sleeping person may not wake up from the first vibration.

**Why the smoke alarm stops the learn state:** the smoke alarm is the most important sound, so it always goes first.

![State diagram](figures/state_diagram.png)

*Figure 5. State diagram of the software.*

### 5.3 Crying baby (Could)
TODO: only after R1 to R4 work.

---

## 6. Case design
**Strap:** a standard 20 mm watch strap with spring bars. It is strong and comfortable, and I only have to print the case. The case needs lugs (the parts that hold the spring bars).

TODO: place of the sound hole, USB-C, button and switch. The size follows after I measure the real parts.

---

## 7. Open points
- The current of the wristband is not measured yet, so the battery time is an estimate.
- The slide switch SK-12D07 is a different model than SW2 on the PCB. Its pin distance and current rating must be checked. If it does not fit, it is connected with wires.
- The pin order and the real size of the microphone module must be checked.
- The exact pattern of most smoke alarms in the Netherlands is not in the manuals. I need real recordings.
