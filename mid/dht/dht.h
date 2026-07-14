/**
  **************************************************************************************************
  * @file   dht.h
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
#ifndef DHT_H
#define DHT_H

#ifdef __cplusplus
extern "C"{
#endif
/* Includes --------------------------------------------------------------------------------------*/

/* Global configuration. */
#include "zerr.h"

/* C standard library. */
#include "zcfg.h"
/* Public macros ---------------------------------------------------------------------------------*/

/* Public data types -----------------------------------------------------------------------------*/
/* Public function prototypes --------------------------------------------------------------------*/
typedef struct
{
	uint8_t temperature;
	uint8_t humidity;
} dht_data_t;

zerr_t dht_open(void);

zerr_t dht_get_data(dht_data_t *p_data);

#endif

#ifdef __cplusplus
}
#endif /* DHT_H */
/* END OF FILE ************************************************************************************/
