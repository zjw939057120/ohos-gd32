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

#define HELLO_TASK_PRIO       11
#define HELLO_TASK_STACK_SIZE LOSCFG_BASE_CORE_TSK_DEFAULT_STACK_SIZE
#define HELLO_INTERVAL_TICKS  3000U

static VOID *HelloTask(UINT32 arg)
{
    (void)arg;
    while (1) {
        printf("Hello World!\n");
        (void)LOS_TaskDelay(HELLO_INTERVAL_TICKS);
    }
    return NULL;
}

static void HelloWorldEntry(void)
{
    UINT32 taskId;
    TSK_INIT_PARAM_S taskParam = {0};

    taskParam.pfnTaskEntry = HelloTask;
    taskParam.uwStackSize  = HELLO_TASK_STACK_SIZE;
    taskParam.pcName       = "HelloTask";
    taskParam.usTaskPrio   = HELLO_TASK_PRIO;

    if (LOS_TaskCreate(&taskId, &taskParam) != LOS_OK) {
        printf("[HelloWorld] Failed to create HelloTask!\n");
    }
}

APP_FEATURE_INIT(HelloWorldEntry);
