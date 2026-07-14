/**
  **************************************************************************************************
  * @file   delay.h
  * @brief  Starting point of this project.
  * @by     duonghd | 4-Nov-2024 | Launch for WhiteCat-FWCore.
  **************************************************************************************************
  * This file is part of WhiteCat-FWCore.
  **************************************************************************************************
  */


/*  Indent using spaces
    Tab width: 4 spaces
    Line width: 100 characters
    Line ending: LF (0x0A) */

#ifndef _DELAY_H
#define _DELAY_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes --------------------------------------------------------------------------------------*/

/* Global configuration. */
#include "zerr.h"

/* C standard library. */
#include <stdint.h>

/* Public macros ---------------------------------------------------------------------------------*/

/* Public data types -----------------------------------------------------------------------------*/

/* Public function prototypes --------------------------------------------------------------------*/

zerr_t delay_open (void);
void delay_ms (uint32_t num_ms);
void delay_us (uint32_t num_us);

#ifdef __cplusplus
}
#endif

#endif /* _DELAY_H */

/* END OF FILE ************************************************************************************/
