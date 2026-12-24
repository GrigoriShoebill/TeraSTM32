#include "dht.h"

void DHT_Init_Pin(void) {
    // Включаем тактирование порта B
    RCC->APB2ENR |= (1 << 3); // IOPB
    
    // Настраиваем PB12 как Output Push-Pull, 50MHz
    DHT_PORT->CRH &= ~(0xF << 16); 
    DHT_PORT->CRH |=  (0x3 << 16); 
    
    // Устанавливаем высокий уровень (линия в покое подтянута к 3.3В)
    DHT_PORT->BSRR = (1 << DHT_PIN);
}

int DHT_Read(int *temperature, unsigned int *humidity) {
    unsigned char data[5] = {0, 0, 0, 0, 0}; // Массив для 5 байт данных
    
    // 1. ОТПРАВКА СТАРТ-ИМПУЛЬСА
    // Переключаем пин в режим ВЫХОДА
    DHT_PORT->CRH &= ~(0xF << 16); 
    DHT_PORT->CRH |=  (0x3 << 16); 
    
    DHT_PORT->BRR = (1 << DHT_PIN); // Пин в 0
    delay_ms(2);                     // Держим > 1 мс
    
    DHT_PORT->BSRR = (1 << DHT_PIN); // Пин в 1
    delay_us(30);                     // Отпускаем линию
    
    // 2. ПЕРЕКЛЮЧАЕМ ПИН В РЕЖИМ ВХОДА (Чтение)
    DHT_PORT->CRH &= ~(0xF << 16); 
    DHT_PORT->CRH |=  (0x4 << 16); // Input Floating (или Pull-up)
    
    // 3. ЖДЕМ ОТВЕТА ДАТЧИКА (DHT22 прижимает линию к земле на 80 мкс)
    unsigned int timeout = 0;
    while ((DHT_PORT->IDR & (1 << DHT_PIN))) { // Ждем, пока линия не станет 0
        timeout++;
        if (timeout > 10000) return 0; // Ошибка: датчик не отвечает
    }
    
    timeout = 0;
    while (!(DHT_PORT->IDR & (1 << DHT_PIN))) { // Ждем, пока линия не станет 1
        timeout++;
        if (timeout > 10000) return 0; // Ошибка
    }
    
    timeout = 0;
    while ((DHT_PORT->IDR & (1 << DHT_PIN))) { // Ждем, пока датчик не отпустит линию (конец ответа)
        timeout++;
        if (timeout > 10000) return 0; // Ошибка
    }
    
    // 4. ЧТЕНИЕ 40 БИТ (5 байт)
    for (int i = 0; i < 40; i++) {
        // Ждем начала бита (линия опускается на 50 мкс)
        while (!(DHT_PORT->IDR & (1 << DHT_PIN))); 
        
        // Замеряем длительность высокого уровня
        // 0: ~26-28 мкс, 1: ~70 мкс
        delay_us(40); // Пропускаем первые 40 мкс
        
        // Если линия всё еще в 1 — это бит "1"
        if (DHT_PORT->IDR & (1 << DHT_PIN)) {
            data[i / 8] |= (1 << (7 - (i % 8))); // Устанавливаем бит в байте
            // Ждем конца бита "1"
            while (DHT_PORT->IDR & (1 << DHT_PIN));
        }
        // Если линия упала в 0 — это бит "0", ничего не делаем
    }
    
    // 5. ПРОВЕРКА КОНТРОЛЬНОЙ СУММЫ
    unsigned char checksum = data[0] + data[1] + data[2] + data[3];
    if (checksum != data[4]) {
        return 0; // Ошибка: данные повреждены
    }
    
    // 6. ПАРСИНГ ДАННЫХ (для DHT22)
    // Влажность: 2 байта (старший и младший)
    *humidity = (data[0] << 8) | data[1];
    
    // Температура: 2 байта. Старший бит — знак (0 = плюс, 1 = минус)
    *temperature = ((data[2] & 0x7F) << 8) | data[3];
    if (data[2] & 0x80) {
        *temperature = -*temperature; // Если минус
    }
    
    return 1; // Успех
}
