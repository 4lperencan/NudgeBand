# Realisation: NudgeBand

*Feel what you can't hear*

A wristband that vibrates when it hears a smoke alarm.

What is built so far, how it was built, and who or what made each part.

| | |
|---|---|
| Name | Alperen Can |
| Student number | 6024483 |
| Project | Start semester final project (Passion Challenge, individual) |
| Learning outcome | LO2: Creating professional IT products (Realisation) |
| Status | Draft |

| Version | Date | What changed |
|---|---|---|
| 0.1 | 23 December 2026 | First draft: status, steps, tools, GenAI use with origin table, comparison with the design, GenAI statement at the start of section 4, project name added |
| 0.2 | 23 December 2026 | PCB v1.2 (battery measurement) added to status, steps, origin table and comparison with the design. Decisions B1 to B15 added to the comparison. |

> **Draft:** text marked **TODO** is still open.

## Contents
1. What is built so far
2. Steps so far
3. Tools
4. Use of GenAI
5. Does the realisation follow the design?
6. Open points

---

## 1. What is built so far
NudgeBand does not run on a real board yet. The software is tested on my laptop with sound files. The PCB and the case are designed, but not made.

| Part | Status on 23 December 2026 |
|---|---|
| Smoke alarm detection | Works on the computer: 10 of 10 test sounds correct |
| Doorbell learning | Works on the computer: 59 of 60 tests passed |
| Wristband states (alarm, mute, learn) | Works on the computer: 19 of 19 tests passed |
| Firmware for the ESP32 | Compiles for the ESP32 board and the XIAO. Not tested on a board. |
| PCB v1.2 | Designed and checked in KiCad (R3 and R4 for the battery measurement). Not ordered yet. Order planned for 27 December 2026. |
| Decisions B1 to B15 | Written in `docs/Decisions_AlperenCan.md` and in the Design document. Not in the code yet. |
| Case | 3D concept with print files. Some sizes are estimates. Not printed. |
| 3D web page | Works in the browser. It is a demo, not the real software. |

*Table 1. Status of the parts.*

![3D concept of the wristband](../media/2026-12-23_wristband-3d-outside.png)

*Figure 1. 3D concept of the wristband. This is a screenshot of the 3D web page, not a photo.*

The code is in `code`, the case in `case`, the web page in `web` and the PCB in `pcb`. The file `README.md` explains how to run the tests.

---

## 2. Steps so far
The details are in `notes/process-log.md`. GenAI means generative artificial intelligence: tools that make text, code or models from a prompt. "GenAI tool" in the last column means that the tool ran the test, not me. ERC and DRC are the checks of KiCad for the schematic and the board.

