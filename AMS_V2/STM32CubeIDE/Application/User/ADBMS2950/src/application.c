/**
********************************************************************************
*
* @file:    application.c
*
* @brief:   This file contains the application test cases.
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
/*============= I N C L U D E S =============*/
/*============== D E F I N E S ===============*/
/*============= E X T E R N A L S ============*/
/*============= E N U M E R A T O R S ============*/

#include <adi_2950.h>
#include <pal.h>
#include <print_result.h>
#include "adbms2950.h"
#include "main.h"
#include <string.h>

/* #include "adBms_Application.h" */

#include "common.h"

/* #include "adBms6830CmdList.h" */
/* #include "mcuWrapper.h" */
/* #include "serialPrintResult.h" */
/* #include "adBms6830CmdList.h" */
/* #include "adBms6830GenericType.h" */

#ifdef MBED
extern Serial pc;
#endif /* MBED */
extern float TS_Current;

extern void adbms_init_loop(void);
/**
*******************************************************************************
* @brief Setup Variables
* The following variables can be modified to configure the software.
*******************************************************************************
*/

#define TOTAL_IC_2950 1
cell_asic_29 IC2950[TOTAL_IC_2950];
int loop_measurment_count = 10;      /* Loop measurment count (default count)*/
int loop_measurment_time = 1;        /* milliseconds(mS)*/
//int loop_count = 0;

#define MIXED_CHAIN_ADBMS2950_IC  1u
#define MIXED_CHAIN_MAX_ADBMS6830_IC  5u
#define MIXED_CHAIN_ADBMS6830_IC  MIXED_CHAIN_MAX_ADBMS6830_IC
#define MIXED_CHAIN_MAX_TOTAL_IC      (MIXED_CHAIN_ADBMS2950_IC + MIXED_CHAIN_MAX_ADBMS6830_IC)
#define MIXED_CHAIN_TOTAL_IC      MIXED_CHAIN_MAX_TOTAL_IC
#define MIXED_CHAIN_DATA_BYTES    6u
#define MIXED_CHAIN_PACKET_BYTES  8u
#define MIXED_CHAIN_CMD_BYTES     4u

/* cell_asic IC6830[MIXED_CHAIN_ADBMS6830_IC]; */

/*
 * Physical daisy-chain slot map used by the mixed-chain helper functions.
 *
 * Current hardware order:
 *   MCU -> ADBMS6830[0] -> ADBMS6830[1] -> ... -> ADBMS2950
 *
 * Slot 0 follows the ADI example-code convention: IC index 0 is the device
 * nearest the MCU. The SPI write frame is transmitted from the farthest slot
 * down to slot 0, because the first data packet shifted into a daisy chain is
 * latched by the last physical IC.
 */
#define MIXED_CHAIN_ADBMS6830_SLOT0 0u
#define MIXED_CHAIN_ADBMS6830_SLOT1 1u
#define MIXED_CHAIN_ADBMS6830_SLOT2 2u
#define MIXED_CHAIN_ADBMS6830_SLOT3 3u
#define MIXED_CHAIN_ADBMS6830_SLOT4 4u
#define MIXED_CHAIN_ADBMS2950_RX_SLOT  0u

static const uint8_t mixed_chain_adbms6830_slots[MIXED_CHAIN_ADBMS6830_IC] =
{
  MIXED_CHAIN_ADBMS6830_SLOT0,
  MIXED_CHAIN_ADBMS6830_SLOT1,
  MIXED_CHAIN_ADBMS6830_SLOT2,
  MIXED_CHAIN_ADBMS6830_SLOT3,
  MIXED_CHAIN_ADBMS6830_SLOT4
};

static uint8_t mixed_chain_6830_configa_payloads[MIXED_CHAIN_ADBMS6830_IC][MIXED_CHAIN_DATA_BYTES];
static uint8_t mixed_chain_6830_configb_payloads[MIXED_CHAIN_ADBMS6830_IC][MIXED_CHAIN_DATA_BYTES];
static uint8_t mixed_chain_6830_configa_payload_valid[MIXED_CHAIN_ADBMS6830_IC];
static uint8_t mixed_chain_6830_configb_payload_valid[MIXED_CHAIN_ADBMS6830_IC];
static uint8_t mixed_chain_normal_configa_payloads[MIXED_CHAIN_ADBMS6830_IC][MIXED_CHAIN_DATA_BYTES];
static uint8_t mixed_chain_normal_configa_payload_valid[MIXED_CHAIN_ADBMS6830_IC];

uint8_t MixedChain_Active6830Count = 5u;
int16_t MixedChain_6830_CellCodes[MIXED_CHAIN_MAX_ADBMS6830_IC][16];
uint8_t MixedChain_LastReadPackets[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_PACKET_BYTES];
uint8_t MixedChain_LastReadPecError[MIXED_CHAIN_TOTAL_IC];
uint8_t MixedChain_LastReadCmdCounter[MIXED_CHAIN_TOTAL_IC];
uint8_t MixedChain_6830_LastRxSlot[MIXED_CHAIN_MAX_ADBMS6830_IC] =
{
  MIXED_CHAIN_ADBMS6830_SLOT0,
  MIXED_CHAIN_ADBMS6830_SLOT1,
  MIXED_CHAIN_ADBMS6830_SLOT2,
  MIXED_CHAIN_ADBMS6830_SLOT3,
  MIXED_CHAIN_ADBMS6830_SLOT4
};
uint8_t MixedChain_6830_LastReadValid[MIXED_CHAIN_MAX_ADBMS6830_IC];
uint8_t MixedChain_2950_LastRxSlot = MIXED_CHAIN_ADBMS2950_RX_SLOT;
uint8_t MixedChain_2950_LastReadValid = 0u;
uint8_t MixedChain_DebugNonzeroMask[4];
uint8_t MixedChain_DebugPecOkMask[4];
uint32_t MixedChain_2950_LastCurrentCode = 0u;
float MixedChain_2950_LastCurrentA = 0.0f;
uint8_t MixedChain_6830_TempMuxIndex = 0u;
uint8_t MixedChain_6830_TempReadValid[MIXED_CHAIN_MAX_ADBMS6830_IC];

static SEG_PARAMS *mixed_chain_seg_params[MIXED_CHAIN_MAX_ADBMS6830_IC] =
{
  &SEG1,
  &SEG2,
  &SEG3,
  &SEG4,
  &SEG5
};

static uint8_t mixed_chain_total_ic(void)
{
  return (uint8_t)(MIXED_CHAIN_ADBMS2950_IC + MixedChain_Active6830Count);
}

static uint8_t mixed_chain_get_2950_chain_slot(void)
{
  return MixedChain_Active6830Count;
}

static uint8_t mixed_chain_get_2950_rx_slot(void)
{
  /*
   * Hardware order: MCU -> ADBMS6830... -> ADBMS2950.
   * Keep 2950 as the last logical slot for the active chain length.
   */
  return mixed_chain_get_2950_chain_slot();
}

static uint8_t mixed_chain_get_6830_rx_slot(uint8_t adbms6830_index)
{
  return adbms6830_index;
}

void MixedChain_SetActive6830Count(uint8_t active_count)
{
  if (active_count > MIXED_CHAIN_MAX_ADBMS6830_IC)
  {
    active_count = MIXED_CHAIN_MAX_ADBMS6830_IC;
  }

  MixedChain_Active6830Count = active_count;
}

static void mixed_chain_copy_payload(uint8_t payloads[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_DATA_BYTES],
                                     uint8_t chain_slot,
                                     const uint8_t payload[MIXED_CHAIN_DATA_BYTES])
{
  if (chain_slot < MIXED_CHAIN_TOTAL_IC)
  {
    memcpy(payloads[chain_slot], payload, MIXED_CHAIN_DATA_BYTES);
  }
}

static uint8_t mixed_chain_all_payloads_valid(uint8_t valid[MIXED_CHAIN_ADBMS6830_IC])
{
  for (uint8_t ic = 0u; ic < MixedChain_Active6830Count; ic++)
  {
    if (valid[ic] == 0u)
    {
      return 0u;
    }
  }

  return 1u;
}

void MixedChain_Set6830ConfigAPayload(uint8_t adbms6830_index,
                                      uint8_t payload[MIXED_CHAIN_DATA_BYTES])
{
  if (adbms6830_index < MIXED_CHAIN_ADBMS6830_IC)
  {
    memcpy(mixed_chain_6830_configa_payloads[adbms6830_index], payload, MIXED_CHAIN_DATA_BYTES);
    mixed_chain_6830_configa_payload_valid[adbms6830_index] = 1u;
  }
}

void MixedChain_Set6830ConfigBPayload(uint8_t adbms6830_index,
                                      uint8_t payload[MIXED_CHAIN_DATA_BYTES])
{
  if (adbms6830_index < MIXED_CHAIN_ADBMS6830_IC)
  {
    memcpy(mixed_chain_6830_configb_payloads[adbms6830_index], payload, MIXED_CHAIN_DATA_BYTES);
    mixed_chain_6830_configb_payload_valid[adbms6830_index] = 1u;
  }
}

void MixedChain_SendCommand(uint8_t command[2])
{
  uint8_t frame[MIXED_CHAIN_CMD_BYTES];
  uint16_t cmd_pec;
  uint8_t total_ic = mixed_chain_total_ic();

  frame[0] = command[0];
  frame[1] = command[1];
  cmd_pec = Pec15_Calc(2, frame);
  frame[2] = (uint8_t)(cmd_pec >> 8);
  frame[3] = (uint8_t)(cmd_pec);

  ad29BmsWakeupIc(total_ic);
  /* adBmsWakeupIc(MIXED_CHAIN_TOTAL_IC); */
  ad29BmsCsLow();
  /* adBmsCsLow(); */
  ad29spiWriteBytes(frame, MIXED_CHAIN_CMD_BYTES);
  /* spiWriteBytes(MIXED_CHAIN_CMD_BYTES, frame); */
  ad29BmsCsHigh();
  /* adBmsCsHigh(); */
}

static void mixed_chain_read_packets_count(uint8_t command[2],
                                           uint8_t packet_count,
                                           uint8_t packets[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_PACKET_BYTES],
                                           uint8_t pec_error[MIXED_CHAIN_TOTAL_IC],
                                           uint8_t cmd_counter[MIXED_CHAIN_TOTAL_IC])
{
  uint8_t frame[MIXED_CHAIN_CMD_BYTES];
  uint8_t raw[MIXED_CHAIN_TOTAL_IC * MIXED_CHAIN_PACKET_BYTES];
  uint16_t cmd_pec;
  uint16_t received_pec;
  uint16_t calculated_pec;
  uint8_t total_ic = mixed_chain_total_ic();

  if (packet_count > MIXED_CHAIN_TOTAL_IC)
  {
    packet_count = MIXED_CHAIN_TOTAL_IC;
  }

  frame[0] = command[0];
  frame[1] = command[1];
  cmd_pec = Pec15_Calc(2, frame);
  frame[2] = (uint8_t)(cmd_pec >> 8);
  frame[3] = (uint8_t)(cmd_pec);

  ad29BmsWakeupIc(total_ic);
  /* adBmsWakeupIc(MIXED_CHAIN_TOTAL_IC); */
  ad29BmsCsLow();
  /* adBmsCsLow(); */
  ad29spiWriteReadBytes(frame, raw, (uint16_t)(packet_count * MIXED_CHAIN_PACKET_BYTES));
  /* spiWriteReadBytes(frame, raw, sizeof(raw)); */
  ad29BmsCsHigh();
  /* adBmsCsHigh(); */

  for (uint8_t chain_slot = 0u; chain_slot < packet_count; chain_slot++)
  {
    memcpy(packets[chain_slot],
           &raw[chain_slot * MIXED_CHAIN_PACKET_BYTES],
           MIXED_CHAIN_PACKET_BYTES);
    memcpy(MixedChain_LastReadPackets[chain_slot],
           packets[chain_slot],
           MIXED_CHAIN_PACKET_BYTES);

    cmd_counter[chain_slot] = (uint8_t)(packets[chain_slot][6] >> 2);
    received_pec = (uint16_t)(((packets[chain_slot][6] & 0x03u) << 8) |
                              packets[chain_slot][7]);
    calculated_pec = pec10_calc(true, MIXED_CHAIN_DATA_BYTES, packets[chain_slot]);
    pec_error[chain_slot] = (received_pec == calculated_pec) ? 0u : 1u;
  }

  for (uint8_t chain_slot = packet_count; chain_slot < MIXED_CHAIN_TOTAL_IC; chain_slot++)
  {
    memset(packets[chain_slot], 0, MIXED_CHAIN_PACKET_BYTES);
    memset(MixedChain_LastReadPackets[chain_slot], 0, MIXED_CHAIN_PACKET_BYTES);
    pec_error[chain_slot] = 1u;
    cmd_counter[chain_slot] = 0u;
  }
}

void MixedChain_ReadPackets(uint8_t command[2],
                            uint8_t packets[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_PACKET_BYTES],
                            uint8_t pec_error[MIXED_CHAIN_TOTAL_IC],
                            uint8_t cmd_counter[MIXED_CHAIN_TOTAL_IC])
{
  mixed_chain_read_packets_count(command,
                                 mixed_chain_total_ic(),
                                 packets,
                                 pec_error,
                                 cmd_counter);
}

void MixedChain_SendWritePayloads(uint8_t command[2],
                                  uint8_t payloads[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_DATA_BYTES])
{
  uint8_t frame[MIXED_CHAIN_CMD_BYTES + (MIXED_CHAIN_TOTAL_IC * MIXED_CHAIN_PACKET_BYTES)];
  uint16_t cmd_pec;
  uint16_t data_pec;
  uint8_t frame_index = 0u;
  uint8_t total_ic = mixed_chain_total_ic();

  frame[frame_index++] = command[0];
  frame[frame_index++] = command[1];
  cmd_pec = Pec15_Calc(2, frame);
  frame[frame_index++] = (uint8_t)(cmd_pec >> 8);
  frame[frame_index++] = (uint8_t)(cmd_pec);

  for (uint8_t current_ic = total_ic; current_ic > 0u; current_ic--)
  {
    uint8_t chain_slot = (uint8_t)(current_ic - 1u);

    memcpy(&frame[frame_index], payloads[chain_slot], MIXED_CHAIN_DATA_BYTES);
    frame_index = (uint8_t)(frame_index + MIXED_CHAIN_DATA_BYTES);

    data_pec = pec10_calc(false, MIXED_CHAIN_DATA_BYTES, payloads[chain_slot]);
    frame[frame_index++] = (uint8_t)(data_pec >> 8);
    frame[frame_index++] = (uint8_t)(data_pec);
  }

  ad29BmsWakeupIc(total_ic);
  /* adBmsWakeupIc(MIXED_CHAIN_TOTAL_IC); */
  ad29BmsCsLow();
  /* adBmsCsLow(); */
  ad29spiWriteBytes(frame, frame_index);
  /* spiWriteBytes(sizeof(frame), frame); */
  ad29BmsCsHigh();
  /* adBmsCsHigh(); */
}

void MixedChain_SendPayloadToSlot(uint8_t command[2],
                                  uint8_t chain_slot,
                                  uint8_t payload[MIXED_CHAIN_DATA_BYTES])
{
  uint8_t payloads[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_DATA_BYTES] = {0};

  /*
   * Use this only for write commands that are ignored by the other devices in
   * the chain. For shared write commands such as WRCFGA/WRCFGB, use
   * MixedChain_SendWritePayloads(), MixedChain_SendAllConfigA(), or
   * MixedChain_SendAllConfigB(), because every IC latches one payload packet.
   */
  mixed_chain_copy_payload(payloads, chain_slot, payload);
  MixedChain_SendWritePayloads(command, payloads);
}

void MixedChain_Send2950Payload(uint8_t command[2],
                                uint8_t payload[MIXED_CHAIN_DATA_BYTES])
{
  MixedChain_SendPayloadToSlot(command, mixed_chain_get_2950_chain_slot(), payload);
}

void MixedChain_Send6830Payload(uint8_t command[2],
                                uint8_t adbms6830_index,
                                uint8_t payload[MIXED_CHAIN_DATA_BYTES])
{
  if (adbms6830_index < MIXED_CHAIN_ADBMS6830_IC)
  {
    MixedChain_SendPayloadToSlot(command, mixed_chain_adbms6830_slots[adbms6830_index], payload);
  }
}

void MixedChain_Send2950ConfigA(void)
{
  if (mixed_chain_all_payloads_valid(mixed_chain_6830_configa_payload_valid) != 0u)
  {
    MixedChain_SendAllConfigA(mixed_chain_6830_configa_payloads);
  }
}

void MixedChain_Send2950ConfigB(void)
{
  if (mixed_chain_all_payloads_valid(mixed_chain_6830_configb_payload_valid) != 0u)
  {
    MixedChain_SendAllConfigB(mixed_chain_6830_configb_payloads);
  }
}

void MixedChain_SendAllConfigA(uint8_t adbms6830_payloads[MIXED_CHAIN_ADBMS6830_IC][MIXED_CHAIN_DATA_BYTES])
{
  uint8_t payloads[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_DATA_BYTES] = {0};
  uint8_t command[2] = {0x00, 0x01};

  adBms2950CreateConfiga(MIXED_CHAIN_ADBMS2950_IC, &IC2950[0]);
  mixed_chain_copy_payload(payloads, mixed_chain_get_2950_chain_slot(), IC2950[0].configa.tx_data);

  for (uint8_t ic = 0u; ic < MixedChain_Active6830Count; ic++)
  {
    memcpy(mixed_chain_normal_configa_payloads[ic], adbms6830_payloads[ic], MIXED_CHAIN_DATA_BYTES);
    mixed_chain_normal_configa_payload_valid[ic] = 1u;
    mixed_chain_copy_payload(payloads, mixed_chain_adbms6830_slots[ic], adbms6830_payloads[ic]);
  }

  MixedChain_SendWritePayloads(command, payloads);
}

static void mixed_chain_send_temp_configa(uint8_t adbms6830_payloads[MIXED_CHAIN_ADBMS6830_IC][MIXED_CHAIN_DATA_BYTES])
{
  uint8_t payloads[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_DATA_BYTES] = {0};
  uint8_t command[2] = {0x00, 0x01};

  adBms2950CreateConfiga(MIXED_CHAIN_ADBMS2950_IC, &IC2950[0]);
  mixed_chain_copy_payload(payloads, mixed_chain_get_2950_chain_slot(), IC2950[0].configa.tx_data);

  for (uint8_t ic = 0u; ic < MixedChain_Active6830Count; ic++)
  {
    mixed_chain_copy_payload(payloads, mixed_chain_adbms6830_slots[ic], adbms6830_payloads[ic]);
  }

  MixedChain_SendWritePayloads(command, payloads);
}

static void mixed_chain_restore_normal_configa(void)
{
  for (uint8_t ic = 0u; ic < MixedChain_Active6830Count; ic++)
  {
    if (mixed_chain_normal_configa_payload_valid[ic] == 0u)
    {
      return;
    }
  }

  MixedChain_SendAllConfigA(mixed_chain_normal_configa_payloads);
}

void MixedChain_SendAllConfigB(uint8_t adbms6830_payloads[MIXED_CHAIN_ADBMS6830_IC][MIXED_CHAIN_DATA_BYTES])
{
  uint8_t payloads[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_DATA_BYTES] = {0};
  uint8_t command[2] = {0x00, 0x24};

  adBms2950CreateConfigb(MIXED_CHAIN_ADBMS2950_IC, &IC2950[0]);
  mixed_chain_copy_payload(payloads, mixed_chain_get_2950_chain_slot(), IC2950[0].configb.tx_data);

  for (uint8_t ic = 0u; ic < MixedChain_Active6830Count; ic++)
  {
    mixed_chain_copy_payload(payloads, mixed_chain_adbms6830_slots[ic], adbms6830_payloads[ic]);
  }

  MixedChain_SendWritePayloads(command, payloads);
}

static void mixed_chain_parse_6830_cell_packet(uint8_t adbms6830_index,
                                               uint8_t cell_group,
                                               uint8_t packet[MIXED_CHAIN_PACKET_BYTES])
{
  uint8_t cell_index = (uint8_t)(cell_group * 3u);

  if (adbms6830_index >= MIXED_CHAIN_MAX_ADBMS6830_IC)
  {
    return;
  }

  if (cell_index < 16u)
  {
    MixedChain_6830_CellCodes[adbms6830_index][cell_index] =
      (int16_t)((uint16_t)packet[0] | ((uint16_t)packet[1] << 8));
  }

  if ((uint8_t)(cell_index + 1u) < 16u)
  {
    MixedChain_6830_CellCodes[adbms6830_index][cell_index + 1u] =
      (int16_t)((uint16_t)packet[2] | ((uint16_t)packet[3] << 8));
  }

  if ((uint8_t)(cell_index + 2u) < 16u)
  {
    MixedChain_6830_CellCodes[adbms6830_index][cell_index + 2u] =
      (int16_t)((uint16_t)packet[4] | ((uint16_t)packet[5] << 8));
  }
}

static float mixed_chain_get_6830_voltage(int16_t code)
{
  return ((code + 10000) * 0.000150f);
}

static uint8_t mixed_chain_reverse4bits(uint8_t x)
{
  static const uint8_t rev4_lut[16] =
  {
    0x0u, 0x8u, 0x4u, 0xCu,
    0x2u, 0xAu, 0x6u, 0xEu,
    0x1u, 0x9u, 0x5u, 0xDu,
    0x3u, 0xBu, 0x7u, 0xFu
  };

  return rev4_lut[x & 0x0Fu];
}

static float mixed_chain_get_temp_from_voltage(float voltage)
{
  float coeffs[7];
  float offset;
  float v_prime;
  float temp;

  if (voltage > 2.3299f)
  {
    offset = 2.448116f;
    coeffs[0] = -40.0f;
    coeffs[1] = -277.02597f;
    coeffs[2] = -2158.7002f;
    coeffs[3] = -57401.977f;
    coeffs[4] = -336871.0f;
    coeffs[5] = 4091673.8f;
    coeffs[6] = 32178934.0f;
  }
  else if (voltage > 2.0638f)
  {
    offset = 2.329855f;
    coeffs[0] = -15.0f;
    coeffs[1] = -35.84161f;
    coeffs[2] = 2084.3179f;
    coeffs[3] = 16646.664f;
    coeffs[4] = 19478.951f;
    coeffs[5] = -196392.22f;
    coeffs[6] = -501810.7f;
  }
  else if (voltage > 1.6991f)
  {
    offset = 2.063768f;
    coeffs[0] = 10.0f;
    coeffs[1] = -125.60757f;
    coeffs[2] = -1229.5671f;
    coeffs[3] = -11787.77f;
    coeffs[4] = -52521.227f;
    coeffs[5] = -111740.266f;
    coeffs[6] = -91734.23f;
  }
  else if (voltage > 1.5020f)
  {
    offset = 1.699130f;
    coeffs[0] = 40.0f;
    coeffs[1] = -78.087166f;
    coeffs[2] = 548.28186f;
    coeffs[3] = 1052.2971f;
    coeffs[4] = -9148.8f;
    coeffs[5] = 7719.947f;
    coeffs[6] = 212690.75f;
  }
  else if (voltage > 1.3936f)
  {
    offset = 1.502029f;
    coeffs[0] = 65.0f;
    coeffs[1] = 31.022549f;
    coeffs[2] = 10350.445f;
    coeffs[3] = 122236.35f;
    coeffs[4] = -205808.05f;
    coeffs[5] = -9048350.0f;
    coeffs[6] = -27475272.0f;
  }
  else
  {
    offset = 1.393623f;
    coeffs[0] = 90.0f;
    coeffs[1] = 300.7878f;
    coeffs[2] = 52135.133f;
    coeffs[3] = 1725735.5f;
    coeffs[4] = 31025744.0f;
    coeffs[5] = 288140380.0f;
    coeffs[6] = 1082880500.0f;
  }

  v_prime = voltage - offset;
  temp = coeffs[6];
  for (int8_t i = 5; i >= 0; i--)
  {
    temp = temp * v_prime + coeffs[i];
  }

  return temp;
}

static float mixed_chain_v_to_temp(float x)
{
  return mixed_chain_get_temp_from_voltage(x);
}

static void mixed_chain_make_temp_configa_payload(uint8_t mux_index,
                                                  uint8_t payload[MIXED_CHAIN_DATA_BYTES])
{
  uint16_t gpo_bits;
  uint8_t mux_value = (uint8_t)(mux_index - 1u);

  /*
   * Matches AMS_v1:
   *   ic[i].tx_cfga.gpo = (((reverse4bits(value) << 5) & 0x3FF) | 0x21F)
   * where value is 0..11.
   */
  gpo_bits = (uint16_t)((((uint16_t)mixed_chain_reverse4bits(mux_value) << 5u) & 0x03FFu) | 0x021Fu);

  payload[0] = 0x80u; /* REFON */
  payload[1] = 0x00u;
  payload[2] = 0x00u;
  payload[3] = (uint8_t)(gpo_bits & 0xFFu);
  payload[4] = (uint8_t)((gpo_bits >> 8u) & 0x03u);
  payload[5] = 0x07u; /* FC = 7, same as existing cfgA6830 payload */
}

static uint8_t mixed_chain_packet_has_nonzero_data(uint8_t packet[MIXED_CHAIN_PACKET_BYTES])
{
  for (uint8_t byte = 0u; byte < MIXED_CHAIN_DATA_BYTES; byte++)
  {
    if (packet[byte] != 0u)
    {
      return 1u;
    }
  }

  return 0u;
}

static uint8_t mixed_chain_packet_is_all_ff(uint8_t packet[MIXED_CHAIN_PACKET_BYTES])
{
  for (uint8_t byte = 0u; byte < MIXED_CHAIN_DATA_BYTES; byte++)
  {
    if (packet[byte] != 0xFFu)
    {
      return 0u;
    }
  }

  return 1u;
}

static uint8_t mixed_chain_packet_has_candidate_data(uint8_t packet[MIXED_CHAIN_PACKET_BYTES])
{
  return ((mixed_chain_packet_has_nonzero_data(packet) != 0u) &&
          (mixed_chain_packet_is_all_ff(packet) == 0u)) ? 1u : 0u;
}

static uint8_t mixed_chain_slot_is_used(uint8_t slot,
                                        uint8_t used_slots[MIXED_CHAIN_TOTAL_IC])
{
  return (slot < MIXED_CHAIN_TOTAL_IC) ? used_slots[slot] : 1u;
}

static uint8_t mixed_chain_find_nonzero_6830_slot(uint8_t preferred_slot,
                                                  uint8_t total_ic,
                                                  uint8_t packets[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_PACKET_BYTES],
                                                  uint8_t used_slots[MIXED_CHAIN_TOTAL_IC])
{
  if ((preferred_slot < total_ic) &&
      (mixed_chain_slot_is_used(preferred_slot, used_slots) == 0u) &&
      (mixed_chain_packet_has_candidate_data(packets[preferred_slot]) != 0u))
  {
    return preferred_slot;
  }

  /*
   * Fallback for bring-up: if the physical RX order is not what we expect,
   * still consume any non-zero packet so SEG voltages prove that 6830 data is
   * reaching the MCU. PEC status is kept separately in MixedChain_LastReadPecError.
   */
  for (uint8_t slot = 0u; slot < total_ic; slot++)
  {
    if ((mixed_chain_slot_is_used(slot, used_slots) == 0u) &&
        (mixed_chain_packet_has_candidate_data(packets[slot]) != 0u))
    {
      return slot;
    }
  }

  return preferred_slot;
}

