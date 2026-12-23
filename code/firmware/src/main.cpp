#include <Arduino.h>
#include <ESP_I2S.h>
#include <Preferences.h>

#include "wristband.h"

const uint32_t SAMPLE_RATE = 22050;
const uint32_t SKIP_MS = 300;
const char* PREFS_NAMESPACE = "doorbell";
const char* PREFS_KEY = "fingerprint";

#ifdef WRISTBAND_XIAO
const int BUTTON_PIN = 1;
const int MOTOR_PIN = 2;
const int I2S_SCK = 4;
const int I2S_WS = 5;
const int I2S_SD = 6;
#else
const int BUTTON_PIN = 27;
const int MOTOR_PIN = 32;
const int I2S_SCK = 26;
const int I2S_WS = 25;
const int I2S_SD = 33;
#endif

I2SClass mic;
Wristband wristband(SAMPLE_RATE);
Preferences preferences;
int32_t raw[BLOCK_SIZE];
int16_t samples[BLOCK_SIZE];
float fingerprint[BLOCK_SIZE / 2];

Wristband::State lastState = wristband.state();
uint32_t lastPrint = 0;

void printState(Wristband::State state) {
    Serial.print("state: ");
    switch (state) {
    case Wristband::State::Listening:
        Serial.println("Listening");
        break;
    case Wristband::State::Alarm:
        Serial.println("Alarm");
        break;
    case Wristband::State::Muted:
        Serial.println("Muted");
        break;
    case Wristband::State::Learning:
        Serial.println("Learning");
        break;
    case Wristband::State::Doorbell:
        Serial.println("Doorbell");
        break;
    }
}

void loadSavedDoorbell() {
    preferences.begin(PREFS_NAMESPACE, true);
    size_t bytes = preferences.getBytesLength(PREFS_KEY);
    size_t expected = wristband.doorbellFingerprintSize() * sizeof(float);
    if (bytes != expected) {
        Serial.println("doorbell: none saved");
    } else {
        preferences.getBytes(PREFS_KEY, fingerprint, expected);
        if (wristband.loadDoorbell(fingerprint, wristband.doorbellFingerprintSize())) {
            Serial.println("doorbell: loaded");
        } else {
            Serial.println("doorbell: saved data rejected");
        }
    }
    preferences.end();
}

void saveDoorbell() {
    uint32_t start = micros();
    preferences.begin(PREFS_NAMESPACE, false);
    size_t written = preferences.putBytes(PREFS_KEY, fingerprint, sizeof(fingerprint));
    preferences.end();
    uint32_t elapsed = micros() - start;
    if (written == sizeof(fingerprint)) {
        Serial.println("doorbell: saved");
    } else {
        Serial.println("doorbell: save failed");
    }
    Serial.print("doorbell save time: ");
    Serial.print(elapsed);
    Serial.println(" us");
}

void setup() {
    Serial.begin(115200);
    loadSavedDoorbell();
    pinMode(MOTOR_PIN, OUTPUT);
    digitalWrite(MOTOR_PIN, LOW);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    mic.setPins(I2S_SCK, I2S_WS, -1, I2S_SD);
    if (!mic.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_32BIT,
                   I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT)) {
        Serial.println("I2S begin failed");
        return;
    }

    uint32_t skipBlocks = SAMPLE_RATE * SKIP_MS / 1000 / BLOCK_SIZE + 1;
    for (uint32_t i = 0; i < skipBlocks; i++) {
        mic.readBytes(reinterpret_cast<char*>(raw), BLOCK_SIZE * sizeof(int32_t));
    }

    Serial.println("ready");
}

void loop() {
    size_t bytes = mic.readBytes(reinterpret_cast<char*>(raw), BLOCK_SIZE * sizeof(int32_t));
    if (bytes < BLOCK_SIZE * sizeof(int32_t)) {
        return;
    }

    for (size_t i = 0; i < BLOCK_SIZE; i++) {
        samples[i] = static_cast<int16_t>(raw[i] >> 16);
    }

    float total = 0;
    for (size_t i = 0; i < BLOCK_SIZE; i++) {
        float value = samples[i];
        total += value * value;
    }
    float loudness = sqrtf(total / BLOCK_SIZE);

    bool pressed = digitalRead(BUTTON_PIN) == LOW;
    bool motor = wristband.processBlock(samples, pressed);
    digitalWrite(MOTOR_PIN, motor ? HIGH : LOW);

    if (wristband.takeNewDoorbell()) {
        const float* learned = wristband.doorbellFingerprint();
        size_t count = wristband.doorbellFingerprintSize();
        for (size_t i = 0; i < count; i++) {
            fingerprint[i] = learned[i];
        }
        saveDoorbell();
    }

    Wristband::State state = wristband.state();
    if (state != lastState) {
        lastState = state;
        printState(state);
    }

    if (millis() - lastPrint >= 2000) {
        lastPrint = millis();
        Serial.print("loudness: ");
        Serial.println(loudness);
    }
}
