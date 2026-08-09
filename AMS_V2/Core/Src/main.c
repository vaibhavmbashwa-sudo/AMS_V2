/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "adc.h"
#include "fdcan.h"
#include "gpdma.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "adBms_Application.h"
#include "math.h"
//#include "application.h"
#include "common.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define AVG_SLOPE (4.3F)
#define V_AT_25C  (1.43F)
#define V_REF_INT (1.2F)
#define SDC_CELL_OV_TRIP_V     (4.20F)
#define SDC_CELL_OV_CLEAR_V    (4.15F)
#define SDC_CELL_UV_TRIP_V     (2.60F)
#define SDC_CELL_UV_CLEAR_V    (2.70F)
#define SDC_CELL_TEMP_TRIP_C   (60.0F)
#define SDC_CELL_TEMP_CLEAR_C  (55.0F)
#define SDC_MIN_VALID_CELL_V   (1.00F)
#define SDC_VOLTAGE_CHECK_ENABLED  (1u)
#define SDC_TEMP_CHECK_ENABLED     (1u)
#define SDC_ADC_BAD_READ_TRIP_COUNT (4u)
#define CHARGE_CURRENT_MIN_DA      (20u)   /* 2.0 A, charger protocol uses 0.1 A/bit */
#define CHARGE_CURRENT_MAX_DA      (45u)   /* 4.5 A */
#define CHARGE_CURRENT_BALANCE_DA  (10u)   /* 1.0 A */
#define CHARGE_BALANCE_ON_V        (4.20F)
#define CHARGE_BALANCE_OFF_V       (4.15F)
#define FAN_CELL_TEMP_ON_C         (40.0F)
#define FAN_CELL_TEMP_OFF_C        (37.0F)
#define SOC_DEFAULT_PERCENT        (50.0F)
#define SOC_DEFAULT_DCIR_MOHM      (3.0F)
#define SOC_MIN_VALID_CELL_V       (1.00F)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
SEG_PARAMS  SEG1,SEG2,SEG3,SEG4,SEG5;


SEG_BSTAT SEG1_B, SEG2_B, SEG3_B, SEG4_B, SEG5_B;


//uint16_t TS_Current;
float AMS_SOC = 0.0;
uint8_t AMS_SAFE;

uint16_t AMS_Charg_I = 0001;
uint16_t AMS_Charg_V = 2521;
uint8_t balancingState = 0 ; // 0-> normal mode || 1-> charger connected
//uint8_t MCU_junction_temp;

uint8_t UpdateEve_MCUtemp = 0 ;
uint16_t ADC_RES[2];
float MCUTemperature, V_Sense, V_Ref;
float TS_Current;
uint8_t Charge_EN = 0;
uint8_t Charge_FullAmp = 0;
uint8_t Charge_1Amp = 0;
uint8_t SDC_Temp_CHECK = 0;
uint8_t SDC_FLAG =0;
uint8_t SDC_V_CHECK = 0;
uint8_t SDC_ADC_CHECK = 0;
uint8_t FAN_CTRL=0;
uint8_t FAN_CTRL1=0;
uint8_t FAN_CTRL2=0;
uint8_t FAN_CTRL3=0;
uint8_t FAN_CTRL4=0;
uint8_t FAN_CTRL5=0;
int az,all;

