# Research: NudgeBand

*Feel what you can't hear*

A wristband that vibrates when it hears a smoke alarm.

The research questions, how they were answered, and what is still unknown.

| | |
|---|---|
| Name | Alperen Can |
| Student number | 6024483 |
| Project | Start semester final project (Passion Challenge, individual) |
| Learning outcome | LO3: Professional standard |
| Status | Draft |

| Version | Date | What changed |
|---|---|---|
| 0.1 | 23 December 2026 | First draft: questions, methods, results so far and next steps, project name added |

> **Draft:** text marked **TODO** is still open. I have not read the sources marked *(to check)* yet.

## Contents
1. Why this research
2. Main question and sub-questions
3. Method
4. Results
5. Answer to the main question so far
6. Limits
7. What I do next
8. Use of GenAI
9. Sources

---

## 1. Why this research
Deaf and hard-of-hearing people can miss a smoke alarm, for example at night. I want to build a wristband, called NudgeBand, that hears the alarm with its own microphone and then vibrates.

Before building it, I had to know which products exist, how software can recognise the alarm, and which parts fit on a wrist. The answers are now spread over the project documents and notes. This document puts them next to the research questions and shows how strong the evidence is.

---

## 2. Main question and sub-questions
**Main question:** *How can I build a wristband that recognises a smoke alarm with a microphone and warns the user with vibration, using embedded C/C++ on a small microcontroller board?*

- **Q1:** Which project idea fits my goal and my time best?
- **Q2:** Which products and projects already exist?
- **Q3:** How can a device recognise a smoke alarm?
- **Q4:** Which hardware fits on a wrist, and how long does the battery last?
- **Q5:** Can I design a carrier PCB that works the first time?
- **Q6:** Where can I get the PCB made before Christmas?
- **Q7:** How reliable is the wristband in a real room?

Q1 to Q6 come from the Analysis and Advice document. Q7 is new, because the first six questions do not test the finished wristband. A PCB is a printed circuit board. My carrier PCB is the small board that holds the microcontroller board and the other parts.

---

## 3. Method
The research uses the DOT framework (Development Oriented Triangulation). It has five strategies: Library, Field, Lab, Showroom and Workshop. The method names in Table 1 come from ictresearchmethods.nl. An important question needs at least two strategies, so that one can check the other.

| Question | Strategy and method | What was done | Evidence | Status on 23 December |
|---|---|---|---|---|
| Q1 Idea | Workshop: brainstorm, multi-criteria decision making | Two ideas compared on six criteria | Analysis, 2.4 | Done |
| Q2 Existing products | Library: available product analysis | One product and three open projects compared | Analysis, 2.1; `notes/research-pcb-existing-designs.md` | Answered, sources not read yet |
| Q3 Recognition | Library: literature study. Lab: component test | Search for alarm patterns. Detection tested on the computer with 10 sounds. FFT and Goertzel compared. | Analysis, 2.2; Design, 5.1; `notes/research-fft-goertzel.md`; `code/alarm-detector` | Partly answered |
| Q4 Hardware and battery | Library: literature study. Lab (planned): hardware validation | Parts chosen, battery time estimated | Analysis, 2.3; Design, 4; `notes/research-wristband-build.md` | Partly answered, nothing measured |
| Q5 Carrier PCB | Library: best, good and bad practices. Workshop: prototyping. Lab (planned): hardware validation | Mistakes of other makers collected. Board designed and checked in KiCad. | Design, 4.4; `pcb/release-v1.1` | Open until the board is soldered |
| Q6 PCB maker | Library: available product analysis | Prices and closing dates compared | `notes/research-pcb-ordering-nl.md` | Answered |
| Q7 Real room | Lab: system test, non-functional test. Field: interview | Nothing yet | None | Not started |

*Table 1. Questions, methods and evidence.*

**There is no Field research yet.** Nobody outside the project has used the wristband or answered questions about it. Q1, Q2, Q4 and Q6 have only one strategy so far. For Q4 this matters most, because the battery time is part of a Must requirement.

---

## 4. Results

### 4.1 Q1: Which project idea fits best?
I chose the sound wristband. In my comparison it got 97 points and the tremor meter for people with Parkinson's disease got 85.

The wristband won on three criteria: its parts are easier to get, it is easier to test, and I can reach users more easily. The tremor meter won on "innovation and impact". Both got the same score for "hard embedded learning" and for risk. The wristband also puts a microphone, signal processing, a motor, a battery and my own PCB in one product. That is what I want to learn.

The table did not make this choice for me. My proposal was approved on 14 and 16 December. I set the weights on 22 December and the scores on 23 December, when I was already working on the wristband. An earlier draft with other scores gave the tremor meter more points (104 against 96). So the table explains my choice, but it is not neutral proof that the wristband is the best idea.

### 4.2 Q2: What already exists?
Bellman Visit is a product for deaf people with a wrist receiver. It needs a transmitter at every sound source (Deaf Connect, n.d.). My wristband listens by itself, so it needs no transmitters.

