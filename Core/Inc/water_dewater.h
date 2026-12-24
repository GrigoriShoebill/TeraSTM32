#ifndef WATER_DEWATER_H
#define WATER_DEWATER_H

#include "standard_f.h"

extern volatile int F;
extern volatile int priv;
extern volatile int s1;
extern volatile int s2;

void button_exti_init(void);
void water_adc_init(void);
int water_read_percent(void);
void humidity_classify(unsigned int humidity, int wer);
void sosto(void);

#endif