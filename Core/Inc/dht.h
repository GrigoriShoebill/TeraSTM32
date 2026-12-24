#ifndef DHT_H
#define DHT_H

#include "standard_f.h"

void DHT_Init_Pin(void);
int DHT_Read(int *temperature, unsigned int *humidity);

#endif