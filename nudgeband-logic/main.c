#include <stdio.h>
#include <stdbool.h>

bool isBeep(int durationMs) {
    return durationMs >= 450 && durationMs <= 550;
}
bool isPause(int durationMs) {
    return durationMs >= 1350 && durationMs <= 1650;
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

}
