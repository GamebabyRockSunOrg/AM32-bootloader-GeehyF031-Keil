/*!
 * @file        systick.h
 *
 * @brief       
 *
 * @version     V1.0
 *
 * @date        2025-09-26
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

/** Define to prevent recursive inclusion */
#ifndef __SYSTICK_H
#define __SYSTICK_H 			   

/** Files includes */
//#include "HAL_conf.h"
//#include "HAL_device.h"
#include "dev_include.h"
/** 
 * @addtogroup Geehy_System_Layer
 * @{
 */

/** 
 * @addtogroup Systick
 * @{
 */

extern void Systick_Init(uint32_t ticks);
extern uint32_t Get_Systick_Cnt(void);
extern uint32_t Get_Systick_Val(void);
extern uint32_t Get_Over_Flag(void);
extern void Clear_Over_Flag(void);
extern void Inc_Systicks(void);

extern void Systick_Delay(volatile uint32_t Delay);

/**
  * @}
*/

/**
  * @}
*/

#endif

