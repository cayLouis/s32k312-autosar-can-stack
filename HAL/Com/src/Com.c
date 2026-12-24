/*
 * Com.c
 *
 *  Created on: 2026年11月30日
 *      Author: 罗灿
 */
#include "Com_Priv.h"

// 信号缓冲区
static uint32_t s_TxSigRaw[COM_TX_SIGNAL_COUNT];
static uint32_t s_RxSigRaw[COM_RX_SIGNAL_COUNT];

static Com_TxPduBufType s_TxPduBuf[Com_TxPduCount];
static Com_RxPduBufType s_RxPduBuf[Com_RxPduCount];


// static void Com_UpdateSignalCache(uint16_t signalId, Com_SignalType signalType, float phy);
static void Com_PackRawValue(uint8_t* DataPtr, const Com_SignalConfigType* sigCfg, uint32_t rawValue);
static void Com_UpdatePduBuf(Com_TxPduCfgType* pduCfg, Com_TxPduBufType* pduBuf);
// static uint32_t Com_GetRawValueFromCache(const Com_SignalConfigType* sigCfg); // 从缓冲区获取信号值

void Com_Init(void){
	// 初始化计数器
	for (uint8_t i = 0; i < Com_TxPduCount; i++)
	{
		s_TxPduBuf[i].PeriodMs = Com_TxPduCfg[i].PeriodMs;
		s_TxPduBuf[i].TxTimerMs = 0;
		s_TxPduBuf[i].Length = Com_TxPduCfg[i].Length;
	}

	for (uint8_t i = 0; i < Com_RxPduCount; i++)
	{
		s_RxPduBuf[i].TimeoutMs = Com_RxPduCfg[i].TimeoutMs;
		s_RxPduBuf[i].RxTimerMs = 0;
	}
}

// COM层主函数，主要负责周期发送以及接收超时检测
void Com_MainFunction(void) {
	const Com_SignalConfigType* signalList;
	// 1.遍历发送PDU配置表，并判断发送是否超时
	for (uint8_t i = 0; i < Com_TxPduCount; i++) {
		Com_TxPduBufType* pduBuf = &s_TxPduBuf[i];
		const Com_TxPduCfgType* pduCfg =  &Com_TxPduCfg[i];
		boolean needTx = FALSE;
		if (pduCfg->TxMode == COM_TX_PERIODIC && pduBuf->PeriodMs > 0) { // 周期报文处理
			if (pduBuf->TxTimerMs >= pduBuf->PeriodMs) { // 周期报文处理
			// 如果已到PDU发送时间，更新计数
				pduBuf->TxTimerMs = 0;
				needTx = TRUE;
			}
			pduBuf->TxTimerMs++;
		} else if (pduCfg->TxMode == COM_TX_EVENT) { // 事件报文处理
			if (pduBuf->TxPending) {
				pduBuf->TxPending = FALSE;
				needTx = TRUE;
			}
		}

		if (needTx) // 如果需要发送
		{
			Com_UpdatePduBuf(pduCfg, pduBuf);
			if (CanIf_Transmit(pduCfg->PduId, pduBuf->Sdu, pduBuf->Length) != E_OK)
			{
				if (pduCfg->TxMode == COM_TX_EVENT) { pduBuf->TxPending = TRUE; } // TODO 发送失败处理
			}
		}
	}

	// 2.遍历接收PDU配置表
	for (uint8_t i = 0; i < Com_RxPduCount; i++)
	{
		Com_RxPduBufType* pduBuf = &s_RxPduBuf[i];
		if (!pduBuf->RxPending) continue;
		pduBuf->RxPending = FALSE; // 清除挂起标志
		if (Com_TxPduCfg[i].Notification == NULL) continue;
		Com_TxPduCfg[i].Notification(Com_TxPduCfg[i].PduId);
	}
}

// 事件报文
Std_ReturnType Com_TriggerTransmit(uint16_t PduId) {
	(void)PduId;
	// TODO
	return E_OK;
}

