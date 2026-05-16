#include "key.h"

void KEY_Init(void) {
    // Assuming GPIO Clock is enabled in main.c (MX_GPIO_Init)
    // If not, we would need __HAL_RCC_GPIOB_CLK_ENABLE();
    
    // Check if pins are configured as Input/Pull-up in CubeMX
}

KeyState_t KEY_Scan(void) {
    // Simple polling with software debounce
    if (HAL_GPIO_ReadPin(KEY1_PORT, KEY1_PIN) == GPIO_PIN_RESET) {
        HAL_Delay(20); // Debounce
        if (HAL_GPIO_ReadPin(KEY1_PORT, KEY1_PIN) == GPIO_PIN_RESET) {
            while (HAL_GPIO_ReadPin(KEY1_PORT, KEY1_PIN) == GPIO_PIN_RESET); // Wait for release
            return KEY1_PRESS;
        }
    }
    
    if (HAL_GPIO_ReadPin(KEY2_PORT, KEY2_PIN) == GPIO_PIN_RESET) {
        HAL_Delay(20); // Debounce
        if (HAL_GPIO_ReadPin(KEY2_PORT, KEY2_PIN) == GPIO_PIN_RESET) {
            while (HAL_GPIO_ReadPin(KEY2_PORT, KEY2_PIN) == GPIO_PIN_RESET); // Wait for release
            return KEY2_PRESS;
        }
    }

    return KEY_NONE;
}
