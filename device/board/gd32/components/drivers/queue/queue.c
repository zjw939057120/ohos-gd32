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

#include "queue.h"
#include "los_interrupt.h"
#include "los_event.h"
#include "los_queue.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

void QueueInit(void)
{
#if (DRIVER_QUEUE_0_ENABLED == 1)
    Queue0Init();
#endif
#if (DRIVER_QUEUE_1_ENABLED == 1)
    Queue1Init();
#endif
#if (DRIVER_QUEUE_2_ENABLED == 1)
    Queue2Init();
#endif
#if (DRIVER_QUEUE_3_ENABLED == 1)
    Queue3Init();
#endif
#if (DRIVER_QUEUE_4_ENABLED == 1)
    Queue4Init();
#endif
#if (DRIVER_QUEUE_5_ENABLED == 1)
    Queue5Init();
#endif
}

#if (DRIVER_QUEUE_0_ENABLED == 1)
uint32_t g_queueID_0 = 0;
uint32_t Queue0Init(void)
{
    uint32_t ret = 0;
    ret = LOS_QueueCreate("Queue0", QUEUE_QUEUE_MAX_LEN_0, &g_queueID_0, 0, QUEUE_QUEUE_MAX_NODE_SIZE_0);
    if (ret != LOS_OK) {
        printf("[Queue0Init] Failed to create queue! 0x%x\n", ret);
    }
    return ret;
}

uint32_t Queue0Put(uint8_t *bufferAddr, uint32_t bufferSize,bool sync)
{
    return LOS_QueueWriteCopy(g_queueID_0,bufferAddr,bufferSize,sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}

uint32_t Queue0Get(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync){
    return LOS_QueueReadCopy(g_queueID_0, bufferAddr, bufferSize, sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}
#endif

#if (DRIVER_QUEUE_1_ENABLED == 1)
uint32_t g_queueID_1 = 0;
uint32_t Queue1Init(void)
{
    uint32_t ret = 0;
    ret = LOS_QueueCreate("Queue1", QUEUE_QUEUE_MAX_LEN_1, &g_queueID_1, 0, QUEUE_QUEUE_MAX_NODE_SIZE_1);
    if (ret != LOS_OK) {
        printf("[Queue1Init] Failed to create queue! 0x%x\n", ret);
    }
    return ret;
}

uint32_t Queue1Put(uint8_t *bufferAddr, uint32_t bufferSize,bool sync)
{
    return LOS_QueueWriteCopy(g_queueID_1,bufferAddr,bufferSize,sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}

uint32_t Queue1Get(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync){
    return LOS_QueueReadCopy(g_queueID_1, bufferAddr, bufferSize, sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}
#endif

#if (DRIVER_QUEUE_2_ENABLED == 1)
uint32_t g_queueID_2 = 0;
uint32_t Queue2Init(void)
{
    uint32_t ret = 0;
    ret = LOS_QueueCreate("Queue2", QUEUE_QUEUE_MAX_LEN_2, &g_queueID_2, 0, QUEUE_QUEUE_MAX_NODE_SIZE_2);
    if (ret != LOS_OK) {
        printf("[Queue2Init] Failed to create queue! 0x%x\n", ret);
    }
    return ret;
}

uint32_t Queue2Put(uint8_t *bufferAddr, uint32_t bufferSize,bool sync)
{
    return LOS_QueueWriteCopy(g_queueID_2,bufferAddr,bufferSize,sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}

uint32_t Queue2Get(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync){
    return LOS_QueueReadCopy(g_queueID_2, bufferAddr, bufferSize, sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}
#endif

#if (DRIVER_QUEUE_3_ENABLED == 1)
uint32_t g_queueID_3 = 0;
uint32_t Queue3Init(void)
{
    uint32_t ret = 0;
    ret = LOS_QueueCreate("Queue3", QUEUE_QUEUE_MAX_LEN_3, &g_queueID_3, 0, QUEUE_QUEUE_MAX_NODE_SIZE_3);
    if (ret != LOS_OK) {
        printf("[Queue3Init] Failed to create queue! 0x%x\n", ret);
    }
    return ret;
}

uint32_t Queue3Put(uint8_t *bufferAddr, uint32_t bufferSize,bool sync)
{
    return LOS_QueueWriteCopy(g_queueID_3,bufferAddr,bufferSize,sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}

uint32_t Queue3Get(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync){
    return LOS_QueueReadCopy(g_queueID_3, bufferAddr, bufferSize, sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}
#endif

#if (DRIVER_QUEUE_4_ENABLED == 1)
uint32_t g_queueID_4 = 0;
uint32_t Queue4Init(void)
{
    uint32_t ret = 0;
    ret = LOS_QueueCreate("Queue4", QUEUE_QUEUE_MAX_LEN_4, &g_queueID_4, 0, QUEUE_QUEUE_MAX_NODE_SIZE_4);
    if (ret != LOS_OK) {
        printf("[Queue4Init] Failed to create queue! 0x%x\n", ret);
    }
    return ret;
}

uint32_t Queue4Put(uint8_t *bufferAddr, uint32_t bufferSize,bool sync)
{
    return LOS_QueueWriteCopy(g_queueID_4,bufferAddr,bufferSize,sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}

uint32_t Queue4Get(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync){
    return LOS_QueueReadCopy(g_queueID_4, bufferAddr, bufferSize, sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}
#endif

#if (DRIVER_QUEUE_5_ENABLED == 1)
uint32_t g_queueID_5 = 0;
uint32_t Queue5Init(void)
{
    uint32_t ret = 0;
    ret = LOS_QueueCreate("Queue5", QUEUE_QUEUE_MAX_LEN_5, &g_queueID_5, 0, QUEUE_QUEUE_MAX_NODE_SIZE_5);
    if (ret != LOS_OK) {
        printf("[Queue5Init] Failed to create queue! 0x%x\n", ret);
    }
    return ret;
}

uint32_t Queue5Put(uint8_t *bufferAddr, uint32_t bufferSize,bool sync)
{
    return LOS_QueueWriteCopy(g_queueID_5,bufferAddr,bufferSize,sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}

uint32_t Queue5Get(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync){
    return LOS_QueueReadCopy(g_queueID_5, bufferAddr, bufferSize, sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}
#endif

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */