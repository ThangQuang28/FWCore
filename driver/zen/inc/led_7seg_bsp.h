/**
  **************************************************************************************************
  * @file   led7_seg_bsp.h
  * @brief  Starting point of this project.
  * @by     duonghd | 31-Dec-2024 | Launch for WhiteCat-FWCore.
  **************************************************************************************************
  * Fiverr: https://www.fiverr.com/duonghd_catw
  **************************************************************************************************
  */

/*  Indent using spaces
    Tab width   : 4 spaces
    Line width  : 100 characters
    Line ending : LF (0x0A) */

#ifndef _LED7_SEG_BSP_H
#define _LED7_SEG_BSP_H

/* Includes --------------------------------------------------------------------------------------*/

/* Global */
#include "zcfg.h"

/* Middleware. */

/* C Library */
#include "stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Public macros ---------------------------------------------------------------------------------*/

/* Public data types -----------------------------------------------------------------------------*/

/* Public function prototypes --------------------------------------------------------------------*/

zerr_t led7_seg_bsp_open(void);

void led7_seg_bsp_num(uint8_t num);
	
void led7_seg_bsp_char(char * ch);

void led7_seg_bsp_off(void);

void led7_seg_bsp_on(void);

void led7_seg_bsp_toggle(void);

#ifdef __cplusplus
}
#endif

#endif /* _LED7_SEG_BSP_H */
/* END OF FILE ************************************************************************************/
