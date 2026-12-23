# Analysis and Advice: Sound Alert Wristband

A wristband that vibrates when it hears a smoke alarm, for deaf and hard-of-hearing people.

| | |
|---|---|
| Name | Alperen Can |
| Student number | 6024483 |
| Project | Start semester final project (Passion Challenge, individual) |
| Learning outcome | LO2: Creating professional IT products (Analyse and Advise) |
| Date | December 2026 |
| Status | Draft |

> **Draft:** text marked **TODO (Alperen)** is still open. I fill it in with my own decisions. Sources marked *(to check)* I still open and read before the final version.

## Contents
1. Project description
2. Analysis
3. Requirements
4. Proposed solution
5. Planning
6. Sources

## Terms and abbreviations
| Term | Meaning |
|---|---|
| DOT | Development Oriented Triangulation: the Fontys research framework with five strategies (Library, Field, Lab, Showroom, Workshop). |
| MoSCoW | Priority labels: Must, Should, Could, Won't (this time). |
| PCB | Printed Circuit Board. |
| Carrier PCB | My own small PCB. The microcontroller board and the other parts are soldered onto it. |
| GPIO | General Purpose Input/Output: a pin of the microcontroller that the code can read or switch. |
| I2S | Inter-IC Sound: a digital connection for audio between a microphone and a microcontroller. |
| FFT | Fast Fourier Transform: a calculation that shows which frequencies are in a sound. |
| T3 pattern | Temporal-3: the rhythm of many smoke alarms (three beeps, then a pause). |
| LiPo | Lithium polymer battery (3.7 V). |
| JST-PH | A small 2-pin plug, often used on LiPo batteries. |
| ERC / DRC | Electrical Rules Check / Design Rules Check: automatic checks in KiCad for the schematic and the board. |

---

## 1. Project description

### 1.1 Context and problem
Deaf and hard-of-hearing people often do not hear important sounds at home. The most dangerous one is a smoke alarm, for example at night.

Existing alert systems put a transmitter at every sound source (smoke alarm, doorbell, phone). The user must buy and install a transmitter for each device (see section 2.1).

### 1.2 Goal and main question
**Goal:** I build a working prototype of a wristband. It listens with its own microphone and vibrates when it hears a smoke alarm.

**Main question:** *How can I build a wristband that recognises a smoke alarm with a microphone and warns the user with vibration, using embedded C/C++ on a small microcontroller board?*

### 1.3 Stakeholders
Table 1 shows who has an interest in the project.

| Stakeholder | Interest |
|---|---|
| Deaf and hard-of-hearing people (end users) | Notice a smoke alarm at home, also at night. |
| Teachers (Sreedevi S. Thayyakathe, Jeroen de Kort) | Approved my Passion Challenge proposal on 14 and 16 December 2026. They assess the result. |
| Me (developer) | Learn hard embedded: C/C++, signal processing and PCB design. |

*Table 1. Stakeholders.*

I do not know a deaf person. Hearing people can also test the product, because the test is whether the wristband vibrates when the alarm sounds.

### 1.4 Scope
**In scope**
- Recognising a smoke alarm (T3 pattern) with signal processing on the microcontroller.
- Vibration on the wrist.
- A battery, an on/off switch and a "learn" button.
- My own carrier PCB, designed in KiCad and ordered at a PCB maker.
- A 3D-printed case.

**Out of scope**
- Machine Learning for the smoke alarm. It is only a Could, for a baby crying.
- A camera. I use the plain XIAO ESP32-S3, not the Sense version.
- Transmitters at the sound sources, like existing products use.
- A phone app, Wi-Fi and Bluetooth.
- A display.
- A waterproof case.
- A safety certification. The wristband is a prototype. It does not replace a certified alarm system.

### 1.5 What I want to learn
- Embedded C/C++ on a microcontroller.
- Signal processing: filter, FFT and pattern check.
- PCB design in KiCad, ordering a PCB and soldering it.

---

## 2. Analysis

### Research approach (DOT)
I split the main question into six sub-questions. Table 2 shows the method for each one.

| # | Sub-question | Strategy | Method | Where | Status |
|---|---|---|---|---|---|
| Q1 | Which project idea fits my goal and my time best? | Workshop | Brainstorm, multi-criteria decision making | 2.4 | Done (idea 6) |
| Q2 | Which products and projects already exist? | Library | Available product analysis | 2.1 | Done |
| Q3 | How can a device recognise a smoke alarm? | Library | Literature study | 2.2 | Done. Standards not checked yet |
| Q4 | Which hardware fits on a wrist, and how long does the battery last? | Library | Literature study | 2.3 | Done. Battery life to measure |
| Q5 | Can I design a carrier PCB that works the first time? | Library, Workshop | Best, good and bad practices; prototyping (design review, ERC, DRC) | 2.3 | Design done. Board not tested yet |
| Q6 | Where can I get the PCB made before Christmas? | Library | Available product analysis | 2.3 | Done |