| Date | Step | Result of the test | Who ran the test |
|---|---|---|---|
| 15 December | PCB v1.0 drawn in KiCad | ERC 0 errors, DRC 0 errors, 0 unconnected pads | GenAI tool, on my saved file |
| 22 December | PCB v1.1: capacitor C1 added | ERC 0 errors, DRC 0 errors, 0 unconnected pads | GenAI tool |
| 22 December | Step 1: read a WAV file | 22050 Hz, 712000 samples, 32.29 s, highest value 8261. All as expected. | Me |
| 22 December | Step 2: find loud blocks | 24 beeps in the alarm sound. Problem: speech gives 16 false beeps. | Me (alarm), GenAI tool (speech) |
| 22 December | Step 3: tone check | Alarm sound 24 beeps, speech 0 beeps | Me (alarm), GenAI tool (speech) |
| 22 December | Step 4: T3 pattern check | Alarm sound 7 alarms, speech 0 alarms | Me (speech), GenAI tool (alarm) |
| 22 December | Step 5: eight more sounds | 7 correct. In `alarm-room`, 1 of 4 beep groups was missed. | GenAI tool |
| 23 December | New loudness and time limits | 10 of 10 sounds correct | GenAI tool |
| 23 December | First 3D case and 3D web page | The corners of the PCB did not fit. This was changed. | GenAI tool |
| 23 December | Detection in its own files, with the Goertzel method | 10 of 10 sounds correct. Compiles for both boards. | Me (sounds), GenAI tool (compiling) |
| 23 December | FFT instead of Goertzel | 10 of 10 sounds correct, same alarm times | GenAI tool |
| 23 December | Doorbell learning, first version | The three doorbells are recognised. Problem: speech, people talking and music can be learned too. | GenAI tool |
| 23 December | Wristband states and firmware | First 8 tests passed. A code review still found five mistakes (section 4.3). | GenAI tool |
| 23 December | Mistakes fixed, harder tests added | Smoke alarm 10 of 10, wristband 15 of 15, doorbell 59 of 60 | GenAI tool |
| 23 December | Case improved | Parts do not overlap in the 3D check | GenAI tool |
| 23 December | Learned doorbell saved in flash memory | Wristband 19 of 19. The saving is not tested on a board. | GenAI tool |
| 23 December | Decisions B1 to B15 about vibration, button and battery warning | Written in the Decisions document. The code is not changed yet. | Me (decisions), GenAI tool (examples and options) |
| 23 December | All three test programs run again in CLion, final version | Smoke alarm 10 of 10, wristband 19 of 19, doorbell 59 of 60. These results are from before the decisions B1 to B15. | Me |
| 23 December | PCB v1.2: R3 and R4 added for the battery measurement (BAT_SENSE to D8) | ERC 0 errors and 0 warnings. DRC 0 errors, 0 unconnected pads and 36 warnings, all about silkscreen text. The 12 Gerber files match the board. A review against the JLCPCB limits found no problem. | Me (ERC and DRC in KiCad), GenAI tool (ERC and DRC again on the final files, review and Gerber check) |

*Table 2. Steps and test results.*

The failed doorbell test is the electronic doorbell at 10 % volume. It is too soft for the loudness limit. This test stays in the list as a FAIL.

The limits were chosen with the same recordings that are used in the tests. New recordings must show that they are good.

**PCB: who did what**
- For v1.2, I drew the schematic change, placed R3 and R4 and drew the tracks in KiCad myself. The reason is the low battery warning (decision B14): the plain XIAO cannot measure its own battery, so R3 and R4 make a voltage divider to D8.
- A GenAI tool proposed the circuit, the position and the route. It also corrected the label positions, the version text and the dates, exported the Gerber files and did the review.
- The review gave notes for the build: an M2 screw with a head of at most 4 mm and no metal washer at H1, the highest ADC range, measuring when the motor is off, and a check of the battery plug polarity. The notes are in the Design document (section 4.3 and 4.4).
- I placed the parts and drew the tracks in KiCad, with a route map as a guide. The board is based on the template esphome-xiao-base by 0rax.
- For v1.1, I added C1 and placed it on the board. I used the wrong power symbol (`+3V3`, not `+3.3V`), so I could not draw the track.
- I asked a GenAI tool to check and correct this. The tool changed the symbol and the footprint name, drew the track from J1 to C1, filled the GND zone again, moved the text of C1 and made the new Gerber files.
- I drew all tracks of v1.0 in KiCad myself: 6 on the top layer, 5 on the bottom layer and the motor track on both layers. A GenAI tool (Claude) made the route map and checked my saved file with DRC after each step.
- A GenAI tool (Claude) reviewed v1.0 with a checklist and made the six corrections in `notes/process-log.md`, because I asked for it.

---

## 3. Tools

