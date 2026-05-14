#include "dev_include.h"
#include "drv_uart.h"

void drv_uart_init(void)
{
    DDL_GPIO_InitTypeDef GPIO_InitStruct;
    DDL_USART_InitTypeDef USART_InitStruct;
    
    DDL_RCC_Unlock();
    DDL_AHB_GRP1_EnableClock(DDL_AHB_GRP1_PERIPH_GPIOA);
    DDL_APB_GRP1_EnableClock(DDL_APB_GRP1_PERIPH_USART);
    DDL_RCC_Lock();

    DDL_GPIO_LockKey(GPIO_USART, DDL_GPIO_LOCK_DISABLE);

    GPIO_InitStruct.Pin         =   GPIO_PIN_USARTTX;
    GPIO_InitStruct.Mode        =   DDL_GPIO_MODE_ALTERNATE;
    GPIO_InitStruct.Pull        =   DDL_GPIO_PULL_UP;
    GPIO_InitStruct.Alternate   =   DDL_GPIO_AF_0;
    DDL_GPIO_Init(GPIO_USART, &GPIO_InitStruct);

    GPIO_InitStruct.Pin         =   GPIO_PIN_USARTRX;
    GPIO_InitStruct.Mode        =   DDL_GPIO_MODE_ALTERNATE;
    GPIO_InitStruct.Pull        =   DDL_GPIO_PULL_UP;
    GPIO_InitStruct.Alternate   =   DDL_GPIO_AF_0;
    DDL_GPIO_Init(GPIO_USART, &GPIO_InitStruct);
    
    DDL_GPIO_LockKey(GPIO_USART, DDL_GPIO_LOCK_ENABLE);
    
    USART_InitStruct.BaudRate            = 115200;
    USART_InitStruct.TransferDirection   = DDL_USART_DIRECTION_TX_RX;
    USART_InitStruct.HardwareFlowControl = DDL_USART_HWCONTROL_NONE;
    USART_InitStruct.Parity              = DDL_USART_PARITY_NONE;
    USART_InitStruct.StopBits            = DDL_USART_STOPBITS_1;
    USART_InitStruct.DataWidth           = DDL_USART_DATAWIDTH_8B;
    USART_InitStruct.OverSampling        = DDL_USART_OVERSAMPLING_16;
    DDL_USART_Init(USART, &USART_InitStruct);
    
    DDL_USART_Enable(USART);
}

int fputc(int ch, FILE* f)
{
    DDL_USART_TransmitData8(USART, (uint8_t)ch);
    while(DDL_USART_IsActiveFlag_TXE(USART) == RESET);
    return (ch);
}