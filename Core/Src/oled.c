#include "oled.h"
#include <stdarg.h>

volatile int SIZE_TXT = 1;

const char font[40][6] = {
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00,},// ' '
    {0x00, 0x7C, 0x12, 0x11, 0x12, 0x7C}, // A
    {0x00, 0x7F, 0x49, 0x49, 0x49, 0x31}, // B
    {0x00, 0x3E, 0x41, 0x41, 0x41, 0x22}, // C
    {0x00, 0x7F, 0x41, 0x41, 0x41, 0x3E}, // D
    {0x00, 0x7F, 0x49, 0x49, 0x49, 0x49}, // E
    {0x00, 0x7F, 0x09, 0x09, 0x09, 0x09}, // F
    {0x00, 0x3E, 0x41, 0x49, 0x49, 0x7A}, // G
    {0x00, 0x7F, 0x08, 0x08, 0x08, 0x7F}, // H
    {0x00, 0x41, 0x7F, 0x41, 0x00, 0x00}, // I
    {0x00, 0x20, 0x40, 0x41, 0x3F, 0x01}, // J
    {0x00, 0x7F, 0x08, 0x14, 0x22, 0x41}, // K
    {0x00, 0x7F, 0x40, 0x40, 0x40, 0x40}, // L
    {0x00, 0x7F, 0x02, 0x0C, 0x02, 0x7F}, // M
    {0x00, 0x7F, 0x04, 0x08, 0x10, 0x7F}, // N
    {0x00, 0x3E, 0x41, 0x41, 0x41, 0x3E}, // O
    {0x00, 0x7F, 0x09, 0x09, 0x09, 0x06}, // P
    {0x00, 0x3E, 0x41, 0x51, 0x21, 0x5E}, // Q
    {0x00, 0x7F, 0x09, 0x19, 0x29, 0x46}, // R
    {0x00, 0x46, 0x49, 0x49, 0x49, 0x31}, // S
    {0x00, 0x01, 0x01, 0x7F, 0x01, 0x01}, // T
    {0x00, 0x3F, 0x40, 0x40, 0x40, 0x3F}, // U
    {0x00, 0x1F, 0x20, 0x40, 0x20, 0x1F}, // V
    {0x00, 0x3F, 0x40, 0x38, 0x40, 0x3F}, // W
    {0x00, 0x63, 0x14, 0x08, 0x14, 0x63}, // X
    {0x00, 0x07, 0x08, 0x78, 0x08, 0x07}, // Y
    {0x00, 0x61, 0x51, 0x49, 0x45, 0x43}, // Z
    {0x00, 0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
    {0x00, 0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
    {0x00, 0x42, 0x61, 0x51, 0x49, 0x46}, // 2
    {0x00, 0x21, 0x41, 0x45, 0x4B, 0x31}, // 3
    {0x00, 0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
    {0x00, 0x27, 0x45, 0x45, 0x45, 0x39}, // 5
    {0x00, 0x3C, 0x4A, 0x49, 0x49, 0x30}, // 6
    {0x00, 0x01, 0x71, 0x09, 0x05, 0x03}, // 7
    {0x00, 0x36, 0x49, 0x49, 0x49, 0x36}, // 8
    {0x00, 0x06, 0x49, 0x49, 0x29, 0x1E}, // 9
    {0x00, 0x00, 0x00, 0x22, 0x00, 0x00,}, // :
    {0x00, 0x06, 0x09, 0x09, 0x06, 0x00,}, // `
    {0x00, 0x63, 0x13, 0x08, 0x66, 0x61}// %
};

int PW(int n, int m){
    if(m==-1){
        return 0;
    }
    if(m==0){
        return 1;
    }
    int s = n;
        m--;
    while(m){
        n *= s;
        m--;
    }
    return n;
}

void OLED_INIT(void) { // ИНИЦИАЛИЗАЦИЯ
    // SPI ((D0 -> A5) & (D1 -> A7)), RES -> B0, DC -> B1, CS -> B10

    // Тактирование
    RCC->APB2ENR |= (1 << 2) | (1 << 3) | (1 << 12);

    // Пины
    GPIOA->CRL &= ~(0xF << 20); GPIOA->CRL |= (0xB << 20); // PA5 (SCK)
    GPIOA->CRL &= ~(0xF << 28); GPIOA->CRL |= (0xB << 28); // PA7 (MOSI)
    GPIOB->CRL &= ~(0xF << 0);   GPIOB->CRL |= (0x2 << 0); // PB0 (RES)
    GPIOB->CRL &= ~(0xF << 4);   GPIOB->CRL |= (0x2 << 4); // PB1 (DC)
    GPIOB->CRH &= ~(0xF << 8);   GPIOB->CRH |= (0x2 << 8); // PB10 (CS)

    // SPI1
    SPI1->CR1 |= (1 << 2) | (1 << 9) | (1 << 8) | (1 << 6);
    SPI1->CR1 |= (4 << 3); // Делитель /32

    // Сброс экрана
    GPIOB->BRR = (1 << 0); // RES
    for (volatile int i = 0; i < 100000; i++); 
    GPIOB->BSRR = (1 << 0); 
    for (volatile int i = 0; i < 500000; i++); 

    // Инициализация
    GPIOB->BRR = (1 << 10); // CS = 0
    GPIOB->BRR = (1 << 1);  // DC = 0

    // Отправка команд для включения/настройки
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0xAE; while (SPI1->SR & (1 << 7)); // Display OFF (Выключить дисплей)
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0x8D; while (SPI1->SR & (1 << 7)); 
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0x14; while (SPI1->SR & (1 << 7)); // 0x8D + 0x14 — Charge Pump (Включить внутренний преобразователь)
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0xA1; while (SPI1->SR & (1 << 7)); // 0xA0 — нормальное отображение (колонка 0 слева). 0xA1 — зеркальное (колонка 127 слева).
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0xC8; while (SPI1->SR & (1 << 7)); // 0xC0 — сканирование сверху вниз. 0xC8 — снизу вверх.
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0x20; while (SPI1->SR & (1 << 7));
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0x00; while (SPI1->SR & (1 << 7)); // 0x20 + 0x00 — Memory Addressing Mode (Режим адресации) : 0x00 включает горизонтальный режим
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0xAF; while (SPI1->SR & (1 << 7)); // Display ON (Включить дисплей)
}

void OLED_CLEAR(void) { // ПОЛНАЯ ОЧИСТКА
    GPIOB->BRR = (1 << 1); // DC = 0;
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0x21; while (SPI1->SR & (1 << 7));
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0x00; while (SPI1->SR & (1 << 7));
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0x7F; while (SPI1->SR & (1 << 7));
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0x22; while (SPI1->SR & (1 << 7));
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0x00; while (SPI1->SR & (1 << 7));
    while (!(SPI1->SR & (1 << 1))); SPI1->DR = 0x07; while (SPI1->SR & (1 << 7));
    GPIOB->BSRR = (1 << 1); // DC = 1
    for(int i=0; i<1024; i++){
        while (!(SPI1->SR & (1 << 1))); 
        SPI1->DR = 0x00; 
    }
    while (SPI1->SR & (1 << 7));
}

void OLED_BYE(void) { // ПОЛНАЯ ЗАКРАСКА
    for(int i=0; i<1024; i++){
        while (!(SPI1->SR & (1 << 1))); 
        SPI1->DR = 0xFF;  
    }
    while (SPI1->SR & (1 << 7)); 
}

void OLED_SET_SIZE_TXT(int n) {
    SIZE_TXT = (n == 1 || n == 2 || n == 4 || n == 8) ? n : 1;
}

void OLED_PRINT(const char *str, ...) {
    
    va_list args;
    int inp_index[168] = {0};
    int kol_index = 0;
    int kol_str = 0;
    while(str[kol_str]!='\0'){kol_str++;}
    va_start(args, str);
    kol_str = 0;
        
    while(str[kol_str]!='\0'){
        if(str[kol_str]>='A' && str[kol_str]<='Z'){
            inp_index[kol_index] = str[kol_str] - 'A' + 1;kol_index++;
        }else if(str[kol_str]>='0' && str[kol_str]<='9'){
            inp_index[kol_index] = str[kol_str] - '0' + 27;kol_index++;
        }else if(str[kol_str] == '@'){
            int num = va_arg(args, int);
            int r = 0;
                        while(num/PW(10, r)){
                            r++;
                        }
            int wer = 0;
            while(r){
                                if(wer==0){
                                    inp_index[kol_index] = num/PW(10,r-1) + 27;
                                    wer++;
                                }else{
                                    inp_index[kol_index] = (num/PW(10, r-1))%PW(10, wer) + 27;
                                }
                                
                                r--;
                                kol_index++;
            }
        }else if(str[kol_str] == ':'){
            inp_index[kol_index] = 37;kol_index++;
        }else if(str[kol_str] == '`'){
            inp_index[kol_index] = 38;kol_index++;
        }else if(str[kol_str] == ' '){
            inp_index[kol_index] = 0;kol_index++;
        }else if(str[kol_str] == '%'){
                        inp_index[kol_index] = 39;kol_index++;
                }else if(str[kol_str] == '^'){
            int q = (128/(6*SIZE_TXT))-(kol_index%(128/(6*SIZE_TXT)));
                        if(!((kol_index)%(128/(6*SIZE_TXT)))){
                            q   = 0;
                        }
            for(int i=0;i<q;i++){
                inp_index[kol_index] = 0;kol_index++;
            }
        }
        kol_str++;
    }
    va_end(args);
        int wer = (128/(6*SIZE_TXT))-(kol_index%(128/(6*SIZE_TXT)));
        if(!((kol_index+1)%(128/(6*SIZE_TXT)))){
            kol_index += wer;
        }
        
    // Отрисовка
    GPIOB->BSRR = (1 << 1); // DC = 1
        int i=0;
        int h=0;
        while(i<=kol_index){
            if(i%(128/(SIZE_TXT*6))==0 && i!=0){//
                for(int j=0;j<128-(SIZE_TXT*6*(128/(SIZE_TXT*6)));j++){
                    while (!(SPI1->SR & (1 << 1)));
                    SPI1->DR = 0x00;
                }
                h++;
                if(h<SIZE_TXT){
                    i -=(128/(6*SIZE_TXT));
                }else{
                    h=0;
                }
            }
            
            for(int j=0;j<6;j++){
                int op = 0;
                for(int k=0;k<8;k++){
                    op |= (!(!(font[inp_index[i]][j] & (1<<(k/SIZE_TXT+h*(8/SIZE_TXT)))))) << k;
                }
                for(int w=0;w<SIZE_TXT;w++){
                    while (!(SPI1->SR & (1 << 1))); 
                    SPI1->DR = op; 
                }
            }
            i++;
        }
    while (SPI1->SR & (1 << 7)); 
}