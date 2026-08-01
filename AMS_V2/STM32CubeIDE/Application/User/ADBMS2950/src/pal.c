/**
********************************************************************************
*
* @file:    pal.c
*
* @brief:   This file contains the pal function implementation.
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

/*! \addtogroup Platform_Abstracion_Layer
*  @{
*/
#include <pal.h>
#include "main.h"
#define WAKEUP_DELAY 1                          /* BMS ic wakeup delay ms*/

#ifdef MBED
extern SPI spi;
extern Timer timer;
extern DigitalOut chip_select;

/**
 *******************************************************************************
 * Function: Delay_ms
 * @brief Delay mili second
 *
 * @details This function insert delay in ms.
 *
 * Parameters:
 * @param [in]  delay   Delay_ms
 *
 * @return None
 *
 *******************************************************************************
*/
void Delay_ms(uint32_t delay)
{
  wait_ms((int)delay);
}

/**
 *******************************************************************************
 * Function: Delay_us
 * @brief Delay micro second
 *
 * @details This function insert delay in us.
 *
 * Parameters:
 * @param [in]	delay	Delay_us
 *
 * @return None
 *
 *******************************************************************************
*/ 
void Delay_us(uint32_t delay) 
{
    wait_us((int)delay);
}

/**
 *******************************************************************************
 * Function: adBmsCsLow
 * @brief Select chip select low
 *
 * @details This function does spi chip select low.
 *
 * @return None
 *
 *******************************************************************************
*/
void adBmsCsLow()
{
  spi.lock();
  chip_select = 0;
}

/**
 *******************************************************************************
 * Function: adBmsCsHigh
 * @brief Select chip select High
 *
 * @details This function does spi chip select high.
 *
 * @return None
 *
 *******************************************************************************
*/
void adBmsCsHigh()
{
  chip_select = 1;
  spi.unlock();
}

/**
 *******************************************************************************
 * Function: spiWriteBytes
 * @brief Writes an array of bytes out of the SPI port.
 *
 * @details This function wakeup bms ic in IsoSpi mode send dumy byte data in spi line..
 *
 * @param [in]  *tx_Data    Tx data pointer
 *
 * @param [in]   size       Numberof bytes to be send on the SPI line
 *
 * @return None
 *
 *******************************************************************************
*/
void spiWriteBytes(uint8_t *tx_data, uint16_t size)
{
  uint8_t rx_data[size];
  spi.write((char *)tx_data, size ,(char *)rx_data, size);
}

/**
 *******************************************************************************
 * Function: spiWriteReadBytes
 * @brief Writes and read a set number of bytes using the SPI port.
 *
 * @details This function writes and read a set number of bytes using the SPI port.
 *
 * @param [in]  *tx_data    Tx data pointer
 *
 * @param [in]  *rx_data    Rx data pointer
 *
 * @param [in]  size            Data size
 *
 * @return None
 *
 *******************************************************************************
*/
void spiWriteReadBytes
(
uint8_t *tx_data,                   /*array of data to be written on SPI port*/
uint8_t *rx_data,                   /*Input: array that will store the data read by the SPI port*/
uint16_t size                       /*Option: number of bytes*/
)
{
  uint16_t data_size = (4 + size);
  uint8_t cmd[data_size];
  memcpy(&cmd[0], &tx_data[0], 4); /* dst, src, size */
  spi.write((char *)cmd, data_size ,(char *)cmd, data_size);
  memcpy(&rx_data[0], &cmd[4], size); /* dst, src, size */
}

/**
 *******************************************************************************
 * Function: spiReadBytes
 * @brief Read number of bytes using the SPI port.
 *
 * @details This function Read a set number of bytes using the SPI port.
 *
 * @param [in]  *rx_data    Rx data pointer
 *
 * @param [in]  size        Data size
 *
 * @return None
 *
 *******************************************************************************
*/
void spiReadBytes(uint8_t *rx_data, uint16_t size)
{
  uint8_t tx_data[size];
  for(uint8_t i=0; i < size; i++)
  {
    tx_data[i] = 0xFF;
  }
  spi.write((char *)tx_data, size ,(char *)rx_data, size);
}

/**
 *******************************************************************************
 * Function: startTimer()
 * @brief Start timer
 *
 * @details This function start the timer.
 *
 * @return None
 *
 *******************************************************************************
*/
void startTimer()
{
  timer.start();
}

/**
 *******************************************************************************
 * Function: stopTimer()
 * @brief Stop timer
 *
 * @details This function stop the timer.
 *
 * @return None
 *
 *******************************************************************************
*/
void stopTimer()
{
  timer.stop();
}

