# Process log: Start semester final project

Working notes for my portfolio (LO1, LO2, LO3). I add a short entry after every step. Later I use these notes for the Analysis/Advice document and my reflections.

Project: solo final project, start semester (block 4, weeks 15-18).
Hand-in: Friday 22 January 2027, 16:00 (week 18).

---

## 13 December 2026 (week 15): Orientation on a project idea

**Phase:** Analyse (research)

**What I did**
- I checked the semester structure (the "Structure of the semester" slide). Week 18 is the portfolio hand-in. Week 19 is the assessors' meeting.
- I checked the dates on the Fontys holiday calendar. Christmas break: 21 Dec 2026 to 3 Jan 2027. Semester 2 starts on 15 Feb 2027. I confirmed the hand-in date (22 Jan 2027).
- I listed my situation: I do the project alone. I have no hardware of my own. Until now I borrowed everything from school.
- I looked at project ideas for embedded systems. The first ideas (parking sensor, weather station, plant monitor, reaction game) were too simple for me. I want a project that solves a real problem.
- From a second list I liked two ideas:
  - Idea 5: a tremor meter for people with Parkinson's disease.
  - Idea 6: a sound alert wristband for deaf and hard of hearing people.
- I compared idea 5 and 6 with criteria (see table below).
- I am leaning to idea 6. A microphone is cheap, so I can buy one. Not final yet.

**Comparison (first version)**
The scores below are a first draft. I still have to set my own weights and scores.

| Criterion | Idea 5: Tremor meter | Idea 6: Sound wristband |
|---|---|---|
| Hard embedded learning | 4 | 5 |
| Parts easy to get | 5 | 3 |
| Easy to test | 5 | 4 |
| Risk (done in 3 weeks?) | 5 | 3 |
| Innovation / impact | 4 | 5 |
| Access to real users | 3 | 3 |

**Open questions** (researched in `research-hardware-wristband.md`)
1. Do I need to solder the microphone?
2. How can all parts fit in a wristband?
3. Which products already exist?

**Research methods used**
- Library: available product analysis (existing alert systems for deaf people).
- Library: literature study (datasheets, maker guides, patents about smoke alarm detection).
- Workshop: brainstorm (project ideas) and multi-criteria decision making (idea 5 vs idea 6).

**Design choice (same day)**
- I chose **design A: all in one wristband**. It is the most logical for a user: one device on the wrist.
- New question from me: the microphone on the wrist also hears clothes and movement. How do I filter this? Do I need Machine Learning, and then do I need Python?
- What I learned (to check in the sources): a smoke alarm is a narrow, steady tone (about 3-4 kHz) in a fixed rhythm. Clothing noise is short and spread over many frequencies. So I can separate them with signal processing in C/C++ on the ESP32 (filter, FFT, tone check, pattern check). Machine Learning is only needed for complex sounds like a baby crying. With TinyML, training happens on a computer (Python or Edge Impulse), but the model runs on the ESP32 in C++.

**Scope decision (same day)**
I accepted this first MoSCoW split:
- **Must:** recognise a smoke alarm with signal processing on the ESP32 (no Machine Learning).
- **Should:** recognise my own doorbell. A "learn" button: the user rings the doorbell once and the wristband stores its frequencies.
- **Could:** recognise a baby crying with TinyML, only if time is left.
- Reason: I can finish this in 3 weeks, and the focus stays on embedded C/C++, not on AI.

**Wristband build research (same day)**
- My question: how do I fit everything in a wristband? Which parts, where do I get the strap, how do I hold the parts inside?
- Research done with web search, notes in `research-wristband-build.md`. Methods: Library: literature study (datasheets, application notes from Espressif and Infineon) and available product analysis (DIY watch projects).
- Main points: XIAO ESP32-S3 Sense + 200 mAh LiPo + coin vibration motor + button fit in a case of about 35 x 26 x 20 mm (estimate). Battery life is a risk: about 3 to 4 hours when always listening (rough calculation, must be measured). Camera must stay unplugged. Case: 3D printed with a standard 20 mm strap or velcro. Microphone needs a hole above it with a soft ring.

**Parts (same day)**
- The school does not have the XIAO ESP32-S3 Sense. I will buy it. Shops in the Netherlands: Kiwi Electronics, Tinytronics, OpenELAB (about € 14 to € 18).
- A friend will help me with soldering.

- Problem: all three shops were out of stock when I checked. I looked for other shops and for alternatives (see `research-wristband-build.md`).

**Own PCB? (same day)**
- My idea: design my own board and order it at PCBWay. I asked why a first board often does not work, and how hard design is.
- Research on what others already built. Notes: `research-pcb-existing-designs.md`.
- Main findings: others needed several board versions (TinyWATCH S3: 3 prototypes). A very similar open project exists (VibHearing), but without published test results. A simple XIAO carrier board is realistic; a full ESP32-S3 board is risky in 3 weeks.
- Decision: open.
- Question: can I design on the template and get it right in one try? Finding (to check): a simple carrier board has a good chance, but no guarantee. The template shows only renders, not a tested board. Plan: make mistakes survivable (sockets, test pads, paper print, DRC, teacher review) and keep the wire version as backup.

**Learning KiCad (same day)**
- To make the carrier board I need to learn KiCad. KiCad 10.0.9 is already installed on my laptop. The template is made in KiCad 9; KiCad 10 can open it (after saving, KiCad 9 cannot open it any more).
- Plan: a small practice board first (LED + resistor + button), then the carrier board on the template.
- Deadline for the board design: about 20 December. If it is not ready, the PCB stays a schematic in the design document.

**Template downloaded (same day)**
- The template is in `pcb/template-esphome-xiao-base` (git clone with the `kicad-lkbd` library as submodule).
- The XIAO footprint in the template is called `MCU_XIAO-RP2040`. All XIAO boards have the same size and pin positions, so it also fits the XIAO ESP32-S3. To check with the real board.
- The ready Gerber zip in `output/` was not downloaded (it needs Git LFS). I do not need it, because I make my own Gerbers.
- Cost: first estimate in `research-pcb-existing-designs.md`. Real prices come from the order screen.
- **Decision: I design the carrier PCB myself and I order it.** It is the part of the project I want to learn most (hard embedded, hardware design).
- Decision: everything I can borrow, I borrow from ISSD at school. I only buy what ISSD does not have. Checklist for ISSD: see `research-wristband-build.md`.

**Next step**
- Order the XIAO ESP32-S3 Sense (check stock and delivery time before Christmas).
- Ask at school: 3D printer, and if the school pays for parts.
- Choose the strap option.
- Check the parts and prices in a Dutch shop.
- Ask at school: is there a soldering station I can use, and can I borrow an ESP32?
- Make the final choice between idea 5 and idea 6 with my own weights.

## 14 December 2026 (week 15)

**Similar project at Fontys**
- At school I heard that a student in another class at Fontys already made this project. This made me doubt the idea. (Correction 17 Dec: first I wrote "another country"; it is another class.)
- I already knew similar work: VibHearing (open project on GitHub) and Bellman Visit (a product). They are part of my available product analysis.
- My conclusion: the idea is not new, but my own carrier PCB, the smoke alarm rhythm detection (T3 pattern) and real test results make my version different. I will name the other projects as sources and not copy their code or design.
- Open: I do not know the details of this other project yet.

**Start of the PCB work**
- Decision: I start the PCB now, because the design must be ready around 20 December to order it before the break.

**Passion challenge proposal**
- I got the Fontys template "Passion challenge". Two teachers must approve the proposal before I start.
- I filled it in with my decisions: `docs/PassionChallenge_AlperenCan.docx`. I still have to read and check it.
- Approval: teacher names still open.
- Stakeholder: I do not know a deaf person. My view: hearing people can also test the product, because the test is whether the wristband vibrates when the alarm sounds.
- Motivation (my words): the project combines many parts of embedded systems.
- The custom PCB is a Should requirement, so the project still works if the board is late.

**KiCad: own copy of the template**
- I opened the template schematic in KiCad 10 and looked at the parts (XIAO, OLED header J1, expansion header J2, three buttons).
- I saved a copy as `pcb/wristkiCad`. The footprint library came with it. I work only in this copy.
- Next: delete J1, J2, SW2 and SW3 in the schematic. Keep the XIAO and SW1 (the "learn" button).
- Done: I deleted J1, J2, SW2, SW3 and the unused labels. The schematic now has only U1 (XIAO), SW1 with the label BTN1, and the power symbols (+5V, +3.3V, GND). Checked in the saved file. Screenshot: `media/2026-12-14_kicad-schematic-cleaned.png`.

## 15 December 2026 (week 16)

**KiCad: motor driver in the schematic**
- I added the motor driver: Q1 (BC337 NPN transistor), R1 1k (base resistor), R2 10k (pull-down), D1 1N4148 (flyback diode) and J1 (2-pin connector for the motor). XIAO pin D1/A1 drives it through the label MOTOR.
- Change from the research: I first planned a MOSFET. I changed to a BC337, because through-hole MOSFETs do not switch fully on with 3.3 V and the BC337 is through-hole and easy to solder. To check with the datasheet.
- I placed the parts and drew the wires myself. The saved file was checked with the KiCad netlist and ERC (kicad-cli) after each step.
- Mistakes I made and fixed: wire ends and labels that looked connected but were not (R2 top, D1 anode, both MOTOR labels). Lesson: a label or wire is only connected when its end point sits exactly on the pin or wire end. Evidence: `media/2026-12-15_schematic-missing-connections.svg`.
- Result: all motor connections are correct in the netlist. Remaining ERC messages: unused XIAO pins (to mark with no-connect flags), power pins without a power flag, and off-grid warnings from the template.

**Where to make the PCB (research)**
- Research: PCB makers in the Netherlands and nearby, and if Fontys can make PCBs. Notes: `research-pcb-ordering-nl.md`.
- Main finding: EU services stop before Christmas (Aisler cut-off 15 Dec, Eurocircuits closed 23 Dec to 3 Jan). JLCPCB and PCBWay keep working. No PCB making facility found at Fontys ICT.
- Schematic: I added no-connect flags on the 9 unused XIAO pins. ERC went from 19 to 10 messages.
- I added 3 PWR_FLAG symbols (+3.3V, +5V, GND). ERC: 0 errors, 7 warnings (off-grid wires from the template).

**Battery connection**
- First I chose to solder the LiPo directly to the BAT+ and BAT- pads under the XIAO (no switch). Then I changed my mind.
- Decision: the battery plugs into a 2-pin connector on the carrier board and goes through a slide switch (on/off). Two short wires go from the board through the cut-out to the BAT+ and BAT- pads under the XIAO.
- Reason: without a switch the battery is always connected and drains when the wristband is not used (about 3 days in deep sleep, rough estimate).
- Note: the battery only charges over USB when the switch is on.
- I added the battery circuit: J2 (battery connector), SW2 (slide switch, SPDT, one side unused), J3 (two pads for the wires to the XIAO battery pads), labels VBAT and VBAT_SW.
- Schematic complete: ERC 0 errors, 7 warnings (off-grid, from the template). All nets checked with the netlist. Evidence: `media/2026-12-15_schematic-complete.png`.
- Footprints assigned to all parts: R1, R2 (vertical through-hole resistors), J1 and J3 (2-pin headers, 2.54 mm), J2 (JST-PH 2-pin, for the LiPo), SW2 (CK OS102011MS2Q slide switch, 2 mm pitch). To check: pitch of the real slide switch, and battery wire polarity on J2.

**KiCad: PCB placement**
- I updated the PCB from the schematic (F8). The OLED, the 12-pin header and two buttons were removed. I deleted all old tracks, vias and copper zones from the template.
- I placed the new parts myself: XIAO left, SW2 (on/off) and J2 (battery) top right, J3 next to the cut-out, Q1, R1, R2, D1 in the middle right, J1 (motor) bottom, SW1 bottom left. Board still 40 x 30 mm.
- DRC (kicad-cli): no overlapping parts. SW2 silkscreen touches the board edge (to fix). Unconnected pads are expected, because there are no tracks yet. 3D render: `media/2026-12-15_pcb-placement-v1.png`.

**Problem found: the Sense microphone board and the flat-soldered XIAO**
- While looking at the XIAO in a web shop, I asked if this is the board we solder onto the carrier.
- Finding (web search, forum and pinout pages, to check on the official Seeed wiki): the Sense expansion board (with the microphone and camera) plugs into a B2B connector on the underside of the XIAO ESP32-S3. The battery pads are also on the underside.
- Problem: my footprint solders the XIAO flat onto the carrier (castellated pads). Then there is no room for the Sense board under it, so I lose the microphone.
- Options: (A) XIAO Sense on pin headers above the carrier, with the Sense board in between. (B) Plain XIAO ESP32-S3 soldered flat + a separate microphone module (for example INMP441) on the carrier.
- Decision: option B. Plain XIAO ESP32-S3 (not Sense), soldered flat, with a separate microphone module (INMP441) on the carrier. Reason: thinner device, the microphone can face the sound hole in the case, no camera needed.

**Next session**
- Add the INMP441 microphone to the schematic and the PCB.
- Shrink the board to about 35 x 30 mm (remove H1 and H3, move R1 and R2, move the right edge 5 mm).
- Then route the tracks and run DRC.
- Order the plain XIAO ESP32-S3 (without headers). Check stock first.

**Plan to finish the PCB and learn C/C++**
- I asked for a plan: 1 to 2 hours today and my school time on the next days, to finish the PCB, and what I must learn in C/C++.
- Plan made from my process log, notes and decisions: `docs/Plan_PCB_and_C-Cpp_AlperenCan.pdf` (v0.1). It has a block diagram, a pin plan, a timeline, a day plan until the order (target Thu 17 Dec, latest Fri 18 Dec), a week plan after the break, three C/C++ learning stages, a parts list, risks and feedback moments.
- Pin plan for the microphone (proposal, to check on the Seeed pin page): I2S_SCK on D3 (GPIO4), I2S_WS on D4 (GPIO5), I2S_SD on D5 (GPIO6). D2 (GPIO3) is skipped because it is a strapping pin.
- The INMP441 module has 3 pins on each side, so the plan uses two 3-pin connectors (J4, J5). The distance between them must be measured on the real module.
- I still have to read and check the plan. Every Friday I compare plan and reality.

**KiCad: microphone in the schematic**
- I added the INMP441 as two 3-pin connectors: J4 (pin 1 I2S_SCK, pin 2 I2S_WS, pin 3 L/R to GND) and J5 (pin 1 I2S_SD, pin 2 VDD to +3.3V, pin 3 GND). XIAO D3, D4 and D5 drive the labels; I removed their no-connect flags.
- Checked with the netlist and ERC: all mic nets correct, ERC 0 errors, 7 warnings (off-grid, from the template).
- The pin order on J4 and J5 is a guess. I check it on the real module at ISSD.
- I placed J4 and J5 (microphone) on the board, in the free space at the bottom between SW1 and D1. The board stays 40 x 30 mm, because the microphone uses the space I wanted to use for shrinking. DRC: no parts outside the board; 2 small courtyard warnings between J4/J5 and the XIAO edge. Final position after I measure the real INMP441 module. Render: `media/2026-12-15_pcb-placement-v2-mic.png`.

**Schematic review (quality check)**
- I asked for a review of the schematic "by ISO 9001". Note: ISO 9001 is a standard for quality management (process), not for drawing rules. So the review uses its design ideas (clause 8.3: review, verification, change control; clause 7.5: documented information with title, date, version, approval) plus normal schematic drawing habits.
- Checked on the saved file (render, netlist, ERC). Snapshot: `media/2026-12-15_schematic-review-v0.1.png`.
- Findings to fix: a stray label on XIAO pin 9 (D8); J4/J5 drawn inside the MCU frame with long wires; old frame title "Encoders & Switches"; crossing wires in the battery part; values like "Conn_01x02" instead of a function name; 7 off-grid warnings; date and version in the title block not updated after the 15 Dec changes; no part numbers or datasheet links for most parts; no notes for battery polarity, BAT pad wires and the unverified mic pin order.
- Design question to check: a bulk capacitor near the motor connector, so motor current spikes do not disturb the 3.3 V rail and the microphone.

