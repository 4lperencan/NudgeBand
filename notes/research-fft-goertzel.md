# FFT or Goertzel for the tone check

Date: 23 December 2026. Question: *Which method fits the wristband best, FFT or Goertzel?*

**Situation:** one block has 512 samples (23.22 ms at 22050 Hz). The tone range 2.9 to 3.5 kHz has 14 frequency steps of 43 Hz.

| Point | FFT | Goertzel | Better |
|---|---|---|---|
| Result on the 10 test sounds | Same | Same | Equal |
| Multiplications for one block (simple version) | 9,216 | 7,168 | Equal |
| Additions for one block (simple version) | 13,824 | 14,336 | Equal |
| Time on my Mac (own test) | 1.8 µs | 7.9 µs | FFT |
| Memory | About 6 kB | Less than 0.1 kB | Goertzel |
| Frequencies you get | All 256 | Only the 14 chosen ones | FFT |
| Code | Library for the ESP32 (ESP-DSP) | A few lines, own code | Goertzel |

**Own test:** both methods ran on all 16,048 loud blocks of the 10 test sounds. The decision "alarm tone or not" was the same in every block.

**Time on the chip (from Espressif):** a 512 point FFT takes 51,503 clock cycles on the ESP32 and 44,594 on the ESP32-S3. At 240 MHz this is about 0.21 ms and 0.19 ms, or about 1 % of the time of one block. Preparing the data is not included. The time of Goertzel on the chip is not measured yet.

**Rule of thumb:** Goertzel is faster when you need fewer than about log2(N) frequencies. For 512 samples that is 9. The smoke alarm needs 14.

**Other requirements:**
- R5 (doorbell): the tone of the doorbell is not known before learning. The software must look at all frequencies. This fits FFT.
- R7 (crying baby): sound models often use the full spectrum as input. This also fits FFT.

**Advice:** FFT. One calculation for each block can be used for the smoke alarm, the doorbell and maybe the crying baby. Goertzel would be the better choice for a small chip with little memory and only one or a few known tones.

**Decision (23 December 2026):** FFT. It is in the code (`code/alarm-detector/fft.cpp`). All 10 test sounds pass, with the same alarm times as with Goertzel. The FFT is a simple version in the project code, not the ESP-DSP library, so the time on the chip can be longer than the numbers above.

**Sources**
- Espressif, ESP-DSP benchmarks: https://docs.espressif.com/projects/esp-dsp/en/latest/esp32/esp-dsp-benchmarks.html
- DSPRelated, Goertzel: https://dsprelated.com/glossary/goertzel
- Circuit Cellar, smoke alarm monitoring with an ESP32 and FFT: https://circuitcellar.com/cc-blog/smoke-alarm-monitoring/
