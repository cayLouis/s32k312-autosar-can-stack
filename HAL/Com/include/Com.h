/*
 * Com.h
 *
 *  Created on: 2026年11月30日
 *      Author: 罗灿
 */

#ifndef COM_INCLUDE_COM_H_
#define COM_INCLUDE_COM_H_

#include "Com_SignalId.h"

void Com_Init(void);

void Com_MainFunction(void);

Std_ReturnType Com_RxIndication(uint16_t PduId, const PduInfoType* pduInfo);

Std_ReturnType Com_GetSignalUint8(uint16_t SignalId, uint8_t* ValuePtr);

Std_ReturnType Com_GetSignalUint16(uint16_t SignalId, uint16_t* ValuePtr);

Std_ReturnType Com_GetSignalUint32(uint16_t SignalId, uint32_t* ValuePtr);

void Com_UpdateSignal(const Com_SignalConfigType* sigCfg, uint32_t rawValue);

#endif /* COM_INCLUDE_COM_H_ */
