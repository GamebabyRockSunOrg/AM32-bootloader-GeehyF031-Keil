/*!
 * @file        drv_timer.h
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
#ifndef __DRV_TIMER_H__
#define __DRV_TIMER_H__

#include "dev_include.h"

/*******************************************************************************
* Function Name  : drv_tmr_init
* Description    : 相关定时器初始化
* Input          : None
* Return         : None
*******************************************************************************/
void drv_tmr_init(void);
/*******************************************************************************
* Function Name  : drv_tmr_enable
* Description    : 相关定时器使能
* Input          : None
* Return         : None
*******************************************************************************/
void drv_tmr_enable(void);

#endif
