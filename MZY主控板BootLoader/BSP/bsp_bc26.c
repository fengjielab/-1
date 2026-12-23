#include "bsp_bc26.h"
//******************************************//
//应为 bsp_ec20.h
//******************************************//
EC20_init EC20init;


void EC20_Choice(void) //选择EC20模块 
{
//	GPIO_SetBits(GPIOB,GPIO_Pin_3);	
//	GPIO_ResetBits(GPIOD,GPIO_Pin_7);	
}

void EC20_Power(void)
{   
    GPIO_SetBits(GPIOC,GPIO_Pin_0);   //复位
		delay_ms(200);
    GPIO_ResetBits(GPIOC, GPIO_Pin_0);   
		delay_ms(1000);
		delay_ms(1000);
		delay_ms(1000);
		delay_ms(1000);	
	  USART_DEBUG("\r\nEC20_Power\r\n");
}

void printf_ATE0(void)
{
	
    printf("ATE0\r\n");
	
}
void printf_CESQ(void)//查询信号强度
{

    printf("AT+CSQ\r\n"); 

}

void printf_CGATT(void)//获取网络状态
{
	
    printf("AT+CGATT?\r\n");
	
}

//**************************************************************************************************************************//
void printf_QHTTPGET(void)//获取数据包到缓存   +QHTTPGET: 0,200,72128
{
	
    printf("AT+QHTTPGET=80\r\n");
	
}
void printf_QHTTPREAD(void)//读取缓存中的数据包   --CONNECT   ......OK     +QHTTPREAD: 0
{
	
    printf("AT+QHTTPREAD=80\r\n");
	
}
void printf_QHTTPURL(u16 count)//推送链接长度   --CONNECT
{
	
	printf("AT+QHTTPURL=%d,80\r\n",count);//发布MQTT数据消息长度 

}
void printf_URL(char* url)//推送链接   --OK
{
	
	printf("%s\r\n",url);

}


