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

#ifndef __RS485_H
#define __RS485_H

#include "los_event.h"
#include "los_compiler.h"
#include "board.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

extern void Rs485Init(void);
extern uint32_t Rs485Puts(uint8_t *str);
extern uint32_t Rs485PutArray(uint8_t *buffer,uint32_t size);
extern void Rs485RxIrqRegister(void);

extern void Rs485EnInit(void);
extern void Rs485En(bool set);

#define RS485_QUEUE_MAX_LEN 10
#define RS485_QUEUE_MAX_NODE_SIZE 10

extern uint32_t Rs485QueueInit(void);
extern uint32_t Rs485QueuePut(uint8_t *bufferAddr, uint32_t bufferSize,bool sync);
extern uint32_t Rs485QueueGet(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync);



#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */
#endif
