/*
 * Com.c
 *
 *  Created on: 2026年11月30日
 *      Author: 罗灿
 */
#include "Com_Priv.h"

// 信号缓冲区
static uint8_t s_SigCacheUint8[SIGNAL_MAX_COUNT];
static uint16_t s_SigCacheUint16[SIGNAL_MAX_COUNT];
static uint32_t s_SigCacheUint32[SIGNAL_MAX_COUNT];
static int8_t s_SigCacheInt8[SIGNAL_MAX_COUNT];
static int16_t s_SigCacheInt16[SIGNAL_MAX_COUNT];
static int32_t s_SigCacheInt32[SIGNAL_MAX_COUNT];
static float s_SigCacheFloat[SIGNAL_MAX_COUNT];

static uint16_t s_PduTimer[COM_PDU_MAX_COUNT]; // 接收/发送计时器

static void Com_UpdateSignalCache(uint16_t signalId, Com_SignalType signalType, float phy);
static void Com_PackRawValue(uint8_t* DataPtr, const Com_SignalConfigType* sigCfg, uint32_t rawValue);
static uint32_t Com_GetRawValueFromCache(const Com_SignalConfigType* sigCfg); // 从缓冲区获取信号值

void Com_Init(void){
	// 初始化计数器
	for (uint8_t i = 0; i < Com_PduMapCount; i++)
	{
		if (Com_PduMapTable[i].Direction == COM_PDU_DIR_TX) // 如果是发送的PDU
		{
			s_PduTimer[i] = Com_PduMapTable[i].RxTimeoutMs;
		} else
		{
			s_PduTimer[i] = Com_PduMapTable[i].TxPeriodMs;
		}
	}
}

// COM层主函数，主要负责周期发送
void Com_MainFunction(void) {
	const Com_SignalConfigType* signalList;
	// 1.遍历配置表，查询发送PDU，并判断发送是否超时
	for (uint8_t i = 0; i < Com_PduMapCount; i++) {
		const Com_PduSignalMapType* pduMap = &Com_PduMapTable[i];
		if (pduMap->Direction == COM_PDU_DIR_RX) continue;
		if (s_PduTimer[i] == 0) {
			// 如果已到PDU发送时间，更新计数
			s_PduTimer[i] = pduMap->TxPeriodMs;
			signalList = pduMap->SignalList;
			// 触发发送
			uint8_t txData[8] = {0}; // 假定是CAN报文
			for (uint8_t j = 0; j < pduMap->SignalCount; j++)
			{
				// 获取缓存的信号值
				uint32_t sigCache = Com_GetRawValueFromCache(&signalList[j]);
				// 把信号打包到PDU缓冲区
				Com_PackRawValue(txData, &signalList[j], sigCache);
			}
			// 调用CanIfTransmit发送报文
			CanIf_Transmit(pduMap->PduId, txData, 8); // DLC硬编码为8
		}
		s_PduTimer[i]--;
	}
}

// 事件报文
Std_ReturnType Com_TriggerTransmit(uint16_t PduId) {
	(void)PduId;
	// TODO

	return E_OK;
}

void Com_RxIndication(uint16_t PduId, const PduInfoType* pduInfo) {
	const Com_SignalConfigType* signalList;
	const Com_PduSignalMapType* pduMap = NULL;
	// 根据PDU ID查询信号列表
	for (uint8_t i = 0U; i < Com_PduMapCount; i++)
	{
		// 判断ID以及PDU方向是否满足条件
		if ( Com_PduMapTable[i].Direction == COM_PDU_DIR_RX  && Com_PduMapTable[i].PduId == PduId) {
			pduMap = &Com_PduMapTable[i];
			break;
		}
	}

	if (pduMap == NULL) return;
	// 遍历信号列表，获取原始信号
	signalList = pduMap->SignalList;
	for (uint8_t i = 0U; i < pduMap->SignalCount; i++)
	{
		const Com_SignalConfigType* signalCfg = &signalList[i];
		uint32_t rawValue = Com_ExtractRawValue(pduInfo->DataPtr, &signalList[i]); // 获取原始信号
		float phy = rawValue * signalCfg->signalType + signalCfg->Offset;
		Com_UpdateSignalCache(signalCfg->SignalId, signalCfg->signalType, phy); // 更新缓存
		// TODO 事件型报文需要通知
	}
}

uint32_t Com_ExtractRawValue(const uint8_t* DataPtr, const Com_SignalConfigType* SigCfg)
{
	uint32_t rawValue = 0U;
	uint8_t StartBit = SigCfg->StartBit; // 起始位
	uint8_t BitLength =SigCfg->BitLength; // 信号长度

	// 参数校验
	if (DataPtr == NULL || BitLength == 0U || BitLength > 32U)
	{
		return 0U;
	}

	if (SigCfg->ByteOrder == COM_BYTE_ORDER_INTEL) // 如果是小端，低位放在低字节的低位
	{
		for (uint8_t i = 0; i < BitLength; i++)
		{
			uint8_t absBit = StartBit+i;
			uint8_t byteIdx = absBit / 8U;
			uint8_t bitInByte = absBit % 8U; // 在字节内的第几位

			if ( (DataPtr[byteIdx] >> bitInByte) & 0x01u) // 取出对应位放在结果第i位
			{
				rawValue |= (1uL << i);
			}
		}
	}
	else
	{
		// 大端，高位放在低字节的高位
		for (uint8_t i = 0; i < BitLength; i++)
		{
			uint8_t absBit = StartBit+ +i;
			uint8_t byteIdx = absBit / 8U;
			uint8_t bitInByte = 7 - (absBit % 8U);

			if ( (DataPtr[byteIdx] >> bitInByte) & 0x01u)
			{
				rawValue |= (1uL << (BitLength - i - 1));
			}
		}

	}
	return rawValue;
}

