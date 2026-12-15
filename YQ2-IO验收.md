# YQ2 固件引脚变更与验收

目标板为 YQ2，主控 STM32F103VCT6。以下“原配置”指本工程改动前实际运行的固件。板卡接线依据为 YQ2 第 4 页 U5 及两版图纸对照。

| 信号 | 原配置 | YQ2 固件 | 上板检查 |
|---|---|---|---|
| HALL_1_ADC | PC0 / IN10 | PC1 / ADC1_IN11，DMA 序位 1 | 单独改变霍尔 1，观察 ADC1_ConvertedValue[0] |
| HALL_2_ADC | PC1 / IN11 | PC2 / ADC1_IN12，DMA 序位 2 | 单独改变霍尔 2，观察数组 [1] |
| HALL_3_ADC | PC2 / IN12 | PC3 / ADC1_IN13，DMA 序位 3 | 单独改变霍尔 3，观察数组 [2] |
| LED1 | PC7 | PD1，推挽，高电平点亮 | 观察主循环每 500 ms 翻转，再分别核对 ON、OFF 的亮灭 |

PC0 留给驱动板温度输入。当前扫描序列只有三路霍尔，DMA 缓冲区长度仍为 3。ADC 时钟配置为 PCLK2 / 6。

| 现有接口 | YQ2 引脚 | 上板检查 |
|---|---|---|
| 三路 SPI DAC（SCK / MOSI / SYNC） | PA5 / PA7 / PC4；PB13 / PB15 / PB12；PB3 / PB5 / PA15 | 断开执行机构负载，经现有 USB 命令分别改变三路设定，测各路片选、时钟和模拟输出，核对通道对应关系 |
| 偏置和驱动 | I²C1 PB6/PB7，片内 DAC PA4，DRI_OE PE12 | 核对启动时的 I²C 写入、偏置电压和使能电平 |
| USB / 串口 | USB D− PA11、D+ PA12；USART2 TX PA2、RX PA3 | 验证 USB 枚举及命令，串口 115200 8N1 检查启动信息 |
| SWD | PA13 / PA14 | 调试器连接并观察三路 DMA 值；SPI 初始化释放 JTAG 引脚供 SPI3 使用 |

旧按键初始化只开 GPIO 时钟，扫描调用已注释。PB0 在新版用于蜂鸣器，PC4 用于 DAC 片选。当前 Keil 目标未包含旧的 motor.c、exti.c 和 adc_dma.c。

新版的温度采集（PC0）、风扇（PA1）、EEPROM（PB10/PB11）、蜂鸣器（PB0）、左右灯（PD3/PD2）、模式灯（PC11/PD0）、工作状态灯（PC10/PC12）和 WORK_MODE（PD4）本轮未接入业务逻辑。

验证记录：Keil 目标 LED 全量编译、链接和 HEX 生成通过，0 个错误，2 条警告均来自原有 key.c（未使用的局部变量、文件末尾缺换行）。日志在 USER/YQ2-build.log，产物在 OBJ/LED.hex。上表中的所有实板检查均待执行。
