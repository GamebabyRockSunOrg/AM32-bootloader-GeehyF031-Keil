/*!
 * @file        drv_timer.c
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
#include "drv_timer.h"
/*******************************************************************************
* Function Name  : BTMR0初始化
* Description    : 用于软件模拟串口功能波特率（时基1us）
* Input          : None
* Return         : None
*******************************************************************************/

void drv_btmr0_init(void)
{
    DDL_BTMR_InitTypeDef BTMR_InitStruct={0};

    DDL_RCC_Unlock();
    DDL_APB_GRP1_EnableClock(DDL_APB_GRP1_PERIPH_BTMR0);
    DDL_RCC_Lock();

    BTMR_InitStruct.Prescaler   =   63;
    BTMR_InitStruct.Autoreload  =   0XFFFF;
    BTMR_InitStruct.CounterMode =   DDL_BTMR_COUNTERMODE_UP;
    DDL_BTMR_Init(BTMR0, &BTMR_InitStruct);
}

/*******************************************************************************
* Function Name  : drv_tmr_init
* Description    : 相关定时器初始化
* Input          : None
* Return         : None
*******************************************************************************/
void drv_tmr_init(void)
{
    drv_btmr0_init();
}

/*******************************************************************************
* Function Name  : drv_tmr_enable
* Description    : 相关定时器使能
* Input          : None
* Return         : None
*******************************************************************************/
void drv_tmr_enable(void)
{
    DDL_BTMR_EnableCounter(BTMR0);
}
