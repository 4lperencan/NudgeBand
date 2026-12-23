# Decisions: NudgeBand

*Feel what you can't hear*

A wristband that vibrates when it hears a smoke alarm.

A wiki with my design decisions: what I chose, why, and how I test it.

| | |
|---|---|
| Name | Alperen Can |
| Student number | 6024483 |
| Project | Start semester final project (Passion Challenge, individual) |
| Learning outcome | LO2: Creating professional IT products (Design) |
| Status | Draft |

| Version | Date | What changed |
|---|---|---|
| 0.1 | 23 December 2026 | First decisions about vibration, button and battery warning |
| 0.2 | 23 December 2026 | PCB v1.2 is ready (B14). Design and Validation documents changed, so these items are removed from the list of changes. |

> **Draft:** text marked **TODO** is still open.

## Contents
1. Introduction
2. Overview of the decisions
3. Decisions B1 to B15
4. Still open
5. Changes needed
6. Sources
7. Use of GenAI

---

## 1. Introduction
NudgeBand is the name of my wristband. This document collects the decisions I made about how the wristband vibrates, how the button works and how it warns about a low battery. A GenAI tool collected the examples and options, and I made the choices.

Every decision has the same parts: Question, Options, Decision, Why, Source, How I test it and Status. All decisions were made by me on 23 December 2026. The values are in the Design document (version 0.4) and in the Validation document (version 0.2). They are not in the code yet. Section 5 lists what must change.

---

## 2. Overview of the decisions

| No | Topic | Decision | Status |
|---|---|---|---|
| B1 | Smoke alarm vibration | 3 x 0.5 s on, 0.5 s off between, then 1.5 s off, repeat | Decided 23 Dec 2026, not in the code yet |
| B2 | End of the alarm vibration | Goes on until the button is pressed | Decided 23 Dec 2026, already in the code |
| B3 | Mute after a press | 10 s, then listen again | Decided 23 Dec 2026, not in the code yet |
| B4 | Doorbell vibration | 2 x 0.4 s, 1 s pause, once more | Decided 23 Dec 2026, not in the code yet |
| B5 | Signals in learn mode | Listening 1 short, learned 1 long, failed 5 quick | Decided 23 Dec 2026, not in the code yet |
| B6 | Waking a sleeping person | No promise to wake | Decided 23 Dec 2026, not in the code yet |
| B7 | Vibration strength | Always full strength | Decided 23 Dec 2026, already what the code does |
| B8 | Smoke alarm and doorbell together | The smoke alarm wins | Decided 23 Dec 2026, already in the code |
| B9 | Start of learn mode | Hold the button 3 s | Decided 23 Dec 2026, already what the code does |
| B10 | Waiting time in learn mode | 30 s | Decided 23 Dec 2026, not in the code yet |
| B11 | Examples for the doorbell | 1 example first | Decided 23 Dec 2026, not in the code yet |
| B12 | Deleting the doorbell | No separate delete | Decided 23 Dec 2026, already what the code does |
| B13 | Power on signal | 1 short vibration when the microphone is ready | Decided 23 Dec 2026, not in the code yet |
| B14 | Low battery warning | 1 long + 1 short, every 10 minutes | PCB v1.2 is ready, not ordered, code not written yet |
| B15 | Short press in normal mode | 1 short vibration | Decided 23 Dec 2026, not in the code yet |

*Table 1. Overview of the decisions. "Short" is 0.3 s and "long" is 1 s.*

---

## 3. Decisions

### B1. Smoke alarm vibration
**Question:** Which vibration rhythm do I use when a smoke alarm is heard?

**Options:**
- 0.8 s on, 0.2 s off (the old value in the code).
- 2 s on, 2 s off (the BS 5446-3 vibrating pad: 2 ± 1 s on, 2 ± 1.5 s off).
- The rhythm of the smoke alarm itself: 3 x 0.5 s on with 0.5 s off between, then 1.5 s off.

