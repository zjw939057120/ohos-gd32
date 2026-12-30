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

#ifndef _QUEUE_H
#define _QUEUE_H

#include "los_event.h"
#include "los_compiler.h"
#include "board.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

void QueueInit(void);

#define QUEUE_QUEUE_MAX_LEN_0 10
#define QUEUE_QUEUE_MAX_NODE_SIZE_0 10

extern uint32_t Queue0Init(void);
extern uint32_t Queue0Put(uint8_t *bufferAddr, uint32_t bufferSize,bool sync);
extern uint32_t Queue0Get(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync);

#define QUEUE_QUEUE_MAX_LEN_1 10
#define QUEUE_QUEUE_MAX_NODE_SIZE_1 10

extern uint32_t Queue1Init(void);
extern uint32_t Queue1Put(uint8_t *bufferAddr, uint32_t bufferSize,bool sync);
extern uint32_t Queue1Get(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync);

#define QUEUE_QUEUE_MAX_LEN_2 10
#define QUEUE_QUEUE_MAX_NODE_SIZE_2 10

extern uint32_t Queue2Init(void);
extern uint32_t Queue2Put(uint8_t *bufferAddr, uint32_t bufferSize,bool sync);
extern uint32_t Queue2Get(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync);

#define QUEUE_QUEUE_MAX_LEN_3 10
#define QUEUE_QUEUE_MAX_NODE_SIZE_3 10

extern uint32_t Queue3Init(void);
extern uint32_t Queue3Put(uint8_t *bufferAddr, uint32_t bufferSize,bool sync);
extern uint32_t Queue3Get(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync);

#define QUEUE_QUEUE_MAX_LEN_4 10
#define QUEUE_QUEUE_MAX_NODE_SIZE_4 10

extern uint32_t Queue4Init(void);
extern uint32_t Queue4Put(uint8_t *bufferAddr, uint32_t bufferSize,bool sync);
extern uint32_t Queue4Get(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync);

#define QUEUE_QUEUE_MAX_LEN_5 10
#define QUEUE_QUEUE_MAX_NODE_SIZE_5 10

extern uint32_t Queue5Init(void);
extern uint32_t Queue5Put(uint8_t *bufferAddr, uint32_t bufferSize,bool sync);
extern uint32_t Queue5Get(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync);

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */
#endif /* _QUEUE_H */