*Table 2. Sub-questions and research methods.*

### 2.1 Available product analysis
Table 3 compares products and open projects with the same goal.

| Product or project | How it works | What I learn from it |
|---|---|---|
| Bellman Visit (commercial) | A transmitter at each sound source sends a signal to a wrist receiver. The receiver vibrates and shows a symbol. | Users need a transmitter for every device. A microphone on the wrist could be simpler to install. |
| VibHearing (open project) | XIAO ESP32-C3, I2S microphone, coin motor, FFT with 6 frequency bands. | Very close to my idea, but no published sound test results. |
| Edge Impulse / Syntiant wearable | Detects sirens and horns with Machine Learning. | No accuracy numbers published. |
| Vibhear (Hackaday Prize 2017) | Vibrates on loud noise. | Smoke alarm detection was only a plan. |

*Table 3. Available product analysis.*

**Conclusion:** the idea is not new. I also heard that a student in another class at Fontys made this project (details still open). My version is different in three ways: my own carrier PCB, recognition of the smoke alarm rhythm (T3 pattern), and real test results in a validation report. I name the other projects as sources. I do not copy their code or design.

### 2.2 Literature study: recognising a smoke alarm
- Many smoke alarms use the T3 pattern: three tones of 0.5 s with 0.5 s pause, then 1.5 s pause. The tolerance is about ±10 % (US patents 9,087,447 and 8,269,625).
- Two alarms with a published tone use about 3 kHz: the X-Sense SD11 3.2 ± 0.3 kHz (X-Sense, n.d.) and the Kidde 2030-DSR 3.0 to 3.5 kHz (Kidde, n.d.).
- A common method: a band-pass filter around the tone, then a check of the on/off pattern over time.
- Clothing noise on the wrist is short and spread over many frequencies. A smoke alarm is a narrow, steady tone. So signal processing in C/C++ can separate them: filter, FFT, tone check, pattern check. Machine Learning is only needed for complex sounds like a baby crying. (To check in the sources.)
- The T3 pattern comes from the American standard ANSI S3.41 (U.S. Consumer Product Safety Commission, 2004).
- The European standard EN 14604 does **not** require T3. It sets the sound output, not the type of signal. The tone is at most 3500 Hz (Storesund & Glansberg, 2019). I read about these standards in reports, because the standards themselves are not free.
- So not every alarm in the Netherlands has the exact T3 timing. The X-Sense SD11 follows it exactly. The Kidde 2030-DSR and the FireAngel ST-620 manuals describe groups of three beeps, but do not give the full timing.

### 2.3 Technical exploration
**Hardware**
- The XIAO ESP32-S3 is 21 x 17.8 mm. It has an ESP32-S3 chip and a LiPo charger on the board.
- A coin vibration motor needs about 60 to 120 mA. A GPIO pin cannot give this, so I need a transistor driver.
- Battery life (my own rough calculation, to measure): always listening at 50 to 65 mA with a 200 mAh battery gives about 3 to 4 hours. This is a known limitation of the prototype.

**PCB**
- Others needed several board versions. TinyWATCH S3, for example, had three prototypes.
- A simple XIAO carrier board is realistic. A full ESP32-S3 board is risky in three weeks.
- I use the open template esphome-xiao-base (licence CERN-OHL-S-2.0) as a start.
- Common mistakes on a first board: strapping pins, wrong LiPo polarity on JST-PH plugs, copper near the antenna.

**PCB maker**
- EU services stop before Christmas: the Aisler cut-off was 15 December, and Eurocircuits is closed from 23 December to 3 January.
- JLCPCB and PCBWay keep working.
- I found no place at Fontys ICT where I can make a PCB.

### 2.4 Choice of project idea
I compared two ideas: idea 5, a tremor meter for Parkinson's disease, and idea 6, a sound alert wristband (Table 4). I chose idea 6.

The weights are my own (1 = not important, 5 = very important). The total is weight x score, added for all criteria.

| Criterion | Weight | Idea 5: Tremor meter | Idea 6: Sound wristband |
|---|---|---|---|
| Hard embedded learning | 5 | 4 | 5 |
| Parts easy to get | 4 | 5 | 3 |
| Easy to test | 4 | 5 | 4 |
| Risk (done in 3 weeks?) | 3 | 5 | 3 |
| Innovation and impact | 5 | 4 | 5 |
| Access to real users | 3 | 3 | 3 |
| **Total (weight x score)** | | **104** | **96** |

*Table 4. Comparison of idea 5 and idea 6 (scores 1 to 5).*

