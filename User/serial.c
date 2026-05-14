#include "serial.h"
#include "hardware.h"
#include "drv_timer.h"
#include "am32config.h"


#define BAUDRATE                19000
#define BITTIME                 51      //1000000/BAUDRATE
#define HALFBITTIME             25      //500000/BAUDRATE

extern uint8_t invalid_command;

void gpio_mode_set(uint8_t mode)
{
    DDL_GPIO_LockKey(GPIO_1WIRES, DDL_GPIO_LOCK_DISABLE);
    if(mode == GPIO_MODE_IN_DOWN)
    {
        DDL_GPIO_SetPinInputMode(GPIO_1WIRES, GPIO_PIN_1WIRES, DDL_GPIO_INPUT_ENABLE);
        DDL_GPIO_SetPinMode(GPIO_1WIRES, GPIO_PIN_1WIRES, DDL_GPIO_MODE_INPUT);
        DDL_GPIO_SetPinPull(GPIO_1WIRES, GPIO_PIN_1WIRES, DDL_GPIO_PULL_DOWN);
    }
    else if(mode== GPIO_MODE_IN_UP)
    {
        DDL_GPIO_SetPinInputMode(GPIO_1WIRES, GPIO_PIN_1WIRES, DDL_GPIO_INPUT_ENABLE);
        DDL_GPIO_SetPinMode(GPIO_1WIRES, GPIO_PIN_1WIRES, DDL_GPIO_MODE_INPUT);
        DDL_GPIO_SetPinPull(GPIO_1WIRES, GPIO_PIN_1WIRES, DDL_GPIO_PULL_UP);
    }
    else if(mode== GPIO_MODE_IN_FLOATING)
    {
        DDL_GPIO_SetPinInputMode(GPIO_1WIRES, GPIO_PIN_1WIRES, DDL_GPIO_INPUT_ENABLE);
        DDL_GPIO_SetPinMode(GPIO_1WIRES, GPIO_PIN_1WIRES, DDL_GPIO_MODE_INPUT);
        DDL_GPIO_SetPinPull(GPIO_1WIRES, GPIO_PIN_1WIRES, DDL_GPIO_PULL_NO);
    }
    else if(mode==GPIO_MODE_OUT)
    {
        DDL_GPIO_SetPinInputMode(GPIO_1WIRES, GPIO_PIN_1WIRES, DDL_GPIO_INPUT_DISABLE);
        DDL_GPIO_SetPinMode(GPIO_1WIRES, GPIO_PIN_1WIRES, DDL_GPIO_MODE_OUTPUT);
        DDL_GPIO_SetPinPull(GPIO_1WIRES, GPIO_PIN_1WIRES, DDL_GPIO_PULL_NO); 
    }
    DDL_GPIO_LockKey(GPIO_1WIRES, DDL_GPIO_LOCK_ENABLE);
}

uint8_t read_1wires(void)
{
    return ((GPIO_1WIRES->INDR & GPIO_PIN_1WIRES) == 0) ? 0 : 1;
}

void delay_us(uint32_t micros)
{
    BTMR0->CNT = 0;
    while (BTMR0->CNT < micros);
}

void serial_writeChar(char data)
{
    SET_1WIRES_LOW;
    
    for(uint8_t i=0;i<8;i++)
    {
        delay_us(BITTIME);
        
        if(data&0x01)   SET_1WIRES_HIGH;
        else            SET_1WIRES_LOW;
        data = data >> 1;
    }
    
    delay_us(BITTIME);
    SET_1WIRES_HIGH;
}
extern char messagereceived;
uint8_t serial_readChar(void)
{
    gpio_mode_set(GPIO_MODE_IN_FLOATING);

//    // wait for rx to go high
    while(!read_1wires())
    {
        if(BTMR0->CNT>20000)
        {
            invalid_command = 101;
            return 0;
        }
    }
    // wait for it go  low
    while(read_1wires())
    {
        if(BTMR0->CNT>250 && messagereceived)
        {
            return 0;
        }
    }
    delay_us(HALFBITTIME);
    
    int rxbyte = 0;
    for(uint8_t i=0;i<8;i++)
    {
        delay_us(BITTIME);
        rxbyte = rxbyte | (read_1wires() << i);
    }
    delay_us(HALFBITTIME);
    messagereceived = 1;
    return rxbyte;
}

void sendString(uint8_t *data, int len)
{
    gpio_mode_set(GPIO_MODE_OUT);
    for(int i = 0; i < len; i++){
        serial_writeChar(data[i]);
        delay_us(BITTIME);
    }
    gpio_mode_set(GPIO_MODE_IN_FLOATING);
}

void send_ack(void)
{
    gpio_mode_set(GPIO_MODE_OUT);
    serial_writeChar(ACK_OK);
    gpio_mode_set(GPIO_MODE_IN_FLOATING);
}

void send_bad_ack(void)
{
    gpio_mode_set(GPIO_MODE_OUT); 
    serial_writeChar(ACK_BAD);
    gpio_mode_set(GPIO_MODE_IN_FLOATING);
}

void send_bad_crc_ack(void)
{
    gpio_mode_set(GPIO_MODE_OUT); 
    serial_writeChar(ACK_BAD_CRC);
    gpio_mode_set(GPIO_MODE_IN_FLOATING);
}

void send_device_info(uint8_t *devinfo)
{
    gpio_mode_set(GPIO_MODE_OUT);
    sendString(devinfo,9);
    gpio_mode_set(GPIO_MODE_IN_FLOATING);
}





