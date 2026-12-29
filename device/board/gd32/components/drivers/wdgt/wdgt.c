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

#include "wdgt.h"
#include "los_interrupt.h"
#include "los_event.h"
#include "los_task.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#define WDGT_TASK_PRIO       11
#define WDGT_TASK_STACK_SIZE LOSCFG_BASE_CORE_TSK_DEFAULT_STACK_SIZE
#define WDGT_BLINK_TICKS     3000U

void *WdgtTask(void)
{
    while (1) {
        fwdgt_counter_reload();
        (void)LOS_TaskDelay(WDGT_BLINK_TICKS);
    }
    return NULL;
}

void WdgtInit(void)
{
    /* enable IRC32K */
    rcu_osci_on(RCU_IRC32K);
    
    /* wait till IRC32K is ready */
    while(SUCCESS != rcu_osci_stab_wait(RCU_IRC32K)){
    }

    /* confiure FWDGT counter clock: 2500 * 128 / 32000 = 10s */
    fwdgt_config(2500, FWDGT_PSC_DIV128);
    
    fwdgt_enable();

    /* check if the system has resumed from FWDGT reset */
    if (RESET != rcu_flag_get(RCU_FLAG_FWDGTRST)){
        /* clear the FWDGT reset flag */
        rcu_all_reset_flag_clear();
	}

    UINT32 taskId;
    TSK_INIT_PARAM_S taskParam = {0};

    taskParam.pfnTaskEntry = WdgtTask;
    taskParam.uwStackSize  = WDGT_TASK_STACK_SIZE;
    taskParam.pcName       = "WdgtTask";
    taskParam.usTaskPrio   = WDGT_TASK_PRIO;

    if (LOS_TaskCreate(&taskId, &taskParam) != LOS_OK) {
        printf("Failed to create WdgtTask!\n");
    }
}

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */