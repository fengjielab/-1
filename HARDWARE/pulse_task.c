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


