#include "dog_app.h"
#include "bsp_time.h"
#include "bsp_pwm.h"
#include "bsp_key.h"
#include "bsp_asrpro.h"
#include "bsp_oled.h"
#include "bsp_audio.h"
#include "dog_motion.h"

static void handle_command(DogCommand_t cmd)
{
    switch (cmd)
    {
    case CMD_FORWARD:
        BSP_OLED_ShowFace(DOG_FACE_WALK_FWD);
        BSP_AudioPlay(AUDIO_FWD);
        DOG_MotionForward();
        break;
    case CMD_BACKWARD:
        BSP_OLED_ShowFace(DOG_FACE_WALK_BACK);
        BSP_AudioPlay(AUDIO_BACK);
        DOG_MotionBackward();
        break;
    case CMD_SIT:
        BSP_OLED_ShowFace(DOG_FACE_SIT);
        BSP_AudioPlay(AUDIO_SIT);
        DOG_MotionSit();
        break;
    case CMD_LIE:
        BSP_OLED_ShowFace(DOG_FACE_LIE);
        BSP_AudioPlay(AUDIO_LIE);
        DOG_MotionLie();
        break;
    default:
        break;
    }
}

void DOG_AppInit(void)
{
    SystemInit();
    BSP_TimeInit();
    BSP_PWMInit();
    BSP_KeyInit();
    BSP_ASRPRO_Init(115200);
    BSP_OLED_Init();
    BSP_AudioInit();

    DOG_MotionInitPose();
    BSP_BreathLedSetDuty(10);
    BSP_OLED_ShowFace(DOG_FACE_BOOT);
    BSP_AudioPlay(AUDIO_BOOT);
}

void DOG_AppTask(void)
{
    DogCommand_t cmd;

    BSP_BreathLedTask();

    if (BSP_KeyFetchPetEvent())
    {
        BSP_OLED_ShowFace(DOG_FACE_HAPPY);
        BSP_AudioPlay(AUDIO_PET);
        DOG_MotionTailWag(3);
    }

    cmd = BSP_ASRPRO_FetchCommand();
    if (cmd != CMD_NONE)
    {
        handle_command(cmd);
    }
}