volatile int chargerRxCount =0;
volatile uint32_t Debug_CurrentReadCalls = 0u;
volatile uint32_t Debug_VoltageReadCalls = 0u;
volatile uint32_t Debug_TempServiceCalls = 0u;
volatile uint32_t Debug_MixedChainRecoveryCount = 0u;
volatile uint32_t Debug_ChargeBalanceUpdateCount = 0u;
volatile uint16_t Debug_ChargeBalanceMask[5] = {0u, 0u, 0u, 0u, 0u};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void PeriphCommonClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static void SDC_UpdateFlags(void)
{
  SEG_PARAMS *segments[] = {&SEG1, &SEG2, &SEG3, &SEG4, &SEG5};
  uint8_t voltageTrip = 0u;
  uint8_t voltageClear = 1u;
  uint8_t validVoltageCount = 0u;
  uint8_t tempTrip = 0u;
  uint8_t tempClear = 1u;
  uint8_t validTempCount = 0u;

  for (uint8_t seg = 0u; seg < 5u; seg++)
  {
    for (uint8_t cell = 0u; cell < 12u; cell++)
    {
      float cellVoltage = segments[seg]->CELL_V[cell];
      float cellTemp = segments[seg]->CELL_T[cell];
      uint8_t tempExcluded = ((seg == 0u) && (cell == 5u)) ? 1u : 0u;

      /*
       * Ignore zero/uninitialized voltage values. The 6830 read path can leave
       * cells at 0.0 before the first valid PEC-good read; that must not create
       * a false undervoltage latch.
       */
      if (cellVoltage > SDC_MIN_VALID_CELL_V)
      {
        validVoltageCount++;

        if ((cellVoltage >= SDC_CELL_OV_TRIP_V) || (cellVoltage <= SDC_CELL_UV_TRIP_V))
        {
          voltageTrip = 1u;
        }

        if ((cellVoltage > SDC_CELL_OV_CLEAR_V) || (cellVoltage < SDC_CELL_UV_CLEAR_V))
        {
          voltageClear = 0u;
        }
      }

      /*
       * Ignore exact 0.0 C as startup/uninitialized data. If your real pack can
       * legitimately run exactly at 0 C and you need that included, replace this
       * validity check with a read-valid flag from the 6830 temp service.
       */
      if ((tempExcluded == 0u) && (cellTemp != 0.0F))
      {
        validTempCount++;

        if (cellTemp >= SDC_CELL_TEMP_TRIP_C)
        {
          tempTrip = 1u;
        }

        if (cellTemp > SDC_CELL_TEMP_CLEAR_C)
        {
          tempClear = 0u;
        }
      }
    }
  }

  if (SDC_VOLTAGE_CHECK_ENABLED == 0u)
  {
    SDC_V_CHECK = 0u;
  }
  else if (voltageTrip != 0u)
  {
    SDC_V_CHECK = 1u;
  }
  else if ((voltageClear != 0u) && (validVoltageCount > 0u))
  {
    SDC_V_CHECK = 0u;
  }

  if (SDC_TEMP_CHECK_ENABLED == 0u)
  {
    SDC_Temp_CHECK = 0u;
  }
  else if (tempTrip != 0u)
  {
    SDC_Temp_CHECK = 1u;
  }
  else if ((tempClear != 0u) && (validTempCount > 0u))
  {
    SDC_Temp_CHECK = 0u;
  }

  SDC_FLAG = ((SDC_V_CHECK != 0u) || (SDC_Temp_CHECK != 0u) || (SDC_ADC_CHECK != 0u)) ? 1u : 0u;
}

static void Charge_UpdateBalancingAndCurrent(uint8_t active6830Count, uint8_t cfgB6830[5][6])
{
  SEG_PARAMS *segments[] = {&SEG1, &SEG2, &SEG3, &SEG4, &SEG5};
  SEG_BSTAT *balanceStats[] = {&SEG1_B, &SEG2_B, &SEG3_B, &SEG4_B, &SEG5_B};
  static uint16_t dischargeMask[5] = {0u, 0u, 0u, 0u, 0u};
  static uint8_t chargeWasEnabled = 0u;
  uint8_t changed = 0u;
  uint8_t anyDischarge = 0u;

  if (active6830Count > 5u)
  {
    active6830Count = 5u;
  }

  if (Charge_EN == 0u)
  {
    for (uint8_t seg = 0u; seg < active6830Count; seg++)
    {
      if (dischargeMask[seg] != 0u)
      {
        dischargeMask[seg] = 0u;
        changed = 1u;
      }
    }

    AMS_Charg_I = CHARGE_CURRENT_MIN_DA;
    chargeWasEnabled = 0u;
  }
  else
  {
    if (chargeWasEnabled == 0u)
    {
      AMS_Charg_I = CHARGE_CURRENT_MIN_DA;
      chargeWasEnabled = 1u;
    }

    for (uint8_t seg = 0u; seg < active6830Count; seg++)
    {
      uint16_t oldMask = dischargeMask[seg];

      for (uint8_t cell = 0u; cell < 12u; cell++)
      {
        float cellVoltage = segments[seg]->CELL_V[cell];
        uint16_t cellBit = (uint16_t)(1u << cell);

        if (cellVoltage >= CHARGE_BALANCE_ON_V)
        {
          dischargeMask[seg] |= cellBit;
        }
        else if ((cellVoltage > SDC_MIN_VALID_CELL_V) && (cellVoltage <= CHARGE_BALANCE_OFF_V))
        {
          dischargeMask[seg] &= (uint16_t)(~cellBit);
        }
      }

      if (oldMask != dischargeMask[seg])
      {
        changed = 1u;
      }
    }

    for (uint8_t seg = 0u; seg < active6830Count; seg++)
    {
      if (dischargeMask[seg] != 0u)
      {
        anyDischarge = 1u;
        break;
      }
    }

    if (anyDischarge != 0u)
    {
      AMS_Charg_I = CHARGE_CURRENT_BALANCE_DA;
    }
    else if (AMS_Charg_I < CHARGE_CURRENT_MAX_DA)
    {
      AMS_Charg_I++;
    }
    else
    {
      AMS_Charg_I = CHARGE_CURRENT_MAX_DA;
    }
  }

  for (uint8_t seg = 0u; seg < 5u; seg++)
  {
    uint16_t mask = (seg < active6830Count) ? dischargeMask[seg] : 0u;

    cfgB6830[seg][4] = (uint8_t)(mask & 0x00FFu);
    cfgB6830[seg][5] = (uint8_t)((mask >> 8u) & 0x00FFu);

    segments[seg]->BAL_STAT = mask;
    balanceStats[seg]->M1to8 = (uint8_t)(mask & 0x00FFu);
    balanceStats[seg]->M9to12 = (uint8_t)((mask >> 8u) & 0x000Fu);
    Debug_ChargeBalanceMask[seg] = mask;
  }

  if (changed != 0u)
  {
    MixedChain_SendAllConfigB(cfgB6830);
    Debug_ChargeBalanceUpdateCount++;
  }
}

static void Fan_UpdateFromTemps(void)
{
  SEG_PARAMS *segments[] = {&SEG1, &SEG2, &SEG3, &SEG4, &SEG5};
  uint8_t *fanControls[] = {&FAN_CTRL1, &FAN_CTRL2, &FAN_CTRL3, &FAN_CTRL4, &FAN_CTRL5};
  uint8_t anyFanOn = 0u;

  for (uint8_t seg = 0u; seg < 5u; seg++)
  {
    uint8_t fanTrip = 0u;
    uint8_t fanClear = 1u;
    uint8_t validTempCount = 0u;

    for (uint8_t cell = 0u; cell < 12u; cell++)
    {
      float cellTemp = segments[seg]->CELL_T[cell];
      uint8_t tempExcluded = ((seg == 0u) && (cell == 5u)) ? 1u : 0u;

      if ((tempExcluded == 0u) && (cellTemp != 0.0F))
      {
        validTempCount++;

        if (cellTemp >= FAN_CELL_TEMP_ON_C)
        {
          fanTrip = 1u;
        }

        if (cellTemp > FAN_CELL_TEMP_OFF_C)
        {
          fanClear = 0u;
        }
      }
    }

    if (fanTrip != 0u)
    {
      *fanControls[seg] = 1u;
    }
    else if ((fanClear != 0u) && (validTempCount > 0u))
    {
      *fanControls[seg] = 0u;
    }

    if (*fanControls[seg] != 0u)
    {
      anyFanOn = 1u;
    }
  }

  FAN_CTRL = anyFanOn;
}

static float SOC_ClampPercent(float soc)
{
  if (soc < 0.0F)
  {
    return 0.0F;
  }

  if (soc > 100.0F)
  {
    return 100.0F;
  }

  return soc;
}

static float SOC_FromOcvMv(float ocvMv)
{
  float soc = 540.44F
            + (-0.3815F * ocvMv)
            + (0.000067F * ocvMv * ocvMv);

  return SOC_ClampPercent(soc);
}

