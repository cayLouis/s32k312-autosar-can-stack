/*
 * CanIf.h
 *
 *  Created on: 2026年11月25日
 *      Author: 罗灿
 */

#ifndef CANIF_INCLUDE_CANIF_H_
#define CANIF_INCLUDE_CANIF_H_
#include "ComStack_Types.h"
#include "Can.h"

typedef void (*CanIf_RxCallback)(uint16_t PduId, const PduInfoType* pduInfo);

typedef enum {
	CANIF_PDU_DIR_RX = 0u, // 仅接收
	CANIF_PDU_DIR_TX, // 仅发送
	CANIF_PDU_DIR_BOTH, // 双向
} CanIf_PduDirectionType;

typedef struct {
	uint16_t PduId; // 逻辑序号：PDU ID
	uint32_t CanId; // Can ID
	uint8_t HwChannel; // 物理通道
	uint8_t DefaultDlc; // 默认数据长度
	CanIf_PduDirectionType Direction;// PDU方向
	CanIf_RxCallback RxCallback; // 回调函数指针
} CanIf_PduConfigType;

extern CanIf_PduConfigType CanIf_PduConfigTable[];
extern const uint8_t CanIf_PduConfigNum;


void CanIf_Init(void);
void CanIf_RxIndication(uint8_t HwChannel, const PduInfoType* pduInfo);
void CanIf_RegisterRxCallback(uint16_t PduId, CanIf_RxCallback callback); // 回调注册
Std_ReturnType CanIf_Transmit(uint16_t PduId, const uint8_t* DataPtr, uint8_t Dlc); //  COM层调用发送

// 上层模块回调声明
extern void Com_RxIndication(uint16_t PduId, const PduInfoType* pduInfo);


#endif /* CANIF_INCLUDE_CANIF_H_ */
