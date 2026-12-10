/*
 * Can_MbConfig.c
 *
 *  Created on: 2026年11月20日
 *      Author: 罗灿
 */

#include "Can_Mb.h"


const Can_MbConfigType Can_MbConfigTable[] = {
		{
			.MbIndex = 0U,
			.MbType = CAN_MB_RX_INDIVIDUAL,
			.CanId = 0x2E3U,
			.IdMask = 0x7FFU,
			.dataLength = 8U,
			.IsExtended = FALSE,
			.fdEnable = FALSE
		}
};

const uint8_t MB_CONFIG_NUM =  sizeof(Can_MbConfigTable) / sizeof(Can_MbConfigType);
