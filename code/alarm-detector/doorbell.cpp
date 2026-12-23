#include "doorbell.h"

#include <cmath>

namespace {
const float DETECT_LOUD_LIMIT = 30;
const float LEARN_LOUD_LIMIT = 80;
const float QUIET_LIMIT = 80;
const float ONSET_RATIO = 4.0f;
const float STABILITY_LIMIT = 0.86f;
const float TONAL_LIMIT = 0.45f;
const float LOWEST_TONE = 250;
const float SIMILARITY_LIMIT = 0.85f;
const float WAIT_AFTER_RING = 3;
const float RISE_ALPHA = 0.5f;
const float FALL_ALPHA = 0.1f;
}

DoorbellDetector::DoorbellDetector(uint32_t rate) : sampleRate(rate) {
    clearWindow();
}

float DoorbellDetector::similarity() const {
    return lastSimilarity;
}

bool DoorbellDetector::hasLearned() const {
    return hasFingerprint;
}

const float* DoorbellDetector::learnedFingerprint() const {
    return learned;
}

size_t DoorbellDetector::learnedSize() const {
    return BINS;
}

bool DoorbellDetector::loadFingerprint(const float* fingerprint, size_t size) {
    if (fingerprint == nullptr || size != BINS) {
        return false;
    }
    float lengthSquared = 0;
    for (size_t bin = 0; bin < BINS; bin++) {
        float value = fingerprint[bin];
        if (std::isnan(value) || std::isinf(value) || value < 0) {
            return false;
        }
        lengthSquared += value * value;
    }
    float length = std::sqrt(lengthSquared);
    if (length < 0.99f || length > 1.01f) {
        return false;
    }
    for (size_t bin = 0; bin < BINS; bin++) {
        learned[bin] = fingerprint[bin];
    }
    hasFingerprint = true;
    return true;
}

void DoorbellDetector::clearWindow() {
    position = 0;
    filled = 0;
    waitBlocks = 0;
}

void DoorbellDetector::resetWindow() {
    clearWindow();
    collecting = false;
}

float DoorbellDetector::blockLoudness(const int16_t* samples) const {
    float total = 0;
    for (size_t i = 0; i < BLOCK_SIZE; i++) {
        float value = samples[i];
        total += value * value;
    }
    return std::sqrt(total / BLOCK_SIZE);
}

void DoorbellDetector::addBlock(const int16_t* samples, float rms) {
    loudBlocks[position] = rms > DETECT_LOUD_LIMIT;
    blockRms[position] = rms;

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

float DoorbellDetector::windowStability(const float* fingerprint) const {
    float totalStability = 0;
    for (size_t block = 0; block < WINDOW_BLOCKS; block++) {
        float blockTotal = 0;
        float dot = 0;
        for (size_t bin = 0; bin < BINS; bin++) {
            float value = window[block][bin];
            blockTotal += value * value;
            dot += value * fingerprint[bin];
        }
        float blockLength = std::sqrt(blockTotal);
        if (blockLength > 0) {
            totalStability += dot / blockLength;
        }
    }
    return totalStability / WINDOW_BLOCKS;
}

void DoorbellDetector::startLearning() {
    clearWindow();
    collecting = false;
    background = 0;
    onsetBackground = 0;
    seenBlocks = 0;
}

bool DoorbellDetector::learnBlock(const int16_t* samples) {
    float rms = blockLoudness(samples);

    if (!collecting) {
        if (seenBlocks == 0) {
            background = rms;
            seenBlocks = 1;
            return false;
        }
        bool sudden = seenBlocks >= 2 &&
                      rms > LEARN_LOUD_LIMIT &&
                      background < QUIET_LIMIT &&
                      rms > ONSET_RATIO * background;
        if (!sudden) {
            float alpha = rms > background ? RISE_ALPHA : FALL_ALPHA;
            background = (1.0f - alpha) * background + alpha * rms;
            seenBlocks++;
            return false;
        }
        collecting = true;
        onsetBackground = background;
        clearWindow();
    }

    if (rms <= LEARN_LOUD_LIMIT * 0.5f) {
        collecting = false;
        clearWindow();
        if (rms > background) {
            background = rms;
        }
        seenBlocks = 1;
        return false;
    }

    addBlock(samples, rms);
    if (filled < WINDOW_BLOCKS) {
        return false;
    }

    makeFingerprint(current);
    float stability = windowStability(current);

    float meanRms = 0;
    for (size_t block = 0; block < WINDOW_BLOCKS; block++) {
        meanRms += blockRms[block];
    }
    meanRms /= WINDOW_BLOCKS;

    float strongestBin = 0;
    for (size_t bin = 0; bin < BINS; bin++) {
        if (current[bin] > strongestBin) {
            strongestBin = current[bin];
        }
    }

    bool accepted = stability >= STABILITY_LIMIT &&
                    meanRms > LEARN_LOUD_LIMIT &&
                    meanRms > ONSET_RATIO * onsetBackground &&
                    strongestBin >= TONAL_LIMIT;

    if (accepted) {
        for (size_t bin = 0; bin < BINS; bin++) {
            learned[bin] = current[bin];
        }
        hasFingerprint = true;
        collecting = false;
        clearWindow();
        return true;
    }

    collecting = false;
    clearWindow();
    background = meanRms;
    seenBlocks = 1;
    return false;
}

bool DoorbellDetector::processBlock(const int16_t* samples) {
    addBlock(samples, blockLoudness(samples));
    lastSimilarity = 0;
    if (waitBlocks > 0) {
        waitBlocks--;
        return false;
    }
    if (!hasFingerprint || filled < WINDOW_BLOCKS) {
        return false;
    }

    bool isLoud = false;
    for (bool loud : loudBlocks) {
        isLoud = isLoud || loud;
    }
    if (!isLoud) {
        return false;
    }

    makeFingerprint(current);
    for (size_t bin = 0; bin < BINS; bin++) {
        lastSimilarity += current[bin] * learned[bin];
    }

    if (lastSimilarity < SIMILARITY_LIMIT) {
        return false;
    }
    waitBlocks = static_cast<uint32_t>(WAIT_AFTER_RING * sampleRate / BLOCK_SIZE);
    return true;
}
