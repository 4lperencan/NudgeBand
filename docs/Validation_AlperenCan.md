# Validation: NudgeBand

*Feel what you can't hear*

A wristband that vibrates when it hears a smoke alarm.

How I test that the wristband meets the requirements R1 to R7.

| | |
|---|---|
| Name | Alperen Can |
| Student number | 6024483 |
| Project | Start semester final project (Passion Challenge, individual) |
| Learning outcome | LO2: Creating professional IT products (Validation) |
| Status | Draft |

| Version | Date | What changed |
|---|---|---|
| 0.1 | 23 December 2026 | First draft: test plan (V1-V8, T1-T7, user test) and round 1 results on the computer, project name added |

> **Draft:** text marked **TODO** is still open. "Not tested yet" means the test still has to run.

## Contents
1. What is tested and what counts as pass
2. Test set-up
3. Verification (V1-V8)
4. Validation (T1-T7)
5. User test
6. Problems and improvements
7. Safety
8. Limits
9. Use of GenAI

---

## 1. What is tested and what counts as pass
Verification checks whether I built the product right: does the code work and are the answers correct. Validation checks whether I built the right product: does NudgeBand meet the requirements and can the user reach their goal.

A test passes when the measured value is inside the limit that is written in the test. For example: at least 9 of 10 alarm vibrations within 6 seconds.

---

## 2. Test set-up
Table 1 shows the set-up for the tests. I fill it in before the tests on the board start.

| Item | Value |
|---|---|
| Software version (git commit) | TODO (Alperen): write the git commit of the tested code |
| Board version | PCB v1.1 (not ordered yet) |
| Microphone | INMP441 (I2S, on 6 wires) |
| Distance | 3 m for R1 and R5 |
| Loudness at the wristband | TODO (Alperen): measured value in dB. Note it for every test, because a phone speaker is softer than a real alarm. |
| Sound source | TODO (Alperen): phone or laptop speaker |
| Loudness meter app or device | TODO (Alperen): name the app or device |
| Room | TODO (Alperen): room size and echo |

*Table 1. Test set-up.*

---

## 3. Verification (V1-V8)
Verification checks that the code and the board work as I designed them. V1, V2 and V3 already ran on the computer with sound files. V4 to V8 need the real board.

| No | Test | Instructions (steps + result) | Result |
|---|---|---|---|
| V1 | Smoke alarm sound files | Play 10 sound files through the detection code on the computer: 3 smoke alarms and 7 other sounds. A smoke alarm gives an alarm, an other sound gives none. Expected: 10 of 10 correct. | PASS. 10 of 10 correct (3 smoke alarms, 7 other sounds). Tested on the computer, 23 December 2026. I ran it in CLion. |
| V2 | `doorbell_test` | Run the doorbell test on the computer. Learn each doorbell, then play the test sounds. A doorbell is recognised, an other sound is not. Expected: all tests pass. | FAIL. 59 of 60 passed. The electronic doorbell at 10 % volume is too soft for the loudness limit. Tested on the computer, 23 December 2026. I ran it in CLion. |
| V3 | `wristband_test` | Run the wristband state test on the computer. Check the states Listening, Alarm, Muted, Learning and Doorbell. Expected: all tests pass. | PASS. 19 of 19 passed. Tested on the computer, 23 December 2026. I ran it in CLion. |
| V4 | Calculation time on the board | Run the speed test on the ESP32. Measure how long one block of 512 samples (about 23.22 ms) takes to calculate. Expected: faster than 23.22 ms per block. | Not tested yet. |
| V5 | Current and estimated battery time | Measure the current of the wristband while it listens. Calculate the battery time with the 350 mAh battery. Expected: at least 6 hours on one charge. | Not tested yet. |
| V6 | Loudness value of the microphone | Play the smoke alarm at 1, 3 and 5 m. Read the loudness value in the code. Expected: a limit that finds the alarm at 3 m and ignores background noise. | Not tested yet. |
| V7 | ERC / DRC | Run ERC and DRC in KiCad on PCB v1.1. Expected: 0 errors, 0 unconnected pads. | PASS. ERC 0 errors, DRC 0 errors, 0 unconnected pads. 22 December 2026. |
| V8 | Electrical check after soldering | Measure between power and ground for a short circuit. Check the battery polarity. Measure 3.3 V on the board. Expected: no short circuit, correct polarity, 3.3 V. | Not tested yet. |

