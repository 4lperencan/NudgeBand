#include "detector.h"

#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct WavFile {
    uint32_t sampleRate = 0;
    std::vector<int16_t> samples;
};

bool loadWav(const std::string& path, WavFile& wav) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        return false;
    }

    uint16_t channels = 0;
    file.seekg(22);
    file.read(reinterpret_cast<char*>(&channels), sizeof(channels));

    file.seekg(24);
    file.read(reinterpret_cast<char*>(&wav.sampleRate), sizeof(wav.sampleRate));

    uint16_t bits = 0;
    file.seekg(34);
    file.read(reinterpret_cast<char*>(&bits), sizeof(bits));

    uint32_t dataSize = 0;
    file.seekg(40);
    file.read(reinterpret_cast<char*>(&dataSize), sizeof(dataSize));

    if (!file || channels != 1 || bits != 16) {
        return false;
    }

    wav.samples.resize(dataSize / sizeof(int16_t));
    file.seekg(44);
    file.read(reinterpret_cast<char*>(wav.samples.data()), dataSize);

    return static_cast<bool>(file);
}

int countAlarms(const WavFile& wav) {
    AlarmDetector detector(wav.sampleRate);
    int alarms = 0;
    for (size_t start = 0; start + BLOCK_SIZE <= wav.samples.size(); start += BLOCK_SIZE) {
        if (detector.processBlock(&wav.samples[start])) {
            alarms++;
        }
    }
    return alarms;
}

struct TestSound {
    std::string name;
    int expected;
};

int main() {
    const std::string folder = "/Users/alperencan/Start Semester Final Project/code/alarm-detector/samples/";
    const std::vector<TestSound> tests = {
        {"smoke-alarm", 7},
        {"alarm-1m", 2},
        {"alarm-room", 4},
        {"speech", 0},
        {"crowd", 0},
        {"music", 0},
        {"microwave", 0},
        {"alarm-clock", 0},
        {"truck", 0},
        {"co-alarm", 0},
    };

    int passed = 0;
    for (const TestSound& test : tests) {
        WavFile wav;
        if (!loadWav(folder + test.name + ".wav", wav)) {
            std::cout << "Could not read " << test.name << std::endl;
            continue;
        }

        int alarms = countAlarms(wav);
        bool ok = alarms == test.expected;
        if (ok) {
            passed++;
        }
        std::cout << (ok ? "PASS  " : "FAIL  ") << test.name << ": " << alarms
            << " alarms, expected " << test.expected << std::endl;
    }

    std::cout << passed << " of " << tests.size() << " passed" << std::endl;
    return 0;
}