**Decision:** I use the rhythm of the smoke alarm: 3 x 0.5 s on with 0.5 s off between, then 1.5 s off, and repeat.

**Why:**
- It is the same rhythm as the smoke alarm sound (ISO 8201, pattern T3).
- An intermittent bed shaker woke 100 % of the people. A continuous one woke 82 to 93 % (Du Bois et al., 2005, cited in Bruck & Thomas, 2007). This is a bed shaker, not a wrist.
- A similar 10 mm coin motor needs about 40 ms to start moving, 87 ms to rise and 115 ms to stop (Precision Microdrives datasheet 310-103). So pauses of 0.2 s are hard to feel.

**Source:** Bruck & Thomas (2007); Precision Microdrives (n.d.). The BS 5446-3 values and the ISO 8201 pattern are described in Smedberg & Ronchi (2021). ISO 8201 also uses this pattern for vibration when it supports the sound in very loud places. The exact T3 times are in my Analysis and Advice document.

**How I test it:** I let friends wear the wristband in a quiet room and in a noisy room. I ask if they can count the three pulses. I also record the motor with the phone slow-motion camera to see the real on and off times.

**Status:** Decided 23 Dec 2026, not in the code yet (the code has 0.8 s on and 0.2 s off).

### B2. The alarm vibration goes on until the button is pressed
**Question:** When does the alarm vibration stop?

**Options:**
- It stops by itself after 1 to 2 minutes.
- It goes on until the button is pressed.

**Decision:** It goes on until the button is pressed.

**Why:** A sleeping or confused user must not lose the warning. Most products I compared stop by themselves, after about 5 s to 1 minute. This product goes on, for safety. The limit is battery use.

**Source:** Silent Call (n.d.): the receiver keeps going as long as a smoke detector sends its signal. Smartify (n.d.): the fire vibration lasts 5 s. Other products: to check.

**How I test it:** I start a smoke alarm sound file and wait 5 minutes without pressing. The vibration must not stop. I measure the battery current while it vibrates (test V5).

**Status:** Decided 23 Dec 2026, already in the code. I check it again after I change B1.

### B3. Mute time after a press during an alarm
**Question:** How long does the wristband stay quiet after the user presses the button during an alarm?

**Options:**
- 60 s (the old value in the code).
- 10 minutes (the hush time of the Bellman smoke alarm).
- 10 s.

**Decision:** 10 s, then the wristband listens again.

**Why:** The FIA guide for vibrating alerters says the vibration must come back within 15 s when the alarm is still on. Recognising the pattern again also takes some seconds. So the mute time must be short. I do not claim that the product meets this guide.

**Source:** FIA (2024); Bellman (n.d.): silence mode times out after 10 minutes.

**How I test it:** I keep the smoke alarm sound on, press the button and measure the total time from the press to the new vibration. I write down the result.

**Status:** Decided 23 Dec 2026, not in the code yet (the code has 60 s).

### B4. Doorbell vibration
**Question:** How does the doorbell feel different from the smoke alarm?

**Options:**
- Once 2 x 0.2 s (the old value in the code).
- 2 x 0.4 s, 1 s pause, and once more.

**Decision:** 2 x 0.4 s, 1 s pause, and once more. The gap inside a pair is not decided: gap 0.3 s, to test.

**Why:** The doorbell must feel different from the smoke alarm. Another product also uses 2 short vibrations for the door (Silent Call Vibra-Call 3). The old value was only one short pair. I have no other reason for exactly 0.4 s and one repeat. These values are a first choice, and the test with friends shows if they work.

**Source:** Silent Call (n.d.): doorbell = 2 short vibrations, fire = continuous short vibrations.

**How I test it:** Friends feel the doorbell and the smoke alarm pattern, with the eyes closed, in random order. They say which is which. I count how many answers are right.

**Status:** Decided 23 Dec 2026, not in the code yet (the code has 2 x 0.2 s once). The gap is to test.