*Table 2. Verification tests. V1, V2 and V3 ran on the computer, not on a board.*

---

## 4. Validation (T1-T7)
Validation checks that the wristband meets the requirements R1 to R7. Every requirement gets one test.

| No | Requirement | Validate (numbered steps) | Result (PASS / FAIL + reason + expected) |
|---|---|---|---|
| T1 | R1: The wristband recognises a smoke alarm (T3 pattern) and vibrates. | 1. Put the wristband on the wrist and switch it on. 2. Play the smoke alarm sound from 3 m. 3. Measure the time from the first beep to the vibration. 4. Repeat 10 times. | Not tested yet. PASS if at least 9 of 10 vibrate within 6 s. |
| T2 | R2: The wristband does not vibrate on normal sounds and movement. | 1. Talk near the wristband for 10 minutes. 2. Play music for 10 minutes. 3. Move the arm for 10 minutes. 4. Count the false vibrations in each block. | Not tested yet. PASS if at most 1 false vibration in the 30 minutes. |
| T3 | R3: The wristband works on a battery, on the wrist. | 1. Charge the battery fully. 2. Switch it on and put it on the wrist. 3. Let it listen and check every hour that it still works. | Not tested yet. PASS if it works at least 6 hours on one charge. |
| T4 | R4: The user can switch the wristband on and off. | 1. On battery power, without USB, switch it on and check that it listens within 5 s. 2. Switch it off and play the alarm sound. It must not vibrate. 3. Repeat 10 times. | Not tested yet. PASS if 10 of 10. |
| T5 | R5: The user can teach it a doorbell sound with a button. | 1. Hold the button for 3 s. One short vibration = "I am listening". 2. Play the doorbell once. Two short vibrations = "I learned it". 3. Play the doorbell 10 times from 3 m. 4. Check that it vibrates within 3 s and that the vibration is different from the alarm vibration. | Not tested yet. PASS if at least 8 of 10. |
| T6 | R6: The electronics sit on my own carrier PCB, designed in KiCad. | 1. Run ERC and DRC on the board (see V7). 2. On the soldered board, check that power, motor, button and microphone all work. | Partly done. ERC and DRC PASS (V7). The board is not soldered yet. PASS when all four parts work. |
| T7 | R7: It recognises a baby crying with TinyML. (Could) | 1. Play 10 recordings of a crying baby. 2. Count the vibrations. | Not tested yet. PASS if at least 7 of 10. |

*Table 3. Validation tests. T1 to T7 test the requirements of the Analysis and Advice document, section 3.*

T1 uses the count table below. I fill in the time for every try.

| Try | Time to vibration (s) | Vibrated (yes/no) | Pass (≤ 6 s) |
|---|---|---|---|
| 1 | Not tested yet | Not tested yet | Not tested yet |
| 2 | Not tested yet | Not tested yet | Not tested yet |
| 3 | Not tested yet | Not tested yet | Not tested yet |
| 4 | Not tested yet | Not tested yet | Not tested yet |
| 5 | Not tested yet | Not tested yet | Not tested yet |
| 6 | Not tested yet | Not tested yet | Not tested yet |
| 7 | Not tested yet | Not tested yet | Not tested yet |
| 8 | Not tested yet | Not tested yet | Not tested yet |
| 9 | Not tested yet | Not tested yet | Not tested yet |
| 10 | Not tested yet | Not tested yet | Not tested yet |

