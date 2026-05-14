#include "recieve.h"
#include "serial.h"
#include "eeprom.h"
#include "am32config.h"

extern uint8_t     deviceInfo[9];
extern uint16_t    invalid_command;

uint8_t     rxBuffer[258];
uint8_t     payLoadBuffer[256];
uint16_t    payload_buffer_size = 0;
char        incoming_payload_no_command = 0;
extern uint16_t    invalid_command;

uint8_t     eeprom_request;
uint32_t    address;
uint16_t    address_expected_increment;

uint16_t    len;
char        messagereceived;

typedef union __attribute__ ((packed)) {
    uint8_t bytes[2];
    uint16_t word;
} union_u8x2_u16;

static uint8_t checkAddressWritable(uint32_t address)
{
    return address >= APPLICATION_ADDRESS;
}

static uint16_t CRC8(uint8_t* pBuff, uint16_t length)
{
    static union_u8x2_u16 CRC_16;
    CRC_16.word = 0;
    for(int i = 0; i < length; i++) 
    {
         uint8_t xb = pBuff[i];
         for (uint8_t j = 0; j < 8; j++)
         {
             if (((xb & 0x01) ^ (CRC_16.word & 0x0001)) !=0 ) 
             {
                 CRC_16.word = CRC_16.word >> 1;
                 CRC_16.word = CRC_16.word ^ 0xA001;
             }
             else
             {
                 CRC_16.word = CRC_16.word >> 1;
             }
             xb = xb >> 1;
         }
     }
     return CRC_16.word;
}

static char CheckCRC(uint8_t* pBuff, uint16_t length)
{
    uint16_t crc_result,recv_result;
    crc_result  = CRC8(pBuff,length);
    recv_result = pBuff[length+1]<<8 | pBuff[length]; 
    return (recv_result == crc_result) ? 1:0;
}

