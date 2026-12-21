/*
 * Com_Cfg.c
 *
 *  Created on: 2026年11月30日
 *      Author: 罗灿
 */
#include "Com_Priv.h"

// 信号定义表，必须与信号ID类型枚举值定义顺序严格保持一致
const Com_SignalConfigType Com_TxSigCfg[] = {
	{
		.SignalId = SIG_TX_Frequency_Point_1,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u

	},
	{
		.SignalId = SIG_TX_Frequency_Point_2,
		.StartBit = 4u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_3,
		.StartBit = 8u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_4,
		.StartBit = 12u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_5,
		.StartBit = 16u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_6,
		.StartBit = 20u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_7,
		.StartBit = 24u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_8,
		.StartBit = 28u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_9,
		.StartBit = 32u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_10,
		.StartBit = 36u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_11,
		.StartBit = 40u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_12,
		.StartBit = 44u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_13,
		.StartBit = 48u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_14,
		.StartBit = 52u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_15,
		.StartBit = 56u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
	{
		.SignalId = SIG_TX_Frequency_Point_16,
		.StartBit = 60u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 0u
	},
};


const Com_SignalConfigType Com_RxSigCfg[] = {
	{
		.SignalId = SIG_RX_Frequency_Point_1,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_2,
		.StartBit = 4u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_3,
		.StartBit = 8u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_4,
		.StartBit = 12u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_5,
		.StartBit = 16u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_6,
		.StartBit = 20u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_7,
		.StartBit = 24u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_8,
		.StartBit = 28u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_9,
		.StartBit = 32u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_10,
		.StartBit = 36u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_11,
		.StartBit = 40u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = SIG_RX_Frequency_Point_12,
		.StartBit = 44u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_13,
		.StartBit = 48u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_14,
		.StartBit = 52u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_15,
		.StartBit = 56u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
	{
		.SignalId = SIG_RX_Frequency_Point_16,
		.StartBit = 60u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
		.PduId = 1u
	},
};


const Com_TxPduCfgType Com_TxPduCfg[] = {
	{
		.PduId = 0U,
		.Length = 8U,
		.PeriodMs = 200u,
		.SigStart = 0U,
		.SigCount = 16U,
		.TxMode = COM_TX_PERIODIC
	},
};

const Com_RxPduCfgType Com_RxPduCfg[] = {
	{
		.PduId = 1U,
		.Length = 8U,
		.TimeoutMs = 200u,
		.SigStart = 0U,
		.SigCount = 16U,
	}
};

const uint8_t Com_RxPduCount = sizeof(Com_RxPduCfg) / sizeof(Com_RxPduCfgType);
const uint8_t Com_TxPduCount = sizeof(Com_TxPduCfg) / sizeof(Com_TxPduCfgType);