**Conclusion:** the tremor meter has a higher total, because its parts are easier to get and it has less risk. I still chose the sound wristband. It is better on the two criteria that are most important to me: hard embedded learning, and innovation and impact. It also combines a microphone, signal processing in C/C++, a vibration motor, a battery and my own PCB in one product. I accept the extra risk. To keep it small, the smoke alarm is the first goal and the other sounds come later.

---

## 3. Requirements
The requirements come from my approved Passion Challenge proposal (Table 5). The last column says how I will test each requirement.

| ID | Requirement | MoSCoW | How will I validate it? |
|---|---|---|---|
| R1 | The wristband recognises a smoke alarm (T3 pattern) and vibrates. | Must | I play a T3 smoke alarm sound 10 times from 3 metres. The wristband vibrates within 6 seconds after the first beep, at least 9 out of 10 times. |
| R2 | The wristband does not vibrate on normal sounds and movement. | Must | I test 30 minutes: 10 minutes of talking, 10 minutes of music and 10 minutes of arm movement. There is at most 1 false vibration in total. |
| R3 | The wristband works on a battery, on the wrist. | Must | I charge the battery fully and let the wristband listen all the time. It works at least 6 hours on one charge. |
| R4 | The user can switch the wristband on and off. | Must | On battery power, without USB, I switch it on and off 10 times. Each time it listens within 5 seconds after switching on. When it is off, it does not vibrate on the alarm sound. |
| R5 | The user can teach it a doorbell sound with a button. | Should | I press the button and play the doorbell once, so the wristband learns it. Then I play the doorbell 10 times from 3 metres. The wristband vibrates within 3 seconds, at least 8 out of 10 times. The vibration is different from the smoke alarm vibration. |
| R6 | The electronics sit on my own carrier PCB, designed in KiCad. | Should | The board passes ERC and DRC. On the soldered board, power, motor, button and microphone all work. |
| R7 | It recognises a baby crying with TinyML (Machine Learning on a microcontroller). | Could | I play 10 recordings of a crying baby. The wristband vibrates on at least 7 of them. |

*Table 5. Requirements (MoSCoW).*

---

## 4. Proposed solution

### 4.1 Solution direction
I build one wristband with everything inside (design A). Figure 1 shows the parts and how they connect. Table 6 lists the parts.

![Figure 1](block_diagram)

*Figure 1. Block diagram of the wristband.*

| Part | Choice | Task |
|---|---|---|
| Microcontroller | Seeed XIAO ESP32-S3 (no headers, not Sense), soldered flat on the carrier | Runs the C/C++ code. Charges the battery over USB-C. |
| Microphone | INMP441 (I2S, digital), on 6 short wires | Listens. Sits behind the sound hole of the case. |
| Vibration | 3 V coin motor with a BC337 transistor and a 1N4148 diode | Warns the user. The diode protects the transistor from the motor's voltage spike. |
| Input | 6 x 6 mm button ("learn") and slide switch (on/off) | Learn a doorbell. Switch the battery. |
| Power | LiPo 3.7 V with a JST-PH plug | Battery. |
| Carrier PCB | My own 2-layer board, 40 x 30 mm, made by JLCPCB | Connects all parts. |
| Case | 3D printed, with a strap | Holds the parts on the wrist. |
| Software | C/C++ (Arduino or ESP-IDF): I2S input, FFT, tone and T3 pattern check | Recognises the alarm. |

*Table 6. Parts of the proposed solution.*

### 4.2 Choices and why
Table 7 shows the options I compared and my advice for each choice.

| Choice | Options | My advice | Why |
|---|---|---|---|
| Device layout | A: all in one wristband. B: listener station + wristband. C: ready watch (LilyGO T-Watch S3). | A | Most logical for a user: one device on the wrist. |
| Recognition method | Signal processing or Machine Learning | Signal processing for the Must | A smoke alarm is a clear tone with a fixed rhythm. I can finish this in 3 weeks, and the focus stays on embedded C/C++, not on AI. |
| PCB | Wires only, own carrier PCB, or a full ESP32-S3 board | Own carrier PCB | The part I want to learn most. A carrier is realistic. A full board is too risky in 3 weeks. |
| Board and microphone | XIAO ESP32-S3 Sense on headers, or plain XIAO soldered flat + INMP441 | Plain XIAO + INMP441 | The Sense board does not fit under a flat-soldered XIAO. The plain XIAO makes the device thinner, the microphone can face the sound hole, and I need no camera. |
| Microphone mounting | On the PCB or on wires | On wires | The module does not fit in the free space on the board (about 12 mm). On wires it lines up with the sound hole and gets less motor vibration. |
| Motor driver | MOSFET, BC337 transistor or DRV2605 driver chip | BC337 | Through-hole MOSFETs do not switch fully on with 3.3 V. The BC337 is through-hole and easy to solder. (To check with the datasheet.) |
| Battery connection | Soldered to the XIAO, or a plug + slide switch | Plug + slide switch | Without a switch, the battery drains when the wristband is not used. Note: the battery only charges when the switch is on. |
| PCB maker | Aisler, Eurocircuits, Multi-CB, JLCPCB, PCBWay | JLCPCB | EU services stop before Christmas. The template uses JLCPCB design rules, and my board passed DRC with them. |
| PCB assembly | By JLCPCB or by me | By me | Most parts are through-hole. The XIAO and the wired parts need my own work anyway, and I want to learn soldering. |

