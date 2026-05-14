/*!
 * @file        drv_comp.c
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
#include "drv_comp.h"
#include "dev_include.h"

/*******************************************************************************
** Func name:               : drv_comp0_Init()
** Param                    : None
**
** Return:
** Description:             : Comp0 Peripheral Init
*******************************************************************************/
void drv_comp0_Init(void)
{
    DDL_GPIO_InitTypeDef    GPIO_InitStruct;
    DDL_COMP0_InitTypeDef   COMP0_InitStruct;
    
    DDL_RCC_Unlock();
    DDL_APB_GRP1_EnableClock(DDL_APB_GRP1_PERIPH_COMP0);
    DDL_AHB_GRP1_EnableClock(DDL_AHB_GRP1_PERIPH_GPIOB);
    DDL_RCC_Lock();
    
//    GPIO_InitStruct.Pin     =   GPIO_PIN_COMP0_INM;
//    GPIO_InitStruct.Mode    =   DDL_GPIO_MODE_ANALOG;
//    DDL_GPIO_Init(GPIO_PORT_COMP0_INM, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin     =   GPIO_PIN_COMP0_INP;
    GPIO_InitStruct.Mode    =   DDL_GPIO_MODE_ANALOG;
    DDL_GPIO_Init(GPIO_PORT_COMP0_INP, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin     =   GPIO_PIN_COMP0_OUT;
    GPIO_InitStruct.Mode    =   DDL_GPIO_MODE_ANALOG;
    DDL_GPIO_Init(GPIO_PORT_COMP0_OUT, &GPIO_InitStruct);
    
    COMP0_InitStruct.HsyN           =   DDL_COMP0_HYSP_DISABLE;
    COMP0_InitStruct.HsyP           =   DDL_COMP0_HYSP_DISABLE;
    COMP0_InitStruct.FilterCFG      =   DDL_COMP0_FILTERCFG_1;
    COMP0_InitStruct.FilterPSC      =   DDL_COMP0_FILTERPSC_1;
    COMP0_InitStruct.OutputPol      =   DDL_COMP0_OUTPUTPOL_NONINVERTED;
    COMP0_InitStruct.InputMinus     =   DDL_COMP0_INPUT_MINUS_PA9;      // N- : Ibus 
    COMP0_InitStruct.InputPlus      =   DDL_COMP0_INPUT_PLUS_BG_2;      // P+ : Internal Voltage : Vbg = 1.21~1.26V, Vbg/2 = 0.61~0.63V
//    COMP0_InitStruct.InputPlus      =   DDL_COMP0_INPUT_PLUS_PA7;       // P+ : External Voltage : User Hardware Self-Allocation
    DDL_COMP0_Init(COMP0, &COMP0_InitStruct);
    
    DDL_COMP0_Enable(COMP0);
}