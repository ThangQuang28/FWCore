/**
  **************************************************************************************************
  * @file   lcd1602_bsp.h
  * @brief  Starting point of this project.
  * @by     duonghd | 23-Jan-2025 | Launch for WhiteCat-FWCore.
  **************************************************************************************************
  * This file is part of WhiteCat-FWCore.
  **************************************************************************************************
  */

/*  Indent using spaces
    Tab width   : 4 spaces
    Line width  : 100 characters
    Line ending : LF (0x0A) */

#ifndef _LCD1602_BSP_H
#define _LCD1602_BSP_H

#ifdef __cplusplus
extern "C" {
#endif

#include "zerr.h"

/* Public macros ---------------------------------------------------------------------------------*/

/*
 * Set 1 to enable I2C polling mode
 * Set 0 to enable I2C Interrupt mode
 */
#define LCD_BSP_I2C_POLLING_MODE          1   	/* polling mode. */
#if !LCD_BSP_I2C_POLLING_MODE
    #undef LCD_BSP_I2C_POLLING_MODE
    #define LCD_BSP_I2C_INTERRUPT_MODE    		/* I2C Interrupt mode. */
#endif

/* Public data types -----------------------------------------------------------------------------*/

/* Public function prototypes --------------------------------------------------------------------*/

zerr_t
lcd1602_bsp_open (void);

zerr_t
lcd1602_bsp_on (void);

void 
lcd1602_bsp_send_cmd(char cmd); 

void 
lcd1602_bsp_send_data(char data);  

void 
lcd1602_bsp_send_string(char *str); 

void 
lcd1602_bsp_put_cur(int row, int col);  

void 
lcd1602_bsp_clear(void);

#ifdef __cplusplus
}
#endif

#endif /* _LCD1602_BSP_H */

/* END OF FILE ************************************************************************************/
