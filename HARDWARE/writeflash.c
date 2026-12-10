#include "writeflash.h"



u16 FLASH_ReadHalfWord(u32 faddr)
{
	return *(vu16*)faddr; 
} 
void myWrite_Flash(uint32_t Address,uint16_t Data)
{
    uint16_t Halfword;

    FLASH_Unlock();
    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
		FLASH_ErasePage(Address);

		FLASH_ProgramHalfWord(Address, Data);
	
    FLASH_Lock();
}