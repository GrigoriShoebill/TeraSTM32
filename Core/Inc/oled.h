#ifndef OLED_H
#define OLED_H

#include "standard_f.h"

extern volatile int SIZE_TXT;

void OLED_INIT(void);
void OLED_CLEAR(void);
void OLED_BYE(void);
void OLED_SET_SIZE_TXT(int n);
void OLED_PRINT(const char *str, ...);

#endif