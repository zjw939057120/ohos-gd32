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

#include "key.h"

/* RS485_ADDR_1: PC2 */
#define RS485_ADDR_1_PORT           GPIOC
#define RS485_ADDR_1_PIN            GPIO_PIN_2
/* RS485_ADDR_2: PC1 */
#define RS485_ADDR_2_PORT           GPIOC
#define RS485_ADDR_2_PIN            GPIO_PIN_1
/* RS485_ADDR_3: PC0 */
#define RS485_ADDR_3_PORT           GPIOC
#define RS485_ADDR_3_PIN            GPIO_PIN_0
/* RS485_ADDR_4: PF10 */
#define RS485_ADDR_4_PORT           GPIOF
#define RS485_ADDR_4_PIN            GPIO_PIN_10
/* RS485_ADDR_5: PF9 */
#define RS485_ADDR_5_PORT           GPIOF
#define RS485_ADDR_5_PIN            GPIO_PIN_9
/* RS485_ADDR_6: PF8 */
#define RS485_ADDR_6_PORT           GPIOF
#define RS485_ADDR_6_PIN            GPIO_PIN_8

void KeyInit(void)
{
    /* enable the button GPIO clock */
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOF);
    /* configure button pin as input */
    gpio_mode_set(RS485_ADDR_1_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, RS485_ADDR_1_PIN);
    gpio_mode_set(RS485_ADDR_2_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, RS485_ADDR_2_PIN);
    gpio_mode_set(RS485_ADDR_3_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, RS485_ADDR_3_PIN);
    gpio_mode_set(RS485_ADDR_4_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, RS485_ADDR_4_PIN);
    gpio_mode_set(RS485_ADDR_5_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, RS485_ADDR_5_PIN);
    gpio_mode_set(RS485_ADDR_6_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, RS485_ADDR_6_PIN);
}

 uint8_t KeyGet(void)
{
    uint8_t state = 1;
    /* active low */
    state = gpio_input_bit_get(RS485_ADDR_1_PORT, RS485_ADDR_1_PIN);
    if (state == 0) {
        return 1;
    }
    /* active low */
    state = gpio_input_bit_get(RS485_ADDR_2_PORT, RS485_ADDR_2_PIN);
    if (state == 0) {
        return 2;
    }
    /* active low */
    state = gpio_input_bit_get(RS485_ADDR_3_PORT, RS485_ADDR_3_PIN);
    if (state == 0) {
        return 3;
    }
    /* active low */
    state = gpio_input_bit_get(RS485_ADDR_4_PORT, RS485_ADDR_4_PIN);
    if (state == 0) {
        return 4;
    }
    /* active low */
    state = gpio_input_bit_get(RS485_ADDR_5_PORT, RS485_ADDR_5_PIN);
    if (state == 0) {
        return 5;
    }
    /* active low */
    state = gpio_input_bit_get(RS485_ADDR_6_PORT, RS485_ADDR_6_PIN);
    if (state == 0) {
        return 6;
    }
    return 1;
}