| Tool | Version | What for |
|---|---|---|
| CLion | 2026.3.0.1 | Open the project, compile and run the C++ tests |
| Apple clang | 21.0.0 | C++ compiler |
| PlatformIO | 6.2.0 (platform espressif32 8.0.0) | Compile the firmware for the ESP32 and the XIAO |
| KiCad | 10.0.9 | Schematic, PCB, ERC, DRC and Gerber files |
| OpenSCAD | 2026.10.11 | 3D model of the case and the STL files |
| three.js and esbuild | 0.170 and 0.24 | Show the 3D model in the browser, make one HTML file |
| ffmpeg | 9.0.2 | Convert the test sounds to mono, 16 bit, 22050 Hz |
| Git and GitHub Desktop | 2.55.0 and 4.0.0 | Save and publish the project |
| Claude (Opus 5.6, Sonnet 5.6) | See section 4 | Code, tests, code review, case and web page |
| DeepSeek (V4 Pro, Flash) | See section 4 | Code, tests, code review, search for test sounds |
| Gemini 4 (in Antigravity) | See section 4 | Fix code, add tests, check pictures of the case |

*Table 3. Tools. The versions are the ones on my laptop on 23 December 2026.*

---

## 4. Use of GenAI
GenAI tools helped me with structure, language and grammar, with first drafts and with finding sources. The decisions are mine. TODO (Alperen): read and correct this document, then add: I checked the content.

This section is about the software, the tests, the 3D case, the 3D web page and the PCB v1.2 change.

Most of this work was generated by GenAI tools from my requests. I ran the first steps, downloaded the test sounds and made decisions. The facts in the tables come from my saved chat of 22 and 23 December 2026.

### 4.1 Origin table

| File or group | Who made it | What I did | How it was tested | Do I understand it? |
|---|---|---|---|---|
| First small WAV program (22 December, now replaced) | Both | I ran the example code. I filled in the second part myself, with mistakes. The tool showed me the mistakes. | I ran it: 22050 and 1424000, as expected | TODO (Alperen) |
| `sound.cpp`, steps 1 to 4 (22 December, now replaced) | GenAI (Claude) | I asked for the complete code. I pasted it step by step and ran it in CLion. | I ran each step. The tool also ran it with the other sound. | TODO (Alperen) |
| `wav.h`, `wav.cpp` (the WAV code from step 1) | GenAI (Claude) | I ran the first version of this code | Used in all three test programs | TODO (Alperen) |
| `detector.h`, `detector.cpp` (smoke alarm) | GenAI (Claude, changes by DeepSeek and Gemini) | I asked to continue without the board. I ran the 10 sounds with the Goertzel version. | 10 of 10 sounds correct | TODO (Alperen) |
| `fft.h`, `fft.cpp` | GenAI (Claude) | I asked for a comparison and chose FFT | 10 of 10 sounds correct, same alarm times as before | TODO (Alperen) |
| `doorbell.h`, `doorbell.cpp` | GenAI (Claude, changes by Gemini and DeepSeek) | I downloaded three doorbell sounds | `doorbell_test`: 59 of 60 | TODO (Alperen) |
| `wristband.h`, `wristband.cpp` (states) | GenAI (DeepSeek, fixes by Gemini) | I decided how the button and the vibration work, from options of the tool (Design, section 5.2) | `wristband_test`: 19 of 19 | TODO (Alperen) |
| Current `sound.cpp`, `doorbell_test.cpp`, `wristband_test.cpp` (tests) | GenAI (Claude, DeepSeek, Gemini) | I ran all three in CLion on 23 December: `sound.cpp` 10 of 10, `doorbell_test` 59 of 60, `wristband_test` 19 of 19. | They are the tests | TODO (Alperen) |
| `code/firmware` (firmware and speed test) | GenAI (Claude, DeepSeek) | The XIAO pins come from my PCB. TODO (Alperen): confirm if I did more | Compiles for both boards. Not tested on a board. | TODO (Alperen) |
| `CMakeLists.txt`, `platformio.ini` | GenAI for the test and board settings. TODO (Alperen): confirm who made the first `CMakeLists.txt` | I opened and ran the project in CLion | The programs compile | TODO (Alperen) |
| Test sounds in `samples` | Recordings by other people (sources in `notes/research-test-sounds.md`). `speech.wav` is the computer voice of the Mac, made by the GenAI tool. | I downloaded the sounds. A GenAI tool made the list for the smoke alarm tests. I picked the three doorbells. | Converted and checked by the tool | TODO (Alperen) |
| `case/wristband_case.scad`, `case/stl` | GenAI (Claude) | I asked for a 3D model that shows what comes out of the 3D printer. I chose the watch strap. | Overlap check in OpenSCAD, picture check by Gemini. Not printed. | TODO (Alperen) |
| `web/wristband-3d.html`, `web/src` | GenAI (Claude). The board model in it comes from my KiCad file. | I asked for it | The tool tested the buttons and the four views in the browser | TODO (Alperen) |
| PCB v1.2: R3, R4 and the BAT_SENSE track (`pcb/wristkiCad`, `pcb/release-v1.2`, `pcb/gerber`) | Both | I drew the schematic change, placed R3 and R4 and drew the tracks in KiCad. The GenAI tool proposed the circuit, the position and the route, corrected label positions, the version text and the dates, exported the Gerber files and did the review. | ERC, DRC, Gerber check and a review against the JLCPCB limits. Not tested on a real board. | TODO (Alperen) |

