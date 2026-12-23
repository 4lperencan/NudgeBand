#include "doorbell.h"

#include <cmath>

namespace {
const float LOUD_LIMIT = 150;
const float LOWEST_TONE = 250;
const float SIMILARITY_LIMIT = 0.85f;
const float WAIT_AFTER_RING = 3;
}

DoorbellDetector::DoorbellDetector(uint32_t rate) : sampleRate(rate) {
    clearWindow();
}

float DoorbellDetector::similarity() const {
    return lastSimilarity;
}

void DoorbellDetector::clearWindow() {
    position = 0;
    filled = 0;
    waitBlocks = 0;
}

void DoorbellDetector::addBlock(const int16_t* samples) {
    float total = 0;
    for (size_t i = 0; i < BLOCK_SIZE; i++) {
        float value = samples[i];
        total += value * value;
    }
    loudBlocks[position] = std::sqrt(total / BLOCK_SIZE) > LOUD_LIMIT;

    fft.run(samples);
    float step = sampleRate / BLOCK_SIZE;
    for (size_t bin = 0; bin < BINS; bin++) {
        window[position][bin] = bin * step < LOWEST_TONE ? 0 : std::sqrt(fft.power(bin));
    }

    position = (position + 1) % WINDOW_BLOCKS;
    if (filled < WINDOW_BLOCKS) {
        filled++;
    }
}

void DoorbellDetector::makeFingerprint(float* fingerprint) const {
    float total = 0;
    for (size_t bin = 0; bin < BINS; bin++) {
        float sum = 0;
        for (size_t block = 0; block < WINDOW_BLOCKS; block++) {
            sum += window[block][bin];
        }
        fingerprint[bin] = sum;
        total += sum * sum;
    }

    float length = std::sqrt(total);
    for (size_t bin = 0; bin < BINS && length > 0; bin++) {
        fingerprint[bin] /= length;
    }
}

void DoorbellDetector::startLearning() {
    hasLearned = false;
    clearWindow();
}

bool DoorbellDetector::learnBlock(const int16_t* samples) {
    addBlock(samples);
    if (!loudBlocks[0]) {
        clearWindow();
        return false;
    }
    if (filled < WINDOW_BLOCKS) {
        return false;
    }

    makeFingerprint(learned);
    hasLearned = true;
    clearWindow();
    return true;
}

bool DoorbellDetector::processBlock(const int16_t* samples) {
    addBlock(samples);
    lastSimilarity = 0;
    if (waitBlocks > 0) {
        waitBlocks--;
        return false;
    }
    if (!hasLearned || filled < WINDOW_BLOCKS) {
        return false;
    }

    bool isLoud = false;
    for (bool loud : loudBlocks) {
        isLoud = isLoud || loud;
    }
    if (!isLoud) {
        return false;
    }

    float current[BINS];
    makeFingerprint(current);
    for (size_t bin = 0; bin < BINS; bin++) {
        lastSimilarity += current[bin] * learned[bin];
    }

    if (lastSimilarity < SIMILARITY_LIMIT) {
        return false;
    }
    waitBlocks = WAIT_AFTER_RING * sampleRate / BLOCK_SIZE;
    return true;
}