/**
 *******************************************************************************
 * Function: getTimCount()
 * @brief Get Timer Count Value
 *
 * @details This function return the timer count value.
 *
 * @return tim_count
 *
 *******************************************************************************
*/
uint32_t getTimCount()
{
  uint32_t count = 0;
  count = timer.read_us();
  timer.reset();
  return(count);
}

/**
 *******************************************************************************
 * Function: adBmsRawWriteRead
 * @brief write and read raw
 *
 * @details This function wakeup thr bms ic using chip select.
 *
 * @param [in]	total_ic	Total_ic
 *
 * @return None
 *
 *******************************************************************************
*/
void adBmsRawWriteRead(uint8_t total_ic, uint8_t *tx_data, uint8_t *rx_data, uint8_t size)
{
  adBmsCsLow();
  //HAL_SPI_Transmit(spi1, tx_data, 4, SPI_TIME_OUT);
  //HAL_SPI_Receive(spi1, rx_data, size, SPI_TIME_OUT);
  spiWriteReadBytes(tx_data, rx_data, size);
  adBmsCsHigh();
}

#else /* not MBED */

#include "main.h"
#include "stm32h5xx_hal.h"
#include "stm32h5xx_hal_tim.h"
#include "stm32h5xx_it.h"

extern SPI_HandleTypeDef hspi1;                     /* Mcu dependent SPI1 handler */
extern SPI_HandleTypeDef hspi3;                     /* Mcu dependent SPI3 handler */
//extern SPI_HandleTypeDef hspi5;                     /* Mcu dependent SPI5 handler */
extern TIM_HandleTypeDef htim2;                     /* Mcu dependent TIM2 handler */
extern TIM_HandleTypeDef htim5;                     /* Mcu dependent TIM5 handler */

#define SPI_TIME_OUT HAL_MAX_DELAY                  /* SPI Time out delay                   */
#define BMS_CS_PIN CS1_Pin               /* Mcu dependent BMS chip select        */
/* #define BMS_CS_PIN CS2_Pin */
#define BMS_GPIO_PORT CS1_GPIO_Port      /* Mcu dependent BMS chip select port   */
/* #define BMS_GPIO_PORT CS2_GPIO_Port */

SPI_HandleTypeDef       *spi1   = &hspi1;           /* MUC SPI handler for BMS chain */
/* SPI_HandleTypeDef       *spi1   = &hspi3; */
//SPI_HandleTypeDef       *spi5   = &hspi5;           /* MUC SPI5 Handler  */
TIM_HandleTypeDef       *tim2   = &htim2;           /* MUC TIM2 Handler  */
TIM_HandleTypeDef       *tim5   = &htim5;           /* MUC TIM5 Handler  */

/**
 *******************************************************************************
 * Function: Delay_ms
 * @brief Delay mili second
 *
 * @details This function insert delay in ms.
 *
 * Parameters:
 * @param [in]  delay   Delay_ms
 *
 * @return None
 *
 *******************************************************************************
*/
void ad29Delay_ms(uint32_t delay)
{
//  HAL_Delay(delay);
	__HAL_TIM_SET_COUNTER(&htim2, 0);
	HAL_TIM_Base_Start(&htim2);
	while(__HAL_TIM_GetCounter(&htim2) < delay*1000);
	HAL_TIM_Base_Stop(&htim2);
}

/**
 *******************************************************************************
 * Function: Delay_us
 * @brief Delay micro second
 *
 * @details This function insert delay in us.
 *
 * Parameters:
 * @param [in]	delay	Delay_us
 *
 * @return None
 *
 *******************************************************************************
*/ 
void ad29Delay_us(uint32_t delay)
{
  __HAL_TIM_SET_COUNTER(&htim2, 0);
  HAL_TIM_Base_Start(&htim2);
  while(__HAL_TIM_GetCounter(&htim2) < delay);
  HAL_TIM_Base_Stop(&htim2);
//	HAL_Delay(delay);
}

/**
 *******************************************************************************
 * Function: adBmsCsLow
 * @brief Select chip select low
 *
 * @details This function does spi chip select low.
 *
 * @return None
 *
 *******************************************************************************
*/
void ad29BmsCsLow()
{
  HAL_GPIO_WritePin(BMS_GPIO_PORT, BMS_CS_PIN, GPIO_PIN_RESET);
}

/**
 *******************************************************************************
 * Function: adBmsCsHigh
 * @brief Select chip select High
 *
 * @details This function does spi chip select high.
 *
 * @return None
 *
 *******************************************************************************
*/
void ad29BmsCsHigh()
{
  HAL_GPIO_WritePin(BMS_GPIO_PORT, BMS_CS_PIN, GPIO_PIN_SET);
}

