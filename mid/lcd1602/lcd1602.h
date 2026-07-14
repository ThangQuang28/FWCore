/**
  **************************************************************************************************
  * @file   lcd1602.h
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

#ifndef _LCD1602_H
#define _LCD1602_H

#ifdef __cplusplus
extern "C" {
#endif

#include "zerr.h"

/* Public macros ---------------------------------------------------------------------------------*/
/* Public data types -----------------------------------------------------------------------------*/

/* Public function prototypes --------------------------------------------------------------------*/

zerr_t
lcd1602_open (void);

/**
  * @brief      Send data to one row of LCD.
  * @param[in]  type: type to be send.
  * @retval     None.
  */
void
lcd1602_first_row(const char* fmt, ...);

/**
  * @brief      Send data to one row of LCD.
  * @param[in]  type: type to be send.
  * @retval     None.
  */
void
lcd1602_second_row(const char* fmt, ...);

void
lcd1602_cls(void);

#ifdef __cplusplus
}
#endif

#endif /* _LCD1602_H */

/* END OF FILE ************************************************************************************/

