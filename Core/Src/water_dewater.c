#include "water_dewater.h"

volatile int F = 0, priv = 0, s1 = 0, s2 = 0;

volatile int e[] = {800,1100,1455,1700,1800,1900,2009,2050,2072,2100};

void EXTI9_5_IRQHandler(){
    for(int i=0;i<100000;i++);
    EXTI->PR = (1 << 6);
    if(!(GPIOA->IDR & (1 << 6))){
        if(F==0){
            F=1; priv = 1;
        }else{
            F=0;
        }
    }
}

void button_exti_init(void) {
    RCC->APB2ENR |= (1 << 2); // A
    RCC->APB2ENR |= (1 << 0); // AFIO

    GPIOA->CRL &= ~(0xF << 24);
    GPIOA->CRL |= (8 << 24);
    GPIOA->ODR |= (1 << 6); // 3.3V

    AFIO->EXTICR[1] &= ~(0xF << 8);
    EXTI->FTSR |= (1 << 6);
    EXTI->IMR |= (1 << 6);
    NVIC_EnableIRQ(EXTI9_5_IRQn);
}

void water_adc_init(void) {
    RCC->APB2ENR |= (1 << 2); // A
    GPIOA->CRL &= ~(0xF << 0); // PA0 analog

    GPIOA->CRL &= ~(0xF << 4);
    GPIOA->CRL |= (0x3 << 4); // PA1 push-pull
    GPIOA->BRR = (1 << 1); // PA1 = 0V

    RCC->APB2ENR |= (1 << 9); // ADC
    ADC1->SMPR2 |= (0x7 << 0); // макс. время выборки
    ADC1->CR2 |= (1 << 0); // включить АЦП

    delay_ms(2);

    ADC1->CR2 |= (1 << 3); // сброс калибровки
    while(ADC1->CR2 & (1 << 3));
    ADC1->CR2 |= (1 << 2); // калибровка
    while(ADC1->CR2 & (1 << 2));
}

int water_read_percent(void) {
    GPIOB->BRR = (1 << 10);
    GPIOA->BSRR = (1 << 1); // PA1 = 3.3V
    delay_ms(2);

    ADC1->SQR1 = 0;
    ADC1->SQR3 = 0; // канал 0
    ADC1->CR2 |= (1 << 0);
    while(!(ADC1->SR & (1 << 1)));
    int ws = ADC1->DR;

    GPIOA->BRR = (1 << 1); // PA1 = 0V

    int wer = 0;
    for(int i=0;i<=9;i++){
        if(ws>=e[i]){
            wer = (i+1)*10;
        }
    }
    return wer;
}

void humidity_classify(unsigned int humidity, int wer) {
    if(humidity>800){
        GPIOA->BRR = (7 << 2);
        GPIOA->BSRR = (1 << 4);
        s1 = 0;
    }else if(humidity>600){
        GPIOA->BRR = (7 << 2);
        GPIOA->BSRR = (1 << 3);
        s1 = 3;
    }else{
        GPIOA->BRR = (7 << 2);
        GPIOA->BSRR = (1 << 2);
        s1 = 2;
    }
    if(wer<50){
        s1 = 0;
    }
}

void sosto(void) {
    while(!(s1==s2)){
        GPIOB->BSRR = 1<<13;
        delay_ms(1000);
        GPIOB->BRR = 1<<13;
        delay_ms(1000);
        s2++;
        if(s2 >= 4){s2=0;}
    }
}