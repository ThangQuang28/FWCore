/**
  **************************************************************************************************
  * @file   led7_seg.h
  * @brief  Starting point of this project.
  * @by     duonghd | 31-Dec-2024 | Launch for WhiteCat-FWCore.
  **************************************************************************************************
  * This file is part of WhiteCat-FWCore.
  **************************************************************************************************
  */

/*  Indent using spaces
    Tab width   : 4 spaces
    Line width  : 100 characters
    Line ending : LF (0x0A) */

#ifndef _LED7_SEG_H
#define _LED7_SEG_H

/* Includes --------------------------------------------------------------------------------------*/

#include "zerr.h"
#include "stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Public macros ---------------------------------------------------------------------------------*/

/* Public data types -----------------------------------------------------------------------------*/

/* Public function prototypes --------------------------------------------------------------------*/

zerr_t led7_seg_open(void);

void led7_seg_num(uint8_t num);

void led7_seg_char(char * ch);

void led7_seg_on(void);
	
void led7_seg_off(void);

void led7_seg_toggle(void);

void led7_shift595_write(uint8_t num);

#ifdef __cplusplus
}
#endif

#endif /* _LED7_SEG_H */
/* END OF FILE ************************************************************************************/
