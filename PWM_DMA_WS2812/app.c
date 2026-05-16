#include "BSP/WS2812/ws2812.h"
#include "BSP/KEY/key.h"
#include <stdint.h>

// Mode definitions
typedef enum {
    MODE_RED = 0,
    MODE_GREEN,
    MODE_BLUE,
    MODE_WHITE,
    MODE_RAINBOW,
    MODE_MAX
} LightingMode_t;

static LightingMode_t current_mode = MODE_RED;
static uint8_t current_brightness = 100;
static uint8_t rainbow_offset = 0;

void App_Init(void) {
    KEY_Init();
    WS2812_Init();
    WS2812_SetBrightness(current_brightness);
}

// Simple Rainbow Generator
void Rainbow_Effect(uint8_t offset) {
    for (int i = 0; i < WS2812_LED_NUM; i++) {
        // Simple hue rotation logic (simplified)
        // In real app, convert HSV to RGB
        uint8_t pos = (i * 10 + offset) & 0xFF;
        if(pos < 85) {
            WS2812_SetColor(i, pos * 3, 255 - pos * 3, 0);
        } else if(pos < 170) {
            pos -= 85;
            WS2812_SetColor(i, 255 - pos * 3, 0, pos * 3);
        } else {
            pos -= 170;
            WS2812_SetColor(i, 0, pos * 3, 255 - pos * 3);
        }
    }
}

void App_Loop(void) {
    KeyState_t key = KEY_Scan();

    // Handle Key 1: Brightness
    if (key == KEY1_PRESS) {
        current_brightness += 50; 
        if (current_brightness > 250) current_brightness = 50; // Cycle 50->100->150->200->250->50
        WS2812_SetBrightness(current_brightness);
    }
    
    // Handle Key 2: Mode
    if (key == KEY2_PRESS) {
        current_mode++;
        if (current_mode >= MODE_MAX) current_mode = MODE_RED;
    }

    // Update LEDs based on Mode
    switch (current_mode) {
        case MODE_RED:
            for(int i=0; i<WS2812_LED_NUM; i++) WS2812_SetColor(i, 255, 0, 0);
            break;
        case MODE_GREEN:
            for(int i=0; i<WS2812_LED_NUM; i++) WS2812_SetColor(i, 0, 255, 0);
            break;
        case MODE_BLUE:
            for(int i=0; i<WS2812_LED_NUM; i++) WS2812_SetColor(i, 0, 0, 255);
            break;
        case MODE_WHITE:
            for(int i=0; i<WS2812_LED_NUM; i++) WS2812_SetColor(i, 255, 255, 255);
            break;
        case MODE_RAINBOW:
            Rainbow_Effect(rainbow_offset++);
            HAL_Delay(50); // Speed control
            break;
        default:
            break;
    }

    WS2812_Show();
    if (current_mode != MODE_RAINBOW) {
        HAL_Delay(10); // Simple delay for stability if not in animation
    }
}
