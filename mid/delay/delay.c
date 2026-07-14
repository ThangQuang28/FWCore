/**
  **************************************************************************************************
  * @file   delay.c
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

/* Includes --------------------------------------------------------------------------------------*/

/* Global configuration. */
#include "zcfg.h"

#include "delay.h"
#include "delay_bsp.h"

/* Private macros --------------------------------------------------------------------------------*/
/* Private data types ----------------------------------------------------------------------------*/
typedef struct {
		uint8_t 				b_is_open; 	/* Flag for initializing */
} delay_h_t;

/* Private variables ----------------------------------------------------------------------------*/
static delay_h_t gh_delay = {0};

/* Private function bodies -----------------------------------------------------------------------*/

/* Public function bodies ------------------------------------------------------------------------*/
zerr_t delay_open (void) {
	ZTRACE_DBG(TR_DELAY, ("DEBUG: %s: open delay driver .. \n", __FUNCTION__));
	return delay_bsp_open();
}
void delay_ms (uint32_t num_ms) {
	delay_bsp_ms(num_ms);
}
void delay_us (uint32_t num_us) {
  	delay_bsp_ms(num_us);
}

/* END OF FILE ************************************************************************************/