### B5. Signals in learn mode
**Question:** How does the wristband tell the user what happens in learn mode?

**Options:**
- Old signals: 1, 2 and 3 short pulses.
- Listening = 1 short, learned = 1 long, failed = 5 quick pulses.

**Decision:** Listening = 1 short (0.3 s). Learned = 1 long (1 s). Failed = 5 quick pulses (0.2 s on, 0.2 s off, to test).

**Why:** 2 pulses is the doorbell and 3 is the smoke alarm. The user must not mix up these signals.

**Source:** Own design reasoning, based on the patterns in B1 and B4.

**How I test it:** Friends start learn mode and say what each signal means, without my help. I also check that 5 quick pulses can be told apart from the doorbell.

**Status:** Decided 23 Dec 2026, not in the code yet (the code has 1, 2 and 3 short pulses).

### B6. No promise to wake a sleeping person
**Question:** Do I say that the wristband wakes a sleeping person?

**Options:**
- Say that it wakes the user.
- Say that it is an extra aid when awake, and not a replacement for a normal alarm or a bed shaker.

**Decision:** I make no promise to wake a sleeping person. NudgeBand is an extra aid when the user is awake. It does not replace a normal alarm or a bed shaker.

**Why:** There is little evidence for wrist devices. In Smedberg & Ronchi (2021), 8 of 10 people with earplugs woke, and none of 3 deaf people woke (it was not clear if the watch was active).

**Source:** Smedberg & Ronchi (2021).

**How I test it:** This is not tested on sleeping people. I check that the documents, the user journey and the product text do not promise waking.

**Status:** Decided 23 Dec 2026. The user journey in the Design document (0.4) and the texts in the Analysis and Advice document are changed. The check of all texts is test V19 in the Validation document.

### B7. Always full strength
**Question:** Does the vibration have different strengths?

**Options:** Strength levels, or always full strength.

**Decision:** Always full strength.

**Why:** If the vibration can wake the user, it should, so I want the strongest vibration. This is not a promise that it wakes a sleeping person (B6). One strength is also simple to build and to test.

**Source:** Own design reasoning. No evidence found.

**How I test it:** I check on the board that the motor is only on or off.

**Status:** Decided 23 Dec 2026, already what the code does (the motor is only on or off).

### B8. The smoke alarm wins over the doorbell
**Question:** What happens when both sounds are heard?

**Options:** The doorbell wins, or the smoke alarm wins.

**Decision:** The smoke alarm wins.

**Why:** A smoke alarm can mean danger. A doorbell does not. Smartify also gives the fire alarm the highest priority.

**Source:** Smartify (n.d.): fire alarm priority 3, doorbell 2, sound 1.

**How I test it:** I play a doorbell sound and then a smoke alarm sound at once. The wristband must vibrate with the smoke alarm pattern.

**Status:** Decided 23 Dec 2026, already in the code: the alarm check runs in the listening, learning and doorbell states. In the mute time it does not run.

### B9. Hold the button 3 s for learn mode
**Question:** How does the user start learn mode?

**Options:** A short press, a hold of 3 s, or a double press.

**Decision:** Hold the button for 3 s.

**Why:** A hold is hard to do by accident. No evidence found, so I test it with friends.

**Source:** None. No evidence found.

**How I test it:** Friends try to start learn mode and I count the accidental starts. Test with friends.

**Status:** Decided 23 Dec 2026, already what the code does (`HOLD_TIME` is 3.0 s).

### B10. Learn mode waits 30 s for the doorbell
**Question:** How long does learn mode wait for the doorbell sound?

**Options:** 15 s (the old value in the code), or 30 s.

**Decision:** 30 s.

**Why:** The user needs time to walk to the door and to let someone ring.

**Source:** Own design reasoning.

**How I test it:** I time how long friends need from the start of learn mode to the first doorbell sound. To test.

**Status:** Decided 23 Dec 2026, not in the code yet (the code has 15 s).

### B11. Learn from 1 example first
**Question:** How many doorbell examples does the wristband need?

