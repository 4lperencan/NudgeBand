#pragma once

#include <cstddef>
#include <cstdint>

#include "fft.h"

class DoorbellDetector {
public:
    explicit DoorbellDetector(uint32_t sampleRate);
    void startLearning();
    void resetWindow();
    bool learnBlock(const int16_t* samples);
    bool processBlock(const int16_t* samples);
    float similarity() const;
    bool hasLearned() const;
    const float* learnedFingerprint() const;
    size_t learnedSize() const;
    bool loadFingerprint(const float* fingerprint, size_t size);

private:
    static const size_t WINDOW_BLOCKS = 22;
    static const size_t BINS = BLOCK_SIZE / 2;

    Fft fft;
    float sampleRate;
    float window[WINDOW_BLOCKS][BINS];
    bool loudBlocks[WINDOW_BLOCKS];
    float blockRms[WINDOW_BLOCKS];
    float learned[BINS];
    float current[BINS];
    bool hasFingerprint = false;
    float lastSimilarity = 0;
    size_t position = 0;
    size_t filled = 0;
    uint32_t waitBlocks = 0;

    bool collecting = false;
    float background = 0;
    float onsetBackground = 0;
    uint32_t seenBlocks = 0;

    void clearWindow();
    float blockLoudness(const int16_t* samples) const;
    void addBlock(const int16_t* samples, float rms);
    void makeFingerprint(float* fingerprint) const;
    float windowStability(const float* fingerprint) const;
};
