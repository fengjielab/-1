#include "spi_dac.h"


void Delay_us(uint32_t us)
{
    uint32_t i, j;
    for(i = 0; i < us; i++)
    {
        for(j = 0; j < 8; j++)
        {
        }
    }
}



void SPI1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    SPI_InitTypeDef SPI_InitStructure;
    
    /* ---------- 1. 使能各时钟 ---------- */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC | RCC_APB2Periph_SPI1, ENABLE);
	
    /* ========== SPI1 配置 ========== */
    /* SCK: PA5, MOSI: PA7 (复用推挽) */
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_5 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* SYNC: PC4 (推挽输出, 初始高) */
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_4;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
	  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);
    
    // 初始化SPI2 - 使用模式0 (CPOL=0, CPHA=0)
    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;     // 时钟空闲时为低电平
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;   // 第一个时钟沿采样
    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_32;  // 进一步降低速度以提高可靠性
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;  // 高位先发送
    SPI_InitStructure.SPI_CRCPolynomial = 7;
		
    SPI_Init(SPI1, &SPI_InitStructure);
    SPI_Cmd(SPI1, ENABLE);
    
    // 设置NSS为高电平
    GPIO_SetBits(GPIOC, GPIO_Pin_4);
}

void SPI2_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    SPI_InitTypeDef SPI_InitStructure;
    
    // 使能SPI2和GPIOB时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    // 配置SPI2引脚
    // NSS: PB12, SCK: PB13, MISO: PB14, MOSI: PB15
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    // NSS引脚配置为推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 初始化SPI2 - 使用模式0 (CPOL=0, CPHA=0)
    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;     // 时钟空闲时为低电平
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;   // 第一个时钟沿采样
    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_16;  // 进一步降低速度以提高可靠性
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;  // 高位先发送
    SPI_InitStructure.SPI_CRCPolynomial = 7;
    SPI_Init(SPI2, &SPI_InitStructure);
    
    // 使能SPI2
    SPI_Cmd(SPI2, ENABLE);
    
    // 设置NSS为高电平
    GPIO_SetBits(GPIOB, GPIO_Pin_12);
		
}

void SPI3_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    SPI_InitTypeDef SPI_InitStructure;
    
    // 使能SPI2和GPIOB时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI3, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);
    
    /* ========== SPI3 配置 ========== */
    /* SCK: PB3, MOSI: PB5 (默认复用功能, 无需重映射) */
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_3 | GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
	  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    /* SYNC: PA15 (推挽输出) */
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
	  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    
    // 初始化SPI2 - 使用模式0 (CPOL=0, CPHA=0)
    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;     // 时钟空闲时为低电平
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;   // 第一个时钟沿采样
    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_16;  // 进一步降低速度以提高可靠性
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;  // 高位先发送
    SPI_InitStructure.SPI_CRCPolynomial = 7;
		
    SPI_Init(SPI3, &SPI_InitStructure);
    SPI_Cmd(SPI3, ENABLE);
    
    // 设置NSS为高电平
    GPIO_SetBits(GPIOA, GPIO_Pin_15);
}
void DAC1_Write(uint16_t value)
{

     uint16_t data1 ;

    data1 = (uint16_t)(((uint32_t)value * 4095 / 3300) & 0xFFF) << 2;
	   
    // 确保NSS为高电平
    GPIO_SetBits(GPIOC, GPIO_Pin_4);
    Delay_us(1);
    
    // 拉低NSS，开始传输
    GPIO_ResetBits(GPIOC, GPIO_Pin_4);
    Delay_us(1);
    
    // 发送高8位
    uint8_t high_byte = (data1 >> 8) & 0xFF;
    while(SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
    SPI_I2S_SendData(SPI1, high_byte);
    while(SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_BSY) == SET);
    while(SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET);	
    SPI_I2S_ReceiveData(SPI1);
    
    // 短暂延时
    Delay_us(1);
    
    // 发送低8位
    uint8_t low_byte = data1 & 0xFF;
    while(SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
    SPI_I2S_SendData(SPI1, low_byte);
    while(SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_BSY) == SET);
    while(SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET);	
    SPI_I2S_ReceiveData(SPI1);
    
    // 短暂延时
    Delay_us(1);
    
    // 拉高NSS，结束传输
    GPIO_SetBits(GPIOC, GPIO_Pin_4);
    
    // 短暂延时，确保DAC有时间处理数据
    Delay_us(2);
}
void DAC2_Write(uint16_t value)
{

    uint16_t data2 ;

    data2 = (uint16_t)(((uint32_t)value * 4095 / 3300) & 0xFFF) << 2;

    // 确保NSS为高电平
    GPIO_SetBits(GPIOB, GPIO_Pin_12);
    Delay_us(1);
    
    // 拉低NSS，开始传输
    GPIO_ResetBits(GPIOB, GPIO_Pin_12);
    Delay_us(1);
    
    // 发送高8位
    uint8_t high_byte = (data2 >> 8) & 0xFF;
    while(SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_TXE) == RESET);
    SPI_I2S_SendData(SPI2, high_byte);
    while(SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_BSY) == SET);
    while(SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE) == RESET);
    SPI_I2S_ReceiveData(SPI2);
    
    // 短暂延时
    Delay_us(1);
    
    // 发送低8位
    uint8_t low_byte = data2 & 0xFF;
    while(SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_TXE) == RESET);
    SPI_I2S_SendData(SPI2, low_byte);
    while(SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_BSY) == SET);
    while(SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE) == RESET);
    SPI_I2S_ReceiveData(SPI2);
    
    // 短暂延时
    Delay_us(1);
    
    // 拉高NSS，结束传输
    GPIO_SetBits(GPIOB, GPIO_Pin_12);
    
    // 短暂延时，确保DAC有时间处理数据
    Delay_us(2);
		
}

