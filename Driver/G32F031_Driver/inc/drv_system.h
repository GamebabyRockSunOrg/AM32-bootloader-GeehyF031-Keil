/*!
 * @file        drv_system.h
 *
 * @brief       
 *
 * @version     V1.0
 *
 * @date        2025-10-18
 *
 * @attention
 *
 *  Copyright (C) 2025-2026 Geehy Semiconductor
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
#ifndef __DRV_SYSTEM_H__
#define __DRV_SYSTEM_H__

#include "stdint.h"


#define   SYS_EnableIRQ()        __enable_irq() 
#define   SYS_DisableIRQ()       __disable_irq()

void MC_SystemClockInit(void);


void SysTimerInit(void);
void SYS_Reboot(void);
void SYS_IspCheck(uint8_t *ptrBuf,uint8_t ucAttr);











#endif

