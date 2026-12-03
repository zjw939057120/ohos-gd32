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

#include "y01v2.h"
#include "los_interrupt.h"
#include "los_event.h"
#include "los_queue.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/* USART2 on PB10 (TX) / PB11 (RX), AF7, 9600 8N1 */
#define Y01V2_UART                         USART2
#define Y01V2_UART_RCU                     RCU_USART2
#define Y01V2_UART_IRQ                     USART2_IRQn
#define Y01V2_UART_BAUD                    (9600U)

#define Y01V2_UART_GPIO_RCU                RCU_GPIOB
#define Y01V2_UART_PORT                    GPIOB
#define Y01V2_UART_TX_PIN                  GPIO_PIN_10
#define Y01V2_UART_RX_PIN                  GPIO_PIN_11
#define Y01V2_UART_AF                      GPIO_AF_7

uint32_t Y01v2Puts(uint8_t *str)
{
    return Y01v2Puta(str, strlen(str));
}

uint32_t Y01v2Puta(uint8_t *buffer,uint32_t size)
{
    uint32_t send_cnt = size;

    while (size--) {
        usart_data_transmit(Y01V2_UART, (uint16_t)*buffer++);
        while(RESET == usart_flag_get(Y01V2_UART, USART_FLAG_TBE));
    }

    return send_cnt;
}

uint8_t Y01V2_rx_buf[Y01V2_QUEUE_MAX_NODE_SIZE];/* 接收缓冲区 */
uint16_t Y01V2_rx_index = 0;/* 接收缓冲区索引 */
uint8_t Y01V2_rx_temp = 0;/* 接收缓冲区临时变量 */

void Y01v2ReceiveHandler(void)
{
    if(usart_flag_get(Y01V2_UART, USART_FLAG_RBNE) != RESET)    //判断是否接收中断标志位置位
    {      
        usart_flag_clear(Y01V2_UART, USART_FLAG_RBNE);
        Y01V2_rx_temp = usart_data_receive(Y01V2_UART);
        if(Y01V2_rx_index < Y01V2_QUEUE_MAX_NODE_SIZE){
            Y01V2_rx_buf[Y01V2_rx_index++] = Y01V2_rx_temp;    //将接收到的数据存入buf    
        }
    }
    else if(usart_flag_get(Y01V2_UART, USART_FLAG_IDLE) != RESET)
    {
        // 清空空闲中断标志位
        usart_data_receive(Y01V2_UART);
        usart_flag_get(Y01V2_UART, USART_FLAG_IDLE);
        UINT32 ret = LOS_OK;
        ret = Y01v2QueuePut(Y01V2_rx_buf, Y01V2_rx_index, false);
        // 清空接收缓冲区
        Y01V2_rx_index = 0;
        if(ret != LOS_OK)
        {
            printf("Y01v2QueuePut fail! 0x%x\n", ret);
        }
    }
}

void Y01v2Init(void)
{
    /* enable GPIOB and USART2 clocks */
    rcu_periph_clock_enable(Y01V2_UART_GPIO_RCU);
    rcu_periph_clock_enable(Y01V2_UART_RCU);

    /* PB10 / PB11 -> AF7 (USART2_TX / USART2_RX) */
    gpio_af_set(Y01V2_UART_PORT, Y01V2_UART_AF, Y01V2_UART_TX_PIN | Y01V2_UART_RX_PIN);
    gpio_mode_set(Y01V2_UART_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, Y01V2_UART_TX_PIN | Y01V2_UART_RX_PIN);
    gpio_output_options_set(Y01V2_UART_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, Y01V2_UART_TX_PIN | Y01V2_UART_RX_PIN);

    /* USART2: 9600 8N1, default word length / stop bit */
    usart_deinit(Y01V2_UART);
    usart_baudrate_set(Y01V2_UART, Y01V2_UART_BAUD);
    usart_receive_config(Y01V2_UART, USART_RECEIVE_ENABLE);
    usart_transmit_config(Y01V2_UART, USART_TRANSMIT_ENABLE);
    usart_enable(Y01V2_UART);

}

void Y01v2RxIrqRegister(void)
{
    /* NVIC + USART1 RBNE interrupt, then hook the LiteOS-M HWI */
    nvic_irq_enable(Y01V2_UART_IRQ, 0, 0);
    usart_interrupt_enable(Y01V2_UART, USART_INT_RBNE);
    usart_interrupt_enable(Y01V2_UART, USART_INT_IDLE);
    (void)LOS_HwiCreate(Y01V2_UART_IRQ, 0, 0, (HWI_PROC_FUNC)Y01v2ReceiveHandler, 0);
}

uint32_t g_y01v2QueueID = 0;
uint32_t Y01v2QueueInit(void)
{
    uint32_t ret = 0;
    ret = LOS_QueueCreate("Y01v2_Queue", Y01V2_QUEUE_MAX_LEN, &g_y01v2QueueID, 0, Y01V2_QUEUE_MAX_NODE_SIZE);
    if (ret != LOS_OK) {
        printf("[Y01v2QueueInit] Failed to create queue! 0x%x\n", ret);
    }
    return ret;
}

uint32_t Y01v2QueuePut(uint8_t *bufferAddr, uint32_t bufferSize,bool sync)
{
    return LOS_QueueWriteCopy(g_y01v2QueueID,bufferAddr,bufferSize,sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}

uint32_t Y01v2QueueGet(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync){
    return LOS_QueueReadCopy(g_y01v2QueueID, bufferAddr, bufferSize, sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */
