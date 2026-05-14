#ifndef __DEV_INCLUDE_H__
#define __DEV_INCLUDE_H__

//std
#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "stdint.h"

//StdPeriph
#include "g32f0xx.h"
#include "g32f031xx.h"
#include "g32f031_ddl_adc.h"
#include "g32f031_ddl_atmr.h"
#include "g32f031_ddl_btmr.h"
#include "g32f031_ddl_bus.h"
#include "g32f031_ddl_comp0.h"
#include "g32f031_ddl_comp1.h"
#include "g32f031_ddl_cortex.h"
#include "g32f031_ddl_crc.h"
#include "g32f031_ddl_div.h"
#include "g32f031_ddl_dma.h"
#include "g32f031_ddl_eint.h"
#include "g32f031_ddl_flash.h"
#include "g32f031_ddl_gpio.h"
#include "g32f031_ddl_gtmr.h"
#include "g32f031_ddl_i2c.h"
#include "g32f031_ddl_iwdt.h"
#include "g32f031_ddl_lptmr.h"
#include "g32f031_ddl_opa.h"
#include "g32f031_ddl_pmu.h"
#include "g32f031_ddl_rcc.h"
#include "g32f031_ddl_scu.h"
#include "g32f031_ddl_spi.h"
#include "g32f031_ddl_usart.h"
#include "g32f031_ddl_uart.h"
#include "g32f031_ddl_utils.h"
#include "g32f031_ddl_wwdt.h"

//devDriver
#include "hardware.h"
#include "drv_timer.h"
#include "drv_io.h"
#include "drv_flash.h"
#include "drv_system.h"
#include "drv_uart.h"
#include "drv_wdt.h"

#endif
