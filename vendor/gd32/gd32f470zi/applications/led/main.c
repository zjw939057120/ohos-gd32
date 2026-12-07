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
#include "ohos_init.h"
#include "los_task.h"
#include "led.h"

#define LED_TASK_PRIO       11
#define LED_TASK_STACK_SIZE LOSCFG_BASE_CORE_TSK_DEFAULT_STACK_SIZE
#define LED_BLINK_TICKS     500U

/* LED (PE2) blink at 1 Hz, active low. */
static VOID *LedTask(UINT32 arg)
{
    (void)arg;
    LedInit();
    while (1) {
        LedOn();                        /* high level lights the LEDs */
        (void)LOS_TaskDelay(LED_BLINK_TICKS);
        LedOff();
        (void)LOS_TaskDelay(LED_BLINK_TICKS);
    }
    return NULL;
}

static void LedExampleEntry(void)
{
    UINT32 taskId;
    TSK_INIT_PARAM_S taskParam = {0};

    taskParam.pfnTaskEntry = LedTask;
    taskParam.uwStackSize  = LED_TASK_STACK_SIZE;
    taskParam.pcName       = "LedTask";
    taskParam.usTaskPrio   = LED_TASK_PRIO;

    if (LOS_TaskCreate(&taskId, &taskParam) != LOS_OK) {
        printf("[LedExample] Failed to create LedTask!\n");
    }
}

#ifdef DRIVERS_USE_LED
APP_FEATURE_INIT(LedExampleEntry);
#endif
