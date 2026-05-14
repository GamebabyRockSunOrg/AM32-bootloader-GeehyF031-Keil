#include "dev_include.h"
#include "drv_wdt.h"

/*********************************************************************************************************
** Func name:               WWDTInit()
** Param:                  
**
** Return:
** Description:             窗口看门狗定时器初始化
*********************************************************************************************************/
void WWDTInit(void)
{
#if   0  
    WWDG_SetCounter(0x7F);
    WWDG_SetPrescaler(WWDG_Prescaler_8);
    WWDG_SetWindowValue(0x7F - 1);
    WWDG_Enable(0x7F);
    
    WWDG_ClearFlag();
    // 调试时看门狗计数器停止工作
    DBG_EnableAPB1Periph(DBG_APB1_PER_WWDT_STOP);  
#else
  
    // 使能  
    IWDT_EnableWriteAccess( );
    
    // 设置预分频器值
    IWDT_ConfigDivider( IWDT_DIV_64  );
    
    // 设置重装载寄存器值
    IWDT_ConfigReload( 625 );//625//40000/32
    
    // Refresh
    IWDT_Refresh();
    
    // 使能 IWDG
    IWDT_Enable();  

    // 调试时看门狗计数器停止工作
//    DBG_EnableAPB1Periph(DBG_APB1_PER_IWDT_STOP);
#endif  
  
}
/*********************************************************************************************************
** Func name:               WWDTFeedDog() 
** Param:                  
**
** Return:
** Description:             窗口看门狗定时器喂狗
*********************************************************************************************************/
void WWDTFeedDog(void)
{
#if  0  
  
  if(WWDG-> < WWDG->CFR)//重新加载，否则系统复位
  {
    WWDG_SetCounter(0x7F);
  }
#else
    //喂狗，防止IWDG复位
    IWDT_Refresh();

#endif  
}
















