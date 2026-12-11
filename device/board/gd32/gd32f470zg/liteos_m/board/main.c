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

unsigned int LosShellInit(void);

/*
 * OHOS bootstrap entry. Traverses the .zinitcall.* init tables (CORE_INIT,
 * SYS_SERVICE_INIT, SYS_RUN, ...) so vendor/application code registered via
 * those macros starts automatically. Declared here because system_init.c
 * does not expose a public header for it.
 */
extern void OHOS_SystemInit(void);

void HwInit(void)
{
    unsigned int ret;
#if (DRIVER_SHELL_ENABLED == 1)
    UartInit();
#endif

#if (DRIVER_UART_0_ENABLED == 1 && DRIVER_SHELL_ENABLED != 1)
    Uart0Init();
#endif
#if (DRIVER_UART_1_ENABLED == 1)
    Uart1Init();
#endif
#if (DRIVER_UART_2_ENABLED == 1)
    Uart2Init();
#endif
#if (DRIVER_UART_3_ENABLED == 1)
    Uart3Init();
#endif
}

void HwInitLast(void)
{
    unsigned int ret;

    OsShellInit();
#if (DRIVER_SHELL_ENABLED == 1)
    ret = LosShellInit();
    if (ret != LOS_OK) {
        printf("LosShellInit failed! ERROR: 0x%x\n", ret);
    }

    UartRxIrqRegister();
#endif
#if (DRIVER_UART_0_ENABLED == 1 && DRIVER_SHELL_ENABLED != 1)
    Uart0RxIrqRegister();
#endif
#if (DRIVER_UART_1_ENABLED == 1)
    Uart1RxIrqRegister();
#endif
#if (DRIVER_UART_2_ENABLED == 1)
    Uart2RxIrqRegister();
#endif
#if (DRIVER_UART_3_ENABLED == 1)
    Uart3RxIrqRegister();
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

    HwInitLast();

    /* Start OHOS auto-init (runs SYS_RUN app entries, e.g. the LED blink). */
    OHOS_SystemInit();

    LOS_Start();

EXIT:
    while (1) {
        __asm volatile("wfi");
    }
}
