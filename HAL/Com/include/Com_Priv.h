/*
 * Com_Priv.h
 *
 *  Created on: 2026年11月30日
 *      Author: 罗灿
 */

#ifndef COM_INCLUDE_COM_PRIV_H_
#define COM_INCLUDE_COM_PRIV_H_

#include "Com.h"
#include "CanIf.h"

#define COM_PDU_MAX_COUNT 32u

// 信号类型枚举定义
typedef enum {
	COM_SIG_TYPE_UINT8 = 0U,
	COM_SIG_TYPE_UINT16,
	COM_SIG_TYPE_UINT32,
	COM_SIG_TYPE_INT8,
	COM_SIG_TYPE_INT16,
	COM_SIG_TYPE_INT32,
} Com_SignalType;

// 字节序枚举定义
typedef enum {
	COM_BYTE_ORDER_INTEL = 0U, // 小端
	COM_BYTE_ORDER_MOTORALA // 大端
} Com_ByteOrderType;

// PDU方向枚举值定义
typedef enum {
	COM_PDU_DIR_RX = 0u,
	COM_PDU_DIR_TX
} Com_PduDirectionType;

// 信号配置结构体
typedef struct {
	uint16_t SignalId; // 信号唯一标识ID
	uint8_t StartBit; // 在PDU中的起始位
	uint8_t BitLength; // 信号位长度
	Com_ByteOrderType ByteOrder; // 字节序
	Com_SignalType signalType; // 信号类型
	float Factor; // 缩放因子
	float Offset; // 偏移量
} Com_SignalConfigType;

// PDU-信号映射结构体
typedef struct {
	uint16_t PduId; // 逻辑PDU ID (与CanIf层对应)
	Com_PduDirectionType Direction; // PDU方向
	const Com_SignalConfigType* SignalList;
	uint8_t SignalCount; // 信号数量
	uint16_t TxPeriodMs; // 发送周期，仅发送PDU有效，接收设为0
	uint16_t RxTimeoutMs; // 接收超时，仅接收PDU有效，发送设为0
} Com_PduSignalMapType;

extern const Com_SignalConfigType Com_SignalConfigTable[];
extern const Com_PduSignalMapType Com_PduMapTable[];
extern const uint8_t Com_PduMapCount;

uint32_t Com_ExtractRawValue(const uint8_t* DataPtr, const Com_SignalConfigType* SigCfg);
void Com_UpdateSignal(const Com_SignalConfigType* sigCfg, uint32_t rawValue);

#endif /* COM_INCLUDE_COM_PRIV_H_ */
