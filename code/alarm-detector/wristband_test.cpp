#include "wristband.h"
#include "wav.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

const uint32_t RATE = 22050;
const std::string FOLDER = "/Users/alperencan/Start Semester Final Project/code/alarm-detector/samples/";

uint32_t blocksFor(float seconds) {
    return static_cast<uint32_t>(seconds * RATE / BLOCK_SIZE + 0.5f);
}

float loudness(const int16_t* samples, size_t size) {
    double total = 0;
    for (size_t i = 0; i < size; i++) {
        total += static_cast<double>(samples[i]) * samples[i];
    }
    return std::sqrt(total / size);
}

struct FeedResult {
    size_t pulses = 0;
    Wristband::State lastState = Wristband::State::Listening;
};

const std::vector<int16_t> SILENCE(BLOCK_SIZE, 0);

FeedResult feedSilence(Wristband& wrist, size_t blocks, bool button) {
    FeedResult result;
    bool wasOn = false;
    for (size_t i = 0; i < blocks; i++) {
        bool on = wrist.processBlock(SILENCE.data(), button);
        if (on && !wasOn) {
            result.pulses++;
        }
        wasOn = on;
        result.lastState = wrist.state();
    }
    return result;
}

FeedResult feedWavUntil(Wristband& wrist, const WavFile& wav, bool button,
                        Wristband::State target, size_t maxBlocks) {
    FeedResult result;
    bool wasOn = false;
    size_t blocks = wav.samples.size() / BLOCK_SIZE;
    if (blocks > maxBlocks) {
        blocks = maxBlocks;
    }
    for (size_t b = 0; b < blocks; b++) {
        bool on = wrist.processBlock(&wav.samples[b * BLOCK_SIZE], button);
        if (on && !wasOn) {
            result.pulses++;
        }
        wasOn = on;
        result.lastState = wrist.state();
        if (result.lastState == target) {
            break;
        }
    }
    return result;
}

bool driveToAlarm(Wristband& wrist, const WavFile& smoke) {
    size_t blocks = smoke.samples.size() / BLOCK_SIZE;
    for (size_t b = 0; b < blocks; b++) {
        wrist.processBlock(&smoke.samples[b * BLOCK_SIZE], false);
        if (wrist.state() == Wristband::State::Alarm) {
            return true;
        }
    }
    return false;
}

bool report(const std::string& name, bool ok) {
    std::cout << (ok ? "  PASS  " : "  FAIL  ") << name << std::endl;
    return ok;
}

