#include "doorbell.h"
#include "wav.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <random>
#include <string>
#include <vector>

const std::string FOLDER = "/Users/alperencan/Start Semester Final Project/code/alarm-detector/samples/";

size_t learnDoorbell(DoorbellDetector& detector, const WavFile& wav, size_t from = 0, size_t maxBlocks = 0) {
    detector.startLearning();
    size_t fed = 0;
    for (size_t start = from; start + BLOCK_SIZE <= wav.samples.size(); start += BLOCK_SIZE) {
        if (maxBlocks > 0 && fed >= maxBlocks) {
            break;
        }
        fed++;
        if (detector.learnBlock(&wav.samples[start])) {
            return start + BLOCK_SIZE;
        }
    }
    return 0;
}

void feedQuiet(DoorbellDetector& detector, uint32_t sampleRate, float seconds) {
    std::vector<int16_t> silence(BLOCK_SIZE, 0);
    size_t blocks = static_cast<size_t>(seconds * sampleRate / BLOCK_SIZE + 0.5f);
    for (size_t i = 0; i < blocks; i++) {
        detector.processBlock(silence.data());
    }
}

int countRings(DoorbellDetector& detector, const WavFile& wav, size_t from, float& highest) {
    feedQuiet(detector, wav.sampleRate, 4.0f);
    int rings = 0;
    highest = 0;
    for (size_t start = from; start + BLOCK_SIZE <= wav.samples.size(); start += BLOCK_SIZE) {
        if (detector.processBlock(&wav.samples[start])) {
            rings++;
        }
        highest = std::max(highest, detector.similarity());
    }
    return rings;
}

int16_t clampSample(float value) {
    return static_cast<int16_t>(std::max(-32768.0f, std::min(32767.0f, value)));
}

float loudness(const WavFile& wav, size_t start, size_t size) {
    double total = 0;
    for (size_t i = start; i < start + size; i++) {
        total += static_cast<double>(wav.samples[i]) * wav.samples[i];
    }
    return std::sqrt(total / size);
}

WavFile addTalking(const WavFile& bell, const WavFile& crowd, size_t learnedUntil) {
    const size_t second = bell.sampleRate / 2;
    float volume = 0.5f * loudness(bell, learnedUntil - second, second) / loudness(crowd, 0, 10 * crowd.sampleRate);

    WavFile mixed = bell;
    for (size_t i = 0; i < mixed.samples.size(); i++) {
        float value = 0.6f * (bell.samples[i] + volume * crowd.samples[i]);
        mixed.samples[i] = clampSample(value);
    }
    return mixed;
}

WavFile scaleVolume(const WavFile& wav, float factor) {
    WavFile scaled = wav;
    for (size_t i = 0; i < scaled.samples.size(); i++) {
        scaled.samples[i] = clampSample(wav.samples[i] * factor);
    }
    return scaled;
}

WavFile addWhiteNoise(const WavFile& wav, size_t signalStart, size_t signalSize, float snrDb, uint32_t seed) {
    float signalLevel = loudness(wav, signalStart, signalSize);
    float noiseLevel = signalLevel / std::pow(10.0f, snrDb / 20.0f);
    std::mt19937 generator(seed);
    std::normal_distribution<float> distribution(0.0f, noiseLevel);

    WavFile noisy = wav;
    for (size_t i = 0; i < noisy.samples.size(); i++) {
        noisy.samples[i] = clampSample(wav.samples[i] + distribution(generator));
    }
    return noisy;
}

WavFile addEcho(const WavFile& wav, float delaySeconds, float decay) {
    size_t delaySamples = static_cast<size_t>(delaySeconds * wav.sampleRate);
    WavFile echoed = wav;
    for (size_t i = delaySamples; i < echoed.samples.size(); i++) {
        echoed.samples[i] = clampSample(wav.samples[i] + decay * wav.samples[i - delaySamples]);
    }
    return echoed;
}

bool report(const std::string& name, int rings, bool shouldRing, float highest) {
    bool ok = (rings > 0) == shouldRing;
    std::cout << (ok ? "  PASS  " : "  FAIL  ") << name << ": " << rings
        << " rings, highest similarity " << highest << std::endl;
    return ok;
}

bool reportBool(const std::string& name, bool ok) {
    std::cout << (ok ? "  PASS  " : "  FAIL  ") << name << std::endl;
    return ok;
}

