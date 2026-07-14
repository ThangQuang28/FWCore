/**
  **************************************************************************************************
  * @file   lcd.h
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
#ifndef LCD_H
#define LCD_H

#ifdef __cplusplus
extern "C"{
#endif

/* Includes --------------------------------------------------------------------------------------*/

#include <stdint.h>
#include "zerr.h"

/* Private macros --------------------------------------------------------------------------------*/

#define LCD_MAX_ROW     4U
#define LCD_MAX_COLUMN  20U

#define LCD_ROW0_OFFSET     0x00U
#define LCD_ROW1_OFFSET     0x40U
#define LCD_ROW2_OFFSET     0x14U
#define LCD_ROW3_OFFSET     0x54U

#define LCD_CLEAR_DISPLAY   0x01U
#define LCD_RETURN_HOME     0x02U

#define LCD_ENTRY_MODE_SET  0x04U
#define LCD_DISPLAY_CONTROL 0x08U
#define LCD_CURSOR_SHIFT    0x10U
#define LCD_FUNCTION_SET    0x20U
#define LCD_SET_CGRAM_ADDR  0x40U
#define LCD_SET_DDRAM_ADDR  0x80U

#define LCD_ENTRY_RIGHT     0x00U
#define LCD_ENTRY_LEFT      0x02U
#define LCD_ENTRY_SHIFT_OFF 0x00U
#define LCD_ENTRY_SHIFT_ON  0x01U

#define LCD_DISPLAY_ON      0x04U
#define LCD_CURSOR_ON       0x02U
#define LCD_BLINK_ON        0x01U

#define LCD_DISPLAY_OFF     0x00U
#define LCD_CURSOR_OFF      0x00U
#define LCD_BLINK_OFF       0x00U

#define LCD_4BIT_MODE       0x00U
#define LCD_8BIT_MODE       0x10U
#define LCD_1LINE           0x00U
#define LCD_2LINE           0x08U
#define LCD_5X8_DOTS        0x00U
#define LCD_5X10_DOTS       0x04U

/* Private data types ----------------------------------------------------------------------------*/
typedef enum
{
    LCD_ROW_0 = 0,
    LCD_ROW_1, 
    LCD_ROW_2,
    LCD_ROW_3
} lcd_row_t;

/* Public function prototypes --------------------------------------------------------------------*/
/**
 * @brief Open LCD.
 */
zerr_t lcd_open(void);

/**
 * @brief Open LCD.
 */
zerr_t lcd_close(void);

/**
 * @brief Clear LCD.
 */
zerr_t lcd_clear(void);

 /**
  * @brief      Return cursor to home.
  * @retval     None.
  */
zerr_t lcd_home(void);

/**
 * @brief Set cursor position.
 *
 * @param[in] row LCD row.
 * @param[in] col LCD column.
 */
zerr_t lcd_set_cursor(lcd_row_t row, uint8_t col);

/**
  * @brief      Print one character.
  * @param[in]  ch: character.
  * @retval     .
  */
zerr_t lcd_putc(char ch);

/**
 * @brief Print string.
 *
 * @param[in] str String pointer.
 */
zerr_t lcd_print(const char *str);


#ifdef __cplusplus
}
#endif

#endif /*LCD_H*/

/* END OF FILE ************************************************************************************/
