#pragma once

#include <cstddef>
#include <cstdint>

#include "fft.h"

class DoorbellDetector {
public:
    explicit DoorbellDetector(uint32_t sampleRate);
    void startLearning();
    bool learnBlock(const int16_t* samples);
    bool processBlock(const int16_t* samples);
    float similarity() const;

private:
    static const size_t WINDOW_BLOCKS = 22;
    static const size_t BINS = BLOCK_SIZE / 2;

    Fft fft;
    float sampleRate;
    float window[WINDOW_BLOCKS][BINS];
    bool loudBlocks[WINDOW_BLOCKS];
    float learned[BINS];
    bool hasLearned = false;
    float lastSimilarity = 0;
    size_t position = 0;
    size_t filled = 0;
    uint32_t waitBlocks = 0;

    void clearWindow();
    void addBlock(const int16_t* samples);
    void makeFingerprint(float* fingerprint) const;
};