int main() {
    const std::vector<std::string> doorbells = {"doorbell-apartment", "doorbell-electronic", "doorbell-classic"};
    const std::vector<std::string> otherSounds = {
        "speech", "crowd", "music", "microwave", "alarm-clock", "truck", "co-alarm",
        "smoke-alarm", "alarm-1m", "alarm-room"
    };

    WavFile crowd;
    if (!loadWav(FOLDER + "crowd.wav", crowd)) {
        std::cout << "Could not read crowd" << std::endl;
        return 1;
    }

    int passed = 0;
    int total = 0;
    for (const std::string& name : doorbells) {
        WavFile bell;
        if (!loadWav(FOLDER + name + ".wav", bell)) {
            std::cout << "Could not read " << name << std::endl;
            continue;
        }

        DoorbellDetector detector(bell.sampleRate);
        size_t learnedUntil = learnDoorbell(detector, bell);
        bool isClassic = name == "doorbell-classic";
        std::cout << "Learned: " << name
            << (isClassic ? " (only one ring in file, tests use same recording)" : "") << std::endl;
        if (learnedUntil == 0) {
            std::cout << "  FAIL  no doorbell heard" << std::endl;
            total++;
            continue;
        }

        float highest = 0;
        int rings = 0;
        size_t testFrom = isClassic ? 0 : learnedUntil + 2 * bell.sampleRate / 2;
        std::string suffix = isClassic ? " (same recording)" : "";

        if (!isClassic) {
            rings = countRings(detector, bell, testFrom, highest);
            passed += report("second ring", rings, true, highest);
            total++;
        }

        rings = countRings(detector, addTalking(bell, crowd, learnedUntil), 0, highest);
        passed += report("same ring with talking", rings, true, highest);
        total++;

        size_t signalSize = bell.sampleRate / 2;
        size_t signalStart = learnedUntil - signalSize;

        rings = countRings(detector, scaleVolume(bell, 0.3f), testFrom, highest);
        passed += report("volume x0.3" + suffix, rings, true, highest);
        total++;

        rings = countRings(detector, scaleVolume(bell, 0.1f), testFrom, highest);
        passed += report("volume x0.1" + suffix, rings, true, highest);
        total++;

        rings = countRings(detector, addWhiteNoise(bell, signalStart, signalSize, 10.0f, 12345), testFrom, highest);
        passed += report("white noise 10 dB SNR" + suffix, rings, true, highest);
        total++;

        rings = countRings(detector, addWhiteNoise(bell, signalStart, signalSize, 6.0f, 12345), testFrom, highest);
        passed += report("white noise 6 dB SNR" + suffix, rings, true, highest);
        total++;

        rings = countRings(detector, addEcho(bell, 0.04f, 0.5f), testFrom, highest);
        passed += report("simple echo" + suffix, rings, true, highest);
        total++;

        std::vector<std::string> others = otherSounds;
        for (const std::string& other : doorbells) {
            if (other != name) {
                others.push_back(other);
            }
        }
        for (const std::string& other : others) {
            WavFile wav;
            if (!loadWav(FOLDER + other + ".wav", wav)) {
                std::cout << "Could not read " << other << std::endl;
                continue;
            }
            rings = countRings(detector, wav, 0, highest);
            passed += report(other, rings, false, highest);
            total++;
        }
    }

    std::cout << "Rejected learning checks" << std::endl;
    {
        WavFile speech;
        WavFile music;
        WavFile electronic;
        if (loadWav(FOLDER + "speech.wav", speech) &&
            loadWav(FOLDER + "music.wav", music) &&
            loadWav(FOLDER + "doorbell-electronic.wav", electronic)) {
            size_t limit15s = static_cast<size_t>(15.0f * speech.sampleRate / BLOCK_SIZE + 0.5f);

            DoorbellDetector speechDet(speech.sampleRate);
            passed += reportBool("reject learning speech.wav", learnDoorbell(speechDet, speech, 0, limit15s) == 0);
            total++;

            DoorbellDetector crowdDet(crowd.sampleRate);
            passed += reportBool("reject learning crowd.wav", learnDoorbell(crowdDet, crowd, 0, limit15s) == 0);
            total++;

            DoorbellDetector musicDet(music.sampleRate);
            passed += reportBool("reject learning music.wav (from 5 s)",
                learnDoorbell(musicDet, music, 5 * music.sampleRate, limit15s) == 0);
            total++;

            DoorbellDetector contDet(speech.sampleRate);
            contDet.startLearning();
            bool acceptedSpeech = false;
            size_t speechBlocks = static_cast<size_t>(4.0f * speech.sampleRate / BLOCK_SIZE);
            for (size_t b = 0; b < speechBlocks && (b + 1) * BLOCK_SIZE <= speech.samples.size(); b++) {
                if (contDet.learnBlock(&speech.samples[b * BLOCK_SIZE])) {
                    acceptedSpeech = true;
                    break;
                }
            }
            std::vector<int16_t> silence(BLOCK_SIZE, 0);
            size_t quietBlocks = static_cast<size_t>(1.5f * speech.sampleRate / BLOCK_SIZE);
            for (size_t b = 0; b < quietBlocks; b++) {
                contDet.learnBlock(silence.data());
            }
            bool learnedAfter = false;
            for (size_t s = 0; s + BLOCK_SIZE <= electronic.samples.size(); s += BLOCK_SIZE) {
                if (contDet.learnBlock(&electronic.samples[s])) {
                    learnedAfter = true;
                    break;
                }
            }
            passed += reportBool("continue learning doorbell after rejected speech", !acceptedSpeech && learnedAfter);
            total++;
        }
    }

    std::cout << passed << " of " << total << " passed" << std::endl;
    return 0;
}
