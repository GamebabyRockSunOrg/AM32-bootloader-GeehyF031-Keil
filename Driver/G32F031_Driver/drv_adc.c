/*!
 * @file        drv_adc.c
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
#include "drv_adc.h"
#include "dev_include.h"
#include "Zero_Crosses.h"
#include "g32f0xx.h"
#include "motor_structure.h"
#include "parameter.h"
volatile int32_t ADC_ConvertedValue[10] = {0}; 

void drv_adc_Init(void)
{
    DDL_GPIO_InitTypeDef    GPIO_InitStruct;
    DDL_DMA_InitTypeDef     DMA_InitStructure;
    
    DDL_RCC_Unlock();
    DDL_AHB_GRP1_EnableClock(DDL_AHB_GRP1_PERIPH_GPIOA);
    DDL_AHB_GRP1_EnableClock(DDL_AHB_GRP1_PERIPH_GPIOB);
    DDL_AHB_GRP1_EnableClock(DDL_AHB_GRP1_PERIPH_DMA);
    DDL_APB_GRP1_EnableClock(DDL_APB_GRP1_PERIPH_ADC);
    DDL_RCC_Lock();
    
    DDL_GPIO_LockKey(GPIOA, DDL_GPIO_LOCK_DISABLE);
    DDL_GPIO_LockKey(GPIOB, DDL_GPIO_LOCK_DISABLE);

    GPIO_InitStruct.Pin        = GPIO_PIN_VBUS;
    GPIO_InitStruct.Mode       = DDL_GPIO_MODE_ANALOG;
    DDL_GPIO_Init(GPIO_PORT_VBUS, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin        = GPIO_PIN_IBUS;
    GPIO_InitStruct.Mode       = DDL_GPIO_MODE_ANALOG;
    DDL_GPIO_Init(GPIO_PORT_IBUS, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin        = GPIO_PIN_RVAD;
    GPIO_InitStruct.Mode       = DDL_GPIO_MODE_ANALOG;
    DDL_GPIO_Init(GPIO_PORT_RVAD, &GPIO_InitStruct);
    
    DDL_GPIO_LockKey(GPIOA, DDL_GPIO_LOCK_ENABLE);
    DDL_GPIO_LockKey(GPIOB, DDL_GPIO_LOCK_ENABLE);

    DDL_DMA_DisableChannel(DMA, DDL_DMA_CHANNEL_1);
    while(DDL_DMA_IsEnabledChannel(DMA, DDL_DMA_CHANNEL_1) != 0 );
    
    /*DMA配置*/
    DMA_InitStructure.Peripheral               = DDL_DMA_PERIPHERAL_0;                  //选择ADC外设
    DMA_InitStructure.Direction                = DDL_DMA_DIRECTION_PERIPH_TO_MEMORY;    //方向(从外设到内存)
    DMA_InitStructure.PeriphOrM2MSrcAddress    = (uint32_t)&(ADC->DATA0);                 //ADC地址
    DMA_InitStructure.MemoryOrM2MDstAddress    = (uint32_t)&ADC_ConvertedValue[0];      //内存地址
    DMA_InitStructure.PeriphOrM2MSrcDataSize   = DDL_DMA_PDATAALIGN_WORD;               //外设数据单位
    DMA_InitStructure.MemoryOrM2MDstDataSize   = DDL_DMA_MDATAALIGN_WORD;               //内存数据单位
    DMA_InitStructure.PeriphOrM2MSrcIncMode    = DDL_DMA_PERIPH_INCREMENT;              //内存地址固定
    DMA_InitStructure.MemoryOrM2MDstIncMode    = DDL_DMA_MEMORY_INCREMENT;              //内存地址递增
    DMA_InitStructure.NbData                   = CHANNEL_TOTAL;                         //传输内容的大小---传输次数
    DMA_InitStructure.Mode                     = DDL_DMA_MODE_CIRCULAR;                 //DMA模式：循环传输
    DMA_InitStructure.Priority                 = DDL_DMA_PRIORITY_HIGH;                 //优先级：高
    DMA_InitStructure.FIFOMode                 = DDL_DMA_FIFOMODE_DISABLE;
    DDL_DMA_Init(DMA, DDL_DMA_CHANNEL_1, &DMA_InitStructure); //配置DMA的1通道
    DMA->LIFCLR = 0;
    DDL_DMA_EnableIT_TC(DMA,DDL_DMA_CHANNEL_1);
    DDL_DMA_EnableChannel(DMA, DDL_DMA_CHANNEL_1);   //使能DMA外设
    
    DDL_RCC_Unlock();
    DDL_RCC_SetADCClkDiv(DDL_RCC_ADCCLK_DIVISION_2);  //配置ADC时钟分频 : 
    DDL_RCC_Lock();
    
    DDL_ADC_SetVREF(ADC, DDL_ADC_VREF_SEL_AVDD);                                                        // ADC参考电压源:AVDD
    DDL_ADC_REG_SetContinuousMode(ADC, DDL_ADC_REG_CONV_SINGLE);                                        // ADC转换模式：单次转换
    DDL_ADC_SetDataAlignment(ADC, DDL_ADC_ALIGNMENT_RIGHT);                                             // 数据对齐方式:右对齐
    DDL_ADC_REG_SetDMATransfer(ADC, DDL_ADC_REG_DMA_TRANSFER_CIRCULAR_MODE);                            // DMA循环模式
    DDL_ADC_REG_SetTriggerSource(ADC, DDL_ADC_REG_TRIG_EXTSEL_ATMR_CC0);                                // ADC外部触发源1: ATMR->CC0
    DDL_ADC_SetChannelSamplingTime(ADC, ADCCH_BEMFU,DDL_ADC_SAMPLINGTIME_2_SCYCLES);                    // 快采样：最快2个ADC CLOCK
    DDL_ADC_SetChannelSamplingTime(ADC, ADCCH_BEMFV,DDL_ADC_SAMPLINGTIME_2_SCYCLES);                    // 快采样：最快2个ADC CLOCK
    DDL_ADC_SetChannelSamplingTime(ADC, ADCCH_BEMFW,DDL_ADC_SAMPLINGTIME_2_SCYCLES);                    // 快采样：最快2个ADC CLOCK
    DDL_ADC_SetChannelSamplingTime(ADC, ADCCH_IBUS, DDL_ADC_SAMPLINGTIME_2_SCYCLES);                    // 快采样：最快2个ADC CLOCK
    DDL_ADC_SetChannelSamplingTime(ADC, ADCCH_VBUS, DDL_ADC_SAMPLINGTIME_2_SCYCLES);                    // 快采样：最快2个ADC CLOCK
    DDL_ADC_SetChannelSamplingTime(ADC, ADCCH_RVAD, DDL_ADC_SAMPLINGTIME_2_SCYCLES);                    // 快采样：最快2个ADC CLOCK
    DDL_ADC_SEQ_SetSectionNumber(ADC, DDL_ADC_SEQ_NUMBER_1);
    DDL_ADC_SEQ_SetSectionTimes(ADC, DDL_ADC_SEQ_SECTION_1, DDL_ADC_SEQ_TRS_TIME_6);
    DDL_ADC_REG_SetSequencerRanks(ADC, DDL_ADC_REG_RANK_1, ADCCH_BEMFU);
    DDL_ADC_REG_SetSequencerRanks(ADC, DDL_ADC_REG_RANK_2, ADCCH_BEMFV);
    DDL_ADC_REG_SetSequencerRanks(ADC, DDL_ADC_REG_RANK_3, ADCCH_BEMFW);
    DDL_ADC_REG_SetSequencerRanks(ADC, DDL_ADC_REG_RANK_4, ADCCH_IBUS);
    DDL_ADC_REG_SetSequencerRanks(ADC, DDL_ADC_REG_RANK_5, ADCCH_VBUS);
    DDL_ADC_REG_SetSequencerRanks(ADC, DDL_ADC_REG_RANK_6, ADCCH_RVAD);
    DDL_ADC_SEQ_SetGapTime(ADC,DDL_ADC_GAPTIME_ADCCLK_0);       // 序列分段采样间隔
    DDL_ADC_SEQ_Enable(ADC);                          // 使能序列分段采样

    DDL_ADC_ClearFlag_EOS(ADC);    // 清除常规序列结束标志
    DDL_ADC_ClearFlag_EOSMP(ADC);  // 清除采样结束标志
    
    DDL_ADC_StopConversion(ADC);   //清除停止转换
    DDL_ADC_Enable(ADC);           // 使能ADC
    DDL_ADC_StartConversion(ADC);  //开始ADC的转换
}

