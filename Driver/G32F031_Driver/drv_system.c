#include "dev_include.h"
#include "drv_system.h"

/*******************************************************************************
* Function Name  : MC_SystemClockInit
* Description    : System clock initialization
*                  
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void MC_SystemClockInit(void)
{

    RCM_EnableAHBPeriphClock(RCM_AHB_PERIPH_DMA | RCM_AHB_PERIPH_GPIOA | RCM_AHB_PERIPH_GPIOB |
                             RCM_AHB_PERIPH_GPIOC | RCM_AHB_PERIPH_GPIOF | RCM_AHB_PERIPH_M0CP |
                             RCM_AHB_PERIPH_PUF | RCM_AHB_PERIPH_CRC);

    RCM_EnableAPB2PeriphClock(RCM_APB2_PERIPH_SYSCFG | RCM_APB2_PERIPH_ADC | RCM_APB2_PERIPH_TMR1 |
                              RCM_APB2_PERIPH_USART1 | RCM_APB2_PERIPH_TMR7);
    
    RCM_EnableAPB1PeriphClock(RCM_APB1_PERIPH_TMR2 | RCM_APB1_PERIPH_WWDT | RCM_APB1_PERIPH_TMR3 | RCM_APB1_PERIPH_TMR4);
}


/*********************************************************************************************************
** Func name:               SysTimerInit()
** Param:                  
**
** Return:
** Description:             定时器0初始化
*********************************************************************************************************/
void SysTimerInit(void)
{
    SysTick_Config(SYSTEM_FREQUENCY/1000); //1000us周期 
    NVIC_EnableIRQ(SysTick_IRQn);
    NVIC_SetPriority(SysTick_IRQn,3);
  
}
/*********************************************************************************************************
** Func name:               SYS_Reboot()
** Param:
**
** Return:
** Description:             系统重启
*********************************************************************************************************/
void SYS_Reboot(void)
{

}
/*********************************************************************************************************
** Func name:               SYS_IspCheck()
** Param:                   ptrBuf 接收到数据缓存的指针
**                          ucAttr 限制属性
** Return:
** Description:             系统ISP升级检测 
*********************************************************************************************************/
void SYS_IspCheck(uint8_t *ptrBuf,uint8_t ucAttr)
{

}
