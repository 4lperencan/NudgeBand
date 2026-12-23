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
| 0.2 | 23 December 2026 | Test plan changed for the decisions B1 to B15 and PCB v1.2: new tests V9 to V19, changed T5, T6 and V7, results of PCB v1.2 (ERC and DRC) added. Results of the new tests stay empty. |

> **Draft:** text marked **TODO** is still open. "Not tested yet" means the test still has to run. The decisions B1 to B15 are in `docs/Decisions_AlperenCan.md` and in the Design document (version 0.4).

## Contents
1. What is tested and what counts as pass
2. Test set-up
3. Verification (V1-V19)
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
| Board version | PCB v1.2 (not ordered yet) |
| Microphone | INMP441 (I2S, on 6 wires) |
| Distance | 3 m for R1 and R5 |
| Loudness at the wristband | TODO (Alperen): measured value in dB. Note it for every test, because a phone speaker is softer than a real alarm. |
| Sound source | TODO (Alperen): phone or laptop speaker |
| Loudness meter app or device | TODO (Alperen): name the app or device |
| Room | TODO (Alperen): room size and echo |

*Table 1. Test set-up.*

---

## 3. Verification (V1-V19)
Verification checks that the code and the board work as I designed them. V1, V2 and V3 already ran on the computer with sound files. V4 to V19 need the real board, except V7 (KiCad).

**Important:** the results of V1, V2 and V3 were made with the old times and signals in the code: alarm 0.8 s on and 0.2 s off, mute time 60 s, learn time 15 s, and 1, 2 and 3 short pulses in learn mode. The decisions B1 to B15 change these values, but they are not in the code yet. After the code changes, V3 must run again, and the old results do not count for the new values. V1 and V2 test the detection of the sound, not the vibration, but I run them again after the changes too.

