#include <stdio.h>
#include <stdbool.h>

static int beepCount = 0;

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











}
