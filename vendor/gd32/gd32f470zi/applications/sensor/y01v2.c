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
#include "y01v2.h"

#define Y01V2_TASK_PRIO       11
#define Y01V2_TASK_STACK_SIZE LOSCFG_BASE_CORE_TSK_DEFAULT_STACK_SIZE

static uint8_t BufferAddr[Y01V2_QUEUE_MAX_NODE_SIZE];  /* 接收缓冲区 */
static uint32_t BufferSize = 0;            /* 接收缓冲区大小 */

static uint32_t Y01v2Process(uint8_t *req, uint32_t reqLen)
{
    printf("Y01v2Process: %d\n", reqLen);
    return reqLen;
}

static VOID *Y01v2Task(UINT32 arg)
{
    uint32_t ret = 0;

    while (1) {
        BufferSize = Y01V2_QUEUE_MAX_NODE_SIZE;
        ret = Y01v2QueueGet(BufferAddr, &BufferSize, true);
        if (ret != LOS_OK) {
            printf("[Y01v2App] Failed to get data from queue! 0x%x\n", ret);
            LOS_TaskDelay(1000);
            continue;
        }
        Y01v2Process(BufferAddr, BufferSize);
    }
    return NULL;
}

static void Y01v2Entry(void)
{
    UINT32 taskId;
    TSK_INIT_PARAM_S taskParam = {0};

    taskParam.pfnTaskEntry = Y01v2Task;
    taskParam.uwStackSize  = Y01V2_TASK_STACK_SIZE;
    taskParam.pcName       = "Y01v2Task";
    taskParam.usTaskPrio   = Y01V2_TASK_PRIO;

    if (LOS_TaskCreate(&taskId, &taskParam) != LOS_OK) {
        printf("[Y01v2App] Failed to create Y01v2Task!\n");
    }
}

#ifdef DRIVERS_USE_Y01V2
APP_FEATURE_INIT(Y01v2Entry);
#endif
