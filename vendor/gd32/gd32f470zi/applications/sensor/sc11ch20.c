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
#include "sc11ch20.h"

#define SC11CH20_TASK_PRIO       11
#define SC11CH20_TASK_STACK_SIZE LOSCFG_BASE_CORE_TSK_DEFAULT_STACK_SIZE

static uint8_t BufferAddr[SC11CH20_QUEUE_MAX_NODE_SIZE];  /* 接收缓冲区 */
static uint32_t BufferSize = 0;            /* 接收缓冲区大小 */

static uint32_t Sc11ch20Process(uint8_t *req, uint32_t reqLen)
{
    printf("Sc11ch20Process: %d\n", reqLen);
    return reqLen;
}

static VOID *Sc11ch20Task(UINT32 arg)
{
    uint32_t ret = 0;

    while (1) {
        BufferSize = SC11CH20_QUEUE_MAX_NODE_SIZE;
        ret = Sc11ch20QueueGet(BufferAddr, &BufferSize, true);
        if (ret != LOS_OK) {
            printf("[Sc11ch20App] Failed to get data from queue! 0x%x\n", ret);
            LOS_TaskDelay(1000);
            continue;
        }
        Sc11ch20Process(BufferAddr, BufferSize);
    }
    return NULL;
}

static void Sc11ch20Entry(void)
{
    UINT32 taskId;
    TSK_INIT_PARAM_S taskParam = {0};

    taskParam.pfnTaskEntry = Sc11ch20Task;
    taskParam.uwStackSize  = SC11CH20_TASK_STACK_SIZE;
    taskParam.pcName       = "Sc11ch20Task";
    taskParam.usTaskPrio   = SC11CH20_TASK_PRIO;

    if (LOS_TaskCreate(&taskId, &taskParam) != LOS_OK) {
        printf("[Sc11ch20App] Failed to create Sc11ch20Task!\n");
    }
}

#ifdef DRIVERS_USE_SC11CH20
APP_FEATURE_INIT(Sc11ch20Entry);
#endif
