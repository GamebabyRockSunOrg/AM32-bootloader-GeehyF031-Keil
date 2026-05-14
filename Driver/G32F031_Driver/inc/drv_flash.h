#ifndef __DRV_FLASH_H__
#define __DRV_FLASH_H__
#include "stdint.h"
//#include "Global_Variable.h"

//FLASH 扇区的起始地址
#define ADDR_FLASH_SECTOR_0     ((uint32_t)0x08000000)   //扇区0起始地址
#define ADDR_FLASH_SECTOR_1     ((uint32_t)0x08001000)   //扇区1起始地址
#define ADDR_FLASH_SECTOR_2     ((uint32_t)0x08002000)   //扇区2起始地址
#define ADDR_FLASH_SECTOR_3     ((uint32_t)0x08003000)   //扇区3起始地址
#define ADDR_FLASH_SECTOR_4     ((uint32_t)0x08004000)   //扇区4起始地址
#define ADDR_FLASH_SECTOR_5     ((uint32_t)0x08005000)   //扇区5起始地址
#define ADDR_FLASH_SECTOR_6     ((uint32_t)0x08006000)   //扇区6起始地址
#define ADDR_FLASH_SECTOR_7     ((uint32_t)0x08007000)   //扇区7起始地址
#define ADDR_FLASH_SECTOR_8     ((uint32_t)0x08008000)   //扇区8起始地址
#define ADDR_FLASH_SECTOR_9     ((uint32_t)0x08009000)   //扇区9起始地址
#define ADDR_FLASH_SECTOR_10    ((uint32_t)0x0800A000)   //扇区10起始地址
#define ADDR_FLASH_SECTOR_11    ((uint32_t)0x0800B000)   //扇区11起始地址
#define ADDR_FLASH_SECTOR_12    ((uint32_t)0x0800C000)   //扇区12起始地址
#define ADDR_FLASH_SECTOR_13    ((uint32_t)0x0800D000)   //扇区13起始地址
#define ADDR_FLASH_SECTOR_14    ((uint32_t)0x0800E000)   //扇区14起始地址 
#define ADDR_FLASH_SECTOR_15    ((uint32_t)0x0800F000)   //扇区15起始地址



#define   FLASH_PAGE_SIZE           1024  //每页字节数
#define   EEPROM_MAX_SIZE           (4096)  //用于内部EEPROM的总字节数
  
#define   DATA_FLASH_BASE             (0x08010000 - EEPROM_MAX_SIZE)   //功能码起始存储地址  

#define REG32(addr) (*(volatile unsigned long * )(addr))

#define STM_SECTOR_SIZE 1024 //字节
//FLASH起始地址
#define APM32_FLASH_BASE 0x08000000     //STM32 FLASH的起始地址
#define APM32_FLASH_SIZE 64             //所选STM32的FLASH容量大小(单位为K)

#define   FlashEeprom_Unlock()                FMC_Unlock()
#define   FlashEeprom_Lock()                  FMC_Lock()
#define   FlashEeprom_ErasePage(Addr)         FMC_ErasePage(Addr)
#define   FlashEeprom_WriteWord(Addr,Data)    FMC_ProgramWord(Addr,Data)






void check_flash(void);

uint16_t get_crc16(uint8_t *ptr,  uint8_t len);
void apm_flash_read(uint32_t ReadAddr,uint16_t *pBuffer,uint16_t NumToRead);
void apm_flash_write(uint32_t WriteAddr,uint16_t *pBuffer,uint16_t NumToWrite);
void apm_flash_write_nocheck(uint32_t WriteAddr,uint16_t *pBuffer,uint16_t NumToWrite);
uint16_t apm_flash_read_halfword(uint32_t faddr);



#endif









