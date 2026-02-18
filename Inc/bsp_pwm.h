#ifndef __BSP_PWM_H
#define __BSP_PWM_H

#include "stm32f10x.h"

typedef enum
{
    SERVO_LEFT_ARM = 0,
    SERVO_RIGHT_ARM,
    SERVO_LEFT_LEG,
    SERVO_RIGHT_LEG,
    SERVO_TAIL,
    SERVO_COUNT
} ServoId_t;

void BSP_PWMInit(void);
void BSP_ServoSetAngle(ServoId_t id, float angle_deg);
void BSP_BreathLedSetDuty(uint8_t duty_percent);
void BSP_BreathLedTask(void);

#endif