void decodeInput(void)
{
    uint8_t cmd = 0;
    /* 1.若接收到有效数据,则进行CRC校验 */
    if(incoming_payload_no_command)
    {
        len = payload_buffer_size;
        if(CheckCRC(rxBuffer,len))
        {
            memset(payLoadBuffer, 0, sizeof(payLoadBuffer));    // reset buffer
            for(int i = 0; i < len; i++){
                payLoadBuffer[i]= rxBuffer[i];
            }
            send_ack();
            incoming_payload_no_command = 0;
            return;
        }
        else
        {
            send_bad_ack();
            return;
        }
    }

    cmd = rxBuffer[0];
    /* 2.若接收到0x7D 回发设备信息 */
    if(rxBuffer[16] == 0x7d)
    {
        if(rxBuffer[8] == 13 && rxBuffer[9] == 66)
        {
            send_device_info(deviceInfo);
            rxBuffer[20]= 0;
        }
        return;
    }
    if(rxBuffer[20] == 0x7d)
    {
        if(rxBuffer[12] == 13 && rxBuffer[13] == 66)
        {
            send_device_info(deviceInfo);
            rxBuffer[20]= 0;
            return;
        }
    }
    if(rxBuffer[40] == 0x7d)
    {
        if(rxBuffer[32] == 13 && rxBuffer[33] == 66)
        {
            send_device_info(deviceInfo);
            rxBuffer[20]= 0;
            return;
        }
    }
    /* 3.若接收到0x7D 回发设备信息 */
    switch(cmd)
    {
        case CMD_RUN:
            if((rxBuffer[1] == 0) && (rxBuffer[2] == 0) && (rxBuffer[3] == 0))
                invalid_command = 101;
        break;
    
        case CMD_PROG_FLASH:
        {
            len = 2;
            if (!CheckCRC((uint8_t*)rxBuffer, len))
            {
                send_bad_crc_ack();
                return;
            }
            if (!checkAddressWritable(address)) {
                send_bad_ack();
                return;
            }
            save_flash_nolib((uint8_t*)payLoadBuffer, payload_buffer_size,address);
            send_ack();
            return;
        }
         break;
    
        case CMD_SET_ADDRESS:
            len = 4;
            if (!CheckCRC((uint8_t*)rxBuffer, len))
            {
                send_bad_crc_ack();
                return;
            }
            invalid_command = 0;
            address = APPLICATION_ADDRESS + (rxBuffer[2] << 8 | rxBuffer[3]);
            send_ack();
            return;
        break;

            
        case CMD_SET_BUFFER:
            len = 4;  // package without 2 byte crc
            if (!CheckCRC((uint8_t*)rxBuffer, len)) {
                send_bad_crc_ack();
                return;
            }
            if(rxBuffer[2] == 0x01)
                payload_buffer_size = 256;                          // if nothing in this buffer
            else
                payload_buffer_size = rxBuffer[3];
            incoming_payload_no_command = 1;
            address_expected_increment = 256;
            return;
        break;

        case CMD_KEEP_ALIVE:
            len = 2;
            if (!CheckCRC((uint8_t*)rxBuffer, len)){
                send_bad_crc_ack();
                return;
            }
            send_bad_ack();
            return;
        break;

        case CMD_ERASE_FLASH:
            len = 2;
            if (!CheckCRC((uint8_t*)rxBuffer, len)){
                send_bad_crc_ack();
                return;
            }
            if (!checkAddressWritable(address)) {
                send_bad_ack();
                return;
            }
            send_bad_ack();
            return;
        break;
            
        case CMD_READ_EEPROM:
            eeprom_request = 1;
        break;
            
        case CMD_READ_FLASH_SIL:
            
            len = 2;
            if (!CheckCRC((uint8_t*)rxBuffer, len)){
                send_bad_crc_ack();
                return;
            }
            
            uint16_t out_buffer_size = rxBuffer[1];//
            if(out_buffer_size == 0){
                out_buffer_size = 256;
            }
            address_expected_increment = 128;
            
            uint8_t read_data[out_buffer_size + 3];        // make buffer 3 larger to fit CRC and ACK
            memset(read_data, 0, sizeof(read_data));
            read_flash_bin((uint8_t*)read_data , address, out_buffer_size);
            
            uint16_t result = CRC8(read_data,out_buffer_size);
            read_data[out_buffer_size  ] = result & 0xff;
            read_data[out_buffer_size+1] = (result>>8) & 0xff;
            read_data[out_buffer_size+2] = 0x30;
            sendString(read_data, out_buffer_size+3);
            return;
        break;
    }
    send_bad_ack();
    invalid_command++;
}

void recieve_buffer(void)
{
    uint8_t     rxbyte= 0;
    uint16_t    count = 0;
    
    messagereceived = 0;
    memset(rxBuffer, 0, sizeof(rxBuffer));
    
    for(int i=0; i<sizeof(rxBuffer); i++)
    {
        rxbyte = serial_readChar();
        if(incoming_payload_no_command)
        {
            if(count == payload_buffer_size+2)
            {
                break;
            }
            rxBuffer[i] = rxbyte;
            count++;
        }
        else
        {
            if(BTMR0->CNT>250)
            {
                count = 0;
                break;
            }
            else
            {
                rxBuffer[i] = rxbyte;
                if(i==257)
                {
                    invalid_command +=20; // needs one hundred to trigger a jump but will be reset on next set address commmand
                }
            }
        }
    }
    
    decodeInput();
}

void update_eeprom(void)
{
    read_flash_bin(rxBuffer , EEPROM_START_ADD , 48);
    if(BOOTLOADER_VERSION != rxBuffer[2])
    {
        if (rxBuffer[2] == 0xFF || rxBuffer[2] == 0x00)
        {
            return;
        }
        rxBuffer[2] = BOOTLOADER_VERSION;
        save_flash_nolib(rxBuffer, 48, EEPROM_START_ADD);
    }
}

