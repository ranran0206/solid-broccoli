#include "bsp_audio.h"
#include "bsp_asrpro.h"

void BSP_AudioInit(void)
{
    /*
     * 当前示例默认通过串口文本通知外置音频模块。
     * 若你使用 DFPlayer、WT588D 或功放芯片，请在这里改为对应驱动初始化。
     */
}

void BSP_AudioPlay(AudioEvent_t event)
{
    switch (event)
    {
    case AUDIO_BOOT:
        BSP_ASRPRO_SendText("AUDIO:BOOT\r\n");
        break;
    case AUDIO_PET:
        BSP_ASRPRO_SendText("AUDIO:PET\r\n");
        break;
    case AUDIO_FWD:
        BSP_ASRPRO_SendText("AUDIO:FWD\r\n");
        break;
    case AUDIO_BACK:
        BSP_ASRPRO_SendText("AUDIO:BACK\r\n");
        break;
    case AUDIO_SIT:
        BSP_ASRPRO_SendText("AUDIO:SIT\r\n");
        break;
    case AUDIO_LIE:
        BSP_ASRPRO_SendText("AUDIO:LIE\r\n");
        break;
    default:
        break;
    }
}