void DAC3_Write(uint16_t value)
{

    uint16_t data3 ;

    data3 = (uint16_t)(((uint32_t)value * 4095 / 3300) & 0xFFF) << 2;
	   
    // 确保NSS为高电平
    GPIO_SetBits(GPIOA, GPIO_Pin_15);
    Delay_us(1);
    
    // 拉低NSS，开始传输
    GPIO_ResetBits(GPIOA, GPIO_Pin_15);
    Delay_us(1);
    
    // 发送高8位
    uint8_t high_byte = (data3 >> 8) & 0xFF;
    while(SPI_I2S_GetFlagStatus(SPI3, SPI_I2S_FLAG_TXE) == RESET);
    SPI_I2S_SendData(SPI3, high_byte);
    while(SPI_I2S_GetFlagStatus(SPI3, SPI_I2S_FLAG_BSY) == SET);
    while(SPI_I2S_GetFlagStatus(SPI3, SPI_I2S_FLAG_RXNE) == RESET);	
    SPI_I2S_ReceiveData(SPI3);
    
    // 短暂延时
    Delay_us(1);
    
    // 发送低8位
    uint8_t low_byte = data3 & 0xFF;
    while(SPI_I2S_GetFlagStatus(SPI3, SPI_I2S_FLAG_TXE) == RESET);
    SPI_I2S_SendData(SPI3, low_byte);
    while(SPI_I2S_GetFlagStatus(SPI3, SPI_I2S_FLAG_BSY) == SET);
    while(SPI_I2S_GetFlagStatus(SPI3, SPI_I2S_FLAG_RXNE) == RESET);	
    SPI_I2S_ReceiveData(SPI3);
    
    // 短暂延时
    Delay_us(1);
    
    // 拉高NSS，结束传输
    GPIO_SetBits(GPIOA, GPIO_Pin_15);
    
    // 短暂延时，确保DAC有时间处理数据
    Delay_us(2);
}

void DAC_SPI_Init(void)
{
	
	 GPIO_InitTypeDef  GPIO_InitStructure;
		
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE  | RCC_APB2Periph_AFIO, ENABLE);	 //使能PC端口时钟
   GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	 GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;				  
	 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 //推挽输出
	 GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		 //IO口速度为50MHz
	 GPIO_Init(GPIOE, &GPIO_InitStructure);					 //根据设定参数初始化
	 GPIO_ResetBits(GPIOE, GPIO_Pin_12);
	
	 SPI1_Init();
	 SPI2_Init();
	 SPI3_Init();	
}