static void SOC_Init(void)
{
  SEG_PARAMS *segments[] = {&SEG1, &SEG2, &SEG3, &SEG4, &SEG5};

  for (uint8_t seg = 0u; seg < 5u; seg++)
  {
    for (uint8_t cell = 0u; cell < 12u; cell++)
    {
      segments[seg]->DCIR[cell] = SOC_DEFAULT_DCIR_MOHM;
      segments[seg]->SOC[cell] = SOC_DEFAULT_PERCENT;
      segments[seg]->SOC_OCV[cell] = SOC_DEFAULT_PERCENT;
      segments[seg]->SOC_CC[cell] = SOC_DEFAULT_PERCENT;
    }
  }

  AMS_SOC = SOC_DEFAULT_PERCENT;
}

static void SOC_UpdateFromVoltage(void)
{
  SEG_PARAMS *segments[] = {&SEG1, &SEG2, &SEG3, &SEG4, &SEG5};
  float socSum = 0.0F;
  uint8_t validSocCount = 0u;

  for (uint8_t seg = 0u; seg < 5u; seg++)
  {
    for (uint8_t cell = 0u; cell < 12u; cell++)
    {
      float cellVoltage = segments[seg]->CELL_V[cell];

      if (cellVoltage > SOC_MIN_VALID_CELL_V)
      {
        float cellMv = cellVoltage * 1000.0F;
        float ocvMv = cellMv + (TS_Current * segments[seg]->DCIR[cell]);
        float soc = SOC_FromOcvMv(ocvMv);

        segments[seg]->SOC_OCV[cell] = soc;
        segments[seg]->SOC[cell] = soc;
        socSum += soc;
        validSocCount++;
      }
    }
  }

  if (validSocCount > 0u)
  {
    AMS_SOC = socSum / validSocCount;
  }
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* Configure the peripherals common clocks */
  PeriphCommonClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_GPDMA1_Init();
  MX_FDCAN1_Init();
  MX_FDCAN2_Init();
  MX_SPI1_Init();
  MX_SPI3_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_UART4_Init();
  MX_TIM5_Init();
  MX_TIM4_Init();
  MX_ADC1_Init();
  MX_TIM6_Init();
  /* USER CODE BEGIN 2 */
  HAL_GPIO_WritePin(AMS_Fault_GPIO_Port, AMS_Fault_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(CS1_GPIO_Port, CS1_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(CS2_GPIO_Port,CS2_Pin,GPIO_PIN_SET);
  HAL_TIM_Base_Start(&htim2);
  HAL_TIM_Base_Start(&htim3);
  HAL_TIM_Base_Start(&htim5);
////  HAL_ADCEx_Calibration_Start(&hadc1,ADC_SINGLE_ENDED);
////  HAL_ADC_Start_DMA(&hadc1, (uint32_t*)ADC_RES, 2);   // Start ADC Conversion for MCU temp
////
  HAL_GPIO_WritePin(monStat_GPIO_Port, monStat_Pin, GPIO_PIN_SET);
//
//  HAL_GPIO_WritePin(AMS_Fault_GPIO_Port, AMS_Fault_Pin, GPIO_PIN_SET);

  HAL_GPIO_WritePin(CAN_EN_CHG_GPIO_Port, CAN_EN_CHG_Pin, GPIO_PIN_RESET);
//  init_contCurrentConv();

  CAN_Data_Init();
    CAN_Charger_Init();
  /* CAN_Charger_Init starts FDCAN1; only then may TIM6 send charger frames. */
  HAL_TIM_Base_Start_IT(&htim6);
  HAL_TIM_Base_Start_IT(&htim4);

//  canFraming();
//  init_contCurrentConv();
  /*
   * Mixed daisy-chain test setup:
   *   slot 0: ADBMS2950
   *   slot 1..5: ADBMS6830, active count selected below
   *
   * WRCFGA/WRCFGB are shared write commands. Both ICs latch one payload, so
   * send valid payloads for both devices in the same frame.
   */
  /*
   * Set this to the number of ADBMS6830 devices physically present before the
   * ADBMS2950 in the daisy chain. Current full setup: 5.
   */
  uint8_t active6830Count = 5u;
  uint8_t cfgA6830[5][6] =
  {
    {0x80, 0x00, 0x00, 0xFF, 0x03, 0x07},
    {0x80, 0x00, 0x00, 0xFF, 0x03, 0x07},
    {0x80, 0x00, 0x00, 0xFF, 0x03, 0x07},
    {0x80, 0x00, 0x00, 0xFF, 0x03, 0x07},
    {0x80, 0x00, 0x00, 0xFF, 0x03, 0x07}
  };

  uint8_t cfgB6830[5][6] =
  {
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
  };

  MixedChain_SetActive6830Count(active6830Count);
  BMS2950_PrepareConfig();
  MixedChain_SendAllConfigA(cfgA6830);
  MixedChain_SendAllConfigB(cfgB6830);
  BMS2950_StartContinuousCurrentConversion();
  MixedChain_StartContinuous6830CellConversion();
  /* adbms_startCellConv_loop(); */
  HAL_Delay(10);
  SOC_Init();

  uint32_t mixedChainLastAdcRestartMs = HAL_GetTick();
  uint32_t mixedChainLastConfigRefreshMs = HAL_GetTick();
  uint8_t mixedChainBadReadCount = 0u;
  uint32_t mixedChainTim5TicksPerUs = HAL_RCC_GetPCLK1Freq() / 1000000u;
  if (mixedChainTim5TicksPerUs == 0u)
  {
	  mixedChainTim5TicksPerUs = 1u;
  }
  uint32_t mixedChainCurrentPeriodTicks = 2500u * mixedChainTim5TicksPerUs;  /* 400 Hz */
  uint32_t mixedChainVoltagePeriodTicks = 250000u * mixedChainTim5TicksPerUs; /* 250 ms */
  uint32_t mixedChainTempPeriodTicks = 250000u * mixedChainTim5TicksPerUs;    /* 250 ms temp service */
  uint32_t mixedChainNextCurrentTick = __HAL_TIM_GET_COUNTER(&htim5);
  uint32_t mixedChainNextVoltageTick = mixedChainNextCurrentTick;
  uint32_t mixedChainNextTempTick = mixedChainNextCurrentTick;


//  cantestFraming();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
//	  while(1)
//	  if(balancingState==0)
//	  	  {
	  SDC_UpdateFlags();
	  AMS_SAFE = SDC_FLAG;
	  if(SDC_FLAG){
		  HAL_GPIO_WritePin(AMS_Fault_GPIO_Port, AMS_Fault_Pin, GPIO_PIN_RESET);
	  } else {
		  HAL_GPIO_WritePin(AMS_Fault_GPIO_Port, AMS_Fault_Pin, GPIO_PIN_SET);
	  }

	  Fan_UpdateFromTemps();
	  Fan_All(FAN_CTRL);
	  Fan_1(FAN_CTRL1);
	  Fan_2(FAN_CTRL2);
	  Fan_3(FAN_CTRL3);
	  Fan_4(FAN_CTRL4);
	  Fan_5(FAN_CTRL5);








	          // Check that the received message is from the charger


		  uint32_t mixedChainNowMs = HAL_GetTick();

		  /*
		   * Keep the mixed chain alive continuously. The ADBMS parts can stop
		   * updating after inactivity/config timeout behavior, so do not rely on
		   * only the startup conversion command.
		   */
		  if ((uint32_t)(mixedChainNowMs - mixedChainLastAdcRestartMs) >= 500u)
		  {
			  BMS2950_StartContinuousCurrentConversion();
			  MixedChain_StartContinuous6830CellConversion();
			  mixedChainLastAdcRestartMs = mixedChainNowMs;
		  }

		  if ((uint32_t)(mixedChainNowMs - mixedChainLastConfigRefreshMs) >= 5000u)
		  {
			  MixedChain_SendAllConfigA(cfgA6830);
			  MixedChain_SendAllConfigB(cfgB6830);
			  BMS2950_StartContinuousCurrentConversion();
			  MixedChain_StartContinuous6830CellConversion();
			  mixedChainLastConfigRefreshMs = mixedChainNowMs;
			  mixedChainLastAdcRestartMs = mixedChainNowMs;
		  }

		  uint32_t mixedChainNowTick = __HAL_TIM_GET_COUNTER(&htim5);

		  if ((int32_t)(mixedChainNowTick - mixedChainNextCurrentTick) >= 0)
		  {
			  Debug_CurrentReadCalls++;
			  MixedChain_Read2950CurrentOnly();
			  CAN_AccuStatTX_400Hz();
			  mixedChainNextCurrentTick += mixedChainCurrentPeriodTicks;
		  }

		  if ((int32_t)(mixedChainNowTick - mixedChainNextVoltageTick) >= 0)
		  {
			  Debug_VoltageReadCalls++;
			  MixedChain_Read6830CellsOnly();
			  SOC_UpdateFromVoltage();
			  Charge_UpdateBalancingAndCurrent(active6830Count, cfgB6830);
			  mixedChainNextVoltageTick += mixedChainVoltagePeriodTicks;

			  if ((MixedChain_6830_LastReadValid[0] == 0u) ||
			      (MixedChain_6830_LastReadValid[1] == 0u) ||
			      (MixedChain_6830_LastReadValid[2] == 0u) ||
			      (MixedChain_6830_LastReadValid[3] == 0u) ||
			      (MixedChain_6830_LastReadValid[4] == 0u))
			  {
				  if (mixedChainBadReadCount < 255u)
				  {
					  mixedChainBadReadCount++;
				  }

				  if (mixedChainBadReadCount >= SDC_ADC_BAD_READ_TRIP_COUNT)
				  {
					  SDC_ADC_CHECK = 1u;
				  }
			  }
			  else
			  {
				  mixedChainBadReadCount = 0u;
				  SDC_ADC_CHECK = 0u;
			  }
		  }

		  if ((int32_t)(mixedChainNowTick - mixedChainNextTempTick) >= 0)
		  {
			  Debug_TempServiceCalls++;
			  MixedChain_Service6830Temps();
			  mixedChainNextTempTick += mixedChainTempPeriodTicks;
		  }

		  if (mixedChainBadReadCount >= 20u)
		  {
			  Debug_MixedChainRecoveryCount++;
			  MixedChain_SendAllConfigA(cfgA6830);
			  MixedChain_SendAllConfigB(cfgB6830);
			  BMS2950_StartContinuousCurrentConversion();
			  MixedChain_StartContinuous6830CellConversion();
			  mixedChainLastConfigRefreshMs = mixedChainNowMs;
			  mixedChainLastAdcRestartMs = mixedChainNowMs;
			  mixedChainNextCurrentTick = __HAL_TIM_GET_COUNTER(&htim5) + mixedChainCurrentPeriodTicks;
			  mixedChainNextVoltageTick = __HAL_TIM_GET_COUNTER(&htim5) + mixedChainVoltagePeriodTicks;
			  mixedChainNextTempTick = __HAL_TIM_GET_COUNTER(&htim5) + mixedChainTempPeriodTicks;
			  mixedChainBadReadCount = 0u;
		  }
		  /* No fixed HAL_Delay here: current sampling is scheduled at 400 Hz. */
//		  ad29Delay_us(2500);






//		  	  adbms_readCell_loop();
//	  	  adbmsReinitMain();
//		  	HAL_Delay(5);
//		  	  adbms_readTempToggle();
//
//	  	  adBms_delayUs(3000);
//	  	CAN_DataTX_1s();
//	  	  }
//	  else
//	  	  {

//	  	  }
//	  	  HAL_Delay(50);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_CSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.CSIState = RCC_CSI_ON;
  RCC_OscInitStruct.CSICalibrationValue = RCC_CSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLL1_SOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 30;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 3;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1_VCIRANGE_3;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1_VCORANGE_WIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_PCLK3;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the programming delay
  */
  __HAL_FLASH_SET_PROGRAM_DELAY(FLASH_PROGRAMMING_DELAY_2);
}

/**
  * @brief Peripherals Common Clock Configuration
  * @retval None
  */
void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Initializes the peripherals clock
  */
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SPI1|RCC_PERIPHCLK_SPI3;
  PeriphClkInitStruct.PLL3.PLL3Source = RCC_PLL3_SOURCE_CSI;
  PeriphClkInitStruct.PLL3.PLL3M = 1;
  PeriphClkInitStruct.PLL3.PLL3N = 64;
  PeriphClkInitStruct.PLL3.PLL3P = 8;
  PeriphClkInitStruct.PLL3.PLL3Q = 2;
  PeriphClkInitStruct.PLL3.PLL3R = 2;
  PeriphClkInitStruct.PLL3.PLL3RGE = RCC_PLL3_VCIRANGE_0;
  PeriphClkInitStruct.PLL3.PLL3VCOSEL = RCC_PLL3_VCORANGE_MEDIUM;
  PeriphClkInitStruct.PLL3.PLL3FRACN = 0;
  PeriphClkInitStruct.PLL3.PLL3ClockOut = RCC_PLL3_DIVP;
  PeriphClkInitStruct.Spi1ClockSelection = RCC_SPI1CLKSOURCE_PLL3P;
  PeriphClkInitStruct.Spi3ClockSelection = RCC_SPI3CLKSOURCE_PLL3P;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */



void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	HAL_GPIO_TogglePin(monStat_GPIO_Port, monStat_Pin); // Toggle Interrupt Rate Indicator Pin
    UpdateEve_MCUtemp = 1;
}

void getMCUTemp(void)
{
	          V_Ref = (float)((V_REF_INT * 4095.0)/ADC_RES[0]);
	          V_Sense = (float)(ADC_RES[1] * V_Ref) / 4095.0;
	          MCUTemperature = (((V_AT_25C - V_Sense) * 1000.0) /AVG_SLOPE) + 25.0;
	          UpdateEve_MCUtemp = 0;

}

void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan,
                               uint32_t RxFifo0ITs)
{

	if(HAL_FDCAN_GetRxFifoFillLevel(&hfdcan1,FDCAN_RX_FIFO0)>0)//MC
	    {
		if (HAL_FDCAN_GetRxMessage(&hfdcan1, FDCAN_RX_FIFO0,
		                                  &RxHeader1, ChargerRxDataA) == HAL_OK)
		      {

			Parse_Charger_Message(ChargerRxDataA);
			chargerRxCount++;  // Watch this in the debugger
		      }



	    }
}

