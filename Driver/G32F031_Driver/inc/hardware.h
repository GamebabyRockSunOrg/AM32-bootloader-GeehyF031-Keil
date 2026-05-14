/*!
 * @file        hardware.h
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

#ifndef __HARDWARE_H__
#define __HARDWARE_H__

#include "g32f0xx.h"

#define GPIO_USART          GPIOA
#define GPIO_PIN_USARTTX    DDL_GPIO_PIN_10
#define GPIO_PIN_USARTRX    DDL_GPIO_PIN_11

#define GPIO_DEBUG          GPIOA
#define GPIO_PIN_DEBUG      DDL_GPIO_PIN_7

#define GPIO_1WIRES         GPIOB
#define GPIO_PIN_1WIRES     DDL_GPIO_PIN_1

#define GPIO_DEBUG          GPIOA
#define GPIO_PIN_DEBUG      DDL_GPIO_PIN_7

#define GPIO_TEST           GPIOB
#define GPIO_PIN_TEST       DDL_GPIO_PIN_2
#endif