void Com_RxIndication(uint16_t PduId, const PduInfoType* pduInfo) {
	const Com_RxPduCfgType* pduCfg = NULL;
	uint8_t pduIndex = 0U;

	// 根据PDU ID查询信号列表
	for (uint8_t i = 0U; i < Com_RxPduCount; i++)
	{
		// 判断ID以及PDU方向是否满足条件
		if ( Com_RxPduCfg[i].PduId == PduId) {
			pduCfg = &Com_RxPduCfg[i];
			pduIndex = i;
			break;
		}
	}

	if (pduCfg == NULL) return;
	// 遍历信号列表，获取原始信号
	for (uint8_t i = pduCfg->SigStart; i < pduCfg->SigStart + pduCfg-> SigCount; i++)
	{
		const Com_SignalConfigType* signalCfg = &Com_RxSigCfg[i];
		s_RxSigRaw[i] = Com_ExtractRawValue(pduInfo->DataPtr, signalCfg); // 获取原始信号并放入缓冲区
		// TODO 事件型报文需要通知
	}
	// 判断是否为事件型报文，如果是，挂起通知标志
	// todo: 通知分为及时通知 和 延后通知
	if (pduCfg->Notification != NULL)
	{
		s_RxPduBuf[pduIndex].RxPending = TRUE;
	}
	
}

