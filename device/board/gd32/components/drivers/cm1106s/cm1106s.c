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

#include "cm1106s.h"
#include "los_interrupt.h"
#include "los_event.h"
#include "los_queue.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/* USART1 on PA2 (TX) / PA3 (RX), AF7, 9600 8N1 */
#define CM1106S_UART                         USART1
#define CM1106S_UART_RCU                     RCU_USART1
#define CM1106S_UART_IRQ                     USART1_IRQn
#define CM1106S_UART_BAUD                    (9600U)

#define CM1106S_UART_GPIO_RCU                RCU_GPIOA
#define CM1106S_UART_PORT                    GPIOA
#define CM1106S_UART_TX_PIN                  GPIO_PIN_2
#define CM1106S_UART_RX_PIN                  GPIO_PIN_3
#define CM1106S_UART_AF                      GPIO_AF_7

uint32_t Cm1106sPuts(uint8_t *str)
{
    return Cm1106sPuta(str, strlen(str));
}

uint32_t Cm1106sPuta(uint8_t *buffer,uint32_t size)
{
    uint32_t send_cnt = size;

    while (size--) {
        usart_data_transmit(CM1106S_UART, (uint16_t)*buffer++);
        while(RESET == usart_flag_get(CM1106S_UART, USART_FLAG_TBE));
    }

    return send_cnt;
}

uint8_t CM1106S_rx_buf[CM1106S_QUEUE_MAX_NODE_SIZE];/* 接收缓冲区 */
uint16_t CM1106S_rx_index = 0;/* 接收缓冲区索引 */
uint8_t CM1106S_rx_temp = 0;/* 接收缓冲区临时变量 */

void Cm1106sReceiveHandler(void)
{
    if(usart_flag_get(CM1106S_UART, USART_FLAG_RBNE) != RESET)    //判断是否接收中断标志位置位
    {      
        usart_flag_clear(CM1106S_UART, USART_FLAG_RBNE);
        CM1106S_rx_temp = usart_data_receive(CM1106S_UART);
        if(CM1106S_rx_index < CM1106S_QUEUE_MAX_NODE_SIZE){
            CM1106S_rx_buf[CM1106S_rx_index++] = CM1106S_rx_temp;    //将接收到的数据存入buf    
        }
    }
    else if(usart_flag_get(CM1106S_UART, USART_FLAG_IDLE) != RESET)
    {
        // 清空空闲中断标志位
        usart_data_receive(CM1106S_UART);
        usart_flag_get(CM1106S_UART, USART_FLAG_IDLE);
        UINT32 ret = LOS_OK;
        ret = Cm1106sQueuePut(CM1106S_rx_buf, CM1106S_rx_index, false);
        // 清空接收缓冲区
        CM1106S_rx_index = 0;
        if(ret != LOS_OK)
        {
            printf("Cm1106sQueuePut fail! 0x%x\n", ret);
        }
    }
}

void Cm1106sInit(void)
{
    /* enable GPIOA and USART1 clocks */
    rcu_periph_clock_enable(CM1106S_UART_GPIO_RCU);
    rcu_periph_clock_enable(CM1106S_UART_RCU);

    /* PA2 / PA3 -> AF7 (USART1_TX / USART1_RX) */
    gpio_af_set(CM1106S_UART_PORT, CM1106S_UART_AF, CM1106S_UART_TX_PIN | CM1106S_UART_RX_PIN);
    gpio_mode_set(CM1106S_UART_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, CM1106S_UART_TX_PIN | CM1106S_UART_RX_PIN);
    gpio_output_options_set(CM1106S_UART_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, CM1106S_UART_TX_PIN | CM1106S_UART_RX_PIN);

    /* USART1: 9600 8N1, default word length / stop bit */
    usart_deinit(CM1106S_UART);
    usart_baudrate_set(CM1106S_UART, CM1106S_UART_BAUD);
    usart_receive_config(CM1106S_UART, USART_RECEIVE_ENABLE);
    usart_transmit_config(CM1106S_UART, USART_TRANSMIT_ENABLE);
    usart_enable(CM1106S_UART);

}

void Cm1106sRxIrqRegister(void)
{
    /* NVIC + USART1 RBNE interrupt, then hook the LiteOS-M HWI */
    nvic_irq_enable(CM1106S_UART_IRQ, 0, 0);
    usart_interrupt_enable(CM1106S_UART, USART_INT_RBNE);
    usart_interrupt_enable(CM1106S_UART, USART_INT_IDLE);
    (void)LOS_HwiCreate(CM1106S_UART_IRQ, 0, 0, (HWI_PROC_FUNC)Cm1106sReceiveHandler, 0);
}

uint32_t g_cm1106sQueueID = 0;
uint32_t Cm1106sQueueInit(void)
{
    uint32_t ret = 0;
    ret = LOS_QueueCreate("Cm1106s_Queue", CM1106S_QUEUE_MAX_LEN, &g_cm1106sQueueID, 0, CM1106S_QUEUE_MAX_NODE_SIZE);
    if (ret != LOS_OK) {
        printf("[Cm1106sQueueInit] Failed to create queue! 0x%x\n", ret);
    }
    return ret;
}

uint32_t Cm1106sQueuePut(uint8_t *bufferAddr, uint32_t bufferSize,bool sync)
{
    return LOS_QueueWriteCopy(g_cm1106sQueueID,bufferAddr,bufferSize,sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}

uint32_t Cm1106sQueueGet(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync){
    return LOS_QueueReadCopy(g_cm1106sQueueID, bufferAddr, bufferSize, sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */
