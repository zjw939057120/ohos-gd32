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

#ifndef __BOARD_H
#define __BOARD_H

#include "gd32f4xx.h"
#include "gd32f4xx_libopt.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define SYSCLK_FREQ        240000000

#ifdef BUILD_XTS
#define DRIVERS_USE_RTT
#else
#define DRIVERS_USE_RTT
#define DRIVERS_USE_POWER
#define DRIVERS_USE_LED
#define DRIVERS_USE_SWITCH
// #define DRIVERS_USE_RTC
#define DRIVERS_USE_WDT
#define DRIVERS_USE_CM1106S
#define DRIVERS_USE_Y01V2
#define DRIVERS_USE_SC11CH20
#endif

#endif
