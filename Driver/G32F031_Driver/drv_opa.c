/*!
 * @file        drv_opa.c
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
#include "drv_opa.h"
#include "dev_include.h"

/*******************************************************************************
** Func name:               drv_opa_init()
** Param:
**
** Return:
** Description:             OPA--运放初始化
*******************************************************************************/
void drv_opa_init(void)
{
    DDL_GPIO_InitTypeDef GPIO_InitStruct;           //IO配置
    
    DDL_RCC_Unlock();
    DDL_AHB_GRP1_EnableClock(DDL_AHB_GRP1_PERIPH_GPIOA);
    DDL_APB_GRP1_EnableClock(RCC_APBCG_OPA_EN);
    DDL_RCC_Lock();
    
    DDL_GPIO_LockKey(GPIOA, DDL_GPIO_LOCK_DISABLE);
    
    GPIO_InitStruct.Pin        = GPIO_Pin_OPA1N;     // opa1-
    GPIO_InitStruct.Mode       = DDL_GPIO_MODE_ANALOG;
    DDL_GPIO_Init(GPIO_OPA1N, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin        = GPIO_Pin_OPA1P;     // opa1 + 
    GPIO_InitStruct.Mode       = DDL_GPIO_MODE_ANALOG;
    DDL_GPIO_Init(GPIO_OPA1P, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin        = GPIO_Pin_OPA1O;     // opa1 O 
    GPIO_InitStruct.Mode       = DDL_GPIO_MODE_ANALOG;
    DDL_GPIO_Init(GPIO_OPA1O, &GPIO_InitStruct);
    
    DDL_GPIO_LockKey(GPIOA, DDL_GPIO_LOCK_ENABLE);
    
    DDL_OPA_Disable(OPA,DDL_OPA_CHANNEL_1);
    DDL_OPA_SetVCM(OPA,DDL_OPA_VCMSEL_AVDD_0_5);                    // OPA Paranoid voltage: 0.5 VADD = 2.5V
    DDL_OPA_SetGain(OPA,DDL_OPA_CHANNEL_1,DDL_OPA_INTERNALGAIN_6); // OPA Gain ：x10
    DDL_OPA_EnableInputControl(OPA,DDL_OPA_CHANNEL_1);
    DDL_OPA_EnableOutputControl(OPA,DDL_OPA_CHANNEL_1);
    DDL_OPA_Enable(OPA,DDL_OPA_CHANNEL_1);
}
