#pragma once

#include <cstddef>
#include <cstdint>

#include "fft.h"

class AlarmDetector {
public:
    explicit AlarmDetector(uint32_t sampleRate);
    void reset();
    bool processBlock(const int16_t* samples);
    bool lastBlockHadTone() const;
    float time() const;

private:
    Fft fft;
    float sampleRate;
    uint32_t blockCount = 0;
    bool lastBlockTone = false;

    bool wasLoud = false;
    float beepStart = 0;
    float beepEnd = 0;
    int beepCount = 0;

    bool isAlarmTone(const int16_t* samples);
};
