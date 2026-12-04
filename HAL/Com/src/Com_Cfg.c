/*
 * Com_Cfg.c
 *
 *  Created on: 2026年11月30日
 *      Author: 罗灿
 */
#include "Com_Priv.h"

// 信号定义表，必须与信号ID类型枚举值定义顺序严格保持一致
const Com_SignalConfigType Com_SignalConfigTable[] = {
	{
		.SignalId = Frequency_Point_1_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_2_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_3_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_4_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_5_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_6_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_7_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_8_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_9_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_10_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_11_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_12_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_13_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_14_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_15_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
	{
		.SignalId = Frequency_Point_16_S,
		.StartBit = 0u,
		.BitLength = 4u,
		.ByteOrder = COM_BYTE_ORDER_INTEL,
		.signalType = COM_SIG_TYPE_UINT8,
		.Factor = 1.0f,
		.Offset = 0.0f,
	},
};

const Com_PduSignalMapType Com_PduMapTable[] = {
	{
		.PduId = 0U,
		.Direction = COM_PDU_DIR_RX,
		.SignalList = Com_SignalConfigTable,
		.SignalCount = 16U,
		.TxPeriodMs = 0,
		.RxTimeoutMs = 200u
	},
	{
			.PduId = 0U,
			.Direction = COM_PDU_DIR_TX,
			.SignalList = Com_SignalConfigTable,
			.SignalCount = 16U,
			.TxPeriodMs = 200u,
			.RxTimeoutMs = 0
	}
};

const uint8_t Com_PduMapCount = sizeof(Com_PduMapTable) / sizeof(Com_PduSignalMapType);



