#include "standard_f.h"

void SysTick_Init(void) {
    SysTick->LOAD = 71999;   // 1 мс при 72 МГц
    SysTick->VAL  = 0;
    SysTick->CTRL |= (1 << 2); // включить, без прерываний
}

void delay_ms(int ms) {
    SysTick->CTRL |= (1 << 0);
    for (int i = 0; i < ms; i++) {
        while (!(SysTick->CTRL & (1 << 16))) {}
    }
    SysTick->CTRL &= ~(1 << 0);
}

void delay_us(unsigned int us) {
    // Грубая задержка: 1 итерация = 10 нс при 72 МГц
    for (volatile unsigned int i = 0; i < us * 8; i++);
}