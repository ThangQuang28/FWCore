/**
  **************************************************************************************************
  * @file   lcd_bsp.c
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
#include <stdbool.h>

#include "lcd_bsp.h"
#include "delay.h"
#include "i2c_bsp.h"

/* Private variables ----------------------------------------------------------------------------*/
static bool g_is_open = false;

/* Private function bodies -----------------------------------------------------------------------*/
static zerr_t lcd_bsp_i2c_write(uint8_t value);

static zerr_t lcd_bsp_write_4bit(uint8_t data);

static zerr_t lcd_bsp_write_byte(uint8_t data, uint8_t rs);

/**
  * @brief  Write 4-bit data to PCF8574.
  * @param  data: upper nibble.
  */
static zerr_t lcd_bsp_write_4bit(uint8_t data)
{
    zerr_t ret;
    uint8_t tx;

    tx = data | LCD_BSP_BL;

    ret = lcd_bsp_i2c_write(tx);
    if (ret != ZERR_OK)
    {
        return ret;
    }
		
		delay_us(1U);
		
    tx |= LCD_BSP_EN;

    ret = lcd_bsp_i2c_write(tx);
    if (ret != ZERR_OK)
    {
        return ret;
    }

    delay_us(1U);

    tx &= ~LCD_BSP_EN;

    ret = lcd_bsp_i2c_write(tx);
    if (ret != ZERR_OK)
    {
        return ret;
    }

    delay_us(50U);

    return ZERR_OK;
}

/**
  * @brief      Send one byte to LCD in 4-bit mode.
  * @param      data: Byte to transmit.
  * @param      rs: Register Select bit
  */
static zerr_t lcd_bsp_write_byte(uint8_t data, uint8_t rs)
  {
    zerr_t ret;

    ret = lcd_bsp_write_4bit((data & 0xF0U) | rs);
    if(ret != ZERR_OK)
    {
        return ret;
    }

    ret = lcd_bsp_write_4bit(((data << 4U) & 0xF0U) | rs);

    return ret;
  }
	
	/**
  * @brief      Write one byte to the LCD I2C expander.
  * @param      value: Byte to transmit.
	*/
	static zerr_t lcd_bsp_i2c_write(uint8_t value)
{
  return i2c_bsp_write(
    LCD_BSP_I2C_ADDRESS,
    &value,
    1U);
}

/* Public function bodies ------------------------------------------------------------------------*/
/**
  * @brief  Open LCD BSP
  */
zerr_t lcd_bsp_open(void)
{
    if(g_is_open)
    {
      return ZERR_OK;
    }

    if(i2c_bsp_open() != ZERR_OK)
    {
      return ZERR_NOT_OPEN;
    }
		
    g_is_open = true;

    return ZERR_OK;
}

/**
  * @brief  Close LCD BSP
  */
zerr_t lcd_bsp_close(void)
{
  if(!g_is_open)
  {
    return ZERR_OK;
  }

  i2c_bsp_close();
  g_is_open = false;
  return ZERR_OK;
}

/**
  * @brief  Send LCD command
  * @param  cmd LCD command
  */
zerr_t
lcd_bsp_write_cmd(uint8_t cmd)
{
  if(!g_is_open)
  {
    return ZERR_NOT_OPEN;
  }

  return lcd_bsp_write_byte(cmd, 0U);
}

/**
  * @brief  Send LCD data
  * @param  cmd LCD data
  */
zerr_t
lcd_bsp_write_data(uint8_t data)
{
    return lcd_bsp_write_byte(data, LCD_BSP_RS);
}

/**
  * @brief  Execute LCD power-on initialization sequence
  */
zerr_t lcd_bsp_init_sequence(void)
{
    zerr_t ret;

    if(!g_is_open)
    {
        return ZERR_NOT_OPEN;
    }

    delay_ms(50U);

    /* Force LCD to 8-bit mode */
    ret = lcd_bsp_write_4bit(0x30U);
    if(ret != ZERR_OK)
    {
        return ret;
    }
    delay_ms(5U);

    ret = lcd_bsp_write_4bit(0x30U);
    if(ret != ZERR_OK)
    {
        return ret;
    }
    delay_ms(1U);

    ret = lcd_bsp_write_4bit(0x30U);
    if(ret != ZERR_OK)
    {
        return ret;
    }
    delay_ms(1U);

    /* Switch to 4-bit mode */
    ret = lcd_bsp_write_4bit(0x20U);
    if(ret != ZERR_OK)
    {
        return ret;
    }
    delay_ms(5U);

    return ZERR_OK;
}
/* END OF FILE ************************************************************************************/
  