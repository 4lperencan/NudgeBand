#include "wristband.h"

namespace {
const float ALARM_ON = 0.8f;
const float ALARM_OFF = 0.2f;
const float PULSE_TIME = 0.2f;
const float HOLD_TIME = 3.0f;
const float MUTED_TIME = 60.0f;
const float LEARN_TIME = 15.0f;
const float TONE_SKIP_TIME = 0.25f;
const float LEARN_COOLDOWN_TIME = 3.0f;
}

Wristband::Wristband(uint32_t rate) : sampleRate(rate), alarm(rate), doorbell(rate) {
}

Wristband::State Wristband::state() const {
    return current;
}

bool Wristband::hasLearnedDoorbell() const {
    return doorbell.hasLearned();
}

const float* Wristband::doorbellFingerprint() const {
    return doorbell.learnedFingerprint();
}

size_t Wristband::doorbellFingerprintSize() const {
    return doorbell.learnedSize();
}

bool Wristband::loadDoorbell(const float* fingerprint, size_t size) {
    return doorbell.loadFingerprint(fingerprint, size);
}

bool Wristband::takeNewDoorbell() {
    bool result = newDoorbell;
    newDoorbell = false;
    return result;
}

uint32_t Wristband::blocksFor(float seconds) const {
    return static_cast<uint32_t>(seconds * sampleRate / BLOCK_SIZE + 0.5f);
}

bool Wristband::debounce(bool pressed) {
    if (pressed == buttonDown) {
        buttonStable = 0;
    } else {
        buttonStable++;
        if (buttonStable >= 2) {
            buttonDown = pressed;
            buttonStable = 0;
        }
    }
    return buttonDown;
}

void Wristband::enter(State next) {
    current = next;
    pulseCount = 0;
    motorOn = false;
    switch (next) {
    case State::Alarm:
        alarmPatternStart = blockCount;
        alarmPressStarted = false;
        ignoreDoorbellBlocks = 0;
        break;
    case State::Muted:
        mutedStart = blockCount;
        alarm.reset();
        break;
    case State::Learning:
        learningStart = blockCount;
        skipLearningBlocks = 0;
        ignoreDoorbellBlocks = 0;
        doorbell.startLearning();
        break;
    case State::Listening:
    case State::Doorbell:
        break;
    }
}

void Wristband::startPulses(uint32_t count) {
    pulseCount = count;
    pulseOn = true;
    pulseStart = blockCount;
}

void Wristband::updateMotor() {
    if (current == State::Alarm) {
        uint32_t period = blocksFor(ALARM_ON + ALARM_OFF);
        uint32_t on = blocksFor(ALARM_ON);
        uint32_t phase = (blockCount - alarmPatternStart) % period;
        motorOn = phase < on;
    } else if (pulseCount > 0) {
        uint32_t elapsed = blockCount - pulseStart;
        if (pulseOn) {
            motorOn = true;
            if (elapsed >= blocksFor(PULSE_TIME)) {
                pulseOn = false;
                pulseStart = blockCount;
            }
        } else {
            motorOn = false;
            if (elapsed >= blocksFor(PULSE_TIME)) {
                pulseCount--;
                if (pulseCount > 0) {
                    pulseOn = true;
                    pulseStart = blockCount;
                }
            }
        }
    } else {
        motorOn = false;
    }
}

bool Wristband::processBlock(const int16_t* samples, bool buttonPressed) {
    bool button = debounce(buttonPressed);
    bool rising = button && !buttonWasDown;
    bool falling = !button && buttonWasDown;

    if (rising) {
        pressStartBlock = blockCount;
        holdHandled = false;
    }

    updateMotor();

    if (current == State::Doorbell && pulseCount == 0) {
        enter(State::Listening);
    }

    switch (current) {
    case State::Listening: {
        if (alarm.processBlock(samples)) {
            enter(State::Alarm);
            break;
        }
        if (ignoreDoorbellBlocks > 0) {
            ignoreDoorbellBlocks--;
        } else if (doorbell.processBlock(samples)) {
            enter(State::Doorbell);
            startPulses(2);
        }
        if (button && !holdHandled && blockCount - pressStartBlock >= blocksFor(HOLD_TIME)) {
            holdHandled = true;
            enter(State::Learning);
            startPulses(1);
        }
        break;
    }
    case State::Alarm: {
        if (rising) {
            alarmPressStarted = true;
        }
        if (falling && alarmPressStarted) {
            alarmPressStarted = false;
            enter(State::Muted);
        }
        break;
    }
    case State::Muted: {
        if (blockCount - mutedStart >= blocksFor(MUTED_TIME)) {
            doorbell.resetWindow();
            enter(State::Listening);
        }
        break;
    }
    case State::Learning: {
        if (alarm.processBlock(samples)) {
            doorbell.resetWindow();
            enter(State::Alarm);
            break;
        }
        if (blockCount - learningStart >= blocksFor(LEARN_TIME)) {
            doorbell.resetWindow();
            enter(State::Listening);
            startPulses(3);
            break;
        }
        if (alarm.lastBlockHadTone()) {
            skipLearningBlocks = blocksFor(TONE_SKIP_TIME);
        }
        if (skipLearningBlocks > 0) {
            skipLearningBlocks--;
            doorbell.startLearning();
            break;
        }
        if (!motorOn && doorbell.learnBlock(samples)) {
            newDoorbell = true;
            enter(State::Listening);
            startPulses(2);
            ignoreDoorbellBlocks = blocksFor(LEARN_COOLDOWN_TIME);
        }
        break;
    }
    case State::Doorbell: {
        if (alarm.processBlock(samples)) {
            enter(State::Alarm);
        }
        break;
    }
    }

    buttonWasDown = button;
    blockCount++;
    return motorOn;
}
