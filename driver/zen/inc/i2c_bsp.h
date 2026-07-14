/**
  **************************************************************************************************
  * @file   i2c_bsp.h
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

#ifndef I2C_BSP_H
#define I2C_BSP_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes --------------------------------------------------------------------------------------*/

#include <stdint.h>

#include "zerr.h"
#include "stm32f1xx_hal.h"

/* Define --------------------------------------------------------------------------------------*/
#define I2C_BSP_INSTANCE            I2C1

#define I2C_BSP_SCL_PORT            GPIOB
#define I2C_BSP_SCL_PIN             GPIO_PIN_6

#define I2C_BSP_SDA_PORT            GPIOB
#define I2C_BSP_SDA_PIN             GPIO_PIN_7

#define I2C_BSP_SPEED               100000U

#define I2C_BSP_TIMEOUT             100U

#define I2C_BSP_GPIO_CLK_ENABLE()   __HAL_RCC_GPIOB_CLK_ENABLE()
#define I2C_BSP_I2C_CLK_ENABLE()    __HAL_RCC_I2C1_CLK_ENABLE()

#define I2C_BSP_GPIO_SPEED          GPIO_SPEED_FREQ_HIGH

#define I2C_BSP_GPIO_MODE           GPIO_MODE_AF_OD

#define I2C_BSP_GPIO_PULL           GPIO_PULLUP

#define I2C_BSP_OWN_ADDRESS         0U

#define I2C_BSP_DUTY_CYCLE          I2C_DUTYCYCLE_2
#define I2C_BSP_ADDRESSING_MODE     I2C_ADDRESSINGMODE_7BIT
#define I2C_BSP_DUAL_ADDRESS        I2C_DUALADDRESS_DISABLE
#define I2C_BSP_GENERAL_CALL        I2C_GENERALCALL_DISABLE
#define I2C_BSP_NO_STRETCH          I2C_NOSTRETCH_DISABLE

/* Public function prototypes --------------------------------------------------------------------*/
zerr_t i2c_bsp_open(void);

zerr_t i2c_bsp_close(void);

zerr_t i2c_bsp_write(
    uint16_t address,
    const uint8_t *p_data,
    uint16_t size);

zerr_t i2c_bsp_read(
    uint16_t address,
    uint8_t *p_data,
    uint16_t size);

#ifdef __cplusplus
}
#endif

#endif /* I2C_BSP_H */

/* END OF FILE ************************************************************************************/