void get_adc_result(BLDC_TypeDef *pstc)
{
    static uint16_t u16Cnt = 0;
    static uint32_t u32IbusSum = 0;
    if(u16Cnt <= 127)
    {
        u16Cnt++;
        u32IbusSum += (int16_t)ADC_ConvertedValue[CHANNEL_IBUS];
    }
    else if(u16Cnt == 128)
    {
        u16Cnt++;
        u32IbusSum = u32IbusSum>>7;
        pstc->stc_MotorControl.s16q15_IbusOffset = u32IbusSum << 3;
        u32IbusSum=0;
    }
    else
    {
        pstc->stc_ZeroCrosses.s32_Euvw[0] = ADC_ConvertedValue[CHANNEL_BEMFU] << 3;
        pstc->stc_ZeroCrosses.s32_Euvw[1] = ADC_ConvertedValue[CHANNEL_BEMFV] << 3;
        pstc->stc_ZeroCrosses.s32_Euvw[2] = ADC_ConvertedValue[CHANNEL_BEMFW] << 3;
        pstc->stc_MotorControl.s16q15_Vbus= ADC_ConvertedValue[CHANNEL_VBUS] << 3;
        pstc->stc_ReceiveData.s32_RV_AD   = ADC_ConvertedValue[CHANNEL_RVAD];
        pstc->stc_ZeroCrosses.u32_ZC_Voltage = pstc->stc_MotorControl.s16q15_Vbus >> 1;
        pstc->stc_MotorControl.s16q15_Ibus = ((abs(ADC_ConvertedValue[CHANNEL_IBUS] << 3) - pstc->stc_MotorControl.s16q15_IbusOffset)* IGAIN_Q10)>>10;
        pstc->stc_MotorControl.s16q15_Ibusfilt = (pstc->stc_MotorControl.s16q15_Ibusfilt * 30382 + pstc->stc_MotorControl.s16q15_Ibus * 2386)>>15;
    }
}
