#ifndef __AM32CONFIG_H__
#define __AM32CONFIG_H__

#include "dev_include.h"

#define BOOTLOADER_VERSION 4


#define CMD_RUN                     0x00
#define CMD_PROG_FLASH              0x01
#define CMD_ERASE_FLASH             0x02
#define CMD_READ_FLASH_SIL          0x03
#define CMD_VERIFY_FLASH            0x03
#define CMD_VERIFY_FLASH_ARM        0x04
#define CMD_READ_EEPROM             0x04
#define CMD_PROG_EEPROM             0x05
#define CMD_READ_SRAM               0x06
#define CMD_READ_FLASH_ATM          0x07
#define CMD_KEEP_ALIVE              0xFD
#define CMD_SET_ADDRESS             0xFF
#define CMD_SET_BUFFER              0xFE

#define ACK_OK                      0x30
#define ACK_BAD                     0xC1
#define ACK_BAD_CRC                 0xC2

#define DRVICE_FLASH_START          0x00000000
#define FIRMWARE_RELATIVE_START     0x00002000
#define EEPROM_RELATIVE_START       0x00008C00

#define APPLICATION_ADDRESS         (uint32_t)(DRVICE_FLASH_START + 0x1000) // 4k
#define EEPROM_START_ADD            (uint32_t)(DRVICE_FLASH_START + EEPROM_RELATIVE_START)
#define FLASH_END_ADD               (uint32_t)(DRVICE_FLASH_START + 0x7FFF)               // 32 k

#define FLASH_EE_PAGE_NUM               ((uint32_t)1)

#endif
