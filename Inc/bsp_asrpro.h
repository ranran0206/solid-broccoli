#ifndef __BSP_ASRPRO_H
#define __BSP_ASRPRO_H

#include "dog_app.h"

void BSP_ASRPRO_Init(uint32_t baud);
DogCommand_t BSP_ASRPRO_FetchCommand(void);
void BSP_ASRPRO_SendText(const char *text);

#endif