| No | Test | Instructions (steps + result) | Result |
|---|---|---|---|
| V1 | Smoke alarm sound files | Play 10 sound files through the detection code on the computer: 3 smoke alarms and 7 other sounds. A smoke alarm gives an alarm, an other sound gives none. Expected: 10 of 10 correct. | PASS. 10 of 10 correct (3 smoke alarms, 7 other sounds). Tested on the computer, 23 December 2026. I ran it in CLion. |
| V2 | `doorbell_test` | Run the doorbell test on the computer. Learn each doorbell, then play the test sounds. A doorbell is recognised, an other sound is not. Expected: all tests pass. | FAIL. 59 of 60 passed. The electronic doorbell at 10 % volume is too soft for the loudness limit. Tested on the computer, 23 December 2026. I ran it in CLion. |
| V3 | `wristband_test` | Run the wristband state test on the computer. Check the states Listening, Alarm, Muted, Learning and Doorbell. Expected: all tests pass. | PASS. 19 of 19 passed. Tested on the computer, 23 December 2026. I ran it in CLion. |
| V4 | Calculation time on the board | Run the speed test on the ESP32. Measure how long one block of 512 samples (about 23.22 ms) takes to calculate. Expected: faster than 23.22 ms per block. | Not tested yet. |
| V5 | Current and estimated battery time | Measure the current of the wristband while it listens. Calculate the battery time with the 350 mAh battery. Expected: at least 6 hours on one charge. | Not tested yet. |
| V6 | Loudness value of the microphone | Play the smoke alarm at 1, 3 and 5 m. Read the loudness value in the code. Expected: a limit that finds the alarm at 3 m and ignores background noise. | Not tested yet. |
| V7 | ERC / DRC | Run ERC and DRC in KiCad on the PCB. Expected: 0 errors, 0 unconnected pads. | PASS for v1.1: ERC 0 errors, DRC 0 errors, 0 unconnected pads (22 December 2026). PASS for v1.2: ERC 0 errors and 0 warnings. DRC 0 errors, 0 unconnected pads and 36 warnings, all about text on the silkscreen (23 December 2026). The 12 Gerber files match the board. A review against the JLCPCB limits found no problem. I ran ERC and DRC in KiCad, and a GenAI tool ran them again on the final files. |
| V8 | Electrical check after soldering | Measure between power and ground for a short circuit. Check the battery polarity. Measure 3.3 V on the board. Expected: no short circuit, correct polarity, 3.3 V. | Not tested yet. |
| V9 | Smoke alarm rhythm (B1, B7) | 1. Play the smoke alarm sound. 2. Record the motor with the slow-motion camera of the phone, or log the motor pin with times. 3. Write down the on and off times of 5 groups. 4. Check that the motor is only on or off. Expected: 3 pulses of 0.5 s on with 0.5 s off between, then 1.5 s off. Each time within 0.1 s. | Not tested yet. |
| V10 | Alarm goes on until the button is pressed (B2) | 1. Play the smoke alarm sound for 5 minutes without pressing the button. 2. Count the vibrations. 3. Measure the current while it vibrates (see V5). Expected: the vibration does not stop for 5 minutes. | Not tested yet. |
| V11 | Mute time (B3) | 1. Keep the smoke alarm sound on. 2. Press the button during the alarm. 3. Measure the time from the press to the new vibration, 5 times. Expected: no vibration in the first 10 s after the press, and a new vibration after that. I write down the total time of each try. | Not tested yet. |
| V12 | Doorbell vibration (B4) | 1. Learn a doorbell (see V13). 2. Play the doorbell. 3. Record the motor and write down the times. 4. Repeat 10 times. 5. Check in a blind test that friends can tell the doorbell from the smoke alarm. Expected: 2 x 0.4 s, 1 s pause, 2 x 0.4 s, and at least 9 of 10 right answers in the blind test. The gap inside a pair (0.3 s) is written down. | Not tested yet. |
| V13 | Signals and times in learn mode (B5, B9, B10) | 1. Hold the button for 3 s. Check that there is 1 short vibration (0.3 s). 2. Play the doorbell. Check that there is 1 long vibration (1 s). 3. Start learn mode again and play nothing. Measure the time from the start to the failed signal. 4. Check that the failed signal is 5 quick pulses and differs from the doorbell. 5. Start learn mode and play the smoke alarm sound. Check that the smoke alarm vibration starts. Expected: 1 short, 1 long, 5 quick, and the failed signal after 30 s (within 1 s). | Not tested yet. |
| V14 | Doorbell examples and replacing the doorbell (B11, B12) | 1. Learn the real doorbell once. 2. Ring it 10 times and count the vibrations. 3. Learn doorbell A, then doorbell B. Play A and then B. Expected: at least 8 of 10 vibrations. After learning B, only B works. If it is less than 8 of 10, the decision B11 changes to 3 examples. | Not tested yet. |
| V15 | Power on signal (B13) | 1. Switch the wristband on with SW2. 2. Count the vibrations and note when the microphone is ready. 3. Repeat 10 times. Expected: 10 of 10 times 1 short vibration when the microphone is ready. | Not tested yet. |
| V16 | Short press in normal mode (B15) | 1. In normal mode, without an alarm, press the button briefly. 2. Repeat 10 times. 3. During an alarm, press once and check that this still mutes the alarm. Expected: 10 of 10 times 1 short vibration (0.3 s) without an alarm. | Not tested yet. |
| V17 | Battery measurement and low battery warning (B14) | 1. Check the polarity of the battery plug, then connect the battery. 2. With SW2 on and the motor off, measure the battery voltage and the voltage at D8 with a multimeter. D8 must be about half of the battery voltage. 3. Read the ADC value in the code (highest range, average of several samples). Compare it with the multimeter at 3 or more battery levels. 4. Do the same while the motor runs, and write down the difference. 5. With SW2 off and USB connected, write down what D8 shows (the charger voltage, not the battery). 6. Let the voltage go down to the limit. Check that the warning (1 long + 1 short) starts at the limit and repeats every 10 minutes. Expected: the ADC value matches the multimeter, and the warning starts at the chosen limit. The limit is not chosen yet: TODO (Alperen) choose it with the real battery. | Not tested yet. |
| V18 | The smoke alarm wins over the doorbell (B8) | 1. Learn a doorbell. 2. Play the doorbell and the smoke alarm sound at the same time. 3. Play the doorbell first and the smoke alarm after 2 s. Expected: the wristband gives the smoke alarm pattern, not the doorbell pattern. | Not tested yet. |
| V19 | No promise to wake (B6) | 1. Read the documents, the user journey and the product text. 2. Search for words like "wake" and "sleep". Expected: no text promises that the wristband wakes a sleeping person. It is not tested on sleeping people. | Not tested yet. The Design document (0.4) and the Analysis and Advice document are changed. The other texts still have to be checked. |

*Table 2. Verification tests. V1, V2 and V3 ran on the computer, not on a board, and with the old times (see above). The expected values of V9 to V19 come from the decisions B1 to B15. The limits of 0.1 s and 1 s were proposed by a GenAI tool, and I agreed with them.*

---

## 4. Validation (T1-T7)
Validation checks that the wristband meets the requirements R1 to R7. Every requirement gets one test. The requirements and their numbers did not change. The steps of T5 follow the new signals of the decisions B5 and B10.

