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

#include <stdio.h>
#include "ohos_init.h"
#include "los_task.h"
#include "rs485.h"

#define RS485_TASK_PRIO       11
#define RS485_TASK_STACK_SIZE LOSCFG_BASE_CORE_TSK_DEFAULT_STACK_SIZE

/* Modbus RTU 协议参数 */
#define MODBUS_SLAVE_ADDR           0x01U /* 本机从站地址 */
#define MODBUS_FC_READ_HOLDINGS     0x03U /* 读保持寄存器 */
#define MODBUS_FC_EXCEPTION         0x80U /* 异常应答标志位 */
#define MODBUS_EX_ILLEGAL_FUNCTION  0x01U /* 非法功能码 */
#define MODBUS_EX_ILLEGAL_ADDRESS   0x02U /* 非法数据地址 */
#define MODBUS_REQ_MIN_LEN          8U    /* FC03 请求最短长度: addr+fc+regH+regL+qtyH+qtyL+crcL+crcH */
#define MODBUS_HOLDING_REG_NUM      16U   /* 保持寄存器数量 */
#define MODBUS_RESP_MAX_LEN         (3U + MODBUS_HOLDING_REG_NUM * 2U + 2U)

/*
 * 该板卡的 printf 与 RS485 共用 USART0, 调试打印会破坏 Modbus 报文,
 * 默认关闭, 需要时在编译选项中定义 MODBUS_DEBUG。
 */
#ifdef MODBUS_DEBUG
#define MODBUS_DEBUG_PRINTF(fmt, ...) printf(fmt, ##__VA_ARGS__)
#else
#define MODBUS_DEBUG_PRINTF(fmt, ...)
#endif

static uint8_t bufferAddr[RS485_QUEUE_MAX_NODE_SIZE];  /* 接收缓冲区 */
static uint32_t bufferSize = 0;            /* 接收缓冲区大小 */

/* 保持寄存器, 对外提供只读示例数据 */
static uint16_t g_holdingRegs[MODBUS_HOLDING_REG_NUM] = {
    0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008,
    0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x000E, 0x000F, 0x0010,
};

/* 本机从站地址 */
static uint8_t modbusSlaveAddr = 1;

/* Modbus RTU CRC16, 多项式 0xA001, 初值 0xFFFF */
static uint16_t ModbusCrc16(const uint8_t *data, uint32_t len)
{
    uint16_t crc = 0xFFFF;
    uint32_t i;
    uint32_t bit;

    for (i = 0; i < len; i++) {
        crc ^= data[i];
        for (bit = 0; bit < 8; bit++) {
            if (crc & 0x0001U) {
                crc = (uint16_t)((crc >> 1) ^ 0xA001U);
            } else {
                crc = (uint16_t)(crc >> 1);
            }
        }
    }
    return crc;
}

/*
 * 解析一帧 Modbus RTU 请求并返回应答。
 * 支持 FC03(读保持寄存器), 例如 01 03 00 00 00 0A C5 CD 表示读取
 * 从地址 0 开始的 10 个保持寄存器。
 * 返回实际发送的应答长度, 0 表示不回复(地址不匹配/帧长不足/CRC 错误)。
 */
static uint32_t ModbusProcess(uint8_t *req, uint32_t reqLen)
{
    uint8_t resp[MODBUS_RESP_MAX_LEN];
    uint32_t respLen = 0;
    uint16_t startAddr = 0;
    uint16_t quantity = 0;
    uint16_t crc = 0;
    uint32_t i = 0;

    if (reqLen < MODBUS_REQ_MIN_LEN) {
        MODBUS_DEBUG_PRINTF("[Modbus] frame too short: %u\n", reqLen);
        return 0;
    }

    /* CRC 校验, Modbus RTU 为低字节在前 */
    crc = ModbusCrc16(req, reqLen - 2);
    if (crc != (uint16_t)(req[reqLen - 2] | ((uint16_t)req[reqLen - 1] << 8))) {
        MODBUS_DEBUG_PRINTF("[Modbus] CRC error!\n");
        return 0;
    }

    /* 非本机地址的帧直接忽略 */
    if (req[0] != modbusSlaveAddr) {
        return 0;
    }

    if (req[1] == MODBUS_FC_READ_HOLDINGS) {
        startAddr = (uint16_t)(((uint16_t)req[2] << 8) | req[3]);
        quantity = (uint16_t)(((uint16_t)req[4] << 8) | req[5]);

        if (quantity == 0 || quantity > MODBUS_HOLDING_REG_NUM ||
            (uint32_t)startAddr + quantity > MODBUS_HOLDING_REG_NUM) {
            /* 异常应答: 非法数据地址 */
            resp[0] = modbusSlaveAddr;
            resp[1] = MODBUS_FC_READ_HOLDINGS | MODBUS_FC_EXCEPTION;
            resp[2] = MODBUS_EX_ILLEGAL_ADDRESS;
            respLen = 3;
        } else {
            resp[0] = modbusSlaveAddr;
            resp[1] = MODBUS_FC_READ_HOLDINGS;
            resp[2] = (uint8_t)(quantity * 2);
            for (i = 0; i < quantity; i++) {
                resp[3 + i * 2] = (uint8_t)(g_holdingRegs[startAddr + i] >> 8);
                resp[3 + i * 2 + 1] = (uint8_t)(g_holdingRegs[startAddr + i] & 0xFF);
            }
            respLen = 3 + quantity * 2;
        }
    } else {
        /* 异常应答: 非法功能码 */
        resp[0] = modbusSlaveAddr;
        resp[1] = (uint8_t)(req[1] | MODBUS_FC_EXCEPTION);
        resp[2] = MODBUS_EX_ILLEGAL_FUNCTION;
        respLen = 3;
    }

    /* 追加 CRC, 低字节在前 */
    crc = ModbusCrc16(resp, respLen);
    resp[respLen] = (uint8_t)(crc & 0xFF);
    resp[respLen + 1] = (uint8_t)(crc >> 8);
    respLen += 2;

    Rs485Puta(resp, respLen);
    return respLen;
}

static VOID *Rs485Task(UINT32 arg)
{
    uint32_t ret = 0;
    modbusSlaveAddr = KeyGet();
    printf("modbusSlaveAddr: %d\n", modbusSlaveAddr);

    while (1) {
        bufferSize = RS485_QUEUE_MAX_NODE_SIZE;
        ret = Rs485QueueGet(bufferAddr, &bufferSize, true);
        if (ret != LOS_OK) {
            printf("[Rs485App] Failed to get data from queue! 0x%x\n", ret);
            LOS_TaskDelay(1000);
            continue;
        }
        ModbusProcess(bufferAddr, bufferSize);
    }
    return NULL;
}

static void Rs485Entry(void)
{
    UINT32 taskId;
    TSK_INIT_PARAM_S taskParam = {0};

    taskParam.pfnTaskEntry = Rs485Task;
    taskParam.uwStackSize  = RS485_TASK_STACK_SIZE;
    taskParam.pcName       = "Rs485Task";
    taskParam.usTaskPrio   = RS485_TASK_PRIO;

    if (LOS_TaskCreate(&taskId, &taskParam) != LOS_OK) {
        printf("[Rs485App] Failed to create Rs485Task!\n");
    }
}

APP_FEATURE_INIT(Rs485Entry);
