#ifndef _BSP_BC26_H
#define _BSP_BC26_H
#include "main.h"


typedef struct    
{
    unsigned char status;
	  unsigned char RDYflag;	
    unsigned char CGATTflag;
	
	  char *pbytenum	;         //bytenum
	  char *ppoint1	;
	  char *ppoint2	;
		char bytenumstr[5];	 
	  unsigned long bytenum;
    	
}EC20_init;
extern EC20_init EC20init;




void EC20_Power(void);
void EC20_Choice(void);

void printf_ATE0(void);
void printf_CESQ(void);//查询信号强度
void printf_CGATT(void);//获取网络状态

void printf_QHTTPGET(void);
void printf_QHTTPREAD(void);
void printf_QHTTPURL(u16 count);
void printf_URL(char* url);




#endif
