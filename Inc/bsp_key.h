#ifndef __BSP_KEY_H
#define __BSP_KEY_H

#include "stm32f10x.h"

void BSP_KeyInit(void);
uint8_t BSP_KeyFetchPetEvent(void);

#endif
