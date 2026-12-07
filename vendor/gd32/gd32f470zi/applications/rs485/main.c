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
static uint8_t g_modbusSlaveAddr = 1;

/*
 * Modbus RTU CRC16 查找表, 多项式 0xA001(反射), 初值 0xFFFF。
 * 表项为"单字节在 crc=0 时的 16 位 CRC", 每字节只需一次查表代替 8 次移位。
 */
static const uint16_t g_modbusCrcTable[256] = {
    0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241,
    0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440,
    0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40,
    0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841,
    0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40,
    0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41,
    0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641,
    0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040,
    0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240,
    0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441,
    0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41,
    0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840,
    0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41,
    0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
    0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640,
    0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041,
    0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240,
    0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
    0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41,
    0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840,
    0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
    0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40,
    0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640,
    0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041,
    0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241,
    0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440,
    0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40,
    0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
    0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40,
    0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41,
    0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641,
    0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040,
};

/* Modbus RTU CRC16, 多项式 0xA001, 初值 0xFFFF */
static uint16_t ModbusCrc16(const uint8_t *data, uint32_t len)
{
    uint16_t crc = 0xFFFF;
    uint32_t i;

    for (i = 0; i < len; i++) {
        crc = (uint16_t)((crc >> 8) ^ g_modbusCrcTable[(crc ^ data[i]) & 0xFF]);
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
    if (req[0] != g_modbusSlaveAddr) {
        return 0;
    }

    if (req[1] == MODBUS_FC_READ_HOLDINGS) {
        startAddr = (uint16_t)(((uint16_t)req[2] << 8) | req[3]);
        quantity = (uint16_t)(((uint16_t)req[4] << 8) | req[5]);

        if (quantity == 0 || quantity > MODBUS_HOLDING_REG_NUM ||
            (uint32_t)startAddr + quantity > MODBUS_HOLDING_REG_NUM) {
            /* 异常应答: 非法数据地址 */
            resp[0] = g_modbusSlaveAddr;
            resp[1] = MODBUS_FC_READ_HOLDINGS | MODBUS_FC_EXCEPTION;
            resp[2] = MODBUS_EX_ILLEGAL_ADDRESS;
            respLen = 3;
        } else {
            resp[0] = g_modbusSlaveAddr;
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
        resp[0] = g_modbusSlaveAddr;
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

#ifdef DRIVERS_USE_SWITCH
    SwitchInit();
#endif
    g_modbusSlaveAddr = SwitchGet();
    printf("device address: 0x%x\n", g_modbusSlaveAddr);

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
