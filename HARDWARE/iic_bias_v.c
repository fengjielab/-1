#include "iic_bias_v.h"


void I2C1_Init(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    I2C_InitTypeDef   I2C_InitStructure;

    // 1. 使能时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);

    // 2. 配置 SCL(PB6) 和 SDA(PB7) 为复用开漏输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;   // 复用开漏
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 3. 配置 I2C1
    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;        // 快速模式占空比
    I2C_InitStructure.I2C_OwnAddress1 = 0x00;                 // 主机模式，自身地址无关
    I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;               // 使能应答
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_InitStructure.I2C_ClockSpeed = 400000;                // 400kHz 快速模式
    I2C_Init(I2C1, &I2C_InitStructure);

    // 4. 使能 I2C1
    I2C_Cmd(I2C1, ENABLE);
}




/**
  * @brief  向指定地址的MCP4725写入12位DAC值
  * @param  addr   器件7位地址（0x60或0x61）
  * @param  data   12位DAC输出值（0~4095）
  * @retval 无
  */
void MCP4725_WriteData(uint8_t addr, uint16_t data) {
	
    if(data > 3300) data = 3300;
    data = (uint16_t)((uint32_t)data * 4095 / 3300);
	
    // 等待I2C总线空闲
    while(I2C_GetFlagStatus(I2C1, I2C_FLAG_BUSY));

    // 产生起始信号
    I2C_GenerateSTART(I2C1, ENABLE);
    // 等待EV5: 起始信号已发送
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT));

    // 发送从机地址（写方向），7位地址左移1位
    I2C_Send7bitAddress(I2C1, addr << 1, I2C_Direction_Transmitter);
    // 等待EV6: 从机应答
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

    // 第一字节：高4位为数据[11:8]，PD1:PD0 = 0:0 正常模式
    uint8_t highByte = (data >> 8) & 0x0F;   // 仅保留D11..D8
    I2C_SendData(I2C1, highByte);
    // 等待字节发送完成
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    // 第二字节：数据[7:0]
    uint8_t lowByte = data & 0xFF;
    I2C_SendData(I2C1, lowByte);
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    // 产生停止信号
    I2C_GenerateSTOP(I2C1, ENABLE);
}



//************************************************************************************************************************//
/**
 * @brief  初始化 DAC 通道1，PA4 输出模拟电压
 * @note   不需要触发，通过软件直接写 DAC 数据寄存器更新输出
 */
void DAC1_Init(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    DAC_InitTypeDef   DAC_InitStructure;

    // ---------- 使能时钟 ----------
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_DAC, ENABLE);   // DAC 时钟在 APB1

    // ---------- 配置 PA4 为模拟输入（DAC 输出必须设为模拟模式）----------
    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_4;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;         // 关键：模拟输入
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // ---------- DAC 通道1 配置 ----------
    DAC_InitStructure.DAC_Trigger = DAC_Trigger_None;     // 不使用触发，软件直接写入
    DAC_InitStructure.DAC_WaveGeneration = DAC_WaveGeneration_None;   // 不产生波形
    DAC_InitStructure.DAC_LFSRUnmask_TriangleAmplitude = DAC_LFSRUnmask_Bit0; // 无关
    DAC_InitStructure.DAC_OutputBuffer = DAC_OutputBuffer_Enable;   // 使能输出缓冲（可根据负载决定）
    DAC_Init(DAC_Channel_1, &DAC_InitStructure);

    // ---------- 使能 DAC 通道1 ----------
    DAC_Cmd(DAC_Channel_1, ENABLE);
}

/**
 * @brief  设置 DAC 通道1 输出原始值 (0~4095)
 */
void DAC1_SetValue(uint16_t value)
{
    if(value > 4095) value = 4095;
    DAC_SetChannel1Data(DAC_Align_12b_R, value);   // 12位右对齐
}

/**
 * @brief  设置 DAC 通道1 输出电压 (单位 V)
 * @param  voltage  目标电压 (0 ~ VREF)
 * @param  vref     参考电压，通常 3.3V
 */
void DAC1_SetVoltage(float voltage, float vref)
{
    uint16_t val;
    if(voltage < 0) voltage = 0;
    if(voltage > vref) voltage = vref;

    val = (uint16_t)((voltage / vref) * 4095);
    if(val > 4095) val = 4095;
    DAC_SetChannel1Data(DAC_Align_12b_R, val);
}
