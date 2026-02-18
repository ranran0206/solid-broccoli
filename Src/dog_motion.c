#include "dog_motion.h"
#include "bsp_pwm.h"
#include "bsp_time.h"

void DOG_MotionInitPose(void)
{
    BSP_ServoSetAngle(SERVO_LEFT_ARM, 90.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_ARM, 90.0f);
    BSP_ServoSetAngle(SERVO_LEFT_LEG, 90.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_LEG, 90.0f);
    BSP_ServoSetAngle(SERVO_TAIL, 90.0f);
}

void DOG_MotionTailWag(uint8_t times)
{
    uint8_t i;
    for (i = 0; i < times; i++)
    {
        BSP_ServoSetAngle(SERVO_TAIL, 55.0f);
        BSP_DelayMs(150);
        BSP_ServoSetAngle(SERVO_TAIL, 125.0f);
        BSP_DelayMs(150);
    }
    BSP_ServoSetAngle(SERVO_TAIL, 90.0f);
}

void DOG_MotionForward(void)
{
    BSP_ServoSetAngle(SERVO_LEFT_ARM, 70.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_ARM, 110.0f);
    BSP_ServoSetAngle(SERVO_LEFT_LEG, 110.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_LEG, 70.0f);
    BSP_DelayMs(250);

    BSP_ServoSetAngle(SERVO_LEFT_ARM, 110.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_ARM, 70.0f);
    BSP_ServoSetAngle(SERVO_LEFT_LEG, 70.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_LEG, 110.0f);
    BSP_DelayMs(250);

    DOG_MotionInitPose();
}

void DOG_MotionBackward(void)
{
    BSP_ServoSetAngle(SERVO_LEFT_ARM, 110.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_ARM, 70.0f);
    BSP_ServoSetAngle(SERVO_LEFT_LEG, 110.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_LEG, 70.0f);
    BSP_DelayMs(250);

    BSP_ServoSetAngle(SERVO_LEFT_ARM, 70.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_ARM, 110.0f);
    BSP_ServoSetAngle(SERVO_LEFT_LEG, 70.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_LEG, 110.0f);
    BSP_DelayMs(250);

    DOG_MotionInitPose();
}

void DOG_MotionSit(void)
{
    BSP_ServoSetAngle(SERVO_LEFT_LEG, 135.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_LEG, 45.0f);
    BSP_ServoSetAngle(SERVO_LEFT_ARM, 80.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_ARM, 100.0f);
}

void DOG_MotionLie(void)
{
    BSP_ServoSetAngle(SERVO_LEFT_ARM, 40.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_ARM, 140.0f);
    BSP_ServoSetAngle(SERVO_LEFT_LEG, 140.0f);
    BSP_ServoSetAngle(SERVO_RIGHT_LEG, 40.0f);
}
