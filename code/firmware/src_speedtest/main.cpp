#include <Arduino.h>

#include "detector.h"

const uint32_t SAMPLE_RATE = 22050;
const float TONE = 3200;
const float LOUDNESS = 7000;

int16_t samples[BLOCK_SIZE];
AlarmDetector detector(SAMPLE_RATE);

bool beepIsOn(float time) {
    float position = fmodf(time, 4.0f);
    return position < 2.5f && fmodf(position, 1.0f) < 0.5f;
}

void makeBlock(uint32_t firstSample) {
    for (size_t i = 0; i < BLOCK_SIZE; i++) {
        uint32_t index = firstSample + i;
        float time = static_cast<float>(index) / SAMPLE_RATE;
        float phase = fmodf(TONE * (index % SAMPLE_RATE) / SAMPLE_RATE, 1.0f);
        samples[i] = beepIsOn(time) ? LOUDNESS * sinf(2 * PI * phase) : 0;
    }
}

void setup() {
    Serial.begin(115200);
    delay(2000);

    const uint32_t blocks = 12 * SAMPLE_RATE / BLOCK_SIZE;
    uint32_t slowest = 0;
    uint64_t total = 0;
    int alarms = 0;

    for (uint32_t block = 0; block < blocks; block++) {
        makeBlock(block * BLOCK_SIZE);

        uint32_t start = micros();
        bool alarm = detector.processBlock(samples);
        uint32_t duration = micros() - start;

        total += duration;
        slowest = max(slowest, duration);
        if (alarm) {
            alarms++;
        }
    }

    float available = 1000.0f * BLOCK_SIZE / SAMPLE_RATE;
    Serial.printf("Time for one block: %.2f ms\n", available);
    Serial.printf("Average: %.2f ms\n", total / 1000.0f / blocks);
    Serial.printf("Slowest: %.2f ms\n", slowest / 1000.0f);
    Serial.printf("Alarms: %d, expected 3\n", alarms);
}

void loop() {
}
