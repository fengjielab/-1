#ifndef __BOOT_H
#define __BOOT_H

#include "stm32f10x.h"

/* ================= Flash 分区 ================= */
/* bootloader 占 32KB (0x08000000 ~ 0x08008000) */
#define APP_A_ADDR      0x08008000   /* APP A 区起始 */
#define APP_B_ADDR      0x0801C000   /* APP B 区起始 */
#define APP_SIZE        0x14000      /* 每区 80KB */

/* ================= 标志位存储(每个占一页 2KB) ================= */
#define FLASH_NEED_UPGRADE    0x0803E000  /* 是否需要升级  0x00:否 0x01:是 */
#define FLASH_UPGRADE_BLOCK   0x0803E800  /* 升级到哪个区  0x0A:A 0x0B:B */
#define FLASH_FUNCTION_BLOCK  0x0803F000  /* 当前运行区    0x0A:A 0x0B:B */

#define BLOCK_A   0x0A
#define BLOCK_B   0x0B

/* ================= 升级命令(AA55帧的 cmd 字节) ================= */
#define CMD_START_UPGRADE   0x12   /* 开始升级(携带固件大小) */
#define CMD_ACK_START       0x13   /* 开始升级应答 */
#define CMD_END_UPGRADE     0x14   /* 结束升级 */
#define CMD_ACK_END         0x15   /* 升级结果 */

/* 升级结果码 */
#define UPGRADE_OK           0x00
#define UPGRADE_ERR_CRC			 0x01
#define UPGRADE_ERR_FLASH    0x02

/* ================= USB 收发缓冲 ================= */
#define USB_USART_TXFIFO_SIZE   512   /* USB 发送 FIFO 大小 */
#define USB_RX_BUF_SIZE         4096   /* USB 接收环形缓冲大小 */
#define FLASH_PAGE_SIZE         2048  /* 一页 flash 2KB */

#endif /* __BOOT_H */
