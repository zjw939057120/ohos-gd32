/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef _BOARD_H
#define _BOARD_H

#include <stdint.h>
#include <stdbool.h>
#include "gd32f4xx.h"

/* GD32F470ZI system clock: 240MHz from 8MHz HXTAL
 * (system_clock_240m_8m_hxtal in system_gd32f4xx.c) */
#define SYSCLK_FREQ        240000000

#define DRIVER_RTT_ENABLED 1
#if (BUILD_XTS != 1)
// Widget driver
#define DRIVER_WDGT_ENABLED 1
// Shell driver
#define DRIVER_SHELL_ENABLED 0
// RTC driver
#define DRIVER_RTC_ENABLED 1
// Sensor power driver
#define DRIVER_SENSOR_POWER_ENABLED 0
// Switch driver
#define DRIVER_SWITCH_ENABLED 0
// RS485 driver
#define DRIVER_RS485_EN_ENABLED 0
// UART driver
#define DRIVER_UART_0_ENABLED 0
#define DRIVER_UART_1_ENABLED 0
#define DRIVER_UART_2_ENABLED 0
#define DRIVER_UART_3_ENABLED 0
// Queue driver
#define DRIVER_QUEUE_0_ENABLED 0
#define DRIVER_QUEUE_1_ENABLED 0
#define DRIVER_QUEUE_2_ENABLED 0
#define DRIVER_QUEUE_3_ENABLED 0
#define DRIVER_QUEUE_4_ENABLED 0
#define DRIVER_QUEUE_5_ENABLED 0
#endif


#endif /* _BOARD_H */