*Table 4. Origin of the files. If no folder is named, the file is in `code/alarm-detector`.*

### 4.2 Prompts
TODO (Alperen): add a selection of real prompts, with what came back and what I changed. My chats are saved.

### 4.3 Mistakes found in the generated work

| Mistake | Who found it | Solution |
|---|---|---|
| One group of beeps was missed, because one beep was softer than the limit of 1000. | Claude, in the test with a new recording | Lower loudness limit, wider time limits, short echoes ignored |
| The loudness limit of 1000 is too high for the real microphone. | Claude, with the datasheet that I sent | Limit is now 100. It must be measured with the real microphone. |
| The reason for Goertzel ("fewer calculations") was wrong. | Claude, after I asked for the comparison | FFT is used now |
| Speech, people talking and music could be learned as a doorbell. | DeepSeek, in a code review | The sound must start suddenly, stay the same for 0.5 s and have a strong tone |
| The doorbell limit of 150 was too high for 3 metres. | DeepSeek, in the same review | Limit is now 30 |
| Muting made a large temporary object on the small stack. The ESP32 could crash. | Claude, in a code review | Reset function without a new object |
| Releasing a button that was pressed before the alarm muted the alarm. | Claude, in the same review | Only a press that starts during the alarm mutes |
| Learning could go on without end with a constant 3 kHz tone. | Claude, in the same review | It always stops after 15 s |
| The rest of the same ring counted as a new ring. | Claude, in the same review | Doorbells are ignored for 3 s after learning |
| A failed learning deleted the old doorbell. | DeepSeek, in its own report, and Claude | The old one stays until a new one is learned |
| The learned doorbell was gone after switching off. | Claude, while reading the code | It is saved in flash memory |
| The speed test settings could compile the wrong program. | Claude, while checking the files | Settings changed and checked |
| The corners of the PCB did not fit in the case. | Claude, in the overlap check | Inside corners changed |
| The LEARN button and the switch stuck out, and the USB-C opening was narrow. | Gemini, in the picture check | Button 0.7 mm below the surface, switch does not stick out, wider opening |
| The switch cap did not touch the real switch. | Claude, while improving the case | The cap now reaches the switch |

*Table 5. Mistakes in generated work.*

My chat does not show a mistake in this table that I found myself. TODO (Alperen): confirm.

### 4.4 What I write myself from now on (planned)
I write the code for the first tests on the board myself, in small steps. After each step I test it. I use GenAI for explanations, hints and checking, not for complete solutions.

| Step | What I write | How I test it | Status |
|---|---|---|---|
| 1 | LED on and off | I look at the LED | Planned |
| 2 | Read the button | Text in the serial monitor | Planned |
| 3 | Switch the motor | I feel the vibration | Planned, when the parts are here |
| 4 | Print the values of the microphone | Values change when I make a sound | Planned, when the microphone is here |
| 5 | Measure the loudness limits | I measure the alarm sound at 3 metres and write down the values | Planned |