**Microphone: INMP441 connected with wires**
- ISSD has no I2S microphone, only analog modules like KY-038. I buy an INMP441 module myself.
- Size from sellers' pages (not measured yet): round, about 14 mm, two rows of 3 pins, 2.54 mm pitch, 7.62 mm between the rows.
- The module does not fit in the free space on the board (about 12 mm). I also looked at SPH0645, a PDM breakout and MAX9814: they are all 13-26 mm, so they do not fix the space problem.
- Decision: J4 and J5 stay on the board as solder holes. The module connects with 6 short wires and sits behind the sound hole of the case. Reasons: it lines up with the sound hole, less motor vibration reaches the mic, and the board layout does not change.
- New position (tested on a copy with DRC, no courtyard overlap): J4 and J5 horizontal, under the XIAO, next to SW1.
- To check when the module arrives: real size and pin names.

**KiCad: routing done**
- Net classes: Default 0.4 mm tracks; Power 0.6 mm for +3.3V, GND, VBAT, VBAT_SW and the motor current net (Net-(D1-A)). Clearance 0.2 mm.
- I drew all tracks in KiCad myself: 6 on the top layer, 5 on the bottom layer, and MOTOR on both layers with a via. I used a route map as a guide (`media/2026-12-15_routing-plan-top.png`, `media/2026-12-15_routing-plan-bottom.png`) and checked the saved file with DRC after each step.
- My tracks are a bit different from the map. That is fine, because DRC passed.
- Problems: the V key did not place a via, so I placed the via with Place → Via. One track (Q1-B) was deleted by accident while I drew MOTOR. I drew it again.
- GND: a GND zone on both layers and 2 GND vias. One via connects a small copper area between R1 and R2 that was cut off.
- Result: DRC 0 unconnected pads, 0 copper errors. 43 warnings are only about silkscreen text (size, text on pads). I fix these on Thursday.
- Evidence: `media/2026-12-15_pcb-routed-top.png`, `media/2026-12-15_pcb-routed-bottom.png`.

**Gerbers and order choice**
- I made the Gerber and drill files in KiCad (`pcb/gerber/gerber.zip`, 12 files). Check: the files match the board exactly (compared with a fresh export).
- Manufacturer: JLCPCB. Reasons: the template design rules are JLCPCB rules, and DRC passed with them. Small orders (5 boards) are cheap there.
- Main settings: FR-4, 2 layers, 40 x 30 mm, 5 pcs, 1.6 mm, HASL (with lead) for easy hand soldering, tented vias, Remove Mark, flying probe test, 2 days build, DHL Express.
- Decision: no PCB assembly. Most parts are through-hole, the XIAO and the wired parts need my own work anyway, and I want to learn soldering.
- Before paying: check the slide switch pitch and the battery polarity at ISSD.

**Final design review v1.0 (before the order)**
- Full design review with a checklist (parts, pin order, sizes in mm, electrical design, JLCPCB limits, documentation in the ISO 9001 style), and fixes for the problems found.
- Checked and OK: symbol-to-footprint pin order of every part, XIAO pin rows (2.54 mm pitch, 15.24 mm between rows, board 21 x 17.8 mm), XIAO pins in use (D0, D1, D3, D4, D5; no strapping pins), BC337 pin order C-B-E, 1N4148 direction, R1 1k / R2 10k, 6 x 6 mm button, JST-PH 2.0 mm pitch, hole sizes, track widths and clearances against JLCPCB limits.
- Problems found and fixed:
  1. Q1 used the narrow TO-92 footprint (1.27 mm pitch, only 0.22 mm between pads). Risk of solder bridges by hand. Changed to TO-92_Inline_Wide (2.54 mm) and re-routed one track.
  2. No polarity marks for the battery (J2) and the XIAO battery wires (J3). Added + and - on the silkscreen.
  3. No pin names at the microphone holes (J4, J5). Added SCK, WS, L/R, SD, +, -.
  4. Generic part values (Conn_01x02, SW_Push). Changed to MOTOR, BATTERY, XIAO_BAT, LEARN, ON_OFF, XIAO_ESP32S3.
  5. Old title blocks. Schematic and PCB now v1.0, 2026-12-15, with credit to the template (CERN-OHL-S-2.0).
  6. The U1 text was inside the board cutout. Hidden.
- Result: ERC 0 errors, 0 warnings. DRC 0 errors, 0 unconnected pads, schematic and PCB match. 35 text warnings come from the template and are excluded.
- Records: `pcb/release-v1.0` (schematic PDF, BOM, ERC and DRC reports). New Gerbers: `pcb/gerber/gerber.zip`. Renders: `media/2026-12-15_pcb-v1.0-top.png`, `media/2026-12-15_pcb-v1.0-bottom.png`.
- Still to check before paying: slide switch pitch (2.0 mm) and which side is ON, battery plug type (JST-PH 2.0) and polarity, transistor type (BC337, C-B-E). When the XIAO arrives: the BAT pads must be above the cutout.
- Open question: an extra capacitor near the motor connector.

**Passion Challenge approval**
- Sreedevi S. Thayyakathe approved my Passion Challenge proposal on Mon 14 Dec 2026, and Jeroen de Kort on Wed 16 Dec 2026. Both approvals are in the approval field of the document.
- I updated two old lines in the proposal: plain XIAO ESP32-S3 with a separate INMP441 microphone (not the Sense), JLCPCB, and I buy the parts myself (not from ISSD).

## 17 December 2026 (week 16)

**Analysis/Advice document: first draft**
- I started `docs/Analysis_Advice_AlperenCan.md` with the Fontys structure (project description, analysis with DOT, MoSCoW requirements, proposed solution, planning, sources).
- First draft made from my process log, research notes and the approved proposal. Open points are marked TODO: my own weights for the idea comparison, the numbers for testing each requirement, the realise/validate planning, and checking the sources.

## 22 December 2026 (Christmas break)