static void Com_UpdatePduBuf(Com_TxPduCfgType* pduCfg, Com_TxPduBufType* pduBuf)
{
	memset(pduBuf->Sdu, 0, pduCfg->Length);
	for (uint8_t j = pduCfg.SigStart; j < pduCfg->SigStart + pduCfg-> SigCount; j++)
	{
		// 获取信号配置
		Com_SignalConfigType sigCfg = Com_TxSigCfg[j];
		// 把信号打包到PDU缓冲区
		Com_PackRawValue(pduBuf->Sdu, &sigCfg, s_TxSigRaw[j]);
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
			uint8_t absBit = StartBit+i;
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

// static uint32_t Com_GetRawValueFromCache(const Com_SignalConfigType* sigCfg){
// 	float phyFloat = 0.0f;
// 	int32_t phySigned = 0;

// 	uint32_t maxRaw;
// 	uint32_t rawValue;

// 	switch (sigCfg->signalType)
// 	{
// 		case COM_SIG_TYPE_UINT8:
// 			phyFloat = (float) s_SigCacheUint8[sigCfg->SignalId];
// 			break;
// 		case COM_SIG_TYPE_UINT16:
// 			phyFloat = (float) s_SigCacheUint16[sigCfg->SignalId];
// 			break;
// 		case COM_SIG_TYPE_UINT32:
// 			phyFloat = (float) s_SigCacheUint32[sigCfg->SignalId];
// 			break;
// 		case COM_SIG_TYPE_INT8:
// 			phySigned = s_SigCacheInt8[sigCfg->SignalId];
// 			phyFloat = (float)phySigned;
// 			break;
// 		case COM_SIG_TYPE_INT16:
// 			phySigned = s_SigCacheInt16[sigCfg->SignalId];
// 			phyFloat = (float)phySigned;
// 			break;
// 		case COM_SIG_TYPE_INT32:
// 			phySigned = s_SigCacheInt32[sigCfg->SignalId];
// 			phyFloat = (float)phySigned;
// 			break;
// 		default:
// 			return 0U;
// 	}

// 	// 反向运算为原始值
// 	phyFloat = (phyFloat - sigCfg->Offset) / sigCfg->Factor;
// 	// 边界保护 + 转换成无符号原始值
// 	maxRaw = (sigCfg->BitLength == 32u)? 0xFFFFFFFFU: ((1uL << sigCfg->BitLength) - 1u);

// 	if (phyFloat < 0.0f) {
// 		// 截断到位长内，并转成无符号格式（符号保留在bit中）
// 		rawValue = (uint32_t)(int32_t)phyFloat & maxRaw;
// 	} else if (phyFloat > (float)maxRaw) {
// 		rawValue = maxRaw;
// 	} else {
// 		rawValue = (uint32_t) phyFloat;
// 	}
// 	return rawValue;
// }


// static void Com_UpdateSignalCache(uint16_t signalId, Com_SignalType signalType, float phy)
// {
// 	switch (signalType)
// 	{
// 		case COM_SIG_TYPE_UINT8:
// 			s_SigCacheUint8[signalId] = (uint8_t)phy;
// 			break;
// 		case COM_SIG_TYPE_UINT16:
// 			s_SigCacheUint16[signalId] = (uint16_t)phy;
// 			break;
// 		case COM_SIG_TYPE_UINT32:
// 			s_SigCacheUint32[signalId] = (uint32_t)phy;
// 			break;
// 		case COM_SIG_TYPE_INT8:
// 			s_SigCacheInt8[signalId] = (int8_t) phy;
// 			break;
// 		case COM_SIG_TYPE_INT16:
// 			s_SigCacheInt16[signalId] = (int16_t) phy;
// 			break;
// 		case COM_SIG_TYPE_INT32:
// 			s_SigCacheInt32[signalId] = (int32_t) phy;
// 			break;
// 		default:
// 			break;
// 	}
// }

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
// Std_ReturnType Com_GetSignalUint8(uint16_t SignalId, uint8_t* ValuePtr){
// 	if (SignalId >= SIGNAL_MAX_COUNT || ValuePtr == NULL)
// 	{
// 		return E_NOT_OK;
// 	}

// 	*ValuePtr = s_SigCacheUint8[SignalId];
// 	return E_OK;
// }

// 获取类型为uint16_t的数据
// Std_ReturnType Com_GetSignalUint16(uint16_t SignalId, uint16_t* ValuePtr){
// 	if (SignalId >= SIGNAL_MAX_COUNT || ValuePtr == NULL)
// 	{
// 		return E_NOT_OK;
// 	}

// 	*ValuePtr = s_SigCacheUint16[SignalId];
// 	return E_OK;
// }

// 获取类型为uint32_t的数据
// Std_ReturnType Com_GetSignalUint32(uint16_t SignalId, uint32_t* ValuePtr){
// 	if (SignalId >= SIGNAL_MAX_COUNT || ValuePtr == NULL)
// 		{
// 			return E_NOT_OK;
// 		}

// 	*ValuePtr = s_SigCacheUint32[SignalId];
// 	return E_OK;
// }

Std_ReturnType Com_SendSignal(Com_TxSignalIdType SignalId, const uint32_t* DataPtr, boolean TxFlag) 
{
	// 参数校验
	if (SignalId >= COM_TX_SIGNAL_COUNT)
	{
		return E_NOT_OK;
	}

	if (DataPtr == NULL)
	{
		return E_NOT_OK;
	}

	const Com_SignalConfigType* sigCfg = &Com_TxSigCfg[SignalId];

	COM_ENTER_CRITICAL();
	if (s_TxSigRaw[SignalId] != *DataPtr)
	{
		s_TxSigRaw[SignalId] = *DataPtr;
		if (Com_TxPduCfg[sigCfg->PduId].TxMode == COM_TX_EVENT && TxFlag) // 如果是非周期报文
		{
			s_TxPduBuf[sigCfg->PduId].TxPending = TRUE;
		}
	}
	COM_EXIT_CRITICAL();
	
	return E_OK;
}

Std_ReturnType Com_ReceiveSignal(Com_RxSignalIdType SignalId, uint32_t *SignalDataPtr)
{
	if (SignalId >= COM_RX_SIGNAL_COUNT || SignalDataPtr == nullptr)
	{
		return E_NOT_OK;
	}

	*SignalDataPtr = s_RxSigRaw[SignalId];
	return E_OK;
}
