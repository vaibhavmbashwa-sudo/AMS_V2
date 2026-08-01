/**
********************************************************************************
*
* @file:    application.h
*
* @brief:   This file contains the application header files.
*
* @details:
*
*******************************************************************************
Copyright(c) 2020 Analog Devices, Inc. All Rights Reserved. This software is
proprietary & confidential to Analog Devices, Inc. and its licensors. By using
this software you agree to the terms of the associated Analog Devices License
Agreement.
*******************************************************************************
*/
/*! \addtogroup Main
*  @{
*/

/*! \addtogroup Application
*  @{
*/

#ifndef __APPLICATION_H
#define __APPLICATION_H

/*============= I N C L U D E S =============*/
/*============== D E F I N E S ===============*/
/*============= E X T E R N A L S ============*/
/*============= E N U M E R A T O R S ============*/

#include <adi_2950.h>
#include <pal.h>
#include <print_result.h>
#include "adbms2950.h"
#include <stdint.h>
//#define MBED /*!< Switch between IAR Workbench or Mbed Platform*/

#ifdef MBED
#include "mbed.h"
#include "SPI.h"
#include "Timer.h"
#endif /* MBED */

void app_main(void);
void run_command(int cmd);
void BMS2950_PrepareConfig(void);
void BMS2950_StartCurrentConversion(void);
void BMS2950_StartContinuousCurrentConversion(void);
void MixedChain_StartContinuous6830CellConversion(void);
void MixedChain_SetActive6830Count(uint8_t active_count);
void MixedChain_SendCommand(uint8_t command[2]);
void MixedChain_ReadPackets(uint8_t command[2], uint8_t packets[6][8], uint8_t pec_error[6], uint8_t cmd_counter[6]);
void MixedChain_SendWritePayloads(uint8_t command[2], uint8_t payloads[6][6]);
void MixedChain_SendPayloadToSlot(uint8_t command[2], uint8_t chain_slot, uint8_t payload[6]);
void MixedChain_Send2950Payload(uint8_t command[2], uint8_t payload[6]);
void MixedChain_Send6830Payload(uint8_t command[2], uint8_t adbms6830_index, uint8_t payload[6]);
void MixedChain_Set6830ConfigAPayload(uint8_t adbms6830_index, uint8_t payload[6]);
void MixedChain_Set6830ConfigBPayload(uint8_t adbms6830_index, uint8_t payload[6]);
void MixedChain_Send2950ConfigA(void);
void MixedChain_Send2950ConfigB(void);
void MixedChain_SendAllConfigA(uint8_t adbms6830_payloads[5][6]);
void MixedChain_SendAllConfigB(uint8_t adbms6830_payloads[5][6]);
void MixedChain_Read2950CurrentAnd6830Cells(void);
void MixedChain_Read2950CurrentOnly(void);
void MixedChain_Read6830CellsOnly(void);
void MixedChain_Service6830Temps(void);
extern uint8_t MixedChain_Active6830Count;
extern int16_t MixedChain_6830_CellCodes[5][16];
extern uint8_t MixedChain_LastReadPackets[6][8];
extern uint8_t MixedChain_LastReadPecError[6];
extern uint8_t MixedChain_LastReadCmdCounter[6];
extern uint8_t MixedChain_6830_LastRxSlot[5];
extern uint8_t MixedChain_6830_LastReadValid[5];
extern uint8_t MixedChain_2950_LastRxSlot;
extern uint8_t MixedChain_2950_LastReadValid;
extern uint8_t MixedChain_DebugNonzeroMask[4];
extern uint8_t MixedChain_DebugPecOkMask[4];
extern uint32_t MixedChain_2950_LastCurrentCode;
extern float MixedChain_2950_LastCurrentA;
extern uint8_t MixedChain_6830_TempMuxIndex;
extern uint8_t MixedChain_6830_TempReadValid[5];

#endif /* __APPLICATION_H */

/** @}*/
/** @}*/