**Microphone ordered**
- I ordered one INMP441 microphone module (I2S, with pins) from motorobit.com: 204.75 TL + 137.00 TL shipping = 341.75 TL. The shop says it ships within 24-48 hours.
- To check when it arrives: real size, pin names and pin order, compared with J4 and J5 on the PCB.
- The PCB is not ordered yet.

**PCB v1.0 checked again before the order**
- The saved files were checked again: ERC 0 errors, DRC 0 errors, 0 unconnected pads. All nets match the design. The Gerber zip matches the board file.
- Found: no capacitor near the motor connector (this was an open question). Proposal: add one between +3.3V and GND, next to J1.
- Found: the slide switch (C&K OS102011MS2Q) is rated for 0.1 A at 12 V DC. The motor and the XIAO together can use more. To measure with the real motor. If needed, a stronger switch can be connected with wires to the same holes.
- Found: the text SCK, WS, L/R is between J4 and J5. It belongs to J4 (the top row).

**PCB v1.1: capacitor C1 added**
- I added C1 (47 uF) in KiCad and placed it next to J1.
- Problem: no track could be drawn from J1 to C1. Reason: C1 used the power symbol `+3V3`, but the net in this project is `+3.3V`. KiCad sees these as two different nets.
- Fixed in the files: the power symbol, the footprint library name, the J1-C1 track (0.6 mm), the GND zone fill and the position of the C1 text. Version changed to v1.1.
- Result: ERC 0 errors, DRC 0 errors, 0 unconnected pads, schematic and PCB match. The 35 excluded text warnings from the template are the same as before.
- Records: `pcb/release-v1.1`. New Gerbers: `pcb/gerber/gerber.zip`. Old Gerbers: `pcb/release-v1.0/gerber_v1.0.zip`. Renders: `media/2026-12-22_pcb-v1.1-top.png`, `media/2026-12-22_pcb-v1.1-bottom.png`.
- The PCB is not ordered yet.

**Other parts**
- Motorobit was asked by email to add the other parts to the microphone order. Answer: not possible, the order was already sent. A new order is needed.
- Plan: small parts from Motorobit in a new order. The XIAO ESP32-S3 (without headers) and the 350 mAh battery from Kiwi Electronics in the Netherlands, because the shops checked in Turkey had no stock or a much higher price for the plain XIAO.
- The new slide switch does not fit the SW2 holes directly. It will be connected with wires.

**Small parts ordered**
- I ordered the small parts from motorobit.com (new order). Cart total before payment: 447.93 TL + 137.00 TL shipping = 584.93 TL.
- Parts: 2 vibration motors 10 x 2.7 mm (max 100 mA), 5 BC337, 5 1N4148, 10 resistors 1k, 10 resistors 10k, 3 capacitors 47 uF 25 V (5 x 7 mm), 3 push buttons 6 x 6 x 5 mm, 2 JST-PH 2.0 sockets, 2 slide switches SK-12D07, 1 spare INMP441, 40 jumper wires (male-female), 1 breadboard (400 holes).
- Choice: motor 10 x 2.7 mm and not 8 x 3 mm. The price is the same, but the wires are longer (4-5 cm, not 1.5-2 cm).
- To check when the parts arrive: current rating of the slide switch, pin order of the BC337, lead distance of the capacitor (2.5 mm on the PCB).
- Still to order: PCB v1.1 (planned 27-28 December), XIAO ESP32-S3 and battery (planned 2-3 January).

**Requirement R1: numbers chosen**
- R1 test: 10 times a T3 smoke alarm sound from 3 metres, vibration within 6 seconds after the first beep, at least 9 out of 10 times.
- Reason: one T3 cycle is about 4 seconds, so 6 seconds leaves some time for the decision. If there are too many false alarms, I can wait for two cycles, but then the time limit must be about 10 seconds.
- To check: not every smoke alarm in Europe may use the T3 pattern. I want to record a real alarm in the Netherlands.

**Requirements R2, R3 and R4: numbers chosen**
- R2 (Must): at most 1 false vibration in 30 minutes (10 minutes talking, 10 minutes music, 10 minutes arm movement). Reason: nobody wears a wristband that vibrates for nothing.
- R3 (Must): at least 6 hours on one charge while it listens all the time. An estimate with 350 mAh and 30-50 mA gives 7-11 hours. The real current must be measured.
- R4 (Must): the on/off switch works 10 out of 10 times, and the wristband listens within 5 seconds. The test is on battery power, because the switch does not cut USB power.

**Requirements R5 and R7: numbers chosen**
- R5 (Should): after learning, the doorbell gives a vibration within 3 seconds, at least 8 out of 10 times from 3 metres. The limit is lower than for the smoke alarm, because a missed doorbell is less dangerous. The vibration is different: long and strong for the alarm, two short ones for the doorbell.
- R7 (Could): at least 7 out of 10 recordings of a crying baby give a vibration. Moving it to "Won't" was an option, because time is short. I keep it as Could, because I really want to try it.

**Project idea: comparison finished**
- I gave my own weights (1 to 5): hard embedded learning 5, parts easy to get 4, easy to test 4, risk 3, innovation and impact 5, access to real users 3.
- Result: tremor meter 104, sound wristband 96. The tremor meter has more points.
- I still choose the wristband. It is better on my two most important criteria, and it combines many parts of embedded systems in one product. I accept the extra risk.
- Out of scope: phone app, Wi-Fi/Bluetooth, display, waterproof case, safety certification.

**Design document started**
- First draft: `docs/Design_AlperenCan.md` (v0.1). It has the link between requirements and design, the parts, the pin table, the power design and the PCB versions.
- Still open: user journey, block diagram, flowchart, states, case design.

