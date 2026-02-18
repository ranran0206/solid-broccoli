# 曼波机器狗（STM32F103C8T6 + 标准库 + Keil5）

本仓库提供一个可直接放入 Keil5（STM32 标准外设库）工程的应用层参考代码，满足以下目标：

- 上电后 OLED 显示表情1（启动表情）；
- 上电后呼吸灯开始工作，且整个开机期间持续呼吸；
- 按键（PC13）模拟“抚摸”，触发：表情2 + 尾巴摇摆 + 音频事件；
- ASRPRO 通过串口下发语音识别指令，支持：前进、后退、坐下、趴下；
- 不同指令联动：舵机动作 + OLED 表情 + 音频事件。

---

## 1. 引脚分配（按需求表）

- 左手舵机：PA0 (TIM2_CH1)
- 右手舵机：PA1 (TIM2_CH2)
- 左脚舵机：PA2 (TIM2_CH3)
- 右脚舵机：PA3 (TIM2_CH4)
- 尾巴舵机：PB0 (TIM3_CH3)
- OLED_SCL：PB6 (I2C1_SCL)
- OLED_SDA：PB7 (I2C1_SDA)
- ASRPRO_TX -> PA10 (USART1_RX)
- ASRPRO_RX <- PA9 (USART1_TX)
- 按键：PC13 (EXTI13，内部上拉)
- 呼吸灯：PB1 (TIM3_CH4)

> 说明：PB0 与 PB1 同属 TIM3，因此尾巴舵机与呼吸灯共用 50Hz 基准定时器。LED 在 50Hz 下仍可实现占空比呼吸变化。

---

## 2. 代码结构

- `Inc/`：头文件
  - `dog_app.h`：主状态定义
  - `bsp_time.h`：毫秒时基
  - `bsp_pwm.h`：舵机与呼吸灯 PWM
  - `bsp_key.h`：按键 EXTI
  - `bsp_asrpro.h`：ASRPRO 串口协议
  - `bsp_oled.h`：SSD1306 I2C OLED
  - `bsp_audio.h`：音频事件接口
  - `dog_motion.h`：动作编排
- `Src/`：源文件
  - `main.c`：主循环
  - `dog_app.c`：业务逻辑调度
  - `bsp_*.c`：外设驱动
  - `dog_motion.c`：动作实现

---

## 3. ASRPRO 串口协议（示例）

串口：`USART1 @ 115200 8N1`

接收一行文本（`\r` 或 `\n` 结尾）并解析：

- `FORWARD` 或 `前进`
- `BACKWARD` 或 `后退`
- `SIT` 或 `坐下`
- `LIE` 或 `趴下`

你可以在 ASRPRO 侧将语音识别结果映射成上述文本。

---

## 4. Keil5 集成步骤

1. 新建 STM32F103C8 工程并导入 STM32 标准库（SPL）。
2. 将 `Inc/` 加入 Include Path，将 `Src/` 文件加入工程。
3. 启用以下 SPL 源文件（至少）：
   - RCC/GPIO/AFIO
   - TIM
   - I2C
   - USART
   - EXTI
   - misc（NVIC）
4. 启动文件中确保中断向量启用：`SysTick_Handler`、`USART1_IRQHandler`、`EXTI15_10_IRQHandler`。
5. 下载运行。

---

## 5. 音频模块对接说明

当前 `bsp_audio.c` 采用串口文本事件占位输出：

- `AUDIO:BOOT`
- `AUDIO:PET`
- `AUDIO:FWD`
- `AUDIO:BACK`
- `AUDIO:SIT`
- `AUDIO:LIE`

如需真实发声，请在 `BSP_AudioInit/BSP_AudioPlay` 内替换为你的音频芯片控制逻辑（DFPlayer/WT588D/PWM DAC 等）。

---

## 6. 注意事项

- 舵机电源请与主控地共地，建议独立 5V 供电；
- PC13 通常为低速输入口，按键建议硬件去抖；
- OLED I2C 地址默认为 `0x78`（8bit 写地址），若模块不同请修改；
- 若动作幅度和机械结构不匹配，请在 `dog_motion.c` 调整角度。
