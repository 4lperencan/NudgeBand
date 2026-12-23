#include "detector.h"

#include <cmath>

namespace {
const float LOW_TONE = 2900;
const float HIGH_TONE = 3500;
const float LOUD_LIMIT = 100;
const float TONE_LIMIT = 0.5f;

const float SHORTEST_TONE = 0.2f;
const float MIN_BEEP = 0.4f;
const float MAX_BEEP = 0.8f;
const float MIN_PAUSE = 0.2f;
const float MAX_PAUSE = 0.6f;
const float LONG_PAUSE = 1.2f;
}

AlarmDetector::AlarmDetector(uint32_t rate) : sampleRate(rate) {
}

void AlarmDetector::reset() {
    blockCount = 0;
    lastBlockTone = false;
    wasLoud = false;
    beepStart = 0;
    beepEnd = 0;
    beepCount = 0;
}

float AlarmDetector::time() const {
    return blockCount * (BLOCK_SIZE / sampleRate);
}

bool AlarmDetector::lastBlockHadTone() const {
    return lastBlockTone;
}

bool AlarmDetector::isAlarmTone(const int16_t* samples) {
    float total = 0;
    for (size_t i = 0; i < BLOCK_SIZE; i++) {
        float value = samples[i];
        total += value * value;
    }
    if (std::sqrt(total / BLOCK_SIZE) <= LOUD_LIMIT) {
        return false;
    }

    fft.run(samples);

    float step = sampleRate / BLOCK_SIZE;
    float tone = 0;
    for (size_t bin = std::ceil(LOW_TONE / step); bin * step <= HIGH_TONE; bin++) {
        tone += fft.power(bin);
    }
    return 2 * tone / (BLOCK_SIZE * total) > TONE_LIMIT;
}

bool AlarmDetector::processBlock(const int16_t* samples) {
    bool isLoud = isAlarmTone(samples);
    float now = time();
    bool alarm = false;

    if (isLoud && !wasLoud) {
        beepStart = now;
    }
    if (!isLoud && wasLoud) {
        float length = now - beepStart;
        float pause = beepStart - beepEnd;
        if (length >= SHORTEST_TONE) {
            if (pause < MIN_PAUSE || pause > MAX_PAUSE) {
                beepCount = 0;
            }
            if (length >= MIN_BEEP && length <= MAX_BEEP) {
                beepCount++;
            } else {
                beepCount = 0;
            }
            beepEnd = now;
        }
    }
    if (!isLoud && beepCount == 3 && now - beepEnd >= LONG_PAUSE) {
        alarm = true;
        beepCount = 0;
    }

    wasLoud = isLoud;
    lastBlockTone = isLoud;
    blockCount++;
    return alarm;
}
