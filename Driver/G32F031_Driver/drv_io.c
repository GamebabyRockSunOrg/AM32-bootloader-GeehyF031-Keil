/*!
 * @file        drv_io.c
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

/* Includes */
#include "drv_io.h"
#include "dev_include.h"

/*******************************************************************************
** Func name:               IOInit_LED()
** Param:
**
** Return:
** Description:             故障LED引脚IO初始化
*******************************************************************************/
void IOInit_OUTPUT(void)  
{
    DDL_GPIO_InitTypeDef GPIO_InitStruct;           //IO配置
    
    DDL_RCC_Unlock();
    DDL_AHB_GRP1_EnableClock(DDL_AHB_GRP1_PERIPH_GPIOA);
    DDL_AHB_GRP1_EnableClock(DDL_AHB_GRP1_PERIPH_GPIOB);
    DDL_RCC_Lock();
    
    DDL_GPIO_LockKey(GPIOA, DDL_GPIO_LOCK_DISABLE);
    DDL_GPIO_LockKey(GPIOB, DDL_GPIO_LOCK_DISABLE);

    /******************GPIO Configuration --[OUTPUT]***************************/
    GPIO_InitStruct.Pin        =  GPIO_PIN_1WIRES;
    GPIO_InitStruct.Mode       =  DDL_GPIO_MODE_OUTPUT;
    GPIO_InitStruct.OutputType =  DDL_GPIO_OUTPUT_PUSHPULL;
    DDL_GPIO_Init(GPIO_1WIRES, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin        =  GPIO_PIN_TEST;
    GPIO_InitStruct.Mode       =  DDL_GPIO_MODE_OUTPUT;
    GPIO_InitStruct.OutputType =  DDL_GPIO_OUTPUT_PUSHPULL;
    DDL_GPIO_Init(GPIO_TEST, &GPIO_InitStruct);

    GPIO_InitStruct.Pin        =  GPIO_PIN_DEBUG;
    GPIO_InitStruct.Mode       =  DDL_GPIO_MODE_OUTPUT;
    GPIO_InitStruct.OutputType =  DDL_GPIO_OUTPUT_PUSHPULL;
    DDL_GPIO_Init(GPIO_DEBUG, &GPIO_InitStruct);

    DDL_GPIO_SetOutputPin(GPIO_1WIRES, GPIO_PIN_1WIRES);
    
    DDL_GPIO_LockKey(GPIOA, DDL_GPIO_LOCK_ENABLE);
    DDL_GPIO_LockKey(GPIOB, DDL_GPIO_LOCK_ENABLE);

//    while(1)
//    {
//        GPIOB->DOUTR ^= DDL_GPIO_PIN_7;
//        for(uint32_t temp=0;temp<0xfffff;temp++);
//    }

}

void IOInit_INPUT(void)  
{
    DDL_GPIO_InitTypeDef GPIO_InitStruct;
    
    DDL_RCC_Unlock();
    DDL_AHB_GRP1_EnableClock(DDL_AHB_GRP1_PERIPH_GPIOA);
    DDL_AHB_GRP1_EnableClock(DDL_AHB_GRP1_PERIPH_GPIOB);
    DDL_RCC_Lock();
    
    DDL_GPIO_StructInit(&GPIO_InitStruct);
    
    DDL_GPIO_LockKey(GPIOA, DDL_GPIO_LOCK_DISABLE);
    DDL_GPIO_LockKey(GPIOB, DDL_GPIO_LOCK_DISABLE);
    
    /******************GPIO Configuration --[INPUT]***************************/
    
    
    DDL_GPIO_LockKey(GPIOA, DDL_GPIO_LOCK_ENABLE);
    DDL_GPIO_LockKey(GPIOB, DDL_GPIO_LOCK_ENABLE);
}
/*******************************************************************************
* Function Name  : drv_gpio_init
* Description    : 相关GPIO通用输入输出引脚初始化
* Input          : None
* Return         : None
*******************************************************************************/
void drv_gpio_init(void)
{
    IOInit_OUTPUT();
    IOInit_INPUT();
}