**Design decisions: user, software and strap**
- User: a deaf or hard-of-hearing student who lives alone in a student room. Student houses and rooms usually have a smoke alarm.
- Alarm: the vibration goes on until the user presses the button. If the alarm still sounds after 1 minute, it vibrates again. Reason: a sleeping person may not wake up from the first vibration.
- Button: short press = stop. Hold 3 seconds = learn the doorbell. One short vibration = listening, two short vibrations = learned.
- Strap: a standard 20 mm watch strap with spring bars. The other option was a Velcro strap through two slots.
- Learn state: if there is no doorbell within 15 seconds, the wristband gives three short vibrations ("it did not work") and listens again. If the smoke alarm sounds during learning, the alarm goes first.

**Smoke alarm standards and design diagrams**
- The European standard EN 14604 does not require the T3 pattern. It only sets the sound output, with a tone of at most 3500 Hz (Storesund & Glansberg, 2019). T3 comes from the American standard ANSI S3.41.
- Two alarms with a published tone are between 2.9 and 3.5 kHz (X-Sense SD11, Kidde 2030-DSR). This is the first range for the tone check.
- First time limits in the software: beep and short pause 0.4 to 0.6 s, long pause 1.2 to 1.8 s. They can change after tests.
- Possible test sound: "Smoke alarm.wav" by jess90 on Freesound (CC0, free to use): https://freesound.org/people/jess90/sounds/680073/
- The design document now has a block diagram, a flowchart and a state diagram (`docs/figures`).
- The sources are in the document. I still have to open and read them.

**To do later**
- Open and read the sources marked "(to check)" in the Analysis and Advice document, before I make the final PDF.
- Buy a 20 mm watch strap with spring bars.

**Alarm detection on the computer: start**
- Plan: write the detection part first in plain C++ on my Mac and test it with sound files. Later the same code goes to the ESP32. Reason: the microphone is not here yet, and this is the hardest part of the project.
- Test sound: `code/alarm-detector/samples/smoke-alarm.wav` ("Smoke alarm.wav" by jess90, Freesound, CC0). Mono, 16 bit, 22050 Hz, about 32 seconds.
- Measured in the file: tone about 3316 Hz, beeps about 0.5 s, long pause about 1.5 s. This is a T3 pattern inside the limits.
- Step 1 works: the program (`code/alarm-detector/sound.cpp`) reads the WAV file. Output: 22050 Hz, 712000 samples, 32.29 s, highest value 8261. These are the expected values.
- Step 2 works: the program splits the sound into blocks of 512 samples (about 0.02 s) and measures how loud each block is. Limit: 1000. It finds 24 beeps in the test sound: always 3 beeps, then a long pause.
- Problem: this step only looks at loudness, so speech also counts as a beep. Next step: check the tone (2.9 to 3.5 kHz).
- Second test sound: `code/alarm-detector/samples/speech.wav`, about 9 seconds of speech from the text-to-speech voice of the Mac. It must give 0 beeps after the tone check.
- Step 3 works: a block only counts as a beep if more than half of its sound is between 2.9 and 3.5 kHz. The alarm sound still gives 24 beeps and the speech sound gives 0 beeps. Before the tone check, speech gave 16 false beeps.
- Step 4 works: 3 good beeps and then at least 1.2 s of silence = smoke alarm. The alarm sound gives 7 detections, the first about 3.8 s after the first beep. The sound has 8 groups, but the recording stops right after the last one. The speech sound gives 0 detections.
- These are results on the computer with one alarm recording and 9 seconds of speech. The real tests for R1 and R2 come later with the wristband.
- Next: a test with more sounds (music, longer speech, alarm with noise).

**End of the day: status**
- Done today: PCB v1.1 (not ordered yet), small parts and microphone ordered, requirements R1 to R7 with numbers, idea comparison, first Design document, and the first version of the alarm detection on the computer.
- Next session: record three sounds (1 minute of speech, 1 minute of music, and the alarm from a speaker while someone talks) and run the detection on them. Expected: 0 alarms, 0 alarms, and an alarm.
- After that: move the detection to the ESP32 when the microphone is here.
- 27 to 28 December: order the PCB. 2 to 3 January: order the XIAO ESP32-S3 and the battery.
- Research notes for the next steps: `notes/research-test-sounds.md` (more test sounds) and `notes/research-microphone-esp32.md` (microphone settings).
- Step 5 (more sounds): five new test sounds are in `code/alarm-detector/samples`, converted to mono, 16 bit, 22050 Hz. Sources: `notes/research-test-sounds.md`.

| Sound | Length | Alarms | Expected | Result |
|---|---|---|---|---|
| smoke-alarm | 32 s | 7 | Alarm | OK |
| speech | 9 s | 0 | 0 | OK |
| crowd (people talking) | 188 s | 0 | 0 | OK |
| music | 150 s | 0 | 0 | OK |
| microwave | 7 s | 0 | 0 | OK |
| alarm-clock | 20 s | 0 | 0 | OK |
| co-alarm | 3 s | 0 | 0 | OK |

- The strongest tones are about 2000 Hz (microwave), 2050 Hz (alarm clock) and 2820 Hz (CO alarm). All three are below 2.9 kHz, so the tone check stops them. The CO alarm is only 80 Hz below the limit. A CO alarm with a higher tone must be stopped by the pattern check.
- Still open: more real smoke alarms, and the alarm from a speaker while someone talks. The detection is tested with only one smoke alarm recording.
- Two more real smoke alarms and a truck tested:

| Sound | Alarms | Expected | Result |
|---|---|---|---|
| alarm-1m (First Alert, 1 m away) | 2 | 2 | OK |
| alarm-room (small room, echo) | 3 | 4 | First group missed |
| truck (tone about 1030 Hz) | 0 | 0 | OK |