The closest open project is VibHearing. It has a similar small board, a microphone, a motor and a frequency check (fbeser, n.d.). No published sound tests were found for it. Vibhear, a different project from 2017, reacts to loud noise. Smoke alarm detection was only a plan there (Hackaday, 2017).

So the idea is not new. The difference must come from the check of the alarm rhythm, my own carrier PCB and published test results. Those results do not exist yet for the real wristband.

I also heard that a student in another class at Fontys made a similar project. I do not know the details. The price of Bellman Visit was not checked either, so I cannot say that my solution is cheaper.

### 4.3 Q3: How can a device recognise a smoke alarm?
It can check two things: the tone and the rhythm. Many alarms use the T3 pattern: three beeps of 0.5 s with pauses of 0.5 s, then a pause of 1.5 s (U.S. Patent No. 9,087,447). Two alarms with a published tone are between 2.9 and 3.5 kHz (Kidde, n.d.; X-Sense Innovations, n.d.).

**Lab: sound tests on the computer.** The detection was tested with 10 sound files. Three are real smoke alarms. The other seven are speech, people talking, music, a microwave, an alarm clock, a carbon monoxide alarm and a truck.

- With only a loudness check, speech gave 16 false beeps. With the tone check it gave 0.
- The first version was correct for 9 of the 10 sounds. It missed one group of beeps in a small room with echo, because one beep was too soft.
- The loudness limit was lowered and the time limits were made wider. After that, 10 of 10 sounds were correct.

This is weak evidence. Three alarm recordings are very few, and the new limits were chosen with the same recordings that were used for the test. The speech file is a computer voice of only 9 seconds. The carbon monoxide alarm has a tone of about 2820 Hz, only 80 Hz below the limit.

**Lab: FFT or Goertzel.** Both methods measure how strong a tone is. FFT (Fast Fourier Transform) gives all frequencies, Goertzel only the chosen ones. Both gave the same decision in all 16,048 loud blocks of the 10 sounds. On my Mac, one block took 1.8 µs with FFT and 7.9 µs with Goertzel. Goertzel uses less memory. I chose FFT, because the wristband must also learn a doorbell and that tone is not known before. The time on the ESP32 chip is not measured.

**Still missing:** a Dutch smoke alarm. The European standard does not require the T3 pattern (Storesund & Glansberg, 2019). An alarm with another rhythm would be missed, even if the software works as designed.

### 4.4 Q4: Which hardware fits, and how long does the battery last?
On paper, these parts fit: a XIAO ESP32-S3 board of 21 x 17.8 mm (Seeed Studio, n.d.-a), an INMP441 microphone, a 10 mm coin motor and a 350 mAh battery. The 3D model of the case is 45 x 35.4 x 25 mm without the parts that hold the strap. The sizes of the battery and the microphone module in this model are estimates. The case is not printed, so I do not know if it is comfortable.

The battery time is a calculation: 350 mAh divided by 30 to 50 mA gives about 7 to 11 hours. My requirement is at least 6 hours. But the first notes used up to 65 mA, based on values for recording audio to a memory card (Seeed Studio, n.d.-b). With 65 mA the result is only 5.4 hours, and the requirement fails. Only a measurement of the real current can decide this.

### 4.5 Q5: Can the carrier PCB work the first time?
This is not known yet. TinyWATCH S3, a more complex board from another maker, had three prototype versions (TinyWATCH S3, n.d.). That is why I chose a simple carrier board, based on an open template (0rax, n.d.), and not a complete ESP32 board.

The search also gave a list of common mistakes. Two of them are avoided in the design:
- Some pins of the ESP32-S3 influence how the chip starts. The board does not use GPIO3, which is one of them.
- Battery plugs do not all have plus and minus on the same side. The board has + and - marks, and I must check the real battery before I connect it.

Version 1.1 has 0 errors in the electrical check and 0 errors in the board check of KiCad. There are 35 warnings about small text from the template. They were accepted.

These checks find missing connections and tracks that are too close. They do not show that the motor is strong enough or that a real part fits. One example is already known: the slide switch I bought is a different model from the one on the board. If it does not fit, it is connected with wires. My notes show no review of the board by a teacher.

### 4.6 Q6: Where can the PCB be made?
JLCPCB in China. Aisler and Eurocircuits stop or close around Christmas (Aisler, 2026; Eurocircuits, 2026), and no closing dates were found for JLCPCB. The board is not ordered yet, so it will not be here before Christmas. The order is planned for 27 to 28 December.

### 4.7 Q7: How reliable is it in a real room?
There is no result, because there is no working wristband yet. The requirements already say what "reliable" means:
- It vibrates at least 9 out of 10 times, within 6 seconds, with an alarm sound at 3 metres (R1).
- It gives at most 1 false vibration in 30 minutes of talking, music and arm movement (R2).

The sound files cannot answer this question. They were not recorded with my microphone, and they contain no noise from a sleeve or a moving arm.

---

