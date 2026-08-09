/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    fdcan.c
  * @brief   This file provides code for the configuration
  *          of the FDCAN instances.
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
/* Includes ------------------------------------------------------------------*/
#include "fdcan.h"

/* USER CODE BEGIN 0 */
CanTxMsg canSeg1, canSeg2, canSeg3, canSeg4, canSeg5, canAccuStat, canAccuBalancing, canStat, canChargeStat;

SEG_BSTAT *segstat_list[] = {
		&SEG1_B,
		&SEG2_B,
		&SEG3_B,
		&SEG4_B,
		&SEG5_B
};

ChargerData_t ChargerRxData;

FDCAN_FilterTypeDef Chrgr_Filter_All;

//volatile uint32_t chargerRxCount = 0;

uint8_t ChargerTxData[12];

 FDCAN_TxHeaderTypeDef TxHeader1;
 FDCAN_RxHeaderTypeDef RxHeader1;

 int a,psr;


int16_t TSCurrentCAN;
volatile uint32_t Debug_DaqCanTxDropCount = 0u;



uint8_t ChargerRxDataA[12] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00
};
/* USER CODE END 0 */

FDCAN_HandleTypeDef hfdcan1;
FDCAN_HandleTypeDef hfdcan2;

/* FDCAN1 init function */
void MX_FDCAN1_Init(void)
{

  /* USER CODE BEGIN FDCAN1_Init 0 */

  /* USER CODE END FDCAN1_Init 0 */

  /* USER CODE BEGIN FDCAN1_Init 1 */

  /* USER CODE END FDCAN1_Init 1 */
  hfdcan1.Instance = FDCAN1;
  hfdcan1.Init.ClockDivider = FDCAN_CLOCK_DIV1;
  hfdcan1.Init.FrameFormat = FDCAN_FRAME_CLASSIC;
  hfdcan1.Init.Mode = FDCAN_MODE_NORMAL;
  hfdcan1.Init.AutoRetransmission = DISABLE;
  hfdcan1.Init.TransmitPause = DISABLE;
  hfdcan1.Init.ProtocolException = DISABLE;
  hfdcan1.Init.NominalPrescaler = 16;
  hfdcan1.Init.NominalSyncJumpWidth = 4;
  hfdcan1.Init.NominalTimeSeg1 = 13;
  hfdcan1.Init.NominalTimeSeg2 = 6;
  hfdcan1.Init.DataPrescaler = 16;
  hfdcan1.Init.DataSyncJumpWidth = 1;
  hfdcan1.Init.DataTimeSeg1 = 13;
  hfdcan1.Init.DataTimeSeg2 = 6;
  hfdcan1.Init.StdFiltersNbr = 1;
  hfdcan1.Init.ExtFiltersNbr = 1;
  hfdcan1.Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;
  if (HAL_FDCAN_Init(&hfdcan1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN FDCAN1_Init 2 */

  /* USER CODE END FDCAN1_Init 2 */

}
/* FDCAN2 init function */
void MX_FDCAN2_Init(void)
{

  /* USER CODE BEGIN FDCAN2_Init 0 */

  /* USER CODE END FDCAN2_Init 0 */

  /* USER CODE BEGIN FDCAN2_Init 1 */

  /* USER CODE END FDCAN2_Init 1 */
  hfdcan2.Instance = FDCAN2;
  hfdcan2.Init.ClockDivider = FDCAN_CLOCK_DIV1;
  hfdcan2.Init.FrameFormat = FDCAN_FRAME_FD_BRS;
  hfdcan2.Init.Mode = FDCAN_MODE_NORMAL;
  hfdcan2.Init.AutoRetransmission = DISABLE;
  hfdcan2.Init.TransmitPause = DISABLE;
  hfdcan2.Init.ProtocolException = DISABLE;
  hfdcan2.Init.NominalPrescaler = 1;
  hfdcan2.Init.NominalSyncJumpWidth = 21;
  hfdcan2.Init.NominalTimeSeg1 = 138;
  hfdcan2.Init.NominalTimeSeg2 = 21;
  hfdcan2.Init.DataPrescaler = 1;
  hfdcan2.Init.DataSyncJumpWidth = 9;
  hfdcan2.Init.DataTimeSeg1 = 10;
  hfdcan2.Init.DataTimeSeg2 = 9;
  hfdcan2.Init.StdFiltersNbr = 0;
  hfdcan2.Init.ExtFiltersNbr = 0;
  hfdcan2.Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;
  if (HAL_FDCAN_Init(&hfdcan2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN FDCAN2_Init 2 */

  /* USER CODE END FDCAN2_Init 2 */

}

static uint32_t HAL_RCC_FDCAN_CLK_ENABLED=0;

void HAL_FDCAN_MspInit(FDCAN_HandleTypeDef* fdcanHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
  if(fdcanHandle->Instance==FDCAN1)
  {
  /* USER CODE BEGIN FDCAN1_MspInit 0 */

  /* USER CODE END FDCAN1_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_FDCAN;
    PeriphClkInitStruct.FdcanClockSelection = RCC_FDCANCLKSOURCE_PLL1Q;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      Error_Handler();
    }

    /* FDCAN1 clock enable */
    HAL_RCC_FDCAN_CLK_ENABLED++;
    if(HAL_RCC_FDCAN_CLK_ENABLED==1){
      __HAL_RCC_FDCAN_CLK_ENABLE();
    }

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**FDCAN1 GPIO Configuration
    PB7     ------> FDCAN1_TX
    PB8     ------> FDCAN1_RX
    */
    GPIO_InitStruct.Pin = FDCAN_TX_CHG_Pin|FDCAN_RX_CHG_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF9_FDCAN1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* FDCAN1 interrupt Init */
    HAL_NVIC_SetPriority(FDCAN1_IT0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(FDCAN1_IT0_IRQn);
    HAL_NVIC_SetPriority(FDCAN1_IT1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(FDCAN1_IT1_IRQn);
  /* USER CODE BEGIN FDCAN1_MspInit 1 */

  /* USER CODE END FDCAN1_MspInit 1 */
  }
  else if(fdcanHandle->Instance==FDCAN2)
  {
  /* USER CODE BEGIN FDCAN2_MspInit 0 */

  /* USER CODE END FDCAN2_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_FDCAN;
    PeriphClkInitStruct.FdcanClockSelection = RCC_FDCANCLKSOURCE_PLL1Q;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      Error_Handler();
    }

    /* FDCAN2 clock enable */
    HAL_RCC_FDCAN_CLK_ENABLED++;
    if(HAL_RCC_FDCAN_CLK_ENABLED==1){
      __HAL_RCC_FDCAN_CLK_ENABLE();
    }

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**FDCAN2 GPIO Configuration
    PB12     ------> FDCAN2_RX
    PB13     ------> FDCAN2_TX
    */
    GPIO_InitStruct.Pin = FDCAN_RX_DAQ_Pin|FDCAN_TX_DAQ_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF9_FDCAN2;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN FDCAN2_MspInit 1 */

  /* USER CODE END FDCAN2_MspInit 1 */
  }
}

void HAL_FDCAN_MspDeInit(FDCAN_HandleTypeDef* fdcanHandle)
{

  if(fdcanHandle->Instance==FDCAN1)
  {
  /* USER CODE BEGIN FDCAN1_MspDeInit 0 */

  /* USER CODE END FDCAN1_MspDeInit 0 */
    /* Peripheral clock disable */
    HAL_RCC_FDCAN_CLK_ENABLED--;
    if(HAL_RCC_FDCAN_CLK_ENABLED==0){
      __HAL_RCC_FDCAN_CLK_DISABLE();
    }

    /**FDCAN1 GPIO Configuration
    PB7     ------> FDCAN1_TX
    PB8     ------> FDCAN1_RX
    */
    HAL_GPIO_DeInit(GPIOB, FDCAN_TX_CHG_Pin|FDCAN_RX_CHG_Pin);

    /* FDCAN1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(FDCAN1_IT0_IRQn);
    HAL_NVIC_DisableIRQ(FDCAN1_IT1_IRQn);
  /* USER CODE BEGIN FDCAN1_MspDeInit 1 */

  /* USER CODE END FDCAN1_MspDeInit 1 */
  }
  else if(fdcanHandle->Instance==FDCAN2)
  {
  /* USER CODE BEGIN FDCAN2_MspDeInit 0 */

  /* USER CODE END FDCAN2_MspDeInit 0 */
    /* Peripheral clock disable */
    HAL_RCC_FDCAN_CLK_ENABLED--;
    if(HAL_RCC_FDCAN_CLK_ENABLED==0){
      __HAL_RCC_FDCAN_CLK_DISABLE();
    }

    /**FDCAN2 GPIO Configuration
    PB12     ------> FDCAN2_RX
    PB13     ------> FDCAN2_TX
    */
    HAL_GPIO_DeInit(GPIOB, FDCAN_RX_DAQ_Pin|FDCAN_TX_DAQ_Pin);

  /* USER CODE BEGIN FDCAN2_MspDeInit 1 */

  /* USER CODE END FDCAN2_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
uint8_t prevTx = 0;

static float CAN_GetTotalVoltage(void)
{
	float totalVoltage = 0.0f;

	for (int i = 0; i <= 11; i++)
	{
		totalVoltage += SEG1.CELL_V[i];
		totalVoltage += SEG2.CELL_V[i];
		totalVoltage += SEG3.CELL_V[i];
		totalVoltage += SEG4.CELL_V[i];
		totalVoltage += SEG5.CELL_V[i];
	}

	return totalVoltage;
}

static void CAN_UpdateAccuStatFrame(void)
{
	float totalVoltage = CAN_GetTotalVoltage();
	float scaledCurrent = TS_Current * 100.0f;

	if (scaledCurrent > 32767.0f)
	{
		scaledCurrent = 32767.0f;
	}
	else if (scaledCurrent < -32768.0f)
	{
		scaledCurrent = -32768.0f;
	}

	TSCurrentCAN = (int16_t) roundf(scaledCurrent);
	canAccuStat.datas[0] = (uint8_t)(((uint16_t)TSCurrentCAN) & 0xFFu);
	canAccuStat.datas[1] = (uint8_t)(((uint16_t)TSCurrentCAN) >> 8);
	canAccuStat.datas[2] = (uint8_t) round((AMS_SOC) * 2);
	canAccuStat.datas[3] = AMS_SAFE;
	canAccuStat.datas[4] = (uint8_t) round(totalVoltage);
	canAccuStat.datas[5] = 0u;
}

void canFraming(void)
{

	float TOTAL_VOLTAGE=0;
	canStat.datas[0] = (uint8_t) round(MCUTemperature*4); // need to be verified
//	canStat.datas[1] = ERR_CODES;
	canStat.datas[1] = 0x1;
	for (int i=0; i<=11; i++)
	{
		canSeg1.datas[i] = (uint8_t) round((SEG1.CELL_V[i])*50) ;
		TOTAL_VOLTAGE += SEG1.CELL_V[i];


		canSeg1.datas[i+12] = (uint8_t) round((SEG1.CELL_T[i])*4) ;


	}




	for (int i=0; i<=11; i++)
	{
		canSeg2.datas[i] = (uint8_t) round((SEG2.CELL_V[i])*50) ;
		TOTAL_VOLTAGE += SEG2.CELL_V[i];
		canSeg2.datas[i+12] = (uint8_t) round((SEG2.CELL_T[i])*4) ;
	}


	for (int i=0; i<=11; i++)
	{
		canSeg3.datas[i] = (uint8_t) round((SEG3.CELL_V[i])*50) ;
		TOTAL_VOLTAGE += SEG3.CELL_V[i];
		canSeg3.datas[i+12] = (uint8_t) round((SEG3.CELL_T[i])*4) ;
	}


	for (int i=0; i<=11; i++)
	{
		canSeg4.datas[i] = (uint8_t) round((SEG4.CELL_V[i])*50) ;
		TOTAL_VOLTAGE += SEG4.CELL_V[i];
		canSeg4.datas[i+12] = (uint8_t) round((SEG4.CELL_T[i])*4) ;
	}



	for (int i=0; i<=11; i++)
	{
		canSeg5.datas[i] = (uint8_t) round((SEG5.CELL_V[i])*50) ;
		TOTAL_VOLTAGE += SEG5.CELL_V[i];
		canSeg5.datas[i+12] = (uint8_t) round((SEG5.CELL_T[i])*4) ;
	}

	//int j = 0;

	for (int j=0; j<9; j=j+2)
	{
		SEG_BSTAT *st = segstat_list[j/2];
		canAccuBalancing.datas[j] = st->M1to8 ;
		canAccuBalancing.datas[j+1] = st->M9to12 ;
	}

	CAN_UpdateAccuStatFrame();

	canAccuBalancing.datas[10] = (uint8_t) round((SEG1.IC_T)*4);
	canAccuBalancing.datas[11] = (uint8_t) round((SEG2.IC_T)*4);
	canAccuBalancing.datas[12] = (uint8_t) round((SEG3.IC_T)*4);
	canAccuBalancing.datas[13] = (uint8_t) round((SEG4.IC_T)*4);
	canAccuBalancing.datas[14] = (uint8_t) round((SEG5.IC_T)*4);
	canAccuBalancing.datas[15] = 0u;
//	canAccuStat.datas[19] = 0xA7;

	canChargeStat.datas[0] = ((uint16_t) round((AMS_Charg_V)*100)) & 0xFF;
	canChargeStat.datas[1] = ((uint16_t) round((AMS_Charg_V)*100))  >> 8;
	canChargeStat.datas[2] = ((uint16_t) round((AMS_Charg_I)*100)) & 0xFF;
	canChargeStat.datas[3] = ((uint16_t) round((AMS_Charg_I)*100))  >> 8;




}

void CAN_Charger_Init (void)
{


	Chrgr_Filter_All.IdType=FDCAN_EXTENDED_ID;
	Chrgr_Filter_All.FilterIndex=0;
	Chrgr_Filter_All.FilterType=FDCAN_FILTER_RANGE;
	Chrgr_Filter_All.FilterConfig=FDCAN_FILTER_TO_RXFIFO0;
	Chrgr_Filter_All.FilterID1=0x00000000;
	Chrgr_Filter_All.FilterID2=0x1FFFFFFF;



	 if (HAL_FDCAN_ConfigFilter(&hfdcan1, &Chrgr_Filter_All) != HAL_OK) {
	      Error_Handler();
	  }

	  if (HAL_FDCAN_ConfigGlobalFilter(&hfdcan1,
	                                   FDCAN_REJECT,
	                                   FDCAN_REJECT,
	                                   FDCAN_REJECT_REMOTE,
	                                   FDCAN_REJECT_REMOTE) != HAL_OK) {
	      Error_Handler();
	  }






	  TxHeader1.Identifier          = 0x1806E5F4;
	  TxHeader1.IdType              = FDCAN_EXTENDED_ID;
	  TxHeader1.TxFrameType         = FDCAN_DATA_FRAME;
	  /* FDCAN1 is configured for classic CAN, whose payload is limited to 8 bytes. */
	  TxHeader1.DataLength          = FDCAN_DLC_BYTES_8;
	  TxHeader1.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	  TxHeader1.BitRateSwitch       = FDCAN_BRS_OFF;
	  TxHeader1.FDFormat            = FDCAN_CLASSIC_CAN;
	  TxHeader1.TxEventFifoControl  = FDCAN_NO_TX_EVENTS;
	  TxHeader1.MessageMarker       = 0;


	  if (HAL_FDCAN_ActivateNotification(&hfdcan1,
	  	                                     FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0) !=
	  	                                     HAL_OK) {
	  	      Error_Handler();
	  	  }

	  	  if (HAL_FDCAN_Start(&hfdcan1) != HAL_OK) {
	  	      Error_Handler();
	  	  }

//	  HAL_FDCAN_ActivateNotification(&hfdcan1,FDCAN_IT_TX_FIFO_EMPTY,513);

}



void CAN_Data_Init (void)
{
//	if(HAL_FDCAN_Start(&hfdcan1)!= HAL_OK) {
//		Error_Handler();
//	}



	canSeg1.header.Identifier = 0x0E1;
	canSeg1.header.IdType = FDCAN_STANDARD_ID;
	canSeg1.header.TxFrameType = FDCAN_DATA_FRAME;
	canSeg1.header.DataLength = FDCAN_DLC_BYTES_24;
//	canSeg1.header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	canSeg1.header.BitRateSwitch = FDCAN_BRS_ON;
	canSeg1.header.FDFormat = FDCAN_FD_CAN;


//	canSeg1.header.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
//	canSeg1.header.MessageMarker = 0;

	canSeg2.header.Identifier = 0x0E2;
	canSeg2.header.IdType = FDCAN_STANDARD_ID;
	canSeg2.header.TxFrameType = FDCAN_DATA_FRAME;
	canSeg2.header.DataLength = FDCAN_DLC_BYTES_24;
//	canSeg2.header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	canSeg2.header.BitRateSwitch = FDCAN_BRS_OFF;
	canSeg2.header.FDFormat = FDCAN_FD_CAN;
//	canSeg2.header.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
//	canSeg2.header.MessageMarker = 0;

	canSeg3.header.Identifier = 0x0E3;
	canSeg3.header.IdType = FDCAN_STANDARD_ID;
	canSeg3.header.TxFrameType = FDCAN_DATA_FRAME;
	canSeg3.header.DataLength = FDCAN_DLC_BYTES_24;
//	canSeg3.header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	canSeg3.header.BitRateSwitch = FDCAN_BRS_OFF;
	canSeg3.header.FDFormat = FDCAN_FD_CAN;
//	canSeg3.header.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
//	canSeg3.header.MessageMarker = 0;

	canSeg4.header.Identifier = 0x0E4;
	canSeg4.header.IdType = FDCAN_STANDARD_ID;
	canSeg4.header.TxFrameType = FDCAN_DATA_FRAME;
	canSeg4.header.DataLength = FDCAN_DLC_BYTES_24;
//	canSeg4.header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	canSeg4.header.BitRateSwitch = FDCAN_BRS_OFF;
	canSeg4.header.FDFormat = FDCAN_FD_CAN;
//	canSeg4.header.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
//	canSeg4.header.MessageMarker = 0;

	canSeg5.header.Identifier = 0x0E5;
	canSeg5.header.IdType = FDCAN_STANDARD_ID;
	canSeg5.header.TxFrameType = FDCAN_DATA_FRAME;
	canSeg5.header.DataLength = FDCAN_DLC_BYTES_24;
//	canSeg5.header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	canSeg5.header.BitRateSwitch = FDCAN_BRS_OFF;
	canSeg5.header.FDFormat = FDCAN_FD_CAN;
//	canSeg5.header.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
//	canSeg5.header.MessageMarker = 0;

	canAccuStat.header.Identifier = 0x0F0;
	canAccuStat.header.IdType = FDCAN_STANDARD_ID;
	canAccuStat.header.TxFrameType = FDCAN_DATA_FRAME;
	canAccuStat.header.DataLength = FDCAN_DLC_BYTES_6;
//	canAccuStat.header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	canAccuStat.header.BitRateSwitch = FDCAN_BRS_OFF;
	canAccuStat.header.FDFormat = FDCAN_FD_CAN;
//	canAccuStat.header.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
//	canAccuStat.header.MessageMarker = 0;

	canAccuBalancing.header.Identifier = 0x115;
	canAccuBalancing.header.IdType = FDCAN_STANDARD_ID;
	canAccuBalancing.header.TxFrameType = FDCAN_DATA_FRAME;
	canAccuBalancing.header.DataLength = FDCAN_DLC_BYTES_16;
//	canAccuBalancing.header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	canAccuBalancing.header.BitRateSwitch = FDCAN_BRS_OFF;
	canAccuBalancing.header.FDFormat = FDCAN_FD_CAN;
//	canAccuBalancing.header.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
//	canAccuBalancing.header.MessageMarker = 0;

	canStat.header.Identifier = 0x0FA;
	canStat.header.IdType = FDCAN_STANDARD_ID;
	canStat.header.TxFrameType = FDCAN_DATA_FRAME;
	canStat.header.DataLength = FDCAN_DLC_BYTES_24;
//	canStat.header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	canStat.header.BitRateSwitch = FDCAN_BRS_OFF;
	canStat.header.FDFormat = FDCAN_FD_CAN;
//	canStat.header.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
//	canStat.header.MessageMarker = 0;

	canChargeStat.header.Identifier = 0x0F7;
	canChargeStat.header.IdType = FDCAN_STANDARD_ID;
	canChargeStat.header.TxFrameType = FDCAN_DATA_FRAME;
	canChargeStat.header.DataLength = FDCAN_DLC_BYTES_24;
//	canChargeStat.header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	canChargeStat.header.BitRateSwitch = FDCAN_BRS_OFF;
	canChargeStat.header.FDFormat = FDCAN_FD_CAN;
//	canChargeStat.header.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
//	canChargeStat.header.MessageMarker = 0;
	if(HAL_FDCAN_ConfigTxDelayCompensation(&hfdcan2, 5, 0)!= HAL_OK) {

			Error_Handler();

		}


		if(HAL_FDCAN_EnableTxDelayCompensation(&hfdcan2)!= HAL_OK) {

			Error_Handler();

		}

	if(HAL_FDCAN_Start(&hfdcan2)!= HAL_OK) {
				Error_Handler();
			}



}



void Parse_Charger_Message(uint8_t *Rx)
{
    uint16_t voltage;
    uint16_t current;

    voltage = ((uint16_t)Rx[0] << 8) | Rx[1];
    current = ((uint16_t)Rx[2] << 8) | Rx[3];

    ChargerRxData.Voltage = voltage * 0.1f;

    ChargerRxData.Charging = !(Rx[2] & 0x80);

    current &= 0x7FFF;
    ChargerRxData.Current = current * 0.1f;

    ChargerRxData.Status = Rx[4];

    ChargerRxData.Temperature = Rx[5];
}

void CAN_DataTX_1s (void)
{
	if(prevTx == 0) {
		if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan2) > 0)
		{
			if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan2, &canSeg1.header, canSeg1.datas)!= HAL_OK)
			{
				Debug_DaqCanTxDropCount++;
				/* Do not stop BMS acquisition if one DAQ frame is missed. */
			}
			prevTx = 1;
		}
	}

	if(prevTx == 1) {
		if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan2) > 0)
		{
			if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan2, &canSeg2.header, canSeg2.datas)!= HAL_OK)
			{
				Debug_DaqCanTxDropCount++;
				/* Do not stop BMS acquisition if one DAQ frame is missed. */
			}
			prevTx = 2;
		}
	}

	if(prevTx == 2) {
		if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan2) > 0)
		{
			if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan2, &canSeg3.header, canSeg3.datas)!= HAL_OK)
			{
				Debug_DaqCanTxDropCount++;
				/* Do not stop BMS acquisition if one DAQ frame is missed. */
			}
			prevTx = 3;
		}
	}

	if(prevTx == 3) {
		if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan2) > 0)
		{
			if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan2, &canSeg4.header, canSeg4.datas)!= HAL_OK)
			{
				Debug_DaqCanTxDropCount++;
				/* Do not stop BMS acquisition if one DAQ frame is missed. */
			}
			prevTx = 4;
		}
	}

	if(prevTx == 4) {
		if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan2) > 0)
		{
			if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan2, &canSeg5.header, canSeg5.datas)!= HAL_OK)
			{
				Debug_DaqCanTxDropCount++;
				/* Do not stop BMS acquisition if one DAQ frame is missed. */
			}
			prevTx = 5;
		}
	}

	if(prevTx == 5) {
		if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan2) > 0)
		{
			if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan2, &canAccuBalancing.header, canAccuBalancing.datas)!= HAL_OK)
			{
				Debug_DaqCanTxDropCount++;
				/* Do not stop BMS acquisition if one DAQ frame is missed. */
			}
			prevTx = 6;
		}
	}

	if(prevTx == 6) {
		if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan2) > 0)
		{
			if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan2, &canChargeStat.header, canChargeStat.datas)!= HAL_OK)
			{
				Debug_DaqCanTxDropCount++;
				/* Do not stop BMS acquisition if one DAQ frame is missed. */
			}
			prevTx = 0;
		}

	}
}

void CAN_AccuStatTX_400Hz(void)
{
	CAN_UpdateAccuStatFrame();

	if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan2) > 0)
	{
		if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan2, &canAccuStat.header, canAccuStat.datas) != HAL_OK)
		{
			/* Do not stop acquisition if the 400 Hz telemetry frame is missed. */
		}
	}
}
/* USER CODE END 1 */