/**
 *******************************************************************************
 * Function: spiWriteBytes
 * @brief Writes an array of bytes out of the SPI port.
 *
 * @details This function sends the byte data into spi mosi line.
 *
 * @param [in]  *tx_Data    Tx data pointer
 *
 * @param [in]  size            Numberof bytes to be send on the SPI line
 *
 * @return None
 *
 *******************************************************************************
*/
void ad29spiWriteBytes(uint8_t *tx_data, uint16_t size)
{
  HAL_SPI_Transmit(spi1, tx_data, size, SPI_TIME_OUT); /* SPI1 , data, size, timeout */
}

/**
 *******************************************************************************
 * Function: spiWriteReadBytes
 * @brief Writes and read a set number of bytes using the SPI port.
 *
 * @details This function writes and read a set number of bytes into spi port.
 *
 * @param [in]  *tx_data    Tx data pointer
 *
 * @param [in]  *rx_data    Rx data pointer
 *
 * @param [in]  size            Data size
 *
 * @return None
 *
 *******************************************************************************
*/
void ad29spiWriteReadBytes(uint8_t *tx_data, uint8_t *rx_data, uint16_t size)
{
  HAL_SPI_Transmit(spi1, tx_data, 4, SPI_TIME_OUT);
  HAL_SPI_Receive(spi1, rx_data, size, SPI_TIME_OUT);
}

/**
 *******************************************************************************
 * Function: spiReadBytes
 * @brief Read number of bytes using the SPI port.
 *
 * @details This function Read a set number of bytes spi miso line.
 *
 * @param [in]  *rx_data    Rx data pointer
 *
 * @param [in]  size            Data size
 *
 * @return None
 *
 *******************************************************************************
*/
void ad29spiReadBytes(uint8_t *rx_data, uint16_t size)
{
  HAL_SPI_Receive(spi1, rx_data, size, SPI_TIME_OUT);
}

/**
 *******************************************************************************
 * Function: adBmsRawWriteRead
 * @brief write and read raw
 *
 * @details This function wakeup thr bms ic using chip select.
 *
 * @param [in]	total_ic	Total_ic
 *
 * @return None
 *
 *******************************************************************************
*/
void ad29BmsRawWriteRead(uint8_t total_ic, uint8_t *tx_data, uint8_t *rx_data, uint8_t size)
{
  ad29BmsCsLow();
  HAL_SPI_Transmit(spi1, tx_data, 4, SPI_TIME_OUT);
  HAL_SPI_Receive(spi1, rx_data, size, SPI_TIME_OUT);
  ad29BmsCsHigh();
}

/**
 *******************************************************************************
 * Function: startTimer()
 * @brief Start timer
 *
 * @details This function start the timer.
 *
 * @return None
 *
 *******************************************************************************
*/
void ad29startTimer()
{
  HAL_TIM_Base_Start(tim2);
   __HAL_TIM_SetCounter(tim2, 0);
}

/**
 *******************************************************************************
 * Function: stopTimer()
 * @brief Stop timer
 *
 * @details This function stop the timer.
 *
 * @return None
 *
 *******************************************************************************
*/
void ad29stopTimer()
{
  __HAL_TIM_SetCounter(tim2, 0); /* Reset timer value */
  HAL_TIM_Base_Stop(tim2);
}

/**
 *******************************************************************************
 * Function: getTimCount()
 * @brief Get Timer Count Value
 *
 * @details This function return the timer count value.
 *
 * @return tim_count
 *
 *******************************************************************************
*/
uint32_t ad29getTimCount()
{
  volatile uint32_t count = 0;
  count = __HAL_TIM_GetCounter(tim2);
  __HAL_TIM_SetCounter(tim2, 0);
  return(count);
}
#endif /* MBED */

/**
 *******************************************************************************
 * Function: adBmsWakeupIc
 * @brief Wakeup bms ic using chip select
 *
 * @details This function wakeup thr bms ic using chip select.
 *
 * @param [in]  total_ic    Total_ic
 *
 * @return None
 *
 *******************************************************************************
*/
void ad29BmsWakeupIc(uint8_t total_ic)
{
  for (uint8_t ic = 0; ic < total_ic; ic++)
  {
    ad29BmsCsLow();
#ifdef WAKEUP_us
    ad29Delay_us(WAKEUP_us_DELAY);
#else
    Delay_ms(WAKEUP_DELAY);
#endif
    ad29BmsCsHigh();
#ifdef WAKEUP_us
    ad29Delay_us(WAKEUP_us_DELAY);
#else
    Delay_ms(WAKEUP_DELAY);
#endif
  }
}