void HAL_TIM_PeriodElapsedCallback (TIM_HandleTypeDef *htim)
{
 	if (htim == &htim4) {
 		all++;
 		canFraming();
 		CAN_DataTX_1s();

// 		canFraming();
//

 	}

 	if (htim == &htim6) {
 	 		az++;
 	 		canFraming();

 	 		CAN_Charger_transmit();

 	// 		HAL_Delay(100);

 	 	}

}

void Fan_All (uint8_t FANCtrl)
{
	if(FANCtrl){
			    HAL_GPIO_WritePin(Fan5Ctrl_GPIO_Port, Fan5Ctrl_Pin, GPIO_PIN_SET);
			    HAL_GPIO_WritePin(Fan4Ctrl_GPIO_Port, Fan4Ctrl_Pin, GPIO_PIN_SET);
		  		HAL_GPIO_WritePin(Fan1Ctrl_GPIO_Port, Fan1Ctrl_Pin, GPIO_PIN_SET);
		  		HAL_GPIO_WritePin(Fan2Ctrl_GPIO_Port, Fan2Ctrl_Pin, GPIO_PIN_SET);
		  		HAL_GPIO_WritePin(Fan3Ctrl_GPIO_Port, Fan3Ctrl_Pin, GPIO_PIN_SET);

		  	  } else {
		  		HAL_GPIO_WritePin(Fan5Ctrl_GPIO_Port, Fan5Ctrl_Pin, GPIO_PIN_RESET);
		  	    HAL_GPIO_WritePin(Fan4Ctrl_GPIO_Port, Fan4Ctrl_Pin, GPIO_PIN_RESET);
		  		HAL_GPIO_WritePin(Fan1Ctrl_GPIO_Port, Fan1Ctrl_Pin, GPIO_PIN_RESET);
		  			  		HAL_GPIO_WritePin(Fan2Ctrl_GPIO_Port, Fan2Ctrl_Pin, GPIO_PIN_RESET);
		  			  		HAL_GPIO_WritePin(Fan3Ctrl_GPIO_Port, Fan3Ctrl_Pin, GPIO_PIN_RESET);

		  	  }
}