static uint32_t mixed_chain_get_2950_i1_code(uint8_t packet[MIXED_CHAIN_PACKET_BYTES])
{
  /*
   * RDI returns I1ADC as signed 24-bit little-endian microvolts in bytes 0..2.
   * getCurrent() already sign-extends this 24-bit code and divides by the
   * configured 50 uOhm shunt.
   */
  return ((uint32_t)packet[0]) |
         ((uint32_t)packet[1] << 8) |
         ((uint32_t)packet[2] << 16);
}

#if 0
static uint8_t mixed_chain_pick_rx_slot(uint8_t preferred_slot,
                                        uint8_t packets[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_PACKET_BYTES])
{
  uint8_t alternate_slot = (preferred_slot == 0u) ? 1u : 0u;

  if ((MixedChain_LastReadPecError[preferred_slot] == 0u) &&
      (mixed_chain_packet_has_nonzero_data(packets[preferred_slot]) != 0u))
  {
    return preferred_slot;
  }

  if ((MixedChain_LastReadPecError[alternate_slot] == 0u) &&
      (mixed_chain_packet_has_nonzero_data(packets[alternate_slot]) != 0u))
  {
    return alternate_slot;
  }

  /* Keep old behavior as the final fallback, but make invalid reads visible. */
  return preferred_slot;
}
#endif

static void mixed_chain_update_segments_from_6830_cells(void)
{
  for (uint8_t adbms6830_index = 0u; adbms6830_index < MixedChain_Active6830Count; adbms6830_index++)
  {
    if (MixedChain_6830_LastReadValid[adbms6830_index] != 0u)
    {
      for (uint8_t cell = 0u; cell < 12u; cell++)
      {
        mixed_chain_seg_params[adbms6830_index]->CELL_V[cell] =
          mixed_chain_get_6830_voltage(MixedChain_6830_CellCodes[adbms6830_index][cell]);
      }
    }
  }
}

void MixedChain_Read2950CurrentAnd6830Cells(void)
{
  uint8_t packets[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_PACKET_BYTES];
  uint32_t current_code = 0u;
  uint8_t selected_6830_slot;
  uint8_t used_slots[MIXED_CHAIN_TOTAL_IC];
  uint8_t total_ic = mixed_chain_total_ic();
  uint8_t commands[4][2] =
  {
    {0x00, 0x04}, /* 2950: RDI,    6830: RDCVA */
    {0x00, 0x06}, /* 2950: RDVB,   6830: RDCVB */
    {0x00, 0x08}, /* 2950: RDIVB1, 6830: RDCVC */
    {0x00, 0x0A}  /* 2950: RDV1A,  6830: RDCVD */
  };

  for (uint8_t adbms6830_index = 0u; adbms6830_index < MIXED_CHAIN_MAX_ADBMS6830_IC; adbms6830_index++)
  {
    MixedChain_6830_LastReadValid[adbms6830_index] = 0u;
  }
  MixedChain_2950_LastReadValid = 0u;

  for (uint8_t group = 0u; group < 4u; group++)
  {
    MixedChain_DebugNonzeroMask[group] = 0u;
    MixedChain_DebugPecOkMask[group] = 0u;

    MixedChain_ReadPackets(commands[group],
                           packets,
                           MixedChain_LastReadPecError,
                           MixedChain_LastReadCmdCounter);

    memset(used_slots, 0, sizeof(used_slots));

    for (uint8_t slot = 0u; slot < total_ic; slot++)
    {
      if (mixed_chain_packet_has_candidate_data(packets[slot]) != 0u)
      {
        MixedChain_DebugNonzeroMask[group] |= (uint8_t)(1u << slot);
      }

      if (MixedChain_LastReadPecError[slot] == 0u)
      {
        MixedChain_DebugPecOkMask[group] |= (uint8_t)(1u << slot);
      }
    }

    for (uint8_t adbms6830_index = 0u; adbms6830_index < MixedChain_Active6830Count; adbms6830_index++)
    {
      selected_6830_slot = mixed_chain_find_nonzero_6830_slot(mixed_chain_get_6830_rx_slot(adbms6830_index),
                                                              total_ic,
                                                              packets,
                                                              used_slots);
      MixedChain_6830_LastRxSlot[adbms6830_index] = selected_6830_slot;
      if (selected_6830_slot < MIXED_CHAIN_TOTAL_IC)
      {
        used_slots[selected_6830_slot] = 1u;
      }

      if ((selected_6830_slot < total_ic) &&
          (mixed_chain_packet_has_candidate_data(packets[selected_6830_slot]) != 0u))
      {
        mixed_chain_parse_6830_cell_packet(adbms6830_index, group, packets[selected_6830_slot]);
        MixedChain_6830_LastReadValid[adbms6830_index] =
          (MixedChain_LastReadPecError[selected_6830_slot] == 0u) ? 1u : 2u;
      }
    }

    MixedChain_2950_LastRxSlot = mixed_chain_get_2950_rx_slot();

    if ((group == 0u) &&
        (MixedChain_LastReadPecError[MixedChain_2950_LastRxSlot] == 0u) &&
        (mixed_chain_packet_has_candidate_data(packets[MixedChain_2950_LastRxSlot]) != 0u))
    {
      current_code = mixed_chain_get_2950_i1_code(packets[MixedChain_2950_LastRxSlot]);
      MixedChain_2950_LastCurrentCode = current_code;
      MixedChain_2950_LastReadValid = 1u;
    }
    else if ((group == 2u) && (MixedChain_LastReadPecError[MixedChain_2950_LastRxSlot] == 0u))
    {
      adBms2950ParseIVbatRegData(MIXED_CHAIN_ADBMS2950_IC, &IC2950[0], packets[MixedChain_2950_LastRxSlot]);
      if (IC2950[0].ivbat.i1 != 0u)
      {
        current_code = IC2950[0].ivbat.i1;
        MixedChain_2950_LastCurrentCode = current_code;
        MixedChain_2950_LastReadValid = 1u;
      }
    }
  }

  if (MixedChain_2950_LastReadValid != 0u)
  {
    MixedChain_2950_LastCurrentA = getCurrent(current_code);
    TS_Current = MixedChain_2950_LastCurrentA;
  }
  mixed_chain_update_segments_from_6830_cells();
}