- Why the group was missed: the third beep was softer (loudness 630 to 980) than the limit of 1000.
- A lower limit alone makes it worse: with a limit of 500 the first smoke alarm gives 0 alarms. The echo then makes the beeps longer and the pauses shorter than the time limits.
- Planned fix: loudness limit 300, beep 0.4 to 0.8 s, short pause 0.2 to 0.6 s, and ignore tones shorter than 0.2 s (echo). In a trial this finds all complete groups of the three smoke alarms and gives 0 alarms on the seven other sounds, with every loudness limit from 50 to 700.
- The new values are chosen with these same recordings. New recordings must show that they are good.

## 23 December 2026 (Christmas break)

**Alarm detection: new values in the code**
- The fix is in `code/alarm-detector/sound.cpp`: loudness limit 300, beep 0.4 to 0.8 s, short pause 0.2 to 0.6 s, tones shorter than 0.2 s are ignored.
- Test with all 10 sounds: smoke-alarm 7, alarm-1m 2, alarm-room 4 (it was 3). The seven other sounds give 0 alarms.
- The design document has the new values and the reason (version 0.2, section 5.1).
- Next: a recording of the alarm from a speaker while someone talks. Then the code goes to the ESP32.
- PDF of the draft design document made: `docs/Design_AlperenCan_draft.pdf` (version 0.2).

**First 3D concept of the wristband**
- Case model in OpenSCAD: `case/wristband_case.scad`. Print files: `case/stl`. Interactive 3D page: `web/wristband-3d.html`. Pictures: `media/2026-12-23_wristband-3d-*.png`.
- Size: 45 x 35.4 x 25 mm without the strap lugs. The board comes from the KiCad file of PCB v1.1.
- Five printed parts: base, lid, button, switch cap and motor cup. The lid closes with three M2 screws through the holes in the PCB.
- Choices: the motor is in a cup that touches the skin. The microphone is under the lid with the sound hole up. USB-C stays reachable on the side.
- Found in the fit check: the corners of the PCB did not fit in the first version of the case. The inside corners are changed.
- Estimates, not measured yet: battery 36 x 20 x 5.6 mm, microphone module 14 mm, switch height, capacitor height. Do not print the final case before the real parts are measured.

**Detection prepared for the ESP32**
- The detection is now in its own files: `code/alarm-detector/detector.h` and `detector.cpp`. It works block by block, so the same files can run on the computer and on the ESP32.
- The tone check now uses the Goertzel method. It calculates only the needed frequencies (2.9 to 3.5 kHz) and uses no sine or cosine for each sample. Reason: the first version was probably too slow for the ESP32.
- `sound.cpp` now tests all 10 sounds in one run. Result: 10 of 10 passed, with the same detections as before.
- Speed test for the ESP32: `code/firmware` (PlatformIO). It makes its own alarm sound, so it needs no microphone. It compiles for the ESP32 board and for the XIAO. Not tested on a real board yet.
- One block takes 23.22 ms. The calculation must be faster than that.
- FFT and Goertzel were compared: `notes/research-fft-goertzel.md`. Both give the same result on all test sounds. Goertzel is not faster here, because the alarm range has 14 frequency steps. Advice: FFT, because the doorbell (R5) needs all frequencies. 
- Decision: FFT. The new files are `code/alarm-detector/fft.h` and `fft.cpp`. Test: 10 of 10 sounds passed, with the same alarm times as before. The code compiles for the ESP32 board and the XIAO. The speed on a real board is not measured yet.

**Doorbell learning (R5): first version on the computer**
- Files: `code/alarm-detector/doorbell.h`, `doorbell.cpp` and `doorbell_test.cpp`.
- How it works: after the start of learning, the software waits for a loud sound, takes 0.5 s of it and saves how strong each frequency is (a "fingerprint"). Later it compares the last 0.5 s with this fingerprint. A similarity of 0.85 or more is the learned doorbell.
- Strongest tones measured: apartment about 6760 Hz, electronic about 861 Hz, classic about 775 and 646 Hz.
- First test on the computer: the second ring is recognised for the two sounds that have a second ring, and all three are recognised with talking in the background. The highest similarity of a different sound was about 0.75 (people talking).
- Weak point of the test: the classic doorbell has only one ring, so it is tested with the same recording plus talking.
- Next: the states of the wristband in code, and a test with a real doorbell.

**GitHub**
- Publishing failed, because the 3D models in the KiCad library were only Git LFS links without content.
- These models and the build files are now in `.gitignore`. They are not needed for the PCB.

**Decision: charging**
- I keep the design for PCB v1.1: the battery only charges when SW2 is on. The user must leave the switch on while charging, and I put this in the user instructions.
- Reason: changing the circuit just before the order gives a risk of new mistakes.
- The other option was to change the circuit before the order. In a next version, the battery should also charge when the switch is off.

**Wristband states in code**
- Files: `code/alarm-detector/wristband.h`, `wristband.cpp` and `wristband_test.cpp`.
- The code has the states Listening, Alarm, Muted, Learning and Doorbell from the design.
- It runs on the computer and compiles for the ESP32 board and the XIAO. It uses about 19 % of the RAM.
- Firmware with the microphone: `code/firmware/src/main.cpp`.
- Not tested on a real board.

**Mistakes found and fixed**

