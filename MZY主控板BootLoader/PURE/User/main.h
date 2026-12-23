#ifndef __MAIN_H_
#define __MAIN_H_
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>
#include "stm32f10x_conf.h"
#include "stm32f10x.h"
/**********************************************************/

/**********************************************************/
#define   Version            "Common_zk_Boot_210924"    //前缀，区分不同机型
/**********************************************************/
#include "bsp_usart.h"
#include "bsp_gpio.h"
#include "bsp_delay.h"
#include "bsp_timer.h"
#include "bsp_24cxx.h"
#include "bsp_myiic.h"

//for Upgrade
#define EEADDR_Need_Upgrade             0x100   //判断是否需要升级标志位地址   0x00:不需要   0x01:需要
#define EEADDR_Upgrade_Block            0x101   //升级区块选择标志位地址       0x01:A   0x02:B
#define EEADDR_Function_Block           0x102   //正运行区块标志位地址         0x01:A   0x02:B
#define EEADDR_Happened_Upgrade         0x103   //判断是否执行升级标志位地址   0x00:没有   0x01:有

#define EEADDR_Upgrade_csrId_len        0x104   //csrId长度地址
#define EEADDR_Upgrade_csrId            0x105   //升级csrId地址

//#define EEADDR_URL_len                  0x114   //url长度地址
//#define EEADDR_URL                      0x115   //url地址 

//#define EEADDR_TOTAL_len                0x114   //total长度地址
//#define EEADDR_TOTAL                    0x115   //total地址 

typedef struct    
{
    u8 flag ;             //标志	
    u8 data;              
    u8 ntmp[500];         //缓存池
    char ndat[500];       //有效数据池
    u16 nlen;              // 数据长度
    u16 countStart;        //开始计数
    u16 countEnd;          //结束计数	
    u16 i;	              //缓存池计数
	
	  char Sendmsg[300];  
	  char SendMsg[300];		

	  char *ptotal	;           //total
	  char *ptotal_tail	;
    unsigned char total_len;	
		char total[5];	
	
	  char *pnumb	;           //numb
	  char *pnumb_tail	;
    unsigned char numb_len;	
		char numb[5];	

	  char *ppack	;           //pack
	  char *ppack_tail	;
    unsigned char pack_len;	
		unsigned char pack[100];	

	  char *pserialPort	;         //serialPort=addr
	  char *pserialPorttail	;
		char  serialPort[3];
		unsigned char serialPortlen;			
    unsigned char serialPort_addr;	
	
}ANDRDAT;
extern ANDRDAT andrdat;

#define HBYTE(a)               ((unsigned char)(((unsigned short)(a) >> 8) & 0xFF))
#define LBYTE(a)               ((unsigned char)((unsigned short)(a)& 0xff))
#define MAKEWORD(bLow,bHigh)   ((unsigned short)(((unsigned char)(bLow))|(((unsigned short)((unsigned char)(bHigh)))<<8)))
/**********************************************************/
extern char sttmp[200];
extern u8 Upgrade_Block;
extern u8 Function_Block;
extern u8 Need_Upgrade;
extern u8 upgrade_flag;
/**********************************************************/
void send_zkStart_resultstr(char *results);
void send_zkWill_resultstr(char *results);
void send_zkFinish_resultstr(char *results);
/**********************************************************/
#endif