## 5. Answer to the main question so far
A possible way is a XIAO ESP32-S3 with a digital microphone, a small motor and a battery on my own carrier PCB. C++ software uses FFT to check the tone, then checks the T3 rhythm and switches the motor.

Only the software part has a test result, and only on a computer. The software compiles for the ESP32, but it has not run on a board. I cannot say yet that the wristband warns a user in time.

---

## 6. Limits
- **Sources:** most sources were found with web search and I have not read them yet. The T3 times come from a patent. The standards themselves are not free, so they were not read.
- **Users:** I do not know a deaf person. Hearing people can test if the wristband vibrates. They cannot tell me what a deaf user needs at home.
- **Sleep:** the user journey is about a sleeping person. No test is planned to show that the vibration wakes somebody up.
- **Safety:** the wristband is a prototype. It does not replace a certified alarm system.

---

## 7. What I do next
Table 2 shows the planned work. Hand-in is on 22 January 2027.

| When | What | Strategy and method | For |
|---|---|---|---|
| 4 and 5 January | Talk with a teacher about this research and the weak points of the design. Write down the answers. | Library: expert interview | Q3, Q5 |
| After 4 January | Record a real smoke alarm in the Netherlands. Use the recording as a new test, before any limit is changed. | Field: recording in a real building. Lab: component test | Q3 |
| After 4 January, before the user test | Measure the loudness of an alarm sound at 3 metres with the real microphone, the current, and the calculation time for one block of sound (it must be below 23.22 ms). | Lab: hardware validation, non-functional test | Q3, Q4, Q7 |
| 11 to 17 January | Test R1 and R2. Let 3 to 5 people wear the wristband and ask them short questions after the test. | Lab: system test. Field: interview | Q7 |

*Table 2. Planned research.*

The website lists a talk with an expert under Library, not under Field. The first Field results must therefore come from the real recording and from the people who test the wristband.

The PCB is ordered before the talk with the teacher. If the teacher finds a mistake in the board, I have to repair it with wires.

TODO (Alperen): choose who you ask for the test, and write the questions before 11 January.

---

## 8. Use of GenAI
GenAI tools helped me with structure, language and grammar, with first drafts and with finding sources. The decisions are mine. GenAI tools also searched for sources and ran the tests on the computer. The Realisation document shows this in detail.

TODO (Alperen): read the sources, read and correct this document, then add: I checked the content.

---

## 9. Sources
APA 7. I still have to open and read the sources marked *(to check)*.

0rax. (n.d.). *esphome-xiao-base* [KiCad project]. GitHub. https://github.com/0rax/esphome-xiao-base

Aisler. (2026). *2026 deadlines for your boards, assembly and parts orders*. https://community.aisler.net/t/2026-deadlines-for-your-boards-assembly-and-parts-orders/6180 *(to check)*

Deaf Connect. (n.d.). *Bellman Visit wrist receiver*. https://deafconnect.org.au/product/bellman-visit-wrist-receiver *(to check)*

Eurocircuits. (2026). *Last shipment date 2026*. https://www.eurocircuits.com/eurocircuits-company-update/last-shipment-date-2026/ *(to check)*

fbeser. (n.d.). *VibHearing* [Source code]. GitHub. https://github.com/fbeser/VibHearing *(to check)*

Hackaday. (2017, September 5). *Hackaday Prize entry: Vibhear*. https://hackaday.com/2017/09/05/hackaday-prize-entry-vibhear *(to check)*

Kidde. (n.d.). *Photoelectric smoke alarm with hush: User guide, model 2030-DSR*. https://brandpreventiewinkel.nl/wp-content/uploads/2025/06/2030-DSR-User-Guide_tcm512-218505.pdf *(to check)*

Seeed Studio. (n.d.-a). *Getting started with Seeed Studio XIAO ESP32-S3 series*. https://wiki.seeedstudio.com/xiao_esp32s3_getting_started *(to check)*

Seeed Studio. (n.d.-b). *XIAO ESP32S3 Sense sleep modes*. https://wiki.seeedstudio.com/XIAO_ESP32S3_Consumption/ *(to check)*

Storesund, K., & Glansberg, K. (2019). *Smoke alarm efficiency: Waking sleeping occupants* (MSB1332). Swedish Civil Contingencies Agency. https://rib.msb.se/filer/pdf/28803.pdf *(to check)*

TinyWATCH S3. (n.d.). *Official hardware* [KiCad project]. GitHub. https://github.com/TinyWATCH-S3/Official-hardware *(to check)*

U.S. Patent No. 9,087,447. https://image-ppubs.uspto.gov/dirsearch-public/print/downloadPdf/9087447 *(to check)*

X-Sense Innovations. (n.d.). *Photoelectric smoke alarm SD11: Technical specifications*. https://download.x-sense.com/sd11/SD11-DATASHEET.pdf *(to check)*

The makers and links of the test sounds are in `notes/research-test-sounds.md`. The first smoke alarm sound is "Smoke alarm.wav" by jess90 on Freesound: https://freesound.org/people/jess90/sounds/680073/
