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

#include "enable.h"
#include "los_interrupt.h"
#include "los_event.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#if (DRIVER_SENSOR_POWER_ENABLED == 1)
/* SENSOR_PWR_EN: PG14 */
#define SENSOR_PWR_EN_PORT           GPIOG
#define SENSOR_PWR_EN_PIN            GPIO_PIN_14


void SensorPowerEnable(void)
{
    rcu_periph_clock_enable(RCU_GPIOG);

    gpio_mode_set(SENSOR_PWR_EN_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SENSOR_PWR_EN_PIN);
    gpio_output_options_set(SENSOR_PWR_EN_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, SENSOR_PWR_EN_PIN);

    gpio_bit_set(SENSOR_PWR_EN_PORT, SENSOR_PWR_EN_PIN);
}
#endif

#if (DRIVER_RS485_EN_ENABLED == 1)
#define RS485_EN_RCU                       RCU_GPIOA
#define RS485_EN_PORT                      GPIOA
#define RS485_EN_PIN                       GPIO_PIN_11

void Rs485EnInit(void)
{
    rcu_periph_clock_enable(RS485_EN_RCU);

    gpio_mode_set(RS485_EN_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, RS485_EN_PIN);
    gpio_output_options_set(RS485_EN_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, RS485_EN_PIN);

    gpio_bit_reset(RS485_EN_PORT, RS485_EN_PIN);
}

void Rs485En(bool set)
{
    set == true ? gpio_bit_set(RS485_EN_PORT, RS485_EN_PIN) : gpio_bit_reset(RS485_EN_PORT, RS485_EN_PIN);
}
#endif
#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */