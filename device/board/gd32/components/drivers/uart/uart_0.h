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

#ifndef _UART_0_H
#define _UART_0_H

#include "los_event.h"
#include "los_compiler.h"
#include "board.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

extern VOID Uart0Init(VOID);
extern INT32 Uart0Putc(INT32 c, VOID *file);
extern INT32 Uart0Getc(VOID);
extern VOID Uart0RxIrqRegister(VOID);

#define UART_HW_0_QUEUE_MAX_LEN 10
#define UART_HW_0_QUEUE_MAX_NODE_SIZE 10

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */
#endif /* _UART_0_H */
