#include "standard_f.h"
#include "oled.h"
#include "dht.h"
#include "water_dewater.h"

int main(void) {
    OLED_INIT();
    OLED_CLEAR();
    OLED_SET_SIZE_TXT(2);

    SysTick_Init();

    DHT_Init_Pin();
    int temperature = 0;
    unsigned int humidity = 0;

    button_exti_init();
    water_adc_init();

    GPIOB->CRH &= ~(0xF << 20);
    GPIOB->CRH |= (3 << 20);

    while(1) {
        if(F) {
            if(priv) {
                OLED_SET_SIZE_TXT(4);
                delay_ms(1000);
                OLED_CLEAR();
                OLED_PRINT("  5^");
                GPIOA->BSRR = (1 << 2);
                delay_ms(1000);
                OLED_CLEAR();
                OLED_PRINT("  4^");
                GPIOA->BSRR = (1 << 3);
                delay_ms(1000);
                OLED_CLEAR();
                OLED_PRINT("  3^");
                GPIOA->BSRR = (1 << 4);
                delay_ms(1000);
                OLED_CLEAR();
                OLED_PRINT("  2^");
                GPIOA->BRR = (7 << 2);
                delay_ms(1000);
                OLED_CLEAR();
                OLED_PRINT("  1^");
                GPIOA->BSRR = (7 << 2);
                delay_ms(1000);
                OLED_CLEAR();
                OLED_PRINT("  0^");
                GPIOA->BRR = (7 << 2);
                delay_ms(1000);
                OLED_SET_SIZE_TXT(2);
                OLED_CLEAR();
                priv = 0;
            }

            int wer = water_read_percent();

            DHT_Read(&temperature, &humidity);
            humidity_classify(humidity, wer);

            OLED_CLEAR();

            if(wer == 0) {
                OLED_PRINT("TP:@`^HM:@%^WS:0%^", temperature / 10, humidity / 10);
            } else {
                OLED_PRINT("TP:@`^HM:@%^WS:@%^", temperature / 10, humidity / 10, wer);
            }
            sosto();
            delay_ms(3000);
        } else {
            OLED_CLEAR();
            GPIOA->BRR = (7 << 2);
            s1 = 0;
            sosto();
        }
    }
}