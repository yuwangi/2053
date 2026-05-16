#ifndef __WS2812_H
#define __WS2812_H

#include "main.h"

// Definition of LED Quantity
#define WS2812_LED_NUM  8

// Structure for RGB Color
typedef struct {
    uint8_t R;
    uint8_t G;
    uint8_t B;
} WS2812_Color_t;

// Function Prototypes
void WS2812_Init(void);
void WS2812_SetColor(uint16_t index, uint8_t r, uint8_t g, uint8_t b);
void WS2812_Show(void);
void WS2812_SetBrightness(uint8_t brightness); // 0-255

#endif
