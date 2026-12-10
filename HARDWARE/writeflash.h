#ifndef __WRITEFLASH_H
#define __WRITEFLASH_H
#include "include.h"



//for Upgrade
#define FLASH_HAND_MODE             0x8035000   //0x00:不需要   0x01:需要

	
	
u16 FLASH_ReadHalfWord(u32 faddr);
void myWrite_Flash(uint32_t Address,uint16_t Data);
#endif  