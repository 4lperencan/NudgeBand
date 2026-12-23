#include "doorbell.h"
#include "wav.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

const std::string FOLDER = "/Users/alperencan/Start Semester Final Project/code/alarm-detector/samples/";

size_t learnDoorbell(DoorbellDetector& detector, const WavFile& wav) {
    detector.startLearning();
    for (size_t start = 0; start + BLOCK_SIZE <= wav.samples.size(); start += BLOCK_SIZE) {
        if (detector.learnBlock(&wav.samples[start])) {
            return start + BLOCK_SIZE;
        }
    }
    return 0;
}

int countRings(DoorbellDetector& detector, const WavFile& wav, size_t from, float& highest) {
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
        mixed.samples[i] = std::max(-32768.0f, std::min(32767.0f, value));
    }
    return mixed;
}

bool report(const std::string& name, int rings, bool shouldRing, float highest) {
    bool ok = (rings > 0) == shouldRing;
    std::cout << (ok ? "  PASS  " : "  FAIL  ") << name << ": " << rings
        << " rings, highest similarity " << highest << std::endl;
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
        std::cout << "Learned: " << name << std::endl;
        if (learnedUntil == 0) {
            std::cout << "  FAIL  no doorbell heard" << std::endl;
            total++;
            continue;
        }

        float highest = 0;
        int rings = 0;
        if (name != "doorbell-classic") {
            rings = countRings(detector, bell, learnedUntil + 2 * bell.sampleRate / 2, highest);
            passed += report("second ring", rings, true, highest);
            total++;
        }

        rings = countRings(detector, addTalking(bell, crowd, learnedUntil), 0, highest);
        passed += report("same ring with talking", rings, true, highest);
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

    std::cout << passed << " of " << total << " passed" << std::endl;
    return 0;
}