/**
 *******************************************************************************
 * Function: GPIO_WritePin
 * @brief Write GPIO SET/RESET  to GPIO pin on given GPIO port
 *
 * @details This function writes and read a set number of bytes into spi port.
 *
 * @param [in]	*GPIOx	        GPIO_TypeDef pointer (e.g.GPIOA,GPIOB)
 *
 * @param [in]	GPIO_Pin	GPIO  pin number 
 *
 * @param [in]	PinState        specifies the value to be written to the selected bit.
  *                             This parameter can be one of the GPIO_PinState enum values:
  *                             @arg GPIO_PIN_RESET: to clear the port pin
  *                             @arg GPIO_PIN_SET: to set the port pin
 *
 * @return None
 *
 *******************************************************************************
*/
 void GPIO_WritePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState)
{
    HAL_GPIO_WritePin(GPIOx, GPIO_Pin, PinState);                       /*!< Set GPIO pin to PinState */
}

/**
*******************************************************************************
* Function: spiTransmit
* @brief SPI transmit bytes function with chip select control
*
* @details This function pulls the chip select low and writes given data to SPI port and pulls chip select high.
*
* @param [in]	*hspi	SPI_HandleTypeDef pointer
*
* @param [in]	*tx_data	Tx data pointer
*
* @param [in]	size	        Data size
*
* @param [in]	CS_GPIO_PORT	GPIO_TypeDef pointer (e.g.GPIOA,GPIOB)
*
* @param [in]	CS_GPIO_Pin	GPIO  pin number 
*
* @return None
*
*******************************************************************************
*/
void ad29spiTransmit(SPI_HandleTypeDef *hspi,uint8_t *tx_data, uint16_t size,GPIO_TypeDef* CS_GPIO_PORT, uint16_t CS_GPIO_Pin)
{
  HAL_GPIO_WritePin(CS_GPIO_PORT, CS_GPIO_Pin, GPIO_PIN_RESET);         /*!< Pull CS pin low */
  HAL_SPI_Transmit(hspi, tx_data, size, HAL_MAX_DELAY);                  /*!< Transmit data over spi */
  HAL_GPIO_WritePin(CS_GPIO_PORT, CS_GPIO_Pin, GPIO_PIN_SET);           /*!< Pull CS pin high */

}

/**
*******************************************************************************
* Function: spiTransmitReceive
* @brief SPI transmit and receive bytes function with chip select control
*
* @details This function pulls the chip select low and writes and reads data through SPI port and pulls chip select high.
*
* @param [in]	*hspi	SPI_HandleTypeDef pointer
*
* @param [in]	*tx_data	Tx data pointer
*
* @param [in]	*rx_data	Rx data pointer
*
* @param [in]	size	        Data size
*
* @param [in]	CS_GPIO_PORT	GPIO_TypeDef pointer (e.g.GPIOA,GPIOB)
*
* @param [in]	CS_GPIO_Pin	GPIO  pin number 
*
* @return None
*
*******************************************************************************
*/
void ad29spiTransmitReceive(SPI_HandleTypeDef *hspi,uint8_t *tx_data, uint8_t *rx_data ,uint16_t size,GPIO_TypeDef* CS_GPIO_PORT, uint16_t CS_GPIO_Pin)
{
  HAL_GPIO_WritePin(CS_GPIO_PORT, CS_GPIO_Pin, GPIO_PIN_RESET);         /*!< Pull CS pin low */
  HAL_SPI_TransmitReceive(hspi, tx_data, rx_data, size, HAL_MAX_DELAY); /*!< Transmit and receive data over spi */
  HAL_GPIO_WritePin(CS_GPIO_PORT, CS_GPIO_Pin, GPIO_PIN_SET);           /*!< Pull CS pin high */
}

/**
*******************************************************************************
* Function: spiReceive
* @brief SPI receive bytes function with chip select control
*
* @details This function pulls the chip select low and reads data from SPI port and pulls chip select high.
*
* @param [in]	*hspi	SPI_HandleTypeDef pointer
*
* @param [in]	*rx_data	Rx data pointer
*
* @param [in]	size	        Data size
*
* @param [in]	CS_GPIO_PORT	GPIO_TypeDef pointer (e.g.GPIOA,GPIOB)
*
* @param [in]	CS_GPIO_Pin	GPIO  pin number 
*
* @return None
*
*******************************************************************************
*/
void ad29spiReceive(SPI_HandleTypeDef *hspi,uint8_t *rx_data, uint16_t size,GPIO_TypeDef* CS_GPIO_PORT, uint16_t CS_GPIO_Pin)
{
  HAL_GPIO_WritePin(CS_GPIO_PORT, CS_GPIO_Pin, GPIO_PIN_RESET);         /*!< Pull CS pin low */
  HAL_SPI_Receive(hspi, rx_data, size, HAL_MAX_DELAY);                  /*!< Receive data over spi */
  HAL_GPIO_WritePin(CS_GPIO_PORT, CS_GPIO_Pin, GPIO_PIN_SET);           /*!< Pull CS pin high */

}

/** @}*/
