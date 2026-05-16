#ifndef __STM32F4xx_HAL_H
#define __STM32F4xx_HAL_H

#include <stdint.h>

typedef struct {
    void *Instance;
} TIM_HandleTypeDef;

typedef struct {
    void *Instance;
} DMA_HandleTypeDef;

#define TIM1 ((void*)0)
#define TIM_CHANNEL_1 0
#define GPIO_PIN_RESET 0
#define GPIO_PIN_SET 1
#define GPIO_PIN_5 5
#define GPIO_PIN_4 4

void HAL_TIM_PWM_Start_DMA(TIM_HandleTypeDef *htim, uint32_t Channel, uint32_t *pData, uint16_t Length);
void HAL_TIM_PWM_Stop_DMA(TIM_HandleTypeDef *htim, uint32_t Channel);
int HAL_GPIO_ReadPin(void* GPIOx, uint16_t GPIO_Pin);
void HAL_Delay(uint32_t Delay);

#endif
