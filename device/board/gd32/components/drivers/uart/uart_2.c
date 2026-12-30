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

#include "uart_2.h"
#include "los_interrupt.h"
#include "los_event.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#if (DRIVER_UART_2_ENABLED == 1)
/* USART2 on PB10 (TX) / PB11 (RX), AF7, 9600 8N1 */
#define UART_HW                         USART2
#define UART_HW_RCU                     RCU_USART2
#define UART_HW_IRQ                     USART2_IRQn
#define UART_HW_BAUD                    (9600U)

#define UART_HW_GPIO_RCU                RCU_GPIOB
#define UART_HW_PORT                    GPIOB
#define UART_HW_TX_PIN                  GPIO_PIN_10
#define UART_HW_RX_PIN                  GPIO_PIN_11
#define UART_HW_GPIO_AF                 GPIO_AF_7

int32_t Uart2Putc(int32_t c, void *file)
{
    (void)file;
    /* wait until the transmit data buffer is empty */
    while (RESET == usart_flag_get(UART_HW, USART_FLAG_TBE)) {
    }
    usart_data_transmit(UART_HW, (uint16_t)(c & 0xFF));
    return c;
}


static uint8_t rx_buf[UART_HW_2_QUEUE_MAX_NODE_SIZE];/* 接收缓冲区 */
static uint16_t rx_index = 0;/* 接收缓冲区索引 */
static uint8_t rx_temp = 0;/* 接收缓冲区临时变量 */

void Uart2ReceiveHandler(void)
{
    if(usart_flag_get(UART_HW, USART_FLAG_RBNE) != RESET)    //判断是否接收中断标志位置位
    {      
        usart_flag_clear(UART_HW, USART_FLAG_RBNE);
        rx_temp = usart_data_receive(UART_HW);
        if(rx_index < UART_HW_2_QUEUE_MAX_NODE_SIZE){
            rx_buf[rx_index++] = rx_temp;    //将接收到的数据存入buf    
        }
    }
    else if(usart_flag_get(UART_HW, USART_FLAG_IDLE) != RESET)
    {
        // 清空空闲中断标志位
        usart_data_receive(UART_HW);
#if (DRIVER_QUEUE_2_ENABLED == 1)
         uint32_t ret = Queue2Put(rx_buf, rx_index, false);
         if(ret != LOS_OK){
            printf("Queue2Put failed! ERROR: 0x%x\n", ret);
         }
#endif
        rx_index = 0;
    }
}

void Uart2Init(void)
{
    rcu_periph_clock_enable(UART_HW_GPIO_RCU);
    rcu_periph_clock_enable(UART_HW_RCU);

    gpio_af_set(UART_HW_PORT, UART_HW_GPIO_AF, UART_HW_TX_PIN | UART_HW_RX_PIN);
    gpio_mode_set(UART_HW_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, UART_HW_TX_PIN | UART_HW_RX_PIN);
    gpio_output_options_set(UART_HW_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, UART_HW_TX_PIN | UART_HW_RX_PIN);

    /* 9600 8N1, default word length / stop bit */
    usart_deinit(UART_HW);
    usart_baudrate_set(UART_HW, UART_HW_BAUD);
    usart_receive_config(UART_HW, USART_RECEIVE_ENABLE);
    usart_transmit_config(UART_HW, USART_TRANSMIT_ENABLE);
    usart_enable(UART_HW);

}

void Uart2RxIrqRegister(void)
{
    /* NVIC + RBNE interrupt, then hook the LiteOS-M HWI */
    nvic_irq_enable(UART_HW_IRQ, 0, 0);
    usart_interrupt_enable(UART_HW, USART_INT_RBNE);
    usart_interrupt_enable(UART_HW, USART_INT_IDLE);
    (void)LOS_HwiCreate(UART_HW_IRQ, 0, 0, (HWI_PROC_FUNC)Uart2ReceiveHandler, 0);
}

#endif
#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */