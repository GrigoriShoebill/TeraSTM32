#include "oled.h"

volatile int SIZE_TXT = 1;

void OLED_INIT(void) {
    // TODO
}

void OLED_CLEAR(void) {
    // TODO
}

void OLED_BYE(void) {
    // TODO
}

void OLED_SET_SIZE_TXT(int n) {
    SIZE_TXT = (n == 1 || n == 2 || n == 4 || n == 8) ? n : 1;
}

void OLED_PRINT(const char *str, ...) {
    // TODO
}