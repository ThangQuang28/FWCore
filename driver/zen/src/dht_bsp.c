/**
  **************************************************************************************************
  * @file   dht_bsp.c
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

/* Global configuration. */
//#include "cfg.h"

/* Middleware. */
#include "delay.h"
/* BSP. */
#include "dht_bsp.h"

/* Private macros --------------------------------------------------------------------------------*/
#define DHT_PORT        				GPIOA
#define DHT_PIN         				GPIO_PIN_9
#define DHT_BSP_TIM                     TIM4
#define DHT_BSP_TIM_CLK_ENB()           __HAL_RCC_TIM4_CLK_ENABLE();
/* Private data types ----------------------------------------------------------------------------*/
typedef struct {
	uint8_t 						b_is_open; 		/* Flag for initializing */
	TIM_HandleTypeDef				h_tim;				/* Handle to TIM */
	
} dht_bsp_h_t;

/* Private variables -----------------------------------------------------------------------------*/
static dht_bsp_h_t gh_dht_bsp = {0};
/* Private function prototypes -------------------------------------------------------------------*/
/* Public function bodies ------------------------------------------------------------------------*/
zerr_t dht_bsp_open(void)
{
    if (gh_dht_bsp.b_is_open)
    {
        return ZERR_OK;
    }
	ZTRACE_DBG(TR_DHT_BSP, ("DEBUG: %s: open dht low level driver .. \n", __FUNCTION__));
    DHT_BSP_TIM_CLK_ENB();
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	__HAL_RCC_GPIOA_CLK_ENABLE();
	TIM_ClockConfigTypeDef sClockSourceConfig = {0};
	TIM_MasterConfigTypeDef sMasterConfig = {0};

	gh_dht_bsp.h_tim.Instance = DHT_BSP_TIM;
	gh_dht_bsp.h_tim.Init.Prescaler = 72-1;
	gh_dht_bsp.h_tim.Init.CounterMode = TIM_COUNTERMODE_UP;
	gh_dht_bsp.h_tim.Init.Period = 0xffff-1;
	gh_dht_bsp.h_tim.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	gh_dht_bsp.h_tim.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	if (HAL_TIM_Base_Init(&gh_dht_bsp.h_tim) != HAL_OK)
	{

	}
	sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
	if (HAL_TIM_ConfigClockSource(&gh_dht_bsp.h_tim, &sClockSourceConfig) != HAL_OK)
	{
		
	}
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
	if (HAL_TIMEx_MasterConfigSynchronization(&gh_dht_bsp.h_tim, &sMasterConfig) != HAL_OK)
	{

	}
	HAL_TIM_Base_Start(&gh_dht_bsp.h_tim);
	HAL_GPIO_WritePin(DHT_PORT, DHT_PIN, GPIO_PIN_RESET);

	/*Configure GPIO pin : DHT11_Pin */
	GPIO_InitStruct.Pin = DHT_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DHT_PORT, &GPIO_InitStruct);
	
    gh_dht_bsp.b_is_open = 1;

    return ZERR_OK;
}


void dht_bsp_delay_us(uint16_t us)
{
    __HAL_TIM_SET_COUNTER(&gh_dht_bsp.h_tim, 0);
    while (__HAL_TIM_GET_COUNTER(&gh_dht_bsp.h_tim) < us);
}

void dht_bsp_set_pin_out(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.Pin = DHT_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DHT_PORT, &GPIO_InitStruct);
}

void dht_bsp_set_pin_in(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.Pin = DHT_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(DHT_PORT, &GPIO_InitStruct);
}

void dht_bsp_write_pin(uint8_t value)
{
	HAL_GPIO_WritePin(DHT_PORT, DHT_PIN, value);
}

uint8_t dht_bsp_read_pin(void)
{
	uint8_t value;
	value =  HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN);
	return value;
}
/* END OF FILE ************************************************************************************/
