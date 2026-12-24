/*
 * Light.c
 *
 *  Created on: 2026年11月27日
 *      Author: 罗灿
 */

#include "Light.h"

void LightMusicRhythm(void){

    uint32_t freqIntensity[16] = {0};

    Com_ReceiveSignal(SIG_RX_Frequency_Point_1, &freqIntensity[0]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_2, &freqIntensity[1]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_3, &freqIntensity[2]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_4, &freqIntensity[3]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_5, &freqIntensity[4]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_6, &freqIntensity[5]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_7, &freqIntensity[6]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_8, &freqIntensity[7]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_9, &freqIntensity[8]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_10, &freqIntensity[9]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_11, &freqIntensity[10]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_12, &freqIntensity[11]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_13, &freqIntensity[12]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_14, &freqIntensity[13]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_15, &freqIntensity[14]);
    Com_ReceiveSignal(SIG_RX_Frequency_Point_16, &freqIntensity[15]);

    Com_SendSignal(SIG_TX_Frequency_Point_1, &freqIntensity[0], TRUE);
}
