#include "bsp_oled.h"
#include "stm32f10x_i2c.h"

#define OLED_ADDR 0x78

static const uint8_t g_face_boot[8]  = {0x3C,0x42,0xA9,0x85,0xA9,0x91,0x42,0x3C};
static const uint8_t g_face_happy[8] = {0x3C,0x42,0xA1,0x85,0x91,0xA9,0x42,0x3C};
static const uint8_t g_face_fwd[8]   = {0x10,0x18,0x1C,0xFE,0x1C,0x18,0x10,0x00};
static const uint8_t g_face_back[8]  = {0x08,0x18,0x38,0xFE,0x38,0x18,0x08,0x00};
static const uint8_t g_face_sit[8]   = {0x00,0x66,0x66,0x18,0x18,0x7E,0x24,0x00};
static const uint8_t g_face_lie[8]   = {0x00,0x7E,0x00,0x18,0x18,0x00,0x7E,0x00};

static void i2c_wait_event(uint32_t event)
{
    while (!I2C_CheckEvent(I2C1, event))
    {
    }
}

static void oled_write_cmd(uint8_t cmd)
{
    I2C_GenerateSTART(I2C1, ENABLE);
    i2c_wait_event(I2C_EVENT_MASTER_MODE_SELECT);
    I2C_Send7bitAddress(I2C1, OLED_ADDR, I2C_Direction_Transmitter);
    i2c_wait_event(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED);
    I2C_SendData(I2C1, 0x00);
    i2c_wait_event(I2C_EVENT_MASTER_BYTE_TRANSMITTED);
    I2C_SendData(I2C1, cmd);
    i2c_wait_event(I2C_EVENT_MASTER_BYTE_TRANSMITTED);
    I2C_GenerateSTOP(I2C1, ENABLE);
}

static void oled_write_data(uint8_t data)
{
    I2C_GenerateSTART(I2C1, ENABLE);
    i2c_wait_event(I2C_EVENT_MASTER_MODE_SELECT);
    I2C_Send7bitAddress(I2C1, OLED_ADDR, I2C_Direction_Transmitter);
    i2c_wait_event(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED);
    I2C_SendData(I2C1, 0x40);
    i2c_wait_event(I2C_EVENT_MASTER_BYTE_TRANSMITTED);
    I2C_SendData(I2C1, data);
    i2c_wait_event(I2C_EVENT_MASTER_BYTE_TRANSMITTED);
    I2C_GenerateSTOP(I2C1, ENABLE);
}

static void oled_set_pos(uint8_t x, uint8_t page)
{
    oled_write_cmd(0xB0 + page);
    oled_write_cmd(((x & 0xF0) >> 4) | 0x10);
    oled_write_cmd((x & 0x0F) | 0x01);
}

static void oled_clear(void)
{
    uint8_t i, j;
    for (i = 0; i < 8; i++)
    {
        oled_set_pos(0, i);
        for (j = 0; j < 128; j++)
        {
            oled_write_data(0x00);
        }
    }
}

static void oled_draw_face(const uint8_t icon[8])
{
    uint8_t i;
    oled_clear();
    oled_set_pos(60, 3);
    for (i = 0; i < 8; i++)
    {
        oled_write_data(icon[i]);
    }
}

void BSP_OLED_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);

    GPIO_InitTypeDef gpio;
    gpio.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    gpio.GPIO_Mode = GPIO_Mode_AF_OD;
    GPIO_Init(GPIOB, &gpio);

    I2C_InitTypeDef i2c;
    i2c.I2C_Mode = I2C_Mode_I2C;
    i2c.I2C_DutyCycle = I2C_DutyCycle_2;
    i2c.I2C_OwnAddress1 = 0x00;
    i2c.I2C_Ack = I2C_Ack_Enable;
    i2c.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    i2c.I2C_ClockSpeed = 400000;

    I2C_Init(I2C1, &i2c);
    I2C_Cmd(I2C1, ENABLE);

    oled_write_cmd(0xAE);
    oled_write_cmd(0x20);
    oled_write_cmd(0x10);
    oled_write_cmd(0xB0);
    oled_write_cmd(0xC8);
    oled_write_cmd(0x00);
    oled_write_cmd(0x10);
    oled_write_cmd(0x40);
    oled_write_cmd(0x81);
    oled_write_cmd(0xCF);
    oled_write_cmd(0xA1);
    oled_write_cmd(0xA6);
    oled_write_cmd(0xA8);
    oled_write_cmd(0x3F);
    oled_write_cmd(0xA4);
    oled_write_cmd(0xD3);
    oled_write_cmd(0x00);
    oled_write_cmd(0xD5);
    oled_write_cmd(0xF0);
    oled_write_cmd(0xD9);
    oled_write_cmd(0x22);
    oled_write_cmd(0xDA);
    oled_write_cmd(0x12);
    oled_write_cmd(0xDB);
    oled_write_cmd(0x20);
    oled_write_cmd(0x8D);
    oled_write_cmd(0x14);
    oled_write_cmd(0xAF);

    oled_clear();
}

void BSP_OLED_ShowFace(DogFace_t face)
{
    switch (face)
    {
    case DOG_FACE_BOOT:
        oled_draw_face(g_face_boot);
        break;
    case DOG_FACE_HAPPY:
        oled_draw_face(g_face_happy);
        break;
    case DOG_FACE_WALK_FWD:
        oled_draw_face(g_face_fwd);
        break;
    case DOG_FACE_WALK_BACK:
        oled_draw_face(g_face_back);
        break;
    case DOG_FACE_SIT:
        oled_draw_face(g_face_sit);
        break;
    case DOG_FACE_LIE:
        oled_draw_face(g_face_lie);
        break;
    default:
        break;
    }
}
