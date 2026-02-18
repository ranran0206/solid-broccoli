#ifndef __BSP_TIME_H
#define __BSP_TIME_H

#include "stm32f10x.h"

void BSP_TimeInit(void);
uint32_t BSP_Millis(void);
void BSP_DelayMs(uint32_t ms);

#endif
