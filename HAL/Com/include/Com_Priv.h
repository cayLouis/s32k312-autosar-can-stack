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
#include <string.h>

#define COM_PDU_MAX_COUNT    32u
#define COM_TX_PDU_MAX_LEN   8u    /* = max(Com_TxPduCfg[].Length) */
#define COM_RX_PDU_MAX_LEN   8u    /* = max(Com_RxPduCfg[].Length) */
#define Com_TxPduCount 1u
#define Com_RxPduCount 1u

typedef void (*Com_RxNotification)(uint16_t PduId);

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

typedef enum {
	COM_TX_PERIODIC = 0U, // 周期型
	COM_TX_EVENT, // 事件型
	COM_TX_MIXED // 混合型
} Com_PduTxMode;


// 信号配置结构体
typedef struct {
	uint16_t SignalId; // 信号唯一标识ID
	uint8_t StartBit; // 在PDU中的起始位
	uint8_t BitLength; // 信号位长度
	Com_ByteOrderType ByteOrder; // 字节序
	Com_SignalType signalType; // 信号类型
	float Factor; // 缩放因子
	float Offset; // 偏移量
	uint16_t PduId; // PduId，用户反查PDU配置
} Com_SignalConfigType;

// 发送PDU配置结构体
typedef struct {
	uint16_t PduId; // 逻辑PDU ID (与CanIf层对应)
	uint8_t Length;
	uint16_t PeriodMs; // 0 代表纯事件型
	uint8_t SigStart;
	uint8_t SigCount;
	Com_PduTxMode TxMode; // 发送模式 
} Com_TxPduCfgType;

// 接收PDU配置结构体
typedef struct {
	uint16_t PduId; // 逻辑PDU ID (与CanIf层对应)
	uint8_t Length;
	uint16_t TimeoutMs; // 超时
	uint8_t SigStart;
	uint8_t SigCount;
	Com_RxNotification Notification; // 通知回调
} Com_RxPduCfgType;

// 发送I-PDU缓冲结构体
typedef struct {
	uint8_t Sdu[COM_TX_PDU_MAX_LEN];
	uint8_t Length; // 实际长度
	uint16_t PeriodMs; 
	uint32_t TxTimerMs;
	boolean TxPending;
} Com_TxPduBufType;

// 接收I-PDU缓冲结构体
typedef struct {
	uint8_t Sdu[COM_RX_PDU_MAX_LEN];
	uint8_t Length; // 实际长度
	uint16_t TimeoutMs; // 剩余超时
	uint32_t RxTimerMs;
	boolean RxPending;
} Com_RxPduBufType;


extern const Com_SignalConfigType Com_TxSigCfg[]; // 发送信号定义
extern const Com_TxPduCfgType Com_TxPduCfg[]; // 发送PDU定义

extern const Com_SignalConfigType Com_RxSigCfg[];
extern const Com_RxPduCfgType Com_RxPduCfg[];


uint32_t Com_ExtractRawValue(const uint8_t* DataPtr, const Com_SignalConfigType* SigCfg);
void Com_UpdateSignal(const Com_SignalConfigType* sigCfg, uint32_t rawValue);

#endif /* COM_INCLUDE_COM_PRIV_H_ */
