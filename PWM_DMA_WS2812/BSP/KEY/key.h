#ifndef __KEY_H
#define __KEY_H

#include "main.h"

// Hardware Mapping
// KEY1 -> PB5 (Brightness)
// KEY2 -> PB4 (Mode Switch)

#define KEY1_PIN GPIO_PIN_5
#define KEY1_PORT GPIOB

#define KEY2_PIN GPIO_PIN_4
#define KEY2_PORT GPIOB

typedef enum {
    KEY_NONE = 0,
    KEY1_PRESS,
    KEY2_PRESS
} KeyState_t;

void KEY_Init(void);
KeyState_t KEY_Scan(void);

#endif