*Table 7. Choices and advice.*

---

## 5. Planning
Hand-in: Friday 22 January 2027, 16:00. Christmas break: 21 December 2026 to 3 January 2027. Table 8 shows the planning in the five LO2 activities. The dates after the break come from my plan v0.1 (`Plan_PCB_and_C-Cpp_AlperenCan.pdf`).

| Activity | What | When | Result |
|---|---|---|---|
| Analyse | Project idea, existing products, smoke alarm research, hardware research | 13 to 15 Dec 2026 | Done: research notes, this document |
| Advise | Choices for layout, method, board, microphone, motor driver, PCB maker | 13 to 16 Dec 2026 | Done: section 4.2 |
| Design | Schematic and PCB in KiCad, design review v1.0, Gerber files | 14 to 16 Dec 2026 | Done: PCB v1.0. To do: software design, case design |
| Realise | Solder and test the board, C/C++ for sound input, smoke alarm pattern, doorbell, 3D-printed case | 4 to 18 Jan 2027 | Planned |
| Validate | Test the requirements of section 3, write the test report | 18 to 19 Jan 2027 | Planned |
| Portfolio | Documents as PDF, evidence | 19 to 21 Jan 2027 | Planned |

*Table 8. Planning.*

Every Friday I compare this plan with what really happened.

---

## 6. Sources
APA 7. Sources marked *(to check)* I still open and read.

Kidde. (n.d.). *Photoelectric smoke alarm with hush: User guide, model 2030-DSR*. https://brandpreventiewinkel.nl/wp-content/uploads/2025/06/2030-DSR-User-Guide_tcm512-218505.pdf *(to check)*

Sprue Safety Products. (n.d.). *User manual: Smoke alarm 10 year life ST-620*. https://www.northantsfire.gov.uk/wp-content/uploads/2022/11/User-manual-for-smoke-alarm-model-ST-620.pdf *(to check)*

Storesund, K., & Glansberg, K. (2019). *Smoke alarm efficiency: Waking sleeping occupants* (MSB1332). Swedish Civil Contingencies Agency. https://rib.msb.se/filer/pdf/28803.pdf *(to check)*

U.S. Consumer Product Safety Commission. (2004). *A review of the sound effectiveness of residential smoke alarms*. https://www.cpsc.gov/s3fs-public/alarm1.pdf *(to check)*

X-Sense Innovations. (n.d.). *Photoelectric smoke alarm SD11: Technical specifications*. https://download.x-sense.com/sd11/SD11-DATASHEET.pdf *(to check)*

0rax. (n.d.). *esphome-xiao-base* [KiCad project]. GitHub. https://github.com/0rax/esphome-xiao-base

Aisler. (2026). *2026 deadlines for your boards, assembly and parts orders*. https://community.aisler.net/t/2026-deadlines-for-your-boards-assembly-and-parts-orders/6180 *(to check)*

Deaf Connect. (n.d.). *Bellman Visit wrist receiver*. https://deafconnect.org.au/product/bellman-visit-wrist-receiver *(to check)*

Eurocircuits. (2026). *Last shipment date 2026*. https://www.eurocircuits.com/eurocircuits-company-update/last-shipment-date-2026/ *(to check)*

fbeser. (n.d.). *VibHearing* [Source code]. GitHub. https://github.com/fbeser/VibHearing *(to check)*

Hackaday. (2017, September 5). *Hackaday Prize entry: Vibhear*. https://hackaday.com/2017/09/05/hackaday-prize-entry-vibhear *(to check)*

Seeed Studio. (n.d.-a). *Getting started with Seeed Studio XIAO ESP32-S3 series*. https://wiki.seeedstudio.com/xiao_esp32s3_getting_started *(to check)*

Seeed Studio. (n.d.-b). *XIAO ESP32S3 Sense sleep modes*. https://wiki.seeedstudio.com/XIAO_ESP32S3_Consumption/ *(to check)*

TinyWATCH S3. (n.d.). *Official hardware* [KiCad project]. GitHub. https://github.com/TinyWATCH-S3/Official-hardware *(to check)*

U.S. Patent No. 9,087,447. https://image-ppubs.uspto.gov/dirsearch-public/print/downloadPdf/9087447 *(to check)*
