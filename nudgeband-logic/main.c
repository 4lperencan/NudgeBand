#include <stdio.h>
#include <stdbool.h>

static int beepCount = 0;
static int loudParts = 0;
static int quietParts = 0;

bool isInRange(int value, int min, int max) {
    return value >= min && value <= max;
}

bool isBeep(int durationMs) {
    return isInRange(durationMs,450,550);
}
bool isPause(int durationMs) {
   return isInRange(durationMs,1350,1650);
}

bool isGap(int silenceMs) {
    return isInRange(silenceMs, 450, 550);
}

void onSound(int durationMs) {
    if (isBeep(durationMs)) {
        beepCount++;
    }
    else {
        beepCount = 0;
    }
}
bool hasThreeBeeps(void) {
    return beepCount == 3;
}

bool isAlarm(int silenceMs) {
   return hasThreeBeeps () && isPause(silenceMs);
}

void onSilence(int silenceMs) {
    if (!isGap(silenceMs)) {
        beepCount = 0;
    }

}
int makePositive(int value) {
    if (value < 0) {
        return -value;
    }
    else {
        return value;
    }
}
int getPeak(int samples[],int count) {
    int peak = 0;
    for (int i = 0; i < count; i++) {
        int size = makePositive(samples[i]);
        if (size > peak) {

            peak = size;
        }

    }
    return peak;
}

bool isLoud(int peak) {
  return peak > 1000;
}

void onPart(bool loud) {
    if (loud) {
        if (quietParts > 0) {
            onSilence(50 * quietParts);
            quietParts = 0;
        }
        loudParts++;
    }
    else {
        if (loudParts > 0) {
            onSound(50 * loudParts);
            loudParts = 0;
        }

        quietParts++;
        if (isAlarm( 50 * quietParts)) {
            printf("ALARM!\n");
            beepCount = 0;
        }
    }
}
void sendParts(bool loud, int count) {
    for (int i = 0; i < count; i++) {
    onPart(loud);
    }
}

void sendAlarm(void) {
    sendParts(true, 10);
    sendParts(false, 10);
    sendParts(true, 10);
    sendParts(false, 10);
    sendParts(true, 10);
    sendParts(false, 30);
}


int main() {
    printf("isBeep\n");
    printf("%d\n", isBeep(500));
    printf("%d\n", isBeep(100));
    printf("%d\n", isBeep(2000));
    printf("isPause\n");
    printf("%d\n", isPause(1500));
    printf("%d\n", isPause(500));
    printf("%d\n", isPause(1350));
    printf("%d\n", isPause(1650));
    onSound(500);
    onSound(500);
    onSound(500);
    printf("Before reset\n");
    printf("%d\n", hasThreeBeeps());
    onSound(100);
    printf("After reset\n");
    printf("%d\n", hasThreeBeeps());
    onSound(100);
    printf("Test A\n");
    onSound(500);
    onSound(500);
    onSound(500);
    printf("%d\n", isAlarm(1500));
    onSound(100);
    printf("Test B\n");
    onSound(500);
    onSound(500);
    onSound(500);
    printf("%d\n", isAlarm(500));
    onSound(100);
    printf("Test C\n");
    onSound(500);
    onSound(500);
    onSound(500);
    onSound(500);
    printf("%d\n", isAlarm(1500));
    onSound(100);
    printf("Test D\n");
    onSound(500);
    onSound(500);
    onSound(500);
    printf("%d\n", isAlarm(1500));
    onSilence(1500);
    onSound(500);
    onSound(500);
    onSound(500);
    printf("%d\n", isAlarm(1500));
    onSound(100);
    printf("Test E\n");
    onSound(500);
    onSound(500);
    onSilence(1500);
    onSound(500);
    onSound(500);
    onSound(500);
    printf("%d\n", isAlarm(1500));
    onSound(100);
    printf("Test F\n");
    onSound(500);
    onSilence(5000);
    onSound(500);
    onSilence(5000);
    onSound(500);
    printf("%d\n", isAlarm(1500));
    onSound(100);
    printf("Test G\n");
    onSound(500);
    onSilence(500);
    onSound(500);
    onSilence(500);
    onSound(500);
    printf("%d\n", isAlarm(1500));
    onSound(100);
    printf("Test H\n");
    int samples[6] = {120,3000,80,2500,4000,60};
    printf("%d\n", getPeak(samples,6));
    printf("%d\n", isLoud(getPeak(samples,6)));
    printf("Test I\n");
    int quiet[4] = {5,12,8,3};
    printf("%d\n", getPeak(quiet,4));
    printf("%d\n", isLoud(getPeak(quiet,4)));
    printf("Loud Test\n");
    for (int i = 0; i < 10; i++) {
        onPart(true);
    }
    onPart(false);
    printf("%d\n", beepCount);
    printf("Short Sound test\n");
    for (int i = 0; i < 2; i++) {
        onPart(true);
    }
    onPart(false);
    printf("%d\n", beepCount);
    printf("Full Alarm Test\n");
    sendAlarm();
    printf("Two Alarms Test\n");
    sendAlarm();
    sendAlarm();
    printf("Four Beeps Test\n");
    for (int i = 0; i < 3; i++) {
       sendParts(true, 10);
        sendParts(false, 10);
    }
    sendParts(true, 10);
    sendParts(false, 30);
    printf("Test J\n");
    int negative[4] = {-4000, 50, -3000, 20};
    printf("%d\n", getPeak(negative,4));
    printf("%d\n", isLoud(getPeak(negative,4)));


}
