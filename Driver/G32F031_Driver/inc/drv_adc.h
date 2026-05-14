/*!
 * @file        drv_opa.h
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


#ifndef __DRV_ADC_H__
#define __DRV_ADC_H__
#include "stdint.h"

/*The following is the ADC sampling sequence number*/
/*The following is the ADC sampling sequence number*/
enum{
    CHANNEL_BEMFU,
    CHANNEL_BEMFV,
    CHANNEL_BEMFW,
    CHANNEL_IBUS,
    CHANNEL_VBUS,
    CHANNEL_RVAD,
    CHANNEL_TOTAL
};
#define ADCCH_BEMFU     DDL_ADC_CHANNEL_4
#define ADCCH_BEMFV     DDL_ADC_CHANNEL_6
#define ADCCH_BEMFW     DDL_ADC_CHANNEL_5
#define ADCCH_IBUS      DDL_ADC_CHANNEL_12
#define ADCCH_VBUS      DDL_ADC_CHANNEL_7
#define ADCCH_RVAD      DDL_ADC_CHANNEL_3

#define ADC_GetValue(ucChannel)   ADC_ConvertedValue[ucChannel]

extern volatile int32_t ADC_ConvertedValue[10];

void drv_adc_Init(void);

#endif



