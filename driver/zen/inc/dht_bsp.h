/**
  **************************************************************************************************
  * @file   dht_bsp.h
  * @brief  Starting point of this project.
  * @by     thangbnq | 31-Dec-2024 | Launch for FWCore.
  **************************************************************************************************
  * This file is part of FWCore.
  **************************************************************************************************
  */

/*  Indent using spaces
    Tab width: 4 spaces
    Line width: 100 characters
    Line ending: LF (0x0A) */
#ifndef DHT_BSP_H
#define DHT_BSP_H

#ifdef __cplusplus
extern "C"{
#endif
/* Includes --------------------------------------------------------------------------------------*/

/* Global configuration. */
#include "zerr.h"

/* C standard library. */
#include "zcfg.h"

/* ST driver. */
#include "stm32f1xx_hal.h"
/* Public macros ---------------------------------------------------------------------------------*/

/* Public data types -----------------------------------------------------------------------------*/

/* Public function prototypes --------------------------------------------------------------------*/

zerr_t dht_bsp_open(void);

void dht_bsp_delay_us(uint16_t us);

void dht_bsp_set_pin_out(void);

void dht_bsp_set_pin_in(void);

void dht_bsp_write_pin(uint8_t value);

uint8_t dht_bsp_read_pin(void);

#endif

#ifdef __cplusplus
}
#endif
/* DHT_BSP_H */
/* END OF FILE ************************************************************************************/
