/**
  **************************************************************************************************
  * @file   i2c_bsp.c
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

#include "i2c_bsp.h"

/* Private variables ----------------------------------------------------------------------------*/
static I2C_HandleTypeDef  gh_i2c;
static bool g_is_open = false;

/* Public function bodies ------------------------------------------------------------------------*/
/**
  *@brief Initalize I2C BSP
	*@retval ZERR_OK Initialization successful.
	*@retval     ZERR_NOT_OPEN   Failed to initialize I2C.
	*/
zerr_t i2c_bsp_open(void)
{
    GPIO_InitTypeDef gpio = {0};
		
    /* Return immediately if I2C has already been initialized. */
    if(g_is_open)
    {
        return ZERR_OK;
    }
    
		/* Enable clocks for GPIO and I2C peripheral. */
    I2C_BSP_GPIO_CLK_ENABLE();
    I2C_BSP_I2C_CLK_ENABLE();

		/* Configure SCL and SDA pins. */
    gpio.Pin = I2C_BSP_SCL_PIN | I2C_BSP_SDA_PIN;
    gpio.Mode = I2C_BSP_GPIO_MODE;
    gpio.Speed = I2C_BSP_GPIO_SPEED;

    HAL_GPIO_Init(I2C_BSP_SCL_PORT, &gpio);

		/* Configure I2C peripheral parameters. */
    gh_i2c.Instance = I2C_BSP_INSTANCE;

    gh_i2c.Init.ClockSpeed = I2C_BSP_SPEED;
    gh_i2c.Init.DutyCycle = I2C_BSP_DUTY_CYCLE;
    gh_i2c.Init.OwnAddress1 = I2C_BSP_OWN_ADDRESS;
    gh_i2c.Init.AddressingMode = I2C_BSP_ADDRESSING_MODE;
    gh_i2c.Init.DualAddressMode = I2C_BSP_DUAL_ADDRESS;
    gh_i2c.Init.OwnAddress2 = 0U;
    gh_i2c.Init.GeneralCallMode = I2C_BSP_GENERAL_CALL;
    gh_i2c.Init.NoStretchMode = I2C_BSP_NO_STRETCH;

    /* Initialize the I2C peripheral. */
    if(HAL_I2C_Init(&gh_i2c) != HAL_OK)
    {
        return ZERR_NOT_OPEN;
    }
		
		/* Verify that the I2C peripheral is ready. */
		if(HAL_I2C_GetState(&gh_i2c) != HAL_I2C_STATE_READY)
		{
			return ZERR_NOT_OPEN;
		}
		
    /* Mark I2C as initialized. */
    g_is_open = true;

    return ZERR_OK;
}

/**
  * @brief Close I2C BSP Driver
  */
zerr_t i2c_bsp_close(void)
{
    if(!g_is_open)
    {
        return ZERR_OK;
    }

    if (HAL_I2C_DeInit(&gh_i2c) != HAL_OK)
    {
        return ZERR_NOT_OPEN;
    }
		
		HAL_GPIO_DeInit(I2C_BSP_SCL_PORT, I2C_BSP_SCL_PIN | I2C_BSP_SDA_PIN);
		__HAL_RCC_I2C1_CLK_DISABLE();

g_is_open = false;

return ZERR_OK;
}

/**
  * @brief  Write data to an I2C slave device
  * @param  address: 7-bit slave address
  * @param  p_data: Pointer to transmit data buffer
  * @param  size: Number of bytes to transmit
  */
zerr_t i2c_bsp_write(
    uint16_t address,
    const uint8_t *p_data,
    uint16_t size)
{
    HAL_StatusTypeDef status;
	
	  if(address == 0U)
		{
			return ZERR_INVALID_PARAM;
		}
        
    if (p_data == NULL)
    {
        return ZERR_INVALID_PARAM;
    }
        
    if(size == 0U)
    {
        return ZERR_INVALID_PARAM;
    }

    if(!g_is_open)
    {
        return ZERR_NOT_OPEN;
    }

    status = HAL_I2C_Master_Transmit(
        &gh_i2c,
        address,
        (uint8_t *)p_data,
        size,
        I2C_BSP_TIMEOUT);

    switch (status)
    {
        case HAL_OK:
          return ZERR_OK;

        case HAL_TIMEOUT:
          return ZERR_TIME_OUT;

        default:
          return ZERR_WRITE;
    }
}

zerr_t i2c_bsp_read(
    uint16_t address,
    uint8_t *p_data,
    uint16_t size)
{
    HAL_StatusTypeDef status;
	
	  if(address == 0U)
		{
			return ZERR_INVALID_PARAM;
		}

    if(p_data == NULL)
    {
        return ZERR_INVALID_PARAM;
    }

    if(size == 0)
    {
        return ZERR_INVALID_PARAM;
    }

    if(!g_is_open)
    {
        return ZERR_NOT_OPEN;
    }

    status = HAL_I2C_Master_Receive(
        &gh_i2c,
        address,
        p_data,
        size,
        I2C_BSP_TIMEOUT);

    switch(status)
    {
        case HAL_OK:
          return ZERR_OK;

        case HAL_TIMEOUT:
          return ZERR_TIME_OUT;

        default:
          return ZERR_READ;
    }
}

/* END OF FILE ************************************************************************************/