void Fan_1 (uint8_t FANCtrl1)
{
	if(FANCtrl1){
	//
		  	  		HAL_GPIO_WritePin(Fan1Ctrl_GPIO_Port, Fan1Ctrl_Pin, GPIO_PIN_SET);
	//
		  	  	  } else {

		  	  		HAL_GPIO_WritePin(Fan1Ctrl_GPIO_Port, Fan1Ctrl_Pin, GPIO_PIN_RESET);

		  	  	  }
}

void Fan_2 (uint8_t FANCtrl2)
{
	if(FAN_CTRL2){

		  	  		HAL_GPIO_WritePin(Fan2Ctrl_GPIO_Port, Fan2Ctrl_Pin, GPIO_PIN_SET);

		  	  	  } else {

		  	  			  		HAL_GPIO_WritePin(Fan2Ctrl_GPIO_Port, Fan2Ctrl_Pin, GPIO_PIN_RESET);

		  	  	  }
}
void Fan_3 (uint8_t FANCtrl3)
{
	if(FAN_CTRL3){

		  	  		HAL_GPIO_WritePin(Fan3Ctrl_GPIO_Port, Fan3Ctrl_Pin, GPIO_PIN_SET);

		  	  	  } else {

		  	  			  		HAL_GPIO_WritePin(Fan3Ctrl_GPIO_Port, Fan3Ctrl_Pin, GPIO_PIN_RESET);HAL_GPIO_WritePin(Fan5Ctrl_GPIO_Port, Fan5Ctrl_Pin, GPIO_PIN_RESET);
		  	  	  }
}
void Fan_4 (uint8_t FANCtrl4)
{
	if(FAN_CTRL4){
		  	  		  HAL_GPIO_WritePin(Fan4Ctrl_GPIO_Port, Fan4Ctrl_Pin, GPIO_PIN_SET);

		  	  	  } else {
		  	  		  HAL_GPIO_WritePin(Fan4Ctrl_GPIO_Port, Fan4Ctrl_Pin, GPIO_PIN_RESET);

		  	  	  }
}
void Fan_5 (uint8_t FANCtrl5)
{
	if(FAN_CTRL5){

		  	  		HAL_GPIO_WritePin(Fan5Ctrl_GPIO_Port, Fan5Ctrl_Pin, GPIO_PIN_SET);
		  	  	  } else {

		  	  			  		HAL_GPIO_WritePin(Fan5Ctrl_GPIO_Port, Fan5Ctrl_Pin, GPIO_PIN_RESET);
		  	  	  }
}


void CAN_Charger_transmit(void)
{
	uint16_t chargerCurrent = (Charge_EN != 0u) ? AMS_Charg_I : 0u;

	ChargerTxData[0] = (AMS_Charg_V >> 8) & 0xFF;   // Voltage High
	ChargerTxData[1] = AMS_Charg_V & 0xFF;          // Voltage Low

	ChargerTxData[2] = (chargerCurrent >> 8) & 0xFF;   // Current High
	ChargerTxData[3] = chargerCurrent & 0xFF;          // Current Low

	ChargerTxData[4] = (Charge_EN != 0u) ? 0x00u : 0x01u;   // 0 = Start Charging, 1 = Stop Charging

	ChargerTxData[5] = 0x00;
	ChargerTxData[6] = 0x00;
	ChargerTxData[7] = 0x00;

	if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan1) > 0)
	{
		if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &TxHeader1,  ChargerTxData) != HAL_OK)
		{
			/* Do not stop BMS acquisition if one charger command frame is missed. */
		}

	}
}



/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
