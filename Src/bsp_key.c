#include "bsp_key.h"
#include "bsp_time.h"

static volatile uint8_t s_petEvent = 0;
static volatile uint32_t s_lastTrigMs = 0;

void BSP_KeyInit(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, ENABLE);

    GPIO_InitTypeDef gpio;
    gpio.GPIO_Pin = GPIO_Pin_13;
    gpio.GPIO_Mode = GPIO_Mode_IPU;
    gpio.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOC, &gpio);

    GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource13);

    EXTI_InitTypeDef exti;
    exti.EXTI_Line = EXTI_Line13;
    exti.EXTI_Mode = EXTI_Mode_Interrupt;
    exti.EXTI_Trigger = EXTI_Trigger_Falling;
    exti.EXTI_LineCmd = ENABLE;
    EXTI_Init(&exti);

    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = EXTI15_10_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 1;
    nvic.NVIC_IRQChannelSubPriority = 1;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);
}

uint8_t BSP_KeyFetchPetEvent(void)
{
    if (s_petEvent)
    {
        s_petEvent = 0;
        return 1;
    }
    return 0;
}

void EXTI15_10_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line13) != RESET)
    {
        uint32_t now = BSP_Millis();
        if ((now - s_lastTrigMs) > 80U)
        {
            s_lastTrigMs = now;
            s_petEvent = 1;
        }
        EXTI_ClearITPendingBit(EXTI_Line13);
    }
}
