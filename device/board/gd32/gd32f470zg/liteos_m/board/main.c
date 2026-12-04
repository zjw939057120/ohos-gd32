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

#include <stdio.h>
#include "los_config.h"
#include "uart.h"
#include "los_debug.h"
#include <ohos_init.h>
#include "core_main.h"
#include "board.h"

unsigned int LosShellInit(void);

/*
 * OHOS bootstrap entry. Traverses the .zinitcall.* init tables (CORE_INIT,
 * SYS_SERVICE_INIT, SYS_RUN, ...) so vendor/application code registered via
 * those macros starts automatically. Declared here because system_init.c
 * does not expose a public header for it.
 */
extern void OHOS_SystemInit(void);

void HwInit(void){
#ifdef DRIVERS_USE_POWER
    // 初始化电源
    PowerInit();
#endif

#ifdef DRIVERS_USE_KEY
    // 初始化按键
    KeyInit();
#endif

// 初始化UART
#if (LOSCFG_USE_SHELL == 1)
    UartInit();
#else
    Rs485EnInit();
    Rs485Init();
#endif
}

void HwInitAfter(void){
#ifdef DRIVERS_USE_RTC
    // 初始化RTC
    RtcInit();
#endif

#ifdef DRIVERS_USE_WDT
    // 初始化WDT
    WdgtInit();
#endif

// 初始化UART中断
#if (LOSCFG_USE_SHELL == 1)
    UartRxIrqRegister();
#else
    Rs485QueueInit();
    Rs485RxIrqRegister();
#endif

#ifdef DRIVERS_USE_CM1106S
    // 初始化CM1106S
    Cm1106sInit();
    Cm1106sQueueInit();
    Cm1106sRxIrqRegister();
#endif

#ifdef DRIVERS_USE_Y01V2
    // 初始化Y01V2
    Y01v2Init();
    Y01v2QueueInit();
    Y01v2RxIrqRegister();
#endif

#ifdef DRIVERS_USE_SC11CH20
    // 初始化SC11CH20
    Sc11ch20Init();
    Sc11ch20QueueInit();
    Sc11ch20RxIrqRegister();
#endif
}

/*****************************************************************************
 Function    : main
 Description : Main function entry
 Input       : None
 Output      : None
 Return      : None
 *****************************************************************************/
LITE_OS_SEC_TEXT_INIT int main(void)
{
    unsigned int ret;

    HwInit();

    ret = LOS_KernelInit();
    if (ret != LOS_OK) {
        printf("LiteOS kernel init failed! ERROR: 0x%x\n", ret);
        goto EXIT;
    }
    HwInitAfter();

#if (LOSCFG_USE_SHELL == 1)
    ret = LosShellInit();
    if (ret != LOS_OK) {
        printf("LosShellInit failed! ERROR: 0x%x\n", ret);
    }
#endif

    // 初始化参数服务
    LiteParamService();
    // 初始化应用服务
    MODULE_INIT(app_service);
    // 初始化应用特征
    MODULE_INIT(app_feature);
    /* Start OHOS auto-init (runs SYS_RUN app entries, e.g. the LED blink). */
    OHOS_SystemInit();

    LOS_Start();

EXIT:
    while (1) {
        __asm volatile("wfi");
    }
}