**Options:** 1 example, 3 examples, or 5 examples (Apple uses 5 recordings for custom sounds).

**Decision:** I start with 1 example. The computer test gave 59 of 60. If the real test gives less than 8 of 10, I use 3 examples.

**Why:** One example is the simplest for the user. The computer test is good enough to start. The real doorbell and microphone can give other results.

**Source:** iPhone Life (n.d.): you record the sound five times.

**How I test it:** I learn the real doorbell once, then ring it 10 times. I count how many times the wristband vibrates.

**Status:** Decided 23 Dec 2026, already what the code does (the code learns from one example). The limit of 8 of 10 is to test.

### B12. No separate delete
**Question:** How does the user remove a learned doorbell?

**Options:** A separate delete action, or a new doorbell replaces the old one.

**Decision:** No separate delete. A new doorbell replaces the old one.

**Why:** It needs no extra button action and no extra state in the wristband.

**Source:** Own design reasoning.

**How I test it:** I learn doorbell A, then doorbell B. Only B must work.

**Status:** Decided 23 Dec 2026, already what the code does (the code keeps one learned doorbell, so a new one replaces it; not tested on a board).

### B13. Power on signal
**Question:** How does the user know that the wristband is ready?

**Options:** No signal, or 1 short vibration.

**Decision:** 1 short vibration (0.3 s) when the microphone is ready.

**Why:** The user then knows that the wristband is on and the microphone is ready.

**Source:** Own design reasoning.

**How I test it:** I switch on 10 times. Each time there must be one short vibration.

**Status:** Decided 23 Dec 2026, not in the code yet.

### B14. Low battery warning
**Question:** How does the wristband warn about a low battery?

**Options:** No warning, or a vibration warning.

**Decision:** 1 long (1 s) + 1 short (0.3 s) vibration, every 10 minutes.

**Why:** The user must know that the battery is almost empty before the wristband stops. The plain XIAO ESP32-S3 cannot measure its own battery. So I need extra hardware:
- Two 10k resistors (R3, R4) from VBAT_SW to GND. The middle point goes to D8 (GPIO7, ADC).
- 4.2 V becomes 2.1 V. The extra current is about 0.21 mA.
- R3 and R4 are in the schematic and on PCB v1.2 (23 December 2026). The order is planned for 27 December. If the v1.2 order does not happen, I order v1.1 and put the resistors on with wires.
- Notes from the review of the board: the ADC needs the highest range (11 or 12 dB). Measure when the motor is off and take the average of several samples. With SW2 off and USB connected, D8 shows the charger voltage and not the battery. Check the polarity of the battery plug before I connect it.
- I measure the voltage limit later, with the real battery.

**Source:** Seeed Studio (n.d.): the wiki for the XIAO ESP32-S3.

**How I test it:** I measure the voltage at D8 with a multimeter at different battery levels. Then I check that the warning starts at the limit (test V17 in the Validation document).

**Status:** PCB v1.2 is ready, not ordered, code not written yet. The voltage limit is not chosen yet.

### B15. Short press in normal mode
**Question:** What does a short press do when there is no alarm?

**Options:** Nothing, or 1 short vibration.

**Decision:** 1 short vibration (0.3 s): "I am on and the motor works".

**Why:** The user can check the wristband at any time. The limit is that this does not prove that the microphone works.

**Source:** Own design reasoning.

**How I test it:** I press 10 times. Each time there must be one short vibration.

**Status:** Decided 23 Dec 2026, not in the code yet.

---

## 4. Still open
These values are not final. I test them.

