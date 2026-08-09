/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h5xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Fan3Ctrl_Pin GPIO_PIN_13
#define Fan3Ctrl_GPIO_Port GPIOC
#define Fan5Ctrl_Pin GPIO_PIN_14
#define Fan5Ctrl_GPIO_Port GPIOC
#define Fan4Ctrl_Pin GPIO_PIN_15
#define Fan4Ctrl_GPIO_Port GPIOC
#define Fan1Ctrl_Pin GPIO_PIN_0
#define Fan1Ctrl_GPIO_Port GPIOH
#define Fan2Ctrl_Pin GPIO_PIN_1
#define Fan2Ctrl_GPIO_Port GPIOH
#define RDY1_Pin GPIO_PIN_0
#define RDY1_GPIO_Port GPIOA
#define INTR1_Pin GPIO_PIN_1
#define INTR1_GPIO_Port GPIOA
#define INTR2_Pin GPIO_PIN_2
#define INTR2_GPIO_Port GPIOA
#define RDY2_Pin GPIO_PIN_3
#define RDY2_GPIO_Port GPIOA
#define CS1_Pin GPIO_PIN_4
#define CS1_GPIO_Port GPIOA
#define SCK1_Pin GPIO_PIN_5
#define SCK1_GPIO_Port GPIOA
#define MISO1_Pin GPIO_PIN_6
#define MISO1_GPIO_Port GPIOA
#define MOSI1_Pin GPIO_PIN_7
#define MOSI1_GPIO_Port GPIOA
#define MISO2_Pin GPIO_PIN_0
#define MISO2_GPIO_Port GPIOB
#define SCK2_Pin GPIO_PIN_1
#define SCK2_GPIO_Port GPIOB
#define MOSI2_Pin GPIO_PIN_2
#define MOSI2_GPIO_Port GPIOB
#define CS2_Pin GPIO_PIN_10
#define CS2_GPIO_Port GPIOB
#define FDCAN_RX_DAQ_Pin GPIO_PIN_12
#define FDCAN_RX_DAQ_GPIO_Port GPIOB
#define FDCAN_TX_DAQ_Pin GPIO_PIN_13
#define FDCAN_TX_DAQ_GPIO_Port GPIOB
#define CAN_EN_DAQ_Pin GPIO_PIN_14
#define CAN_EN_DAQ_GPIO_Port GPIOB
#define monStat_Pin GPIO_PIN_15
#define monStat_GPIO_Port GPIOB
#define balStat_Pin GPIO_PIN_8
#define balStat_GPIO_Port GPIOA
#define chgStat_Pin GPIO_PIN_9
#define chgStat_GPIO_Port GPIOA
#define AMS_Fault_Pin GPIO_PIN_10
#define AMS_Fault_GPIO_Port GPIOA
#define CAN_EN_CHG_Pin GPIO_PIN_6
#define CAN_EN_CHG_GPIO_Port GPIOB
#define FDCAN_TX_CHG_Pin GPIO_PIN_7
#define FDCAN_TX_CHG_GPIO_Port GPIOB
#define FDCAN_RX_CHG_Pin GPIO_PIN_8
#define FDCAN_RX_CHG_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
#ifndef SEGM_H
#define SEGM_H
typedef struct {
	float IC_T;
	float CELL_V[12] ;
	float CELL_T[12];
	float SOC_OCV[12];
	float SOC_CC[12];
	float SOC [12];
	float DCIR[12];
	uint16_t BAL_STAT;
} SEG_PARAMS;

extern SEG_PARAMS SEG1, SEG2, SEG3, SEG4, SEG5;

#endif

#ifndef SEGB_H
#define SEGB_H

typedef struct {
	uint8_t M1to8;
	uint8_t M9to12;
} SEG_BSTAT;

extern SEG_BSTAT SEG1_B, SEG2_B, SEG3_B, SEG4_B, SEG5_B;

typedef struct
{
    float Voltage;
    float Current;
    uint8_t Charging;
    uint8_t Status;
    int8_t Temperature;
} ChargerData_t;

extern ChargerData_t ChargerRxData;

extern float TS_Current;
extern float AMS_SOC;
extern uint8_t AMS_SAFE;
extern uint8_t ERR_CODES;
extern uint16_t AMS_Charg_I;
extern uint16_t AMS_Charg_V;

extern uint8_t SDC_FLAG ;
extern uint8_t SDC_V_CHECK ;
extern uint8_t SDC_Temp_CHECK;
extern uint8_t SDC_ADC_CHECK;
extern uint8_t FAN_CTRL;
extern uint8_t FAN_CTRL1;
extern uint8_t FAN_CTRL2;
extern uint8_t FAN_CTRL3;
extern uint8_t FAN_CTRL4;
extern uint8_t FAN_CTRL5;
extern uint8_t Charge_FullAmp ;
extern uint8_t Charge_1Amp ;
//extern uint8_t MCU_junction_temp;
extern float tV;
extern uint8_t UpdateEve_MCUtemp;
extern uint16_t ADC_RES[2];
extern float MCUTemperature, V_Sense, V_Ref,TOTAL_VOLTAGE;
extern uint8_t balancingState ;
extern uint8_t Charge_EN;
extern int az, all;
extern volatile int chargerRxCount;
extern float voltage_float;
//extern uint8_t LimitCurr;
void getMCUTemp(void);
void Fan_All (uint8_t FANCtrl);
void Fan_1 (uint8_t FANCtrl1);
void Fan_2 (uint8_t FANCtrl2);
void Fan_3 (uint8_t FANCtrl3);
void Fan_4 (uint8_t FANCtrl4);
void Fan_5 (uint8_t FANCtrl5);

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


#endif


/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
