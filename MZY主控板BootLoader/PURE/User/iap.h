#ifndef __IAP_H
#define __IAP_H

#include "boot.h"

void bootloader_upgrade(void);
void jump_to_app(uint32_t app_addr);

#endif /* __IAP_H */