| Problem | Solution |
|---|---|
| Muting made a large temporary object on the small stack of the ESP32. It could crash. | Reset function without a new object. |
| Releasing a button that was pressed before the alarm muted the alarm. | Only a press that starts during the alarm mutes. |
| Learning could go on without end with a constant 3 kHz tone. | It always stops after 15 s. |
| The rest of the same ring counted as a new ring. | Doorbells are ignored for 3 s after learning. |
| A failed learning deleted the old doorbell. | The old one stays until a new one is learned. |
| Speech, people talking and music could be learned as a doorbell. | The sound must start suddenly, stay the same for 0.5 s and have one strong tone. |

**How often a sound was wrongly learned, before and after**

| Sound | Before | After |
|---|---|---|
| Speech | 18 of 18 | 0 of 18 |
| Crowd | 375 of 375 | 0 of 375 |
| Music | 291 of 299 | 1 of 299 |
| Three doorbells | 11 of 11 | 11 of 11 |

**Test results**
- Smoke alarm 10 of 10, wristband 15 of 15, doorbell 59 of 60.
- The failed test: the electronic doorbell at 10 % volume is too soft for the limit.
- Loudness limits are now lower (smoke alarm 100, doorbell 30), because the microphone gives low values at 3 m.
- The final limits need measurements with the real microphone.

**Case**
- The LEARN button is now 0.7 mm below the surface and the switch does not stick out, so it is harder to press by accident during sleep.
- Wider USB-C opening, 0.45 mm space around the battery.
- In the first version the switch cap did not touch the switch. This is fixed.
- Size stays 45 x 35.4 x 25 mm.

**The learned doorbell stays after switching off**
- Problem: the learned doorbell was only in the RAM, so it was gone after switching off.
- Solution: the firmware saves it in the flash memory of the ESP32 and loads it at the start. Damaged data is rejected.
- Test on the computer: wristband 19 of 19 (four new tests). The saving itself is not tested on a real board yet.

**GenAI use**
- From now on, the use of GenAI for the software, the tests, the 3D case and the 3D web page is described in `docs/Realisation_AlperenCan.md`. This also covers the entries about these parts from 22 and 23 December.

**Project idea: own scores**
- I scored both ideas again myself, with the same weights. Result: tremor meter 85, sound wristband 97. The draft of 22 December had 104 and 96.
- I gave these scores after the project had started, so the table is not neutral proof. The documents say this.
- I ran the smoke alarm test in CLion with the FFT version: 10 of 10 passed.
- I ran the other two test programs in CLion: wristband_test 19 of 19, doorbell_test 59 of 60 (known FAIL: electronic doorbell at 10 % volume).

**Project name**
- I chose the project name NudgeBand with the slogan "Feel what you can't hear".
- Reason: a nudge is a small push, which is what the vibration does. "Band" shows that it is a wristband.
- I did not use "hear the world", because the wristband does not make people hear, and it only recognises a few sounds.
- Not checked: if another product uses this name.

**Decisions about vibration, button and battery warning**
- I made 15 decisions about the vibration, the button and the low battery warning. They are based on research into products and studies.
- Main changes: the smoke alarm vibration gets the rhythm of the smoke alarm (3 x 0.5 s, then a pause). It goes on until the button is pressed. The mute time after a press goes from 60 s to 10 s. The doorbell and the learn mode get new signals. The learn mode waits 30 s. There is a power on signal and a short press check. I do not promise to wake a sleeping person.
- Written in `docs/Decisions_AlperenCan.md`. The Design and Validation documents and the code do not have these values yet.
- The low battery warning needs a battery measurement on the board. The plain XIAO ESP32-S3 cannot do this. I add two 10k resistors (R3, R4) to the schematic and to PCB v1.2 before the order on 27 December.

**PCB v1.2: battery measurement (R3 and R4)**
- What: two 10k resistors, R3 and R4, form a voltage divider: VBAT_SW - R3 - BAT_SENSE - R4 - GND. BAT_SENSE goes to XIAO D8 (GPIO7, ADC1). 4.2 V becomes 2.1 V and the divider takes about 0.21 mA. Version changed to v1.2.
- Why: the low battery warning (decision B14). The plain XIAO ESP32-S3 cannot measure its own battery.
- Who did what: I drew the schematic change, placed R3 and R4 and drew the tracks in KiCad. A GenAI tool proposed the circuit, the position and the route, corrected the label positions, the version text and the dates, exported the Gerber files and did the review.
- Checks: ERC 0 errors and 0 warnings. DRC 0 errors, 0 unconnected pads and 36 warnings, all about text on the silkscreen. The 12 Gerber files match the board. A review against the JLCPCB limits found no problem.
- Review notes: use an M2 screw with a head of at most 4 mm and no metal washer at H1 (top right), because the BAT_SENSE track is close. The ADC needs the highest range (11 or 12 dB). Measure when the motor is off and take the average of several samples. With SW2 off and USB connected, D8 shows the charger voltage and not the battery. Check the polarity of the battery plug before I connect it. The vertical resistors are about 8 to 9 mm high: to check in the case.
- Files: `pcb/release-v1.2` (schematic, BOM, ERC, DRC), `pcb/gerber/gerber.zip` (v1.2), `pcb/release-v1.1/gerber_v1.1.zip` (old), `media/2026-12-23_pcb-v1.2-top.png` and `media/2026-12-23_pcb-v1.2-bottom.png`.
- Documents changed: Design 0.4, Validation 0.2, Realisation 0.2, Analysis and Advice 0.5, Decisions 0.2 and the README. The user journey no longer has a sleeping user (B6). The old test results on the computer were made with the old times in the code (0.8 s, 60 s, 15 s). The code still has these old values.
- Order plan: JLCPCB, 27 December, 5 boards, purple, 1.6 mm, LeadFree HASL, EuroPacket. Not ordered yet.
- Next: order on 27 December. Then change the code to the decisions B1 to B15 in small steps, and run the tests again.
