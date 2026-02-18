#ifndef __DOG_APP_H
#define __DOG_APP_H

#include "stm32f10x.h"

typedef enum
{
    DOG_FACE_BOOT = 0,
    DOG_FACE_HAPPY,
    DOG_FACE_WALK_FWD,
    DOG_FACE_WALK_BACK,
    DOG_FACE_SIT,
    DOG_FACE_LIE
} DogFace_t;

typedef enum
{
    AUDIO_BOOT = 0,
    AUDIO_PET,
    AUDIO_FWD,
    AUDIO_BACK,
    AUDIO_SIT,
    AUDIO_LIE
} AudioEvent_t;

typedef enum
{
    CMD_NONE = 0,
    CMD_FORWARD,
    CMD_BACKWARD,
    CMD_SIT,
    CMD_LIE
} DogCommand_t;

void DOG_AppInit(void);
void DOG_AppTask(void);

#endif