void MixedChain_Read2950CurrentOnly(void)
{
  uint8_t packets[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_PACKET_BYTES];
  uint8_t command[2] = {0x00, 0x04}; /* 2950: RDI */
  uint8_t total_ic = mixed_chain_total_ic();
  uint32_t current_code;

  MixedChain_ReadPackets(command,
                         packets,
                         MixedChain_LastReadPecError,
                         MixedChain_LastReadCmdCounter);

  MixedChain_DebugNonzeroMask[0] = 0u;
  MixedChain_DebugPecOkMask[0] = 0u;

  for (uint8_t slot = 0u; slot < total_ic; slot++)
  {
    if (mixed_chain_packet_has_candidate_data(packets[slot]) != 0u)
    {
      MixedChain_DebugNonzeroMask[0] |= (uint8_t)(1u << slot);
    }

    if (MixedChain_LastReadPecError[slot] == 0u)
    {
      MixedChain_DebugPecOkMask[0] |= (uint8_t)(1u << slot);
    }
  }

  MixedChain_2950_LastRxSlot = mixed_chain_get_2950_rx_slot();
  MixedChain_2950_LastReadValid = 0u;

  if ((MixedChain_2950_LastRxSlot < total_ic) &&
      (MixedChain_LastReadPecError[MixedChain_2950_LastRxSlot] == 0u) &&
      (mixed_chain_packet_has_candidate_data(packets[MixedChain_2950_LastRxSlot]) != 0u))
  {
    current_code = mixed_chain_get_2950_i1_code(packets[MixedChain_2950_LastRxSlot]);
    MixedChain_2950_LastCurrentCode = current_code;
    MixedChain_2950_LastCurrentA = getCurrent(current_code);
    TS_Current = MixedChain_2950_LastCurrentA;
    MixedChain_2950_LastReadValid = 1u;
  }
}

void MixedChain_Read6830CellsOnly(void)
{
  uint8_t packets[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_PACKET_BYTES];
  uint8_t selected_6830_slot;
  uint8_t used_slots[MIXED_CHAIN_TOTAL_IC];
  uint8_t packet_count = mixed_chain_total_ic();
  uint8_t commands[4][2] =
  {
    {0x00, 0x04}, /* 6830: RDCVA */
    {0x00, 0x06}, /* 6830: RDCVB */
    {0x00, 0x08}, /* 6830: RDCVC */
    {0x00, 0x0A}  /* 6830: RDCVD */
  };

  for (uint8_t adbms6830_index = 0u; adbms6830_index < MIXED_CHAIN_MAX_ADBMS6830_IC; adbms6830_index++)
  {
    MixedChain_6830_LastReadValid[adbms6830_index] = 0u;
  }

  for (uint8_t group = 0u; group < 4u; group++)
  {
    MixedChain_DebugNonzeroMask[group] = 0u;
    MixedChain_DebugPecOkMask[group] = 0u;

    mixed_chain_read_packets_count(commands[group],
                                   packet_count,
                                   packets,
                                   MixedChain_LastReadPecError,
                                   MixedChain_LastReadCmdCounter);

    memset(used_slots, 0, sizeof(used_slots));

    for (uint8_t slot = 0u; slot < packet_count; slot++)
    {
      if (mixed_chain_packet_has_candidate_data(packets[slot]) != 0u)
      {
        MixedChain_DebugNonzeroMask[group] |= (uint8_t)(1u << slot);
      }

      if (MixedChain_LastReadPecError[slot] == 0u)
      {
        MixedChain_DebugPecOkMask[group] |= (uint8_t)(1u << slot);
      }
    }

    for (uint8_t adbms6830_index = 0u; adbms6830_index < MixedChain_Active6830Count; adbms6830_index++)
    {
      selected_6830_slot = mixed_chain_find_nonzero_6830_slot(mixed_chain_get_6830_rx_slot(adbms6830_index),
                                                              packet_count,
                                                              packets,
                                                              used_slots);
      MixedChain_6830_LastRxSlot[adbms6830_index] = selected_6830_slot;
      if (selected_6830_slot < MIXED_CHAIN_TOTAL_IC)
      {
        used_slots[selected_6830_slot] = 1u;
      }

      if ((selected_6830_slot < packet_count) &&
          (mixed_chain_packet_has_candidate_data(packets[selected_6830_slot]) != 0u))
      {
        mixed_chain_parse_6830_cell_packet(adbms6830_index, group, packets[selected_6830_slot]);
        MixedChain_6830_LastReadValid[adbms6830_index] =
          (MixedChain_LastReadPecError[selected_6830_slot] == 0u) ? 1u : 2u;
      }
    }
  }

  mixed_chain_update_segments_from_6830_cells();
}

