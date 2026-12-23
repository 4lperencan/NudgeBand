#include "detector.h"
#include "wav.h"

#include <iostream>
#include <string>
#include <vector>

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
