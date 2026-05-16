#include "ws2812.h"
#include <string.h>

/*
 * WS2812 PWM + DMA Driver
 * 
 * Hardware Requirement: 
 * - Timer PWM Output used for WS2812 Data Line.
 * - DMA used to transfer buffer to Timer CCR.
 * 
 * Implementation Details:
 * - 0 Code: High time ~0.4us (e.g., 29/105 duty @ 800kHz)
 * - 1 Code: High time ~0.8us (e.g., 58/105 duty @ 800kHz)
 * - Reset: > 50us low.
 */

extern TIM_HandleTypeDef htim1; // Assuming TIM1, modify as per hardware
extern DMA_HandleTypeDef hdma_tim1_ch1;

#define WS2812_DATA_LEN (WS2812_LED_NUM * 24)
#define WS2812_RESET_LEN 50

// Buffer for DMA transfer (24 bits per LED + Reset)
uint16_t ws2812_dma_buffer[WS2812_DATA_LEN + WS2812_RESET_LEN];
WS2812_Color_t led_buffer[WS2812_LED_NUM];

static uint8_t global_brightness = 255;

// Helper to scale value by brightness
static uint8_t scale(uint8_t val) {
    return (uint16_t)val * global_brightness / 255;
}

void WS2812_Init(void) {
    memset(led_buffer, 0, sizeof(led_buffer));
    memset(ws2812_dma_buffer, 0, sizeof(ws2812_dma_buffer));
}

void WS2812_SetColor(uint16_t index, uint8_t r, uint8_t g, uint8_t b) {
    if (index < WS2812_LED_NUM) {
        led_buffer[index].R = r;
        led_buffer[index].G = g;
        led_buffer[index].B = b;
    }
}

void WS2812_SetBrightness(uint8_t brightness) {
    global_brightness = brightness;
}

void WS2812_Show(void) {
    uint32_t i, j;
    uint16_t *pBuff = ws2812_dma_buffer;

    // Assuming Timer Period (ARR) is 104 (for 800kHz at 84MHz APB)
    // 0 Code: ~32% duty -> 33
    // 1 Code: ~64% duty -> 67
    const uint16_t DUTY_0 = 33; 
    const uint16_t DUTY_1 = 67;

    for (i = 0; i < WS2812_LED_NUM; i++) {
        // GRB Order
        uint8_t g = scale(led_buffer[i].G);
        uint8_t r = scale(led_buffer[i].R);
        uint8_t b = scale(led_buffer[i].B);
        
        uint32_t color = (g << 16) | (r << 8) | b;

        for (j = 0; j < 24; j++) {
            if (color & (1 << (23 - j))) {
                *pBuff = DUTY_1;
            } else {
                *pBuff = DUTY_0;
            }
            pBuff++;
        }
    }

    // Reset signal (Low for > 50us)
    for (i = 0; i < WS2812_RESET_LEN; i++) {
        *pBuff = 0;
        pBuff++;
    }

    // Start DMA Transfer. Channel 1 example.
    HAL_TIM_PWM_Start_DMA(&htim1, TIM_CHANNEL_1, (uint32_t *)ws2812_dma_buffer, WS2812_DATA_LEN + WS2812_RESET_LEN);
}

// DMA Transfer Complete Callback - Stop PWM to avoid repeating
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
        HAL_TIM_PWM_Stop_DMA(&htim1, TIM_CHANNEL_1);
    }
}