| Value | Where | How I decide |
|---|---|---|
| Gap inside a doorbell pair (0.3 s) | B4 | Test with friends |
| Time of the 5 quick pulses for "failed" (0.2 s on, 0.2 s off) | B5 | Test with friends |
| Hold time of 3 s for learn mode | B9 | Test with friends |
| Waiting time of 30 s in learn mode | B10 | Time how long friends need |
| 1 example for the doorbell (limit 8 of 10) | B11 | Real doorbell test; if less than 8 of 10, use 3 examples |
| Total time from press to new vibration | B3 | Measure in a test |
| Voltage limit of the low battery warning | B14 | Measure with the real battery |
| Order of PCB v1.2 (with R3 and R4) | B14 | Planned for 27 December 2026 (JLCPCB, 5 boards). Not ordered yet. |
| Other products that stop the vibration by themselves | B2 | **TODO:** write the product names I compared |

---

## 5. Changes needed
Done on 23 December 2026: the Design document (version 0.4: user journey, state table, times, pin table, power part) and the Validation document (version 0.2: tests V9 to V19). PCB v1.2 is drawn and checked. These items are removed from this list.

**PCB**
- Order PCB v1.2 on 27 December 2026 (not done yet).

**Code (`code/alarm-detector/wristband.cpp`)**
- `ALARM_ON` 0.8 to 0.5 and `ALARM_OFF` 0.2 to 0.5, with a pause of 1.5 s after three pulses (B1).
- `MUTED_TIME` 60 to 10 (B3).
- `PULSE_TIME` 0.2 to 0.4 for the doorbell, a pause of 1 s and a second pair (B4).
- Signals in learn mode: 1 short, 1 long, 5 quick (B5).
- `LEARN_TIME` 15 to 30 (B10).
- New: power on vibration (B13), short press vibration (B15), low battery warning (B14).
- Low battery warning: read D8 (GPIO7) with the highest ADC range, with the motor off and the average of several samples. Choose the voltage limit with the real battery.
- After the changes, run the three test programs again. The old results are from before these decisions.

---

## 6. Sources
Bellman. (n.d.). *Smoke alarm user manual (BE1481)*. https://www.bellman.com/globalassets/6---product-support-files/product-manuals-pdf/be1481-user-manual.pdf

Bruck, D., & Thomas, I. (2007). *Alarms for people who are deaf or hard of hearing*. https://vuir.vu.edu.au/682/1/hardofhearing%26alarms.pdf

Fire Industry Association. (2024). *Guidance on installation of vibrating tactile devices*. https://www.fia.uk.com/static/61b76927-50e1-4fb4-aae7fc25edfc00fe/Guidance-on-installation-of-vibrating-tactile-devices.pdf

iPhone Life. (n.d.). *How to create your own sound recognition alarms in iOS 16*. https://www.iphonelife.com/content/how-to-create-your-own-sound-recognition-alarms-ios-16

Precision Microdrives. (n.d.). *310-103 datasheet*. https://precisionmicrodrives.com/cdn/catalog_product/89437681-576e-46e1-97cf-5ae185adeb1c/310-103-datasheet.pdf

Seeed Studio. (n.d.). *Getting started with Seeed Studio XIAO ESP32S3*. https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/

Silent Call. (n.d.). *Medallion Series Vibra-Call 3 vibrating body worn receiver*. https://www.rehabmart.com/pdfs/silent_call_medallion_series_vibra-call_3_vibrating_body_worn_receiver_(1).pdf

Smartify. (n.d.). *Household alerts*. https://github.com/KenSu2003/Smartify/blob/development/docs/Household-Alerts.md

Smedberg, J., & Ronchi, E. (2021). *Alarms for deaf and hard of hearing people*. https://content.nfpa.org/-/media/Project/Storefront/Catalog/Files/Research/Research-Foundation/Reports/Detection-and-signaling/RFAlarmsForDeafHOH.pdf

**TODO (Alperen):** check the titles of the sources above against the documents. I wrote short titles from the file names and pages.

---

## 7. Use of GenAI
GenAI tools helped me with structure, language and grammar, with first drafts and with finding sources. The decisions are mine. The software, tests, 3D case and 3D page were also made with GenAI tools; the Realisation document shows this in detail.

**TODO (Alperen):** read and correct this document, then add: I checked the content.