| No | Requirement | Validate (numbered steps) | Result (PASS / FAIL + reason + expected) |
|---|---|---|---|
| T1 | R1: The wristband recognises a smoke alarm (T3 pattern) and vibrates. | 1. Put the wristband on the wrist and switch it on. 2. Play the smoke alarm sound from 3 m. 3. Measure the time from the first beep to the vibration. 4. Repeat 10 times. | Not tested yet. PASS if at least 9 of 10 vibrate within 6 s. |
| T2 | R2: The wristband does not vibrate on normal sounds and movement. | 1. Talk near the wristband for 10 minutes. 2. Play music for 10 minutes. 3. Move the arm for 10 minutes. 4. Count the false vibrations in each block. | Not tested yet. PASS if at most 1 false vibration in the 30 minutes. (A low battery warning is not a false vibration, but I write it down.) |
| T3 | R3: The wristband works on a battery, on the wrist. | 1. Charge the battery fully. 2. Switch it on and put it on the wrist. 3. Let it listen and check every hour that it still works. | Not tested yet. PASS if it works at least 6 hours on one charge. |
| T4 | R4: The user can switch the wristband on and off. | 1. On battery power, without USB, switch it on and check that it listens within 5 s. 2. Switch it off and play the alarm sound. It must not vibrate. 3. Repeat 10 times. | Not tested yet. PASS if 10 of 10. |
| T5 | R5: The user can teach it a doorbell sound with a button. | 1. Hold the button for 3 s. One short vibration = "I am listening". 2. Play the doorbell once. One long vibration = "I learned it". 3. Play the doorbell 10 times from 3 m. 4. Check that it vibrates within 3 s and that the vibration is different from the alarm vibration. The signals and times are also checked in V12 to V14. | Not tested yet. PASS if at least 8 of 10. |
| T6 | R6: The electronics sit on my own carrier PCB, designed in KiCad. | 1. Run ERC and DRC on the board (see V7). 2. On the soldered board, check that power, motor, button and microphone all work. | Partly done. ERC and DRC PASS for v1.2 (V7). The board is not soldered yet. PASS when all four parts work. |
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
6. Feel the smoke alarm vibration and the doorbell vibration with the eyes closed, in random order, and say which is which (decision B4). The person also says what the signals in learn mode mean, without my help (decision B5).

While the person works, I write down what I observe: where they get stuck, what they do without help, and how long each task takes.

After the tasks, I ask these four short questions:
1. Did the vibration warn you clearly?
2. Was it clear how to stop the vibration?
3. Was it clear how to learn a doorbell?
4. What would you change?

Before the test, every person reads and agrees to this sentence:

> I agree to take part in this test. My answers are used in the school report without my name.

I write no names in this report.

| Person | Tasks done | Where they got stuck | Right answers (alarm or doorbell) | Questions (short answers) |
|---|---|---|---|---|
| 1 | Not tested yet | Not tested yet | Not tested yet | Not tested yet |
| 2 | Not tested yet | Not tested yet | Not tested yet | Not tested yet |
| 3 | Not tested yet | Not tested yet | Not tested yet | Not tested yet |

*Table 5. User test results. Three people are the minimum. I add rows for up to 5 people.*

---

## 6. Problems and improvements
The table shows the problems of round 1 (the computer tests) and what was changed. New rounds are added after the tests on the board. The round 1 results were made with the old times in the code (see section 3). Round 2 is empty: no test with the new values has run yet.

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
- V4, V5, V6, V8 to V19 and T1 to T7 are not tested yet. There is no board, no microphone and no battery yet.
- The results of V1, V2 and V3 are from before the decisions B1 to B15. The code has the old values.
- The vibration times (V9 to V13) are measured with a phone camera or a log. The motor needs about 40 ms to start and about 115 ms to stop, so short pauses are hard to measure exactly.
- The wristband is not tested on sleeping people. NudgeBand does not promise to wake a sleeping person (B6).
- The software is only tested with recorded sound files on a computer, not with the real microphone.
- The loudness and time limits were chosen with the same recordings that are used in the tests. New recordings must show that they are good.
- Only 3 of the 10 sounds are real smoke alarms, and none is from the Netherlands. Other alarms can have a different rhythm, because the European standard does not require the T3 pattern.
- Hearing testers cannot replace a deaf user.

---

## 9. Use of GenAI
GenAI tools helped me with structure, language and grammar, with first drafts and with finding sources. The decisions are mine. GenAI tools also wrote and ran most of the tests on the computer. The Realisation document shows this in detail.

TODO (Alperen): read and correct this document, then add: I checked the content.
