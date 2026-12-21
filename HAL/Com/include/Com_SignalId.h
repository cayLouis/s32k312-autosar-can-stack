/*
 * Com_SignalId.h
 *
 *  Created on: 2026年11月30日
 *      Author: 罗灿
 */

#ifndef COM_INCLUDE_COM_SIGNALID_H_
#define COM_INCLUDE_COM_SIGNALID_H_

typedef enum {
	SIG_TX_Frequency_Point_1 = 0u, // 频点信号一
	SIG_TX_Frequency_Point_2, // 频点信号二
	SIG_TX_Frequency_Point_3, // 频点信号三
	SIG_TX_Frequency_Point_4, // 频点信号四
	SIG_TX_Frequency_Point_5, // 频点信号五
	SIG_TX_Frequency_Point_6, // 频点信号六
	SIG_TX_Frequency_Point_7, // 频点信号七
	SIG_TX_Frequency_Point_8, // 频点信号八
	SIG_TX_Frequency_Point_9, // 频点信号九
	SIG_TX_Frequency_Point_10, // 频点信号十
	SIG_TX_Frequency_Point_11, // 频点信号十一
	SIG_TX_Frequency_Point_12, // 频点信号十二
	SIG_TX_Frequency_Point_13, // 频点信号十三
	SIG_TX_Frequency_Point_14, // 频点信号十四
	SIG_TX_Frequency_Point_15, // 频点信号十五
	SIG_TX_Frequency_Point_16, // 频点信号十六
	COM_TX_SIGNAL_COUNT // 信号总数量
} Com_TxSignalIdType;

typedef enum {
	SIG_RX_Frequency_Point_1 = 0u, // 频点信号一
	SIG_RX_Frequency_Point_2, // 频点信号二
	SIG_RX_Frequency_Point_3, // 频点信号三
	SIG_RX_Frequency_Point_4, // 频点信号四
	SIG_RX_Frequency_Point_5, // 频点信号五
	SIG_RX_Frequency_Point_6, // 频点信号六
	SIG_RX_Frequency_Point_7, // 频点信号七
	SIG_RX_Frequency_Point_8, // 频点信号八
	SIG_RX_Frequency_Point_9, // 频点信号九
	SIG_RX_Frequency_Point_10, // 频点信号十
	SIG_RX_Frequency_Point_11, // 频点信号十一
	SIG_RX_Frequency_Point_12, // 频点信号十二
	SIG_RX_Frequency_Point_13, // 频点信号十三
	SIG_RX_Frequency_Point_14, // 频点信号十四
	SIG_RX_Frequency_Point_15, // 频点信号十五
	SIG_RX_Frequency_Point_16, // 频点信号十六
	COM_RX_SIGNAL_COUNT // 信号总数量
} Com_RxSignalIdType;

#endif /* COM_INCLUDE_COM_SIGNALID_H_ */
