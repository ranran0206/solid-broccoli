#include "bsp_pwm.h"
#include "bsp_time.h"

#define SERVO_MIN_US    500U
#define SERVO_MAX_US    2500U
#define PWM_PERIOD_US   20000U /* 50Hz */

static uint32_t s_lastBreathTick = 0;
static uint8_t s_ledDuty = 0;
static int8_t s_ledStep = 1;

static uint16_t angle_to_ccr(float angle)
{
    if (angle < 0.0f)
    {
        angle = 0.0f;
    }
    if (angle > 180.0f)
    {
        angle = 180.0f;
    }

    float pulse = (float)SERVO_MIN_US + (angle / 180.0f) * (float)(SERVO_MAX_US - SERVO_MIN_US);
    return (uint16_t)pulse;
}

void BSP_PWMInit(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2 | RCC_APB1Periph_TIM3, ENABLE);

    GPIO_InitTypeDef gpio;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    gpio.GPIO_Mode = GPIO_Mode_AF_PP;

    /* TIM2_CH1~CH4: PA0~PA3, 四肢舵机 */
    gpio.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
    GPIO_Init(GPIOA, &gpio);

    /* TIM3_CH3(PB0)尾巴舵机 + TIM3_CH4(PB1)呼吸灯 */
    gpio.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_Init(GPIOB, &gpio);

    TIM_TimeBaseInitTypeDef tim;
    tim.TIM_ClockDivision = TIM_CKD_DIV1;
    tim.TIM_CounterMode = TIM_CounterMode_Up;
    tim.TIM_Prescaler = 72 - 1;       /* 1MHz */
    tim.TIM_Period = PWM_PERIOD_US - 1;
    tim.TIM_RepetitionCounter = 0;

    TIM_TimeBaseInit(TIM2, &tim);
    TIM_TimeBaseInit(TIM3, &tim);

    TIM_OCInitTypeDef oc;
    oc.TIM_OCMode = TIM_OCMode_PWM1;
    oc.TIM_OCPolarity = TIM_OCPolarity_High;
    oc.TIM_OutputState = TIM_OutputState_Enable;
    oc.TIM_Pulse = 1500;

    TIM_OC1Init(TIM2, &oc);
    TIM_OC2Init(TIM2, &oc);
    TIM_OC3Init(TIM2, &oc);
    TIM_OC4Init(TIM2, &oc);
    TIM_OC3Init(TIM3, &oc);
    TIM_OC4Init(TIM3, &oc);

    TIM_OC1PreloadConfig(TIM2, TIM_OCPreload_Enable);
    TIM_OC2PreloadConfig(TIM2, TIM_OCPreload_Enable);
    TIM_OC3PreloadConfig(TIM2, TIM_OCPreload_Enable);
    TIM_OC4PreloadConfig(TIM2, TIM_OCPreload_Enable);
    TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);
    TIM_OC4PreloadConfig(TIM3, TIM_OCPreload_Enable);

    TIM_ARRPreloadConfig(TIM2, ENABLE);
    TIM_ARRPreloadConfig(TIM3, ENABLE);

    TIM_Cmd(TIM2, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
}

void BSP_ServoSetAngle(ServoId_t id, float angle_deg)
{
    uint16_t ccr = angle_to_ccr(angle_deg);
    switch (id)
    {
    case SERVO_LEFT_ARM:
        TIM_SetCompare1(TIM2, ccr);
        break;
    case SERVO_RIGHT_ARM:
        TIM_SetCompare2(TIM2, ccr);
        break;
    case SERVO_LEFT_LEG:
        TIM_SetCompare3(TIM2, ccr);
        break;
    case SERVO_RIGHT_LEG:
        TIM_SetCompare4(TIM2, ccr);
        break;
    case SERVO_TAIL:
        TIM_SetCompare3(TIM3, ccr);
        break;
    default:
        break;
    }
}

void BSP_BreathLedSetDuty(uint8_t duty_percent)
{
    if (duty_percent > 100U)
    {
        duty_percent = 100U;
    }
    s_ledDuty = duty_percent;
    TIM_SetCompare4(TIM3, (PWM_PERIOD_US * duty_percent) / 100U);
}

void BSP_BreathLedTask(void)
{
    if ((BSP_Millis() - s_lastBreathTick) < 20U)
    {
        return;
    }

    s_lastBreathTick = BSP_Millis();

    if ((s_ledDuty == 100U) || (s_ledDuty == 0U))
    {
        s_ledStep = -s_ledStep;
    }

    if (s_ledStep > 0)
    {
        s_ledDuty++;
    }
    else
    {
        s_ledDuty--;
    }

    BSP_BreathLedSetDuty(s_ledDuty);
}
