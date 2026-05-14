#include "eeprom.h"

void save_flash_nolib(uint8_t *data, int length, uint32_t address)
{
    uint32_t index = 0;
    uint32_t pAddress = address;
    uint32_t data_length = length / 4;
    
    /* 1.向堆空间按需申请内存 */
    uint32_t *pFlashBuff =(uint32_t *) malloc(sizeof(uint32_t)*data_length);
    if(pFlashBuff==NULL)
    {
        return ;
    }

    __disable_irq();
    /* 2.数据组包 */
    memset(pFlashBuff, 0, length/4);
    for(int i = 0; i < length / 4 ; i ++ )
    {
        pFlashBuff[i] =  (data[i*4+3]<<24)|(data[i*4+2]<<16)|
                            (data[i*4+1]<<8) | data[i*4];
    }
    
    /* 3.Flash解锁 */
    DDL_FLASH_RKEY_Unlock();
    DDL_FLASH_MKEY_Unlock();
    
    /* 4.对目标地址进行扇区擦除(执行扇区擦除标志后，对扇区内任意地址进行操作都会自动扇区擦除) */
    if(pAddress%512==0)
    {
        while(DDL_FLASH_IsActiveFlag_BUSY());
        DDL_FLASH_SetOperationMode(DDL_FLASH_OPERATE_SECTORERASE);
        *((volatile uint32_t *)pAddress) = 0xA5A5;
        while(DDL_FLASH_IsActiveFlag_BUSY());
    }
    //* 4.对目标地址进行数据填充 */
    while(index < data_length)
    {
        if( *(__IO uint32_t*)pAddress == 0xFFFFFFFF)
        {
            DDL_FLASH_SetOperationMode(DDL_FLASH_OPERATE_WRITE);
            *((uint32_t *)pAddress) = pFlashBuff[index];
            while (DDL_FLASH_IsActiveFlag_BUSY());
        }
        
        index++;        // 数据地址偏移
        pAddress += 4;  // 内存地址偏移
    }
    
    /* 5.Flash上锁 */
    DDL_FLASH_MKEY_Lock();
    DDL_FLASH_RKEY_Lock();
    
    /* 6.释放堆内存 */
    free(pFlashBuff);
    __enable_irq();
}

void read_flash_bin(uint8_t*  data , uint32_t address , int buffsize)
{
    for (int i = 0; i < buffsize ; i ++)
    {
        data[i] = *(uint8_t*)(address + i);
    }
}