*Table 6. My own steps on the board.*

---

## 5. Does the realisation follow the design?
The design is in `docs/Design_AlperenCan.md` (version 0.4). Some limits in the design were changed after the tests on the computer. On 23 December the design also got the decisions B1 to B15 and PCB v1.2. The code did not follow yet: the values of these decisions are not in the code.

| Design element | Realised | Difference |
|---|---|---|
| Microphone over I2S (4.2) | In the firmware, compiles | Not tested on a board |
| Pin table (4.2) | The XIAO pins in the firmware are the same as in the design, except D8 | D8 (GPIO7, battery measurement) is in the design and on PCB v1.2, but the firmware does not read it. The firmware also has a second set of pins, for tests with a normal ESP32 board. |
| FFT and tone check (5.1) | Yes | The design says "one strong, narrow tone". The code checks if more than half of the sound is between 2.9 and 3.5 kHz. It does not check if the tone is narrow. |
| T3 pattern check (5.1) | Yes, with the limits of Table 7 in the design | No difference |
| States and button (5.2) | Yes, on the computer | "Off" is not in the code, because the switch SW2 does this. In the state Doorbell, the code can also go to Alarm. This is not in the design table. The mute time is 60 s in the code and 10 s in the design (B3). The learn time is 15 s in the code and 30 s in the design (B10). |
| Vibration patterns (5.2, Table 8b) | Partly, on the computer. The code has the old times: alarm 0.8 s on and 0.2 s off, doorbell 2 x 0.2 s once, 1, 2 and 3 short pulses in learn mode. | The design has the decided values (B1, B4, B5). Not in the code yet. Also new in the design and not in the code: power on signal (B13), short press (B15) and low battery warning (B14). The motor is not tested. |
| Doorbell learning (5.3) | Yes, with the values of Table 9 in the design | The code also has a limit for the background: it must be softer than 80. This is not in the design. |
| Saving the doorbell (5.3) | In the firmware, compiles | Not tested on a board |
| Crying baby (5.4) | No | Planned only after R1 to R4 work |
| Battery and power (4.3) | No | Battery not ordered, current not measured. The battery measurement (R3, R4, D8) is on PCB v1.2, not tested and not in the code. |
| PCB v1.2 (4.4) | Designed, ERC and DRC done, Gerber files ready | Not ordered. The bought slide switch is a different model than SW2. The height of the vertical resistors in the case is not checked. |
| Case (6) | 3D model and print files | Not printed. Some sizes are estimates. |
| 3D web page | Yes | In the demo, mute takes 10 seconds. This is the decided value (B3). The code on the computer still has 60 seconds. |

*Table 7. Design and realisation.*

---

## 6. Open points

**Building**
- TODO: do the five steps of section 4.4 on the ESP32 board.
- TODO: run the speed test on the ESP32. One block of sound takes 23.22 ms, so the calculation must be faster.
- TODO: check the size and the pin names of the microphone module.
- TODO: order PCB v1.2 (planned 27 December), and the XIAO and the battery (planned 2 to 3 January).
- TODO: change the code to the decisions B1 to B15, in small steps, and run the tests again. The old results in Validation are from before these changes.
- TODO: solder the board and measure the current.
- TODO: measure the real parts, change the case and print it.
- TODO: test with a real smoke alarm and a real doorbell.

**Photos and evidence**
- TODO: photo of the parts and of the breadboard with the microphone.
- TODO: photos of the empty PCB, the soldering and the finished board.
- TODO: photos of the printed case and the finished wristband.
- TODO: screenshot of the tests in CLion and of the serial monitor.
- TODO: video of the wristband with an alarm sound.

**For me to check in this document**
- TODO (Alperen): fill in the last column of Table 4 in my own words.
- TODO (Alperen): answer the points marked "confirm".
