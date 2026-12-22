#include "pulse_task.h"


//*********************************************************************************************************************//

void usb_send_pre_data(u8 Cmd,u8 cun,u8 guan,u8 chi)
{
	 u8 dat[8];
   u8 i;
	 
	 dat[0]=0xAA;
	 dat[1]=0x55;
	 dat[2]=Cmd;

	 dat[3]=cun;
	 dat[4]=guan;
	 dat[5]=chi;
	
	 dat[6]=0x0D;	
	 dat[7]=0x0A;	
	
	for(i=0;i<8;i++)
	{
		USB_USART_SendData(dat[i]); 
	}	
}

//远程升级
//发送版本号
void usb_send_version(void)
{
	 u8 dat[9];
   u8 i;
	 
	 dat[0]=0xAA;
	 dat[1]=0x55;
	 dat[2]=0x18;
	 dat[3]=APP_VERSION_H;
	 dat[4]=APP_VERSION_M;
	 dat[5]=APP_VERSION_L;
	 dat[6]=0x0A;
#ifdef APP_SLOT_B
	 dat[6]=0x0B;
#endif
	 dat[7]=0x0D;	
	 dat[8]=0x0A;	
	
	for(i=0;i<9;i++)
	{
		USB_USART_SendData(dat[i]); 
	}
}

