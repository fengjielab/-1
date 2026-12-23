#include "flash.h"

/* 读一个半字(2字节) */
uint16_t flash_read_halfword(uint32_t addr)
{
    return *(volatile uint16_t*)addr;
}

/* 写一个标志: 擦除所在页, 再写一个半字 */
void flash_write_flag(uint32_t addr, uint16_t value)
{
    FLASH_Unlock();
    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
    FLASH_ErasePage(addr);
    FLASH_ProgramHalfWord(addr, value);
    FLASH_Lock();
}

/* 写一页数据: 先擦整页, 再逐半字写入
 * addr 必须页对齐(2KB), len 必须为偶数且 <= 2048
 */
void flash_write_page(uint32_t addr, const uint8_t* buf, uint16_t len)
{
    uint16_t i;

    FLASH_Unlock();
    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
    FLASH_ErasePage(addr);

    for (i = 0; i < len; i += 2)
    {
        uint16_t hw = (uint16_t)buf[i] | ((uint16_t)buf[i + 1] << 8);
        FLASH_ProgramHalfWord(addr + i, hw);
    }

    FLASH_Lock();
}
