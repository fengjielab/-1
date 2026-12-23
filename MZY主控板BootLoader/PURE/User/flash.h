#ifndef __FLASH_H
#define __FLASH_H

#include "boot.h"

uint16_t flash_read_halfword(uint32_t addr);
void flash_write_flag(uint32_t addr, uint16_t value);
void flash_write_page(uint32_t addr, const uint8_t* buf, uint16_t len);

#endif /* __FLASH_H */
