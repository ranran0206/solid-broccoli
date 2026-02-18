#include "bsp_time.h"

static volatile uint32_t s_ms = 0;

void BSP_TimeInit(void)
{
    SysTick_Config(SystemCoreClock / 1000U);
}

uint32_t BSP_Millis(void)
{
    return s_ms;
}

void BSP_DelayMs(uint32_t ms)
{
    uint32_t start = s_ms;
    while ((s_ms - start) < ms)
    {
    }
}

void SysTick_Handler(void)
{
    s_ms++;
}
