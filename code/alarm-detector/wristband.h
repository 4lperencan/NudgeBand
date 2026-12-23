#pragma once

#include <cstdint>

#include "detector.h"
#include "doorbell.h"

class Wristband {
public:
    enum class State { Listening, Alarm, Muted, Learning, Doorbell };

    explicit Wristband(uint32_t sampleRate);
    bool processBlock(const int16_t* samples, bool buttonPressed);
    State state() const;
    bool hasLearnedDoorbell() const;
    const float* doorbellFingerprint() const;
    size_t doorbellFingerprintSize() const;
    bool loadDoorbell(const float* fingerprint, size_t size);
    bool takeNewDoorbell();

private:
    uint32_t blocksFor(float seconds) const;
    bool debounce(bool pressed);
    void enter(State next);
    void startPulses(uint32_t count);
    void updateMotor();

    uint32_t sampleRate;
    uint32_t blockCount = 0;

    AlarmDetector alarm;
    DoorbellDetector doorbell;

    State current = State::Listening;
    bool motorOn = false;

    bool buttonDown = false;
    bool buttonWasDown = false;
    uint32_t buttonStable = 0;
    uint32_t pressStartBlock = 0;
    bool holdHandled = false;
    bool alarmPressStarted = false;

    uint32_t alarmPatternStart = 0;
    uint32_t mutedStart = 0;
    uint32_t learningStart = 0;
    uint32_t skipLearningBlocks = 0;
    uint32_t ignoreDoorbellBlocks = 0;

    uint32_t pulseCount = 0;
    bool pulseOn = false;
    uint32_t pulseStart = 0;

    bool newDoorbell = false;
};
