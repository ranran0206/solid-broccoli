#include "bsp_asrpro.h"
#include "stm32f10x_usart.h"
#include <string.h>

static volatile DogCommand_t s_pendingCmd = CMD_NONE;
static volatile uint8_t s_rxBuf[32];
static volatile uint8_t s_rxIdx = 0;

static void parse_line(const char *line)
{
    if (strcmp(line, "FORWARD") == 0 || strcmp(line, "前进") == 0)
    {
        s_pendingCmd = CMD_FORWARD;
    }
    else if (strcmp(line, "BACKWARD") == 0 || strcmp(line, "后退") == 0)
    {
        s_pendingCmd = CMD_BACKWARD;
    }
    else if (strcmp(line, "SIT") == 0 || strcmp(line, "坐下") == 0)
    {
        s_pendingCmd = CMD_SIT;
    }
    else if (strcmp(line, "LIE") == 0 || strcmp(line, "趴下") == 0)
    {
        s_pendingCmd = CMD_LIE;
    }
}

void BSP_ASRPRO_Init(uint32_t baud)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef gpio;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;

    gpio.GPIO_Pin = GPIO_Pin_9;
    gpio.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &gpio);

    gpio.GPIO_Pin = GPIO_Pin_10;
    gpio.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &gpio);

    USART_InitTypeDef us;
    us.USART_BaudRate = baud;
    us.USART_WordLength = USART_WordLength_8b;
    us.USART_StopBits = USART_StopBits_1;
    us.USART_Parity = USART_Parity_No;
    us.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    us.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_Init(USART1, &us);

    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = USART1_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 1;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);

    USART_Cmd(USART1, ENABLE);
}

DogCommand_t BSP_ASRPRO_FetchCommand(void)
{
    DogCommand_t cmd = s_pendingCmd;
    s_pendingCmd = CMD_NONE;
    return cmd;
}

void BSP_ASRPRO_SendText(const char *text)
{
    while (*text)
    {
        USART_SendData(USART1, (uint16_t)(*text));
        while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET)
        {
        }
        text++;
    }
}

void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        uint8_t ch = (uint8_t)USART_ReceiveData(USART1);
        if (ch == '\r' || ch == '\n')
        {
            if (s_rxIdx > 0)
            {
                s_rxBuf[s_rxIdx] = '\0';
                parse_line((const char *)s_rxBuf);
                s_rxIdx = 0;
            }
        }
        else
        {
            if (s_rxIdx < (sizeof(s_rxBuf) - 1U))
            {
                s_rxBuf[s_rxIdx++] = ch;
            }
            else
            {
                s_rxIdx = 0;
            }
        }
    }
}
