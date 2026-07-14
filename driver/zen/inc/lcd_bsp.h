/**
  **************************************************************************************************
  * @file   lcd_bsp.h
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

#ifndef LCD_BSP_H
#define LCD_BSP_H

#ifdef __cplusplus
extern "C"{
#endif

/* Includes --------------------------------------------------------------------------------------*/
#include <stdint.h>
#include "zerr.h"

/* Define --------------------------------------------------------------------------------------*/

#define LCD_BSP_I2C_ADDRESS  (0x27U << 1)


#define LCD_BSP_RS   (0x01U)
#define LCD_BSP_RW   (0x02U)
#define LCD_BSP_EN   (0x04U)
#define LCD_BSP_BL   (0x08U)

#define LCD_BSP_D4   (0x10U)
#define LCD_BSP_D5   (0x20U)
#define LCD_BSP_D6   (0x40U)
#define LCD_BSP_D7   (0x80U)

/* Public function prototypes --------------------------------------------------------------------*/
/**
  * @brief      Open LCD BSP.
  * @retval    
  */
zerr_t lcd_bsp_open(void);

/**
  * @brief      Close LCD BSP.
  * @retval    
  */
zerr_t lcd_bsp_close(void);

/**
  * @brief      Send a command to LCD.
  * @param[in]  cmd: LCD command.
  * @retval     
  */
zerr_t lcd_bsp_write_cmd(uint8_t cmd);

/**
  * @brief      Send data to LCD.
  * @param[in]  data: LCD data.
  * @retval     
  */
zerr_t lcd_bsp_write_data(uint8_t data);

zerr_t lcd_bsp_init_sequence(void);

#ifdef __cplusplus
}
#endif

#endif /* LCD_BSP_H */

/* END OF FILE ************************************************************************************/
