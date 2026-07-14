
/**
  **************************************************************************************************
  * @file   led7_seg.c
  * @brief  High-level 7-segment LED display driver
  * @by     duonghd | 31-Dec-2024 | Launch for WhiteCat-FWCore.
  **************************************************************************************************
 * Fiverr: https://www.fiverr.com/duonghd_catw
 ******************************************************************************
 */
/*  Indent using spaces
    Tab width   : 4 spaces
    Line width  : 100 characters
    Line ending : LF (0x0A) */

/* Includes --------------------------------------------------------------------------------------*/

/* Global configuration. */
#include "zcfg.h"

/* Middleware. */
#include "led7_seg.h"

/* BSP. */
#include "led7_seg_bsp.h"

/* ST driver. */

/* Private macros --------------------------------------------------------------------------------*/

/* Private data types ----------------------------------------------------------------------------*/
/* Private variables -----------------------------------------------------------------------------*/
/* Private function prototypes -------------------------------------------------------------------*/
/* Public function bodies ------------------------------------------------------------------------*/

/**
 * @brief   Initialize 7-segment LED display driver.
 *
 * Calls BSP layer to configure GPIO and start multiplex timer.
 *
 * @retval  ZERR_OK  Always returns OK (BSP errors handled internally)
 */
zerr_t led7_seg_open(void) {
	
	led7_seg_bsp_open();
	return ZERR_OK;
}

/**
 * @brief   Display a numeric value on 7-segment.
 *
 * @param   num  Number (0-99)
 */
void led7_seg_num(uint8_t num) {
	led7_seg_bsp_num(num);
}

/**
 * @brief   Display a 7-segment character string (e.g., "1H", "2H").
 *
 * @param   ch  Pointer to string (max 2 characters)
 */
void led7_seg_char(char * ch) {
	led7_seg_bsp_char(ch);
}


void led7_seg_on(void)
{
	led7_seg_bsp_on();
}

void led7_seg_off(void)
{
	led7_seg_bsp_off();
}

void led7_seg_toggle(void)
{
	led7_seg_bsp_toggle();
}

void led7_shift595_write(uint8_t num) {

}

/* Private function bodies -----------------------------------------------------------------------*/

/* END OF FILE ************************************************************************************/
