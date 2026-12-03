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

#include "power.h"

/* SENSOR_PWR_EN: PG14 */
#define SENSOR_PWR_EN_PORT           GPIOG
#define SENSOR_PWR_EN_PIN            GPIO_PIN_14

void PowerInit(void)
{
    /* enable GPIOG clocks */
    rcu_periph_clock_enable(RCU_GPIOG);

    /* PG14: push-pull output, no pull, 50MHz */
    gpio_mode_set(SENSOR_PWR_EN_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SENSOR_PWR_EN_PIN);
    gpio_output_options_set(SENSOR_PWR_EN_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, SENSOR_PWR_EN_PIN);

    gpio_bit_set(SENSOR_PWR_EN_PORT, SENSOR_PWR_EN_PIN);
}