static uint32_t Com_GetRawValueFromCache(const Com_SignalConfigType* sigCfg){
	float phyFloat = 0.0f;
	int32_t phySigned = 0;

	uint32_t maxRaw;
	uint32_t rawValue;

	switch (sigCfg->signalType)
	{
		case COM_SIG_TYPE_UINT8:
			phyFloat = (float) s_SigCacheUint8[sigCfg->SignalId];
			break;
		case COM_SIG_TYPE_UINT16:
			phyFloat = (float) s_SigCacheUint16[sigCfg->SignalId];
			break;
		case COM_SIG_TYPE_UINT32:
			phyFloat = (float) s_SigCacheUint32[sigCfg->SignalId];
			break;
		case COM_SIG_TYPE_INT8:
			phySigned = s_SigCacheInt8[sigCfg->SignalId];
			phyFloat = (float)phySigned;
			break;
		case COM_SIG_TYPE_INT16:
			phySigned = s_SigCacheInt16[sigCfg->SignalId];
			phyFloat = (float)phySigned;
			break;
		case COM_SIG_TYPE_INT32:
			phySigned = s_SigCacheInt32[sigCfg->SignalId];
			phyFloat = (float)phySigned;
			break;
		default:
			return 0U;
	}

	// 反向运算为原始值
	phyFloat = (phyFloat - sigCfg->Offset) / sigCfg->Factor;
	// 边界保护 + 转换成无符号原始值
	maxRaw = (sigCfg->BitLength == 32u)? 0xFFFFFFFFU: ((1uL << sigCfg->BitLength) - 1u);

	if (phyFloat < 0.0f) {
		// 截断到位长内，并转成无符号格式（符号保留在bit中）
		rawValue = (uint32_t)(int32_t)phyFloat & maxRaw;
	} else if (phyFloat > (float)maxRaw) {
		rawValue = maxRaw;
	} else {
		rawValue = (uint32_t) phyFloat;
	}
	return rawValue;
}


static void Com_UpdateSignalCache(uint16_t signalId, Com_SignalType signalType, float phy)
{
	switch (signalType)
	{
		case COM_SIG_TYPE_UINT8:
			s_SigCacheUint8[signalId] = (uint8_t)phy;
			break;
		case COM_SIG_TYPE_UINT16:
			s_SigCacheUint16[signalId] = (uint16_t)phy;
			break;
		case COM_SIG_TYPE_UINT32:
			s_SigCacheUint32[signalId] = (uint32_t)phy;
			break;
		case COM_SIG_TYPE_INT8:
			s_SigCacheInt8[signalId] = (int8_t) phy;
			break;
		case COM_SIG_TYPE_INT16:
			s_SigCacheInt16[signalId] = (int16_t) phy;
			break;
		case COM_SIG_TYPE_INT32:
			s_SigCacheInt32[signalId] = (int32_t) phy;
			break;
		default:
			break;
	}
}

static void Com_PackRawValue(uint8_t* DataPtr, const Com_SignalConfigType* sigCfg, uint32_t rawValue)
{
	uint8_t startBit = sigCfg->StartBit; //  信号起始位
	uint8_t bitLength = sigCfg->BitLength; // 信号长度

	uint32_t mask = (bitLength == 32u) ? 0xFFFFFFFFu: ((1uL << bitLength) - 1u);
	rawValue &= mask;

	if (sigCfg->ByteOrder == COM_BYTE_ORDER_INTEL)
	{
		// 需要知道当前位存在缓冲区的哪个字节哪个位
		for (uint8_t i = 0u; i < bitLength; i++)
		{
			// 获取绝对的bit位序
			uint8_t absBit = startBit + i;
			uint8_t byteIdx = absBit / 8u;
			uint8_t bitInByte = absBit % 8u;
			if ((rawValue >> i) & 0x01u)
			{
				DataPtr[byteIdx] |= (1u << bitInByte);
			} else
			{
				DataPtr[byteIdx] &= ~(1u << bitInByte);
			}
		}
	} else
	{
		for (uint8_t i = 0u; i < bitLength; i++)
		{
			uint8_t absBit = startBit + i;
			uint8_t byteIdx = absBit / 8u;
			uint8_t bitInByte = 7 - absBit % 8u;
			if ((rawValue>>(bitLength - 1u -i)) & 0x01u)
			{
				DataPtr[byteIdx] |= (1u << bitInByte);
			} else
			{
				DataPtr[byteIdx] &= ~(1u << bitInByte);
			}
		}

	}
}

// 获取类型为uint8_t的数据
Std_ReturnType Com_GetSignalUint8(uint16_t SignalId, uint8_t* ValuePtr){
	if (SignalId >= SIGNAL_MAX_COUNT || ValuePtr == NULL)
	{
		return E_NOT_OK;
	}

	*ValuePtr = s_SigCacheUint8[SignalId];
	return E_OK;
}

// 获取类型为uint16_t的数据
Std_ReturnType Com_GetSignalUint16(uint16_t SignalId, uint16_t* ValuePtr){
	if (SignalId >= SIGNAL_MAX_COUNT || ValuePtr == NULL)
	{
		return E_NOT_OK;
	}

	*ValuePtr = s_SigCacheUint16[SignalId];
	return E_OK;
}

// 获取类型为uint32_t的数据
Std_ReturnType Com_GetSignalUint32(uint16_t SignalId, uint32_t* ValuePtr){
	if (SignalId >= SIGNAL_MAX_COUNT || ValuePtr == NULL)
		{
			return E_NOT_OK;
		}

	*ValuePtr = s_SigCacheUint32[SignalId];
	return E_OK;
}
