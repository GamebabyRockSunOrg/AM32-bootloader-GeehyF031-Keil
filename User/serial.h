#ifndef __SERIAL_H__
#define __SERIAL_H__

#include "dev_include.h"


#define USE_PA8

enum {
    GPIO_MODE_IN_DOWN = 0,
    GPIO_MODE_IN_UP,
    GPIO_MODE_IN_FLOATING,
    GPIO_MODE_OUT,
};

#define READ_1WIRES()           (GPIO_1WIRES->DINR & GPIO_PIN_1WIRES)
#define SET_1WIRES_HIGH         GPIO_1WIRES->BSRR = GPIO_PIN_1WIRES
#define SET_1WIRES_LOW          GPIO_1WIRES->BRR = GPIO_PIN_1WIRES

#ifdef USE_PA8
#define PIN_NUMBER       8
#define PORT_LETTER      0
#endif



uint8_t serial_readChar(void);

uint8_t read_1wires(void);
void delay_us(uint32_t micros);
void gpio_mode_set(uint8_t mode);
void send_ack();
void send_bad_ack(void);
void sendString(uint8_t *data, int len);
void send_device_info(uint8_t *devinfo);
void send_bad_crc_ack(void);
#endif
