/*
 * CanIf_Cfg.c
 *
 *  Created on: 2026年11月27日
 *      Author: 罗灿
 */

#include "CanIf.h"


CanIf_PduConfigType CanIf_PduConfigTable[] = {
/*  {PduId, CanId, HwChannel, DefaultDlc, Direction, RxCallback} */
	{ 0, 0x2E3U, 0, 8, CANIF_PDU_DIR_RX, Com_RxIndication},
	{ 1, 0x51U,  0, 8, CANIF_PDU_DIR_RX, Com_RxIndication},
};

const uint8_t CanIf_PduConfigNum = sizeof(CanIf_PduConfigTable) / sizeof(CanIf_PduConfigType); // 配置表大小
