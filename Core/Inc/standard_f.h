#ifndef STANDARD_F_H
#define STANDARD_F_H

#include "stm32f10x.h"
#include <stdint.h>

// Пины и порты

// OLED (SPI1): SCK=PA5, MOSI=PA7, RES=PB0, DC=PB1, CS=PB10 
#define OLED_SCK_PIN    5
#define OLED_MOSI_PIN   7
#define OLED_RES_PIN    0
#define OLED_DC_PIN     1
#define OLED_CS_PIN     10

// DHT22: PB12 
#define DHT_PORT        GPIOB
#define DHT_PIN         12

// Датчик воды: PA0 (ADC1_IN0), питание PA1 
#define WATER_ADC_PIN   0
#define WATER_PWR_PIN   1

// Кнопка: PA6 (EXTI6) 
#define BUTTON_PIN      6

// Светодиоды индикации: PA2, PA3, PA4 
#define LED1_PIN        2
#define LED2_PIN        3
#define LED3_PIN        4

// Влагомер / оптопара: PB13 
#define DEWATER_PIN     13

// Функции
void SysTick_Init(void);
void delay_ms(int ms);
void delay_us(unsigned int us);

#endif