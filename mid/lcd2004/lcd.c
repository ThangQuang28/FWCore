/**
  **************************************************************************************************
  * @file   lcd.c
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

/* Includes --------------------------------------------------------------------------------------*/

#include <stdbool.h>
#include <stddef.h>

/* Global configuration. */
#include "lcd.h"
#include "delay.h"
#include "lcd_bsp.h"

/* Private variables ----------------------------------------------------------------------------*/
static bool g_is_open = false;

static zerr_t lcd_init_sequence(void);


/* Private function bodies -----------------------------------------------------------------------*/
/**
  * @brief   Execute LCD initialization sequence 
  */
static zerr_t lcd_init_sequence(void)
{
    zerr_t ret;

    delay_ms(50U);

    /* 4-bit init sequence */
    ret = lcd_bsp_init_sequence();
    if(ret != ZERR_OK)
    {
       return ret;
    }

    ret = lcd_bsp_write_cmd(LCD_FUNCTION_SET | LCD_4BIT_MODE | LCD_2LINE | LCD_5X8_DOTS);
    if(ret != ZERR_OK) return ret;

    ret = lcd_bsp_write_cmd(LCD_DISPLAY_CONTROL | LCD_DISPLAY_ON | LCD_CURSOR_OFF | LCD_BLINK_OFF);
    if(ret != ZERR_OK) return ret;

    ret = lcd_bsp_write_cmd(LCD_CLEAR_DISPLAY);
    if(ret != ZERR_OK) return ret;

    delay_ms(2U);
		
		ret = lcd_bsp_write_cmd(LCD_RETURN_HOME);
    if(ret != ZERR_OK)
    {
       return ret;
    }

    delay_ms(2U);
		

    ret = lcd_bsp_write_cmd(LCD_ENTRY_MODE_SET | LCD_ENTRY_LEFT | LCD_ENTRY_SHIFT_OFF);
    return ret;
}

/* Public function bodies ------------------------------------------------------------------------*/
/**
  * @brief   Initialize LCD  
  */
zerr_t lcd_open(void)
{
    zerr_t ret;

    if(g_is_open)
    {
        return ZERR_OK;
    }

    ret = lcd_bsp_open();
    if(ret != ZERR_OK)
    {
        return ret;
    }

    ret = lcd_init_sequence();
    if(ret != ZERR_OK)
    {
        lcd_bsp_close();
        return ret;
    }

    g_is_open = true;
    return ZERR_OK;
}

/**
  * @brief   Close LCD Driver
  */
zerr_t lcd_close(void)
{
    if (!g_is_open)
    {
        return ZERR_OK;
    }

    g_is_open = false;

    return lcd_bsp_close();
}

/**
  * @brief   Clear LCD Display
  */
zerr_t lcd_clear(void)
{
	zerr_t ret;
  ret = lcd_bsp_write_cmd(LCD_CLEAR_DISPLAY);
	if(ret != ZERR_OK)
	{
		return ret;
	}
  delay_ms(2U);
	return ZERR_OK;
}

/**
  * @brief   Return cursor to home position
  */
zerr_t lcd_home(void)
{
  zerr_t ret;
  ret = lcd_bsp_write_cmd(LCD_RETURN_HOME);
  if(ret != ZERR_OK)
  {
    return ret;
  }

  delay_ms(2U);
  return ZERR_OK;
}

/**
  * @brief   Set LCD cursor position
  * @param   row: LCD row
  * @param   col: LCD column
  */
zerr_t lcd_set_cursor(lcd_row_t row, uint8_t col)
{
    uint8_t address;

	  /*Check column range*/
    if(col >= LCD_MAX_COLUMN)
    {
        return ZERR_INVALID_PARAM;
    }
		
    /*Calculate DDRAM address corresponding to row and column*/
    switch(row)
    {
        case LCD_ROW_0: address = LCD_ROW0_OFFSET + col; 
        break;
        case LCD_ROW_1: address = LCD_ROW1_OFFSET + col; 
        break;
        case LCD_ROW_2: address = LCD_ROW2_OFFSET + col;
        break;
        case LCD_ROW_3: address = LCD_ROW3_OFFSET + col;
        break;
        default: return ZERR_INVALID_PARAM;
    }

    return lcd_bsp_write_cmd(LCD_SET_DDRAM_ADDR | address);
}


/**
  * @brief   Display characater on LCD  
  */
zerr_t lcd_putc(char ch)
{
    return lcd_bsp_write_data((uint8_t)ch);
}

/**
  * @brief   Display a null-terminated string on the LCD.
  */
zerr_t lcd_print(const char *p_str)
{
    zerr_t ret;
    
    if (p_str == NULL)
    {
        return ZERR_INVALID_PARAM;
    }

    while(*p_str != '\0')
    {
        ret = lcd_putc(*p_str);
        if(ret != ZERR_OK)
        {
            return ret;
        }
        p_str++;
    }
    return ZERR_OK;
}