void MixedChain_Service6830Temps(void)
{
  static uint8_t phase = 0u;
  static uint8_t mux_value = 1u;
  static uint32_t conversion_start_ms = 0u;

  uint8_t temp_cfgA[MIXED_CHAIN_MAX_ADBMS6830_IC][MIXED_CHAIN_DATA_BYTES];
  uint8_t packets[MIXED_CHAIN_TOTAL_IC][MIXED_CHAIN_PACKET_BYTES];
  uint8_t adax_gpio10[2] = {0x04, 0x1A}; /* ADAX: AUX_OW_OFF, PUP_DOWN, GPIO10 */
  uint8_t rdauxd[2] = {0x00, 0x1F};
  uint32_t now_ms;
  int16_t aux_code;
  float temp_voltage;

  if (MixedChain_Active6830Count == 0u)
  {
    return;
  }

  now_ms = HAL_GetTick();

  if (phase == 0u)
  {
    for (uint8_t ic = 0u; ic < MIXED_CHAIN_MAX_ADBMS6830_IC; ic++)
    {
      mixed_chain_make_temp_configa_payload(mux_value, temp_cfgA[ic]);
    }

    mixed_chain_send_temp_configa(temp_cfgA);
    MixedChain_SendCommand(adax_gpio10);

    MixedChain_6830_TempMuxIndex = (uint8_t)(mux_value - 1u);
    conversion_start_ms = now_ms;
    phase = 1u;
    return;
  }

  if ((uint32_t)(now_ms - conversion_start_ms) < 8u)
  {
    return;
  }

  MixedChain_ReadPackets(rdauxd,
                         packets,
                         MixedChain_LastReadPecError,
                         MixedChain_LastReadCmdCounter);

  for (uint8_t ic = 0u; ic < MixedChain_Active6830Count; ic++)
  {
    MixedChain_6830_TempReadValid[ic] = 0u;

    if ((MixedChain_LastReadPecError[ic] == 0u) &&
        (mixed_chain_packet_has_candidate_data(packets[ic]) != 0u))
    {
      /*
       * RDAUXD maps AUX code 9 to bytes 0..1 in the ADI parser.
       * The existing temp mux code uses aux.a_codes[9].
       */
      aux_code = (int16_t)((uint16_t)packets[ic][0] |
                           ((uint16_t)packets[ic][1] << 8u));
      temp_voltage = mixed_chain_get_6830_voltage(aux_code);
      mixed_chain_seg_params[ic]->CELL_T[mux_value - 1u] =
        mixed_chain_v_to_temp(temp_voltage);
      MixedChain_6830_TempReadValid[ic] = 1u;
    }
  }

  mux_value++;
  if (mux_value > 12u)
  {
    mux_value = 1u;
  }

  mixed_chain_restore_normal_configa();
  phase = 0u;
}

void BMS2950_StartCurrentConversion(void)
{
  adi2950_start_adi1_single_measurment(MIXED_CHAIN_ADBMS2950_IC, &IC2950[0]);
}

void MixedChain_StartContinuous6830CellConversion(void)
{
  uint8_t command[2] = {0x02, 0xE4};

  /*
   * ADBMS6830 ADCV, matched to the working G474 reference:
   *   CONT = 1, RSTF = 1, DCP = 0, RD = 0, OW = 0.
   * This is also compatible with the ADBMS2950 ADI1 command family on the
   * mixed chain, but the 2950 current conversion is started explicitly below.
   */
  MixedChain_SendCommand(command);
}

void BMS2950_StartContinuousCurrentConversion(void)
{
  uint8_t command[2] = {0x03, 0x70}; /* ADBMS2950 ADI1: RD_ON, OPT4 continuous current */

  MixedChain_SendCommand(command);
  /*
   * Do not block here. main.c already waits after startup, and runtime refresh
   * must not introduce 9 ms gaps in the 400 Hz current sampling schedule.
   */
  /* ad29Delay_ms(ADI1_delay_ms); */
}


void BMS2950_PrepareConfig(void)
  {
      /* adi2950_init_config must only set fields.
         Remove its two ad29BmsWriteData() calls at the end. */
      adi2950_init_config(1, &IC2950[0]);

      /*
       * Current hardware order:
       *   MCU -> 5x ADBMS6830 -> ADBMS2950
       *
       * The 2950 is the last device, so it is not bridging communication to
       * downstream ICs. Keep COMMBK off for this topology.
       */
      IC2950[0].tx_cfga.commbk = COMMBK_OFF;
      IC2950[0].tx_cfga.spi3w = FOUR_WIRE;

      /*
       * Do not call the standalone 6830 init path in the mixed chain. It writes
       * config as if only 6830s exist and can break the 5x6830 + 2950 frame
       * alignment. main.c sends mixed-chain WRCFGA/WRCFGB after this function.
       */
      /* adbms_init_loop(); */
      /* adBms6830_init_config(MIXED_CHAIN_ADBMS6830_IC, &IC6830[0]); */
      /* adBms6830_init_config(5, ); */

  }

  void BMS2950_GetWritePacket(uint8_t command[2], uint8_t packet[6])
  {
      memset(packet, 0, 6);

      if (command[0] == 0x00 && command[1] == 0x01) {
          adBms2950CreateConfiga(1, &IC2950[0]);
          memcpy(packet, IC2950[0].configa.tx_data, 6);
      }
      else if (command[0] == 0x00 && command[1] == 0x24) {
          adBms2950CreateConfigb(1, &IC2950[0]);
          memcpy(packet, IC2950[0].configb.tx_data, 6);
      }

      /* PWM writes and other 6830-only data writes keep zero padding. */
  }

void init_contCurrentConv(void)
{
	adi2950_init_config(TOTAL_IC_2950, &IC2950[0]);
	adi2950_soft_reset(TOTAL_IC_2950, &IC2950[0]);

	adi2950_start_adi1_single_measurment(TOTAL_IC_2950, &IC2950[0]);
//	HAL_Delay(8);
}
void readI (void)
{
	adi2950_read_cr_vbat_ivbat_registers(TOTAL_IC_2950, &IC2950[0]);

}
/** @}*/
/** @}*/
