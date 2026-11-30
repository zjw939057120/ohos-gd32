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
#include "rs485.h"

#define RS485_TASK_PRIO       11
#define RS485_TASK_STACK_SIZE LOSCFG_BASE_CORE_TSK_DEFAULT_STACK_SIZE

static uint8_t bufferAddr[RS485_QUEUE_MAX_NODE_SIZE];  /* 接收缓冲区 */
static uint32_t bufferSize = 0;            /* 接收缓冲区大小 */

static VOID *Rs485Task(UINT32 arg)
{
    uint32_t ret = 0;
    while (1) {
        bufferSize = RS485_QUEUE_MAX_NODE_SIZE;
        ret = Rs485QueueGet(bufferAddr, &bufferSize, true);
        if (ret != LOS_OK) {
            printf("[Rs485App] Failed to get data from queue! 0x%x\n", ret);
            LOS_TaskDelay(1000);
            continue;
        }
        printf("%s\r\n", bufferAddr);
    }
    return NULL;
}

static void Rs485Entry(void)
{
    UINT32 taskId;
    TSK_INIT_PARAM_S taskParam = {0};

    taskParam.pfnTaskEntry = Rs485Task;
    taskParam.uwStackSize  = RS485_TASK_STACK_SIZE;
    taskParam.pcName       = "Rs485Task";
    taskParam.usTaskPrio   = RS485_TASK_PRIO;

    if (LOS_TaskCreate(&taskId, &taskParam) != LOS_OK) {
        printf("[Rs485App] Failed to create Rs485Task!\n");
    }
}

APP_FEATURE_INIT(Rs485Entry);