int main() {
    WavFile smoke;
    WavFile bell;
    WavFile apartment;
    WavFile classic;
    WavFile speech;
    WavFile crowd;
    WavFile music;
    if (!loadWav(FOLDER + "smoke-alarm.wav", smoke) ||
        !loadWav(FOLDER + "doorbell-electronic.wav", bell) ||
        !loadWav(FOLDER + "doorbell-apartment.wav", apartment) ||
        !loadWav(FOLDER + "doorbell-classic.wav", classic) ||
        !loadWav(FOLDER + "speech.wav", speech) ||
        !loadWav(FOLDER + "crowd.wav", crowd) ||
        !loadWav(FOLDER + "music.wav", music)) {
        std::cout << "Could not read samples" << std::endl;
        return 1;
    }

    int passed = 0;
    int total = 0;

    {
        Wristband wrist(RATE);
        size_t blocks = smoke.samples.size() / BLOCK_SIZE;
        size_t firstBeep = static_cast<size_t>(-1);
        size_t alarmBlock = static_cast<size_t>(-1);
        for (size_t b = 0; b < blocks; b++) {
            if (firstBeep == static_cast<size_t>(-1) &&
                loudness(&smoke.samples[b * BLOCK_SIZE], BLOCK_SIZE) > 300.0f) {
                firstBeep = b;
            }
            wrist.processBlock(&smoke.samples[b * BLOCK_SIZE], false);
            if (wrist.state() == Wristband::State::Alarm) {
                alarmBlock = b;
                break;
            }
        }
        bool ok = firstBeep != static_cast<size_t>(-1) &&
                  alarmBlock != static_cast<size_t>(-1) &&
                  alarmBlock - firstBeep <= blocksFor(6.0f);
        std::cout << "  smoke alarm: alarm at block " << alarmBlock
                  << ", first beep at " << firstBeep
                  << ", gap " << (alarmBlock - firstBeep) << " blocks" << std::endl;
        passed += report("smoke alarm -> Alarm within 6 s of first beep", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        bool ok = driveToAlarm(wrist, smoke);
        if (ok) {
            size_t onInLastSecond = 0;
            for (size_t i = 0; i < blocksFor(30.0f); i++) {
                bool on = wrist.processBlock(SILENCE.data(), false);
                if (i >= blocksFor(30.0f) - blocksFor(1.0f) && on) {
                    onInLastSecond++;
                }
            }
            ok = wrist.state() == Wristband::State::Alarm && onInLastSecond > 0;
        }
        passed += report("vibration continues 30 s without a press", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        bool ok = driveToAlarm(wrist, smoke);
        if (ok) {
            feedSilence(wrist, 4, true);
            feedSilence(wrist, 4, false);
            ok = wrist.state() == Wristband::State::Muted;
        }
        passed += report("press -> Muted", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        bool ok = driveToAlarm(wrist, smoke);
        if (ok) {
            feedSilence(wrist, 4, true);
            feedSilence(wrist, 4, false);
            ok = wrist.state() == Wristband::State::Muted;
        }
        if (ok) {
            feedSilence(wrist, blocksFor(60.0f), false);
            ok = wrist.state() == Wristband::State::Listening;
        }
        if (ok) {
            ok = driveToAlarm(wrist, smoke);
        }
        passed += report("alarm still sounding after 60 s -> Alarm again", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        feedSilence(wrist, blocksFor(1.0f), false);
        bool inLearning = wrist.state() == Wristband::State::Learning;
        FeedResult learn = feedWavUntil(wrist, bell, false, Wristband::State::Listening, blocksFor(20.0f));
        bool learned = inLearning && learn.lastState == Wristband::State::Listening;
        size_t successPulses = feedSilence(wrist, blocksFor(2.0f), false).pulses;
        feedSilence(wrist, blocksFor(2.0f), false);
        FeedResult rec = feedWavUntil(wrist, bell, false, Wristband::State::Doorbell, blocksFor(20.0f));
        bool recognised = rec.lastState == Wristband::State::Doorbell;
        std::cout << "  learn: in learning " << inLearning
                  << ", learned " << learned
                  << ", success pulses " << successPulses
                  << ", recognised " << recognised << std::endl;
        bool ok = learned && successPulses == 2 && recognised;
        passed += report("learn doorbell-electronic then recognise it", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        feedSilence(wrist, blocksFor(1.0f), false);
        bool inLearning = wrist.state() == Wristband::State::Learning;
        FeedResult result = feedSilence(wrist, blocksFor(15.0f), false);
        std::cout << "  timeout: in learning " << inLearning
                  << ", pulses " << result.pulses
                  << ", state " << static_cast<int>(result.lastState) << std::endl;
        bool ok = inLearning && result.lastState == Wristband::State::Listening && result.pulses == 3;
        passed += report("15 s timeout gives three pulses", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        feedSilence(wrist, blocksFor(1.0f), false);
        bool inLearning = wrist.state() == Wristband::State::Learning;
        bool wentToAlarm = false;
        bool learnedDuringAlarm = false;
        size_t blocks = smoke.samples.size() / BLOCK_SIZE;
        for (size_t b = 0; b < blocks; b++) {
            wrist.processBlock(&smoke.samples[b * BLOCK_SIZE], false);
            if (wrist.state() == Wristband::State::Alarm) {
                wentToAlarm = true;
                break;
            }
            if (wrist.state() == Wristband::State::Listening) {
                learnedDuringAlarm = true;
                break;
            }
        }
        std::cout << "  smoke during learning: in learning " << inLearning
                  << ", went to alarm " << wentToAlarm
                  << ", learned during alarm " << learnedDuringAlarm << std::endl;
        bool ok = inLearning && wentToAlarm && !learnedDuringAlarm;
        passed += report("smoke alarm during Learning -> Alarm and is not learned", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        bool crowdOk = true;
        size_t blocks = crowd.samples.size() / BLOCK_SIZE;
        for (size_t b = 0; b < blocks; b++) {
            bool on = wrist.processBlock(&crowd.samples[b * BLOCK_SIZE], false);
            if (on || wrist.state() != Wristband::State::Listening) {
                crowdOk = false;
                break;
            }
        }
        bool musicOk = true;
        blocks = music.samples.size() / BLOCK_SIZE;
        for (size_t b = 0; b < blocks; b++) {
            bool on = wrist.processBlock(&music.samples[b * BLOCK_SIZE], false);
            if (on || wrist.state() != Wristband::State::Listening) {
                musicOk = false;
                break;
            }
        }
        passed += report("crowd.wav and music.wav give no vibration", crowdOk && musicOk);
        total++;
    }

    {
        Wristband wrist(RATE);
        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        bool inLearning = wrist.state() == Wristband::State::Learning;
        FeedResult toAlarm = feedWavUntil(wrist, smoke, true, Wristband::State::Alarm,
                                          smoke.samples.size() / BLOCK_SIZE);
        bool reachedAlarm = toAlarm.lastState == Wristband::State::Alarm;
        feedSilence(wrist, 10, false);
        bool stillAlarmAfterRelease = wrist.state() == Wristband::State::Alarm;
        feedSilence(wrist, 4, true);
        feedSilence(wrist, 4, false);
        bool mutedAfterNewPress = wrist.state() == Wristband::State::Muted;
        bool ok = inLearning && reachedAlarm && stillAlarmAfterRelease && mutedAfterNewPress;
        passed += report("release of pre-alarm press does not mute Alarm", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        feedSilence(wrist, blocksFor(0.5f), false);
        bool inLearning = wrist.state() == Wristband::State::Learning;

        const float pi = 3.14159265f;
        std::vector<int16_t> toneBlock(BLOCK_SIZE);
        uint32_t sampleIndex = 0;
        size_t toneBlocks = blocksFor(16.0f);
        size_t pulses = 0;
        bool wasOn = false;
        for (size_t b = 0; b < toneBlocks; b++) {
            for (size_t i = 0; i < BLOCK_SIZE; i++) {
                float phase = 3200.0f * (sampleIndex % RATE) / RATE;
                toneBlock[i] = static_cast<int16_t>(7000.0f * std::sin(2.0f * pi * phase));
                sampleIndex++;
            }
            bool on = wrist.processBlock(toneBlock.data(), false);
            if (on && !wasOn) {
                pulses++;
            }
            wasOn = on;
        }
        FeedResult tail = feedSilence(wrist, blocksFor(2.0f), false);
        pulses += tail.pulses;
        bool ok = inLearning && wrist.state() == Wristband::State::Listening && pulses == 3;
        passed += report("constant 3 kHz tone still times out Learning after 15 s", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        feedSilence(wrist, blocksFor(1.0f), false);
        bool inLearning = wrist.state() == Wristband::State::Learning;

        size_t blocks = classic.samples.size() / BLOCK_SIZE;
        size_t learnBlock = static_cast<size_t>(-1);
        for (size_t b = 0; b < blocks; b++) {
            wrist.processBlock(&classic.samples[b * BLOCK_SIZE], false);
            if (wrist.state() == Wristband::State::Listening) {
                learnBlock = b;
                break;
            }
        }
        bool triggeredEarly = false;
        size_t endCheck = learnBlock + blocksFor(3.0f);
        if (endCheck > blocks) {
            endCheck = blocks;
        }
        for (size_t b = learnBlock + 1; learnBlock != static_cast<size_t>(-1) && b < endCheck; b++) {
            wrist.processBlock(&classic.samples[b * BLOCK_SIZE], false);
            if (wrist.state() == Wristband::State::Doorbell) {
                triggeredEarly = true;
                break;
            }
        }
        bool ok = inLearning && learnBlock != static_cast<size_t>(-1) && !triggeredEarly;
        passed += report("rest of classic ring does not trigger Doorbell within 3 s", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        feedSilence(wrist, blocksFor(1.0f), false);
        bool inLearning = wrist.state() == Wristband::State::Learning;

        size_t blocks = apartment.samples.size() / BLOCK_SIZE;
        size_t learnBlock = static_cast<size_t>(-1);
        for (size_t b = 0; b < blocks; b++) {
            wrist.processBlock(&apartment.samples[b * BLOCK_SIZE], false);
            if (wrist.state() == Wristband::State::Listening) {
                learnBlock = b;
                break;
            }
        }
        bool triggeredEarly = false;
        bool triggeredSecond = false;
        for (size_t b = learnBlock + 1; learnBlock != static_cast<size_t>(-1) && b < blocks; b++) {
            wrist.processBlock(&apartment.samples[b * BLOCK_SIZE], false);
            if (wrist.state() == Wristband::State::Doorbell) {
                if (b - learnBlock <= blocksFor(3.0f)) {
                    triggeredEarly = true;
                } else {
                    triggeredSecond = true;
                }
            }
        }
        bool ok = inLearning && learnBlock != static_cast<size_t>(-1) && !triggeredEarly && triggeredSecond;
        passed += report("apartment ring ignored for 3 s then second ring triggers Doorbell", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        feedSilence(wrist, blocksFor(1.0f), false);
        FeedResult learn = feedWavUntil(wrist, bell, false, Wristband::State::Listening, blocksFor(20.0f));
        feedSilence(wrist, blocksFor(4.0f), false);

        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        feedSilence(wrist, blocksFor(1.0f), false);
        bool enteredSecondLearn = wrist.state() == Wristband::State::Learning;
        FeedResult timeout = feedSilence(wrist, blocksFor(16.0f), false);
        bool timedOut = timeout.lastState == Wristband::State::Listening && timeout.pulses == 3;

        FeedResult rec = feedWavUntil(wrist, bell, false, Wristband::State::Doorbell, blocksFor(20.0f));
        bool ok = learn.lastState == Wristband::State::Listening &&
                  enteredSecondLearn && timedOut && rec.lastState == Wristband::State::Doorbell;
        passed += report("failed learning keeps previously learned doorbell", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        feedSilence(wrist, blocksFor(1.0f), false);
        bool inLearning = wrist.state() == Wristband::State::Learning;

        size_t maxBlocks = blocksFor(15.5f);
        size_t blocks = crowd.samples.size() / BLOCK_SIZE;
        if (blocks > maxBlocks) {
            blocks = maxBlocks;
        }
        bool leftEarly = false;
        size_t pulses = 0;
        bool wasOn = false;
        for (size_t b = 0; b < blocks; b++) {
            bool on = wrist.processBlock(&crowd.samples[b * BLOCK_SIZE], false);
            if (on && !wasOn) {
                pulses++;
            }
            wasOn = on;
            if (wrist.state() != Wristband::State::Learning && b + 1 < blocksFor(13.0f)) {
                leftEarly = true;
                break;
            }
        }
        FeedResult tail = feedSilence(wrist, blocksFor(2.0f), false);
        pulses += tail.pulses;
        bool ok = inLearning && !leftEarly && wrist.state() == Wristband::State::Listening && pulses == 3;
        passed += report("crowd.wav rejected during Learning and times out with 3 pulses", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        feedSilence(wrist, blocksFor(1.0f), false);
        bool inLearning = wrist.state() == Wristband::State::Learning;

        size_t speechBlocks = blocksFor(4.0f);
        bool rejectedSpeech = true;
        for (size_t b = 0; b < speechBlocks && (b + 1) * BLOCK_SIZE <= speech.samples.size(); b++) {
            wrist.processBlock(&speech.samples[b * BLOCK_SIZE], false);
            if (wrist.state() != Wristband::State::Learning) {
                rejectedSpeech = false;
                break;
            }
        }
        feedSilence(wrist, blocksFor(1.5f), false);
        bool stillLearning = wrist.state() == Wristband::State::Learning;
        FeedResult learn = feedWavUntil(wrist, bell, false, Wristband::State::Listening, blocksFor(8.0f));
        FeedResult confirm = feedSilence(wrist, blocksFor(2.0f), false);
        bool ok = inLearning && rejectedSpeech && stillLearning &&
                  learn.lastState == Wristband::State::Listening && confirm.pulses == 2;
        passed += report("after rejected speech Learning continues and learns doorbell", ok);
        total++;
    }

    {
        Wristband first(RATE);
        feedSilence(first, blocksFor(3.0f) + 10, true);
        feedSilence(first, blocksFor(1.0f), false);
        FeedResult learn = feedWavUntil(first, bell, false, Wristband::State::Listening, blocksFor(20.0f));
        bool learned = learn.lastState == Wristband::State::Listening;

        std::vector<float> copy(first.doorbellFingerprintSize());
        const float* src = first.doorbellFingerprint();
        for (size_t i = 0; i < copy.size(); i++) {
            copy[i] = src[i];
        }

        Wristband second(RATE);
        bool loaded = second.loadDoorbell(copy.data(), copy.size());
        FeedResult rec = feedWavUntil(second, bell, false, Wristband::State::Doorbell, blocksFor(20.0f));
        bool recognised = rec.lastState == Wristband::State::Doorbell;
        bool ok = learned && loaded && recognised;
        passed += report("copy learned fingerprint to a new Wristband then recognise", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        size_t size = wrist.doorbellFingerprintSize();
        std::vector<float> unit(size, 0.0f);
        unit[0] = 1.0f;

        std::vector<float> wrongSize(size - 1, 0.0f);
        std::vector<float> negative = unit;
        negative[1] = -0.5f;
        std::vector<float> nan = unit;
        nan[1] = std::numeric_limits<float>::quiet_NaN();
        std::vector<float> inf = unit;
        inf[1] = std::numeric_limits<float>::infinity();
        std::vector<float> badLength(size, 2.0f);

        bool ok = !wrist.loadDoorbell(wrongSize.data(), wrongSize.size()) &&
                  !wrist.loadDoorbell(negative.data(), negative.size()) &&
                  !wrist.loadDoorbell(nan.data(), nan.size()) &&
                  !wrist.loadDoorbell(inf.data(), inf.size()) &&
                  !wrist.loadDoorbell(badLength.data(), badLength.size()) &&
                  !wrist.hasLearnedDoorbell();
        passed += report("invalid fingerprint data is rejected and changes nothing", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        feedSilence(wrist, blocksFor(1.0f), false);
        bool before = wrist.takeNewDoorbell();
        FeedResult learn = feedWavUntil(wrist, bell, false, Wristband::State::Listening, blocksFor(20.0f));
        bool learned = learn.lastState == Wristband::State::Listening;
        bool first = wrist.takeNewDoorbell();
        bool second = wrist.takeNewDoorbell();
        bool ok = !before && learned && first && !second;
        passed += report("new doorbell signal true exactly once after learning", ok);
        total++;
    }

    {
        Wristband wrist(RATE);
        feedSilence(wrist, blocksFor(3.0f) + 10, true);
        feedSilence(wrist, blocksFor(1.0f), false);
        bool inLearning = wrist.state() == Wristband::State::Learning;
        FeedResult timeout = feedSilence(wrist, blocksFor(15.0f), false);
        bool timedOut = timeout.lastState == Wristband::State::Listening && timeout.pulses == 3;
        bool signal = wrist.takeNewDoorbell();
        bool ok = inLearning && timedOut && !signal;
        passed += report("new doorbell signal stays false after failed learning", ok);
        total++;
    }

    std::cout << passed << " of " << total << " passed" << std::endl;
    return 0;
}
