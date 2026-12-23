#include "boot.h"
#include "flash.h"
#include "iap.h"

int main(void)
{
    uint16_t need_upgrade = flash_read_halfword(FLASH_NEED_UPGRADE);

    if (need_upgrade == 0x01)
    {
        /* 需要升级: 进入升级模式 */
        bootloader_upgrade();
    }
    else
    {
        /* 不需要升级: 跳转到当前运行区(A 或 B) */
        uint16_t function_block = flash_read_halfword(FLASH_FUNCTION_BLOCK);
        uint32_t app_addr = (function_block == BLOCK_B) ? APP_B_ADDR : APP_A_ADDR;
        jump_to_app(app_addr);
    }

    while (1);
}
