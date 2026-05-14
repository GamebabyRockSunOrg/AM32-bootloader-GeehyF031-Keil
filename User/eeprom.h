#ifndef __EEPROM_H__
#define __EEPROM_H__

#include "dev_include.h"

void save_flash_nolib(uint8_t *data, int length, uint32_t address);
void read_flash_bin(uint8_t*  data , uint32_t address , int buffsize);
#endif

