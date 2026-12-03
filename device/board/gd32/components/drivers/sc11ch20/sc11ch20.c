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

#include "sc11ch20.h"
#include "los_interrupt.h"
#include "los_event.h"
#include "los_queue.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/* UART3 on PA0 (TX) / PA1 (RX), AF8, 9600 8N1 */
#define SC11CH20_UART                         UART3
#define SC11CH20_UART_RCU                     RCU_UART3
#define SC11CH20_UART_IRQ                     UART3_IRQn
#define SC11CH20_UART_BAUD                    (9600U)

#define SC11CH20_UART_GPIO_RCU                RCU_GPIOA
#define SC11CH20_UART_PORT                    GPIOA
#define SC11CH20_UART_TX_PIN                  GPIO_PIN_0
#define SC11CH20_UART_RX_PIN                  GPIO_PIN_1
#define SC11CH20_UART_AF                      GPIO_AF_8

uint32_t Sc11ch20Puts(uint8_t *str)
{
    return Sc11ch20Puta(str, strlen(str));
}

uint32_t Sc11ch20Puta(uint8_t *buffer,uint32_t size)
{
    uint32_t send_cnt = size;

    while (size--) {
        usart_data_transmit(SC11CH20_UART, (uint16_t)*buffer++);
        while(RESET == usart_flag_get(SC11CH20_UART, USART_FLAG_TBE));
    }

    return send_cnt;
}

uint8_t SC11CH20_rx_buf[SC11CH20_QUEUE_MAX_NODE_SIZE];/* 接收缓冲区 */
uint16_t SC11CH20_rx_index = 0;/* 接收缓冲区索引 */
uint8_t SC11CH20_rx_temp = 0;/* 接收缓冲区临时变量 */

void Sc11ch20ReceiveHandler(void)
{
    if(usart_flag_get(SC11CH20_UART, USART_FLAG_RBNE) != RESET)    //判断是否接收中断标志位置位
    {      
        usart_flag_clear(SC11CH20_UART, USART_FLAG_RBNE);
        SC11CH20_rx_temp = usart_data_receive(SC11CH20_UART);
        if(SC11CH20_rx_index < SC11CH20_QUEUE_MAX_NODE_SIZE){
            SC11CH20_rx_buf[SC11CH20_rx_index++] = SC11CH20_rx_temp;    //将接收到的数据存入buf    
        }
    }
    else if(usart_flag_get(SC11CH20_UART, USART_FLAG_IDLE) != RESET)
    {
        // 清空空闲中断标志位
        usart_data_receive(SC11CH20_UART);
        usart_flag_get(SC11CH20_UART, USART_FLAG_IDLE);
        UINT32 ret = LOS_OK;
        // ret = Sc11ch20QueuePut(SC11CH20_rx_buf, SC11CH20_rx_index, false);
        // 清空接收缓冲区
        SC11CH20_rx_index = 0;
        if(ret != LOS_OK)
        {
            printf("Sc11ch20QueuePut fail! 0x%x\n", ret);
        }
    }
}

void Sc11ch20Init(void)
{
    /* enable GPIOA and UART3 clocks */
    rcu_periph_clock_enable(SC11CH20_UART_GPIO_RCU);
    rcu_periph_clock_enable(SC11CH20_UART_RCU);

    /* PA0 / PA1 -> AF8 (UART3_TX / UART3_RX) */
    gpio_af_set(SC11CH20_UART_PORT, SC11CH20_UART_AF, SC11CH20_UART_TX_PIN | SC11CH20_UART_RX_PIN);
    gpio_mode_set(SC11CH20_UART_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, SC11CH20_UART_TX_PIN | SC11CH20_UART_RX_PIN);
    gpio_output_options_set(SC11CH20_UART_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, SC11CH20_UART_TX_PIN | SC11CH20_UART_RX_PIN);

    /* UART3: 9600 8N1, default word length / stop bit */
    usart_deinit(SC11CH20_UART);
    usart_baudrate_set(SC11CH20_UART, SC11CH20_UART_BAUD);
    usart_receive_config(SC11CH20_UART, USART_RECEIVE_ENABLE);
    usart_transmit_config(SC11CH20_UART, USART_TRANSMIT_ENABLE);
    usart_enable(SC11CH20_UART);

}

void Sc11ch20RxIrqRegister(void)
{
    /* NVIC + UART3 RBNE interrupt, then hook the LiteOS-M HWI */
    nvic_irq_enable(SC11CH20_UART_IRQ, 0, 0);
    usart_interrupt_enable(SC11CH20_UART, USART_INT_RBNE);
    usart_interrupt_enable(SC11CH20_UART, USART_INT_IDLE);
    (void)LOS_HwiCreate(SC11CH20_UART_IRQ, 0, 0, (HWI_PROC_FUNC)Sc11ch20ReceiveHandler, 0);
}

uint32_t g_sc11ch20QueueID = 0;
uint32_t Sc11ch20QueueInit(void)
{
    uint32_t ret = 0;
    ret = LOS_QueueCreate("Sc11ch20_Queue", SC11CH20_QUEUE_MAX_LEN, &g_sc11ch20QueueID, 0, SC11CH20_QUEUE_MAX_NODE_SIZE);
    if (ret != LOS_OK) {
        printf("[Sc11ch20QueueInit] Failed to create queue! 0x%x\n", ret);
    }
    return ret;
}

uint32_t Sc11ch20QueuePut(uint8_t *bufferAddr, uint32_t bufferSize,bool sync)
{
    return LOS_QueueWriteCopy(g_sc11ch20QueueID,bufferAddr,bufferSize,sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}

uint32_t Sc11ch20QueueGet(uint8_t *bufferAddr,uint32_t *bufferSize,bool sync){
    return LOS_QueueReadCopy(g_sc11ch20QueueID, bufferAddr, bufferSize, sync?LOS_WAIT_FOREVER : LOS_NO_WAIT);
}

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */
