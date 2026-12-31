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

#include "core_main.h"
#include <ohos_init.h>
#include <stdio.h>
#include "los_config.h"
#include "uart.h"
#include "los_debug.h"
#include "board.h"
#include "SEGGER_RTT.h"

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
#if (BUILD_XTS == 1)
    SEGGER_RTT_ConfigUpBuffer(0, NULL, NULL, 0, SEGGER_RTT_MODE_BLOCK_IF_FIFO_FULL);
#else
    SEGGER_RTT_ConfigUpBuffer(0, NULL, NULL, 0, SEGGER_RTT_MODE_NO_BLOCK_TRIM);
#endif
    printf("Build Time: %s %s\n",__DATE__,__TIME__);

#if (DRIVER_SHELL_ENABLED == 1)
    // 初始化UART
    UartInit();
#endif
#if (DRIVER_RS485_EN_ENABLED == 1)
    // 初始化RS485使能
    Rs485EnInit();
#endif
#if (DRIVER_UART_0_ENABLED == 1)
    // 初始化UART0
    Uart0Init();
#endif
#if (DRIVER_UART_1_ENABLED == 1)
    // 初始化UART1
    Uart1Init();
#endif
#if (DRIVER_UART_2_ENABLED == 1)
    // 初始化UART2
    Uart2Init();
#endif
#if (DRIVER_UART_3_ENABLED == 1)
    // 初始化UART3
    Uart3Init();
#endif
}

void HwInitLast(void)
{
    unsigned int ret;
    // 初始化shell
    OsShellInit();
#if (DRIVER_WDGT_ENABLED == 1)
    WdgtInit();
#endif
#if (DRIVER_RTC_ENABLED == 1)
    // 初始化RTC
    RtcInit();
#endif
#if (DRIVER_SHELL_ENABLED == 1)
    // 初始化shell
    ret = LosShellInit();
    if (ret != LOS_OK) {
        printf("LosShellInit failed! ERROR: 0x%x\n", ret);
    }
    // 初始化UART接收中断
    UartRxIrqRegister();
#endif

    // 初始化队列
    QueueInit();
#if (DRIVER_UART_0_ENABLED == 1)
    // 初始化UART0接收中断
    Uart0RxIrqRegister();
#endif
#if (DRIVER_UART_1_ENABLED == 1)
    // 初始化UART1接收中断
    Uart1RxIrqRegister();
#endif
#if (DRIVER_UART_2_ENABLED == 1)
    // 初始化UART2接收中断
    Uart2RxIrqRegister();
#endif
#if (DRIVER_UART_3_ENABLED == 1)
    // 初始化UART3接收中断
    Uart3RxIrqRegister();
#endif
#if (DRIVER_SENSOR_POWER_ENABLED == 1)
    // 初始化传感器电源使能
    SensorPowerEnable();
#endif
#if (DRIVER_SWITCH_ENABLED == 1)
    // 初始化开关
    SwitchInit();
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

    // 初始化SAMGR
    SAMGR_Bootstrap();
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
