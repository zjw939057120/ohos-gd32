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

#include "switch.h"
#include "los_interrupt.h"
#include "los_event.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#if (DRIVER_SWITCH_ENABLED == 1)
/* RS485_ADDR_0: PC2 */
#define RS485_ADDR_0_PORT           GPIOC
#define RS485_ADDR_0_PIN            GPIO_PIN_2
/* RS485_ADDR_1: PC1 */
#define RS485_ADDR_1_PORT           GPIOC
#define RS485_ADDR_1_PIN            GPIO_PIN_1
/* RS485_ADDR_2: PC0 */
#define RS485_ADDR_2_PORT           GPIOC
#define RS485_ADDR_2_PIN            GPIO_PIN_0
/* RS485_ADDR_3: PF10 */
#define RS485_ADDR_3_PORT           GPIOF
#define RS485_ADDR_3_PIN            GPIO_PIN_10
/* RS485_ADDR_4: PF9 */
#define RS485_ADDR_4_PORT           GPIOF
#define RS485_ADDR_4_PIN            GPIO_PIN_9
/* RS485_ADDR_5: PF8 */
#define RS485_ADDR_5_PORT           GPIOF
#define RS485_ADDR_5_PIN            GPIO_PIN_8

void SwitchInit(void)
{
    /* 使能GPIOC、GPIOF时钟 */
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOF);

    /* 配置为输入，内部上拉，active low */
    gpio_mode_set(RS485_ADDR_0_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, RS485_ADDR_0_PIN);
    gpio_mode_set(RS485_ADDR_1_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, RS485_ADDR_1_PIN);
    gpio_mode_set(RS485_ADDR_2_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, RS485_ADDR_2_PIN);
    gpio_mode_set(RS485_ADDR_3_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, RS485_ADDR_3_PIN);
    gpio_mode_set(RS485_ADDR_4_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, RS485_ADDR_4_PIN);
    gpio_mode_set(RS485_ADDR_5_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, RS485_ADDR_5_PIN);
}

uint8_t SwitchGet(void)
{
    uint8_t addr = 0;
    if(gpio_input_bit_get(RS485_ADDR_0_PORT, RS485_ADDR_0_PIN) == 0) addr |= (1<<5);
    if(gpio_input_bit_get(RS485_ADDR_1_PORT, RS485_ADDR_1_PIN) == 0) addr |= (1<<4);
    if(gpio_input_bit_get(RS485_ADDR_2_PORT, RS485_ADDR_2_PIN) == 0) addr |= (1<<3);
    if(gpio_input_bit_get(RS485_ADDR_3_PORT, RS485_ADDR_3_PIN) == 0) addr |= (1<<2);
    if(gpio_input_bit_get(RS485_ADDR_4_PORT, RS485_ADDR_4_PIN) == 0) addr |= (1<<1);
    if(gpio_input_bit_get(RS485_ADDR_5_PORT, RS485_ADDR_5_PIN) == 0) addr |= (1<<0);
    return addr;
}
#endif

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */