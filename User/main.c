/*!
 * @file        main.c
 *
 * @brief       
 *
 * @version     V1.0
 *
 * @date        2026-01-04
 *
 * @attention
 *
 *  Copyright (C) 2026 Geehy Semiconductor
 *
 *  You may not use this file except in compliance with the
 *  GEEHY COPYRIGHT NOTICE (GEEHY SOFTWARE PACKAGE LICENSE).
 *
 *  The program is only for reference, which is distributed in the hope
 *  that it will be usefull and instructional for customers to develop
 *  their software. Unless required by applicable law or agreed to in
 *  writing, the program is distributed on an "AS IS" BASIS, WITHOUT
 *  ANY WARRANTY OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the GEEHY SOFTWARE PACKAGE LICENSE for the governing permissions
 *  and limitations under the License.
 */

/* Includes ***************************************************************/
#include "main.h"
#include "am32config.h"
#include "dev_include.h"
#include "serial.h"
#include "recieve.h"

typedef void    (*pFunction)(void);
pFunction       JumpToApplication;
static void     jump(void);

uint16_t    invalid_command;
uint8_t     pin_code = PORT_LETTER << 4 | PIN_NUMBER;
uint8_t     deviceInfo[9] = {0x34,0x37,0x31,0x00,0x1f,0x06,0x06,0x01,0x30};     // am32 device info
//uint8_t     deviceInfo[9] = {0x34,0x37,0x31,0x64,0xf3,0x90,0x06,0x01, 0x30};  // SilabsMcu device id
//uint8_t     deviceInfo[9] = {0x34,0x37,0x31,0x64,0xe8,0xb2,0x06,0x01, 0x30};  // BLHeliSuite device id

void jump(void)
{
    uint32_t HeapStackAddress = 0,JumpAddress = 0;
    uint32_t address = (( *(__IO uint32_t *)FIRMWARE_RELATIVE_START) & 0x2FFE0000);
    if(address == 0x20000000)
    {
        __disable_irq();
        SysTick->CTRL = 0;
        SysTick->LOAD = 0;
        SysTick->VAL = 0;
        
        HeapStackAddress = FIRMWARE_RELATIVE_START;
        JumpAddress = *(__IO uint32_t *)(FIRMWARE_RELATIVE_START + 4);
        JumpToApplication = (pFunction) JumpAddress;
        
        __set_MSP(*(__IO uint32_t *)HeapStackAddress);   //设置堆栈指针
        JumpToApplication();
    }
}
/*
    通过切换引脚输入模式(上拉、下拉、浮空)
    下拉，若持续检测到低电平，表明为可直接跳转APP。
    上拉，若持续检测到高电平，表明没有外界信号
*/
void checkForSignal(void)
{
    static uint32_t low_pin_count = 0;
    
    //1.下拉输入检测信号脚是否低电平,
    gpio_mode_set(GPIO_MODE_IN_DOWN);
    delay_us(500);
    for(int i = 0 ; i < 500; i ++)
    {
        if(read_1wires()==0){
            low_pin_count++;
        }
        delay_us(10);
    }
    
    if(low_pin_count > 450)
    {
        jump();
    }
    
    //2.上拉输入检测信号脚是否还是低电平。若还是低电平，则表明可能有外界引脚，若为高电平，则表明无外界引脚直接退出。
    gpio_mode_set(GPIO_MODE_IN_UP);
    delay_us(500);

    for(int i = 0 ; i < 500; i ++)
    {
        if(read_1wires()==0)
            low_pin_count++;
        delay_us(10);
    }
    if(low_pin_count == 0){
        return;
    }

    //3.浮空输入检测信号脚是否还是低电平
    low_pin_count = 0;
    gpio_mode_set(GPIO_MODE_IN_FLOATING);
    delay_us(500);

    for(int i = 0 ; i < 500; i ++)
    {
        delay_us(10);
        if(read_1wires()==0)
            low_pin_count++;
    }
     if(low_pin_count == 0){
         return;
     }

     if(low_pin_count > 0)
     {
         jump();
     }
}


/**
 * @brief   Main program
 *
 * @param   None
 *
 * @retval  None
 */
extern void seraial_test(void);
int main(void)
{
    __disable_irq();
    /* Device configuration */
    DDL_SysClkConfig();
    drv_tmr_init();
    drv_gpio_init();
    drv_tmr_enable();
//    drv_uart_init();
    checkForSignal();
    
    deviceInfo[3] = pin_code;
//    update_eeprom();
    
    while (1)
    {
        recieve_buffer();
        if (invalid_command > 100)
        {
            jump();
        }
    }
}