*Table 4. T1: 10 tries with the time in seconds.*

---

## 5. User test
I test the wristband with 3 to 5 people. Hearing people can test it, because the test is whether the wristband vibrates. But hearing people cannot replace a deaf user: only a deaf user can say if the vibration is strong enough and easy to feel.

The person does these tasks, one by one:
1. Put the wristband on.
2. Switch it on.
3. React to the alarm vibration.
4. Stop it with the button.
5. Learn a doorbell.

While the person works, I write down what I observe: where they get stuck, what they do without help, and how long each task takes.

After the tasks, I ask these four short questions:
1. Did the vibration warn you clearly?
2. Was it clear how to stop the vibration?
3. Was it clear how to learn a doorbell?
4. What would you change?

Before the test, every person reads and agrees to this sentence:

> I agree to take part in this test. My answers are used in the school report without my name.

I write no names in this report.

| Person | Tasks done | Where they got stuck | Questions (short answers) |
|---|---|---|---|
| 1 | Not tested yet | Not tested yet | Not tested yet |
| 2 | Not tested yet | Not tested yet | Not tested yet |
| 3 | Not tested yet | Not tested yet | Not tested yet |

*Table 5. User test results. Three people are the minimum. I add rows for up to 5 people.*

---

## 6. Problems and improvements
The table shows the problems of round 1 (the computer tests) and what was changed. New rounds are added after the tests on the board.

| Round | Problem | Change | New result |
|---|---|---|---|
| 1 | One group of beeps was missed: one beep was softer than the loudness limit of 1000. | Lower loudness limit, wider time limits, ignore tones shorter than 0.2 s. | Smoke alarm 10 of 10 sounds correct. |
| 1 | The electronic doorbell at 10 % volume is too soft for the loudness limit. | No change yet. It stays a FAIL. | Doorbell 59 of 60. |
| 1 | Speech, talking and music could be learned as a doorbell. | The sound must start suddenly, stay the same for 0.5 s and have one strong tone. | Speech 0 of 18, crowd 0 of 375, music 1 of 299 learned. |
| 1 | The doorbell loudness limit of 150 was too high for 3 m. | Lower the limit to 30. | Doorbell tests pass (59 of 60). |
| 1 | A button that was pressed before the alarm muted the alarm. | Only a press that starts during the alarm mutes. | Wristband tests pass. |
| 1 | The learned doorbell was gone after switching off. | Save it in the flash memory of the ESP32. | Wristband 19 of 19. |

*Table 6. Problems and improvements. The rows come from `notes/process-log.md`.*

---

## 7. Safety
The alarm test is loud and the wristband has a LiPo battery. I test safely:

- Wear ear protection when I play the smoke alarm.
- Warn the people in the building before the test.
- Never make smoke or fire to test the alarm. I use a sound file or a speaker.
- Stop the test when the LiPo battery gets warm.
- Charge the battery only while I watch it.
- Never short the battery, and check the polarity before I connect it.

---

## 8. Limits
- One learning check in `doorbell_test` starts the music at 5 seconds. At 0 seconds this music can still be learned as a doorbell (1 of 299 start positions).
- V4, V5, V6, V8 and T1 to T7 are not tested yet. There is no board, no microphone and no battery yet.
- The software is only tested with recorded sound files on a computer, not with the real microphone.
- The loudness and time limits were chosen with the same recordings that are used in the tests. New recordings must show that they are good.
- Only 3 of the 10 sounds are real smoke alarms, and none is from the Netherlands. Other alarms can have a different rhythm, because the European standard does not require the T3 pattern.
- Hearing testers cannot replace a deaf user.

---

## 9. Use of GenAI
GenAI tools helped me with structure, language and grammar, with first drafts and with finding sources. The decisions are mine. GenAI tools also wrote and ran most of the tests on the computer. The Realisation document shows this in detail.

TODO (Alperen): read and correct this document, then add: I checked the content.
