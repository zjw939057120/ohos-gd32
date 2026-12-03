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
#include "cm1106s.h"

#define SENSOR_TASK_PRIO       11
#define SENSOR_TASK_STACK_SIZE LOSCFG_BASE_CORE_TSK_DEFAULT_STACK_SIZE

static uint8_t Cm1106sBufferAddr[CM1106S_QUEUE_MAX_NODE_SIZE];  /* 接收缓冲区 */
static uint32_t Cm1106sBufferSize = 0;            /* 接收缓冲区大小 */

static uint32_t Cm1106sProcess(uint8_t *req, uint32_t reqLen)
{
    printf("Cm1106sProcess: %d\n", reqLen);
    return reqLen;
}

static VOID *Cm1106sTask(UINT32 arg)
{
    uint32_t ret = 0;

    while (1) {
        Cm1106sBufferSize = CM1106S_QUEUE_MAX_NODE_SIZE;
        ret = Cm1106sQueueGet(Cm1106sBufferAddr, &Cm1106sBufferSize, true);
        if (ret != LOS_OK) {
            printf("[SensorApp] Failed to get data from queue! 0x%x\n", ret);
            LOS_TaskDelay(1000);
            continue;
        }
        Cm1106sProcess(Cm1106sBufferAddr, Cm1106sBufferSize);
    }
    return NULL;
}

static void Cm1106sEntry(void)
{
    UINT32 taskId;
    TSK_INIT_PARAM_S taskParam = {0};

    taskParam.pfnTaskEntry = Cm1106sTask;
    taskParam.uwStackSize  = SENSOR_TASK_STACK_SIZE;
    taskParam.pcName       = "Cm1106sTask";
    taskParam.usTaskPrio   = SENSOR_TASK_PRIO;

    if (LOS_TaskCreate(&taskId, &taskParam) != LOS_OK) {
        printf("[SensorApp] Failed to create Cm1106sTask!\n");
    }
}

APP_FEATURE_INIT(Cm1106sEntry);
