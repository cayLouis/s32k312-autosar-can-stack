/*
 * CanIf.c
 *
 *  Created on: 2026年11月25日
 *      Author: 罗灿
 */


#include "CanIf.h"


void CanIf_Init(void){

}

void CanIf_RxIndication(uint8_t HwChannel, const PduInfoType* pduInfo) {
	// 遍历配置表
	for (uint16_t i = 0; i < CanIf_PduConfigNum; i++)
	{
		const CanIf_PduConfigType* cfg = &CanIf_PduConfigTable[i];
		// 参数校验
		if ((cfg->Direction == CANIF_PDU_DIR_TX) || (cfg->HwChannel != HwChannel) || (cfg->CanId != pduInfo->CanId))
		{
			continue;
		}

		// 回调
		if (cfg->RxCallback != NULL) {
			cfg->RxCallback(cfg->PduId, pduInfo->DataPtr, pduInfo->Dlc);
		}
	}
}


void CanIf_RegisterRxCallback(uint16_t PduId, CanIf_RxCallback callback) {
	// 根据PDU ID匹配配置表注册回调函数
	for (uint16_t i = 0; i < CanIf_PduConfigNum; i++)
	{
		if (PduId == CanIf_PduConfigTable[i].PduId){
			CanIf_PduConfigTable[i].RxCallback = callback;
		}
	}
}


Std_ReturnType CanIf_Transmit(uint16_t PduId, const uint8_t* DataPtr, uint8_t Dlc) {
	const CanIf_PduConfigType* cfg = NULL;
	PduInfoType pduInfo;

	// 查询配置表
	for (uint8_t i = 0; i < CanIf_PduConfigNum; i++)
	{
		if (CanIf_PduConfigTable[i].PduId == PduId)
		{
			cfg = &CanIf_PduConfigTable[i];
		}
	}

	if (cfg == NULL) return E_NOT_OK;

	if (cfg->Direction == CANIF_PDU_DIR_RX) return E_NOT_OK;

	// 封装成PduInfoType类型放入Can的发送缓冲区里面
	pduInfo.CanId = cfg->CanId;
	pduInfo.Dlc = Dlc;
	pduInfo.DataPtr = DataPtr;

	return Can_Write(cfg->HwChannel, &pduInfo);

}
