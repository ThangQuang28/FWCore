/**
  **************************************************************************************************
  * @file   delay_bsp.c
  * @brief  Starting point of this project.
  * @by     duonghd | 4-Nov-2024 | Launch for WhiteCat-FWCore.
  **************************************************************************************************
  * This file is part of WhiteCat-FWCore.
  **************************************************************************************************
  */

/*  Indent using spaces
    Tab width: 4 spaces
    Line width: 100 characters
    Line ending: LF (0x0A) */

/* Includes --------------------------------------------------------------------------------------*/

/* Global configuration. */
#include "zcfg.h"

#include "delay_bsp.h"

#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_dma.h"
#include "stm32f1xx_hal_tim.h"

/* Private macros --------------------------------------------------------------------------------*/

#define DELAY_BSP_TIM                       TIM2
#define DELAY_BSP_TIM_CLK_ENB()             __HAL_RCC_TIM2_CLK_ENABLE();

/* Private data types ----------------------------------------------------------------------------*/
typedef struct {
	uint8_t 						b_is_open; 		/* Flag for initializing */
	TIM_HandleTypeDef				h_tim;				/* Handle to TIM */
	
} delay_bsp_h_t;

/* Private variables ----------------------------------------------------------------------------*/
static delay_bsp_h_t gh_delay = {0};

/* Private function prototypes -------------------------------------------------------------------*/

/* Public function prototypes --------------------------------------------------------------------*/

zerr_t delay_bsp_open(void)
{
    if (gh_delay.b_is_open)
    {
        return ZERR_OK;
    }
	ZTRACE_DBG(TR_DELAY_BSP, ("DEBUG: %s: open delay low level driver .. \n", __FUNCTION__));
    DELAY_BSP_TIM_CLK_ENB();

	TIM_ClockConfigTypeDef sClockSourceConfig = {0};
	TIM_MasterConfigTypeDef sMasterConfig = {0};
	TIM_IC_InitTypeDef sConfigIC = {0};
	
	gh_delay.h_tim.Instance = DELAY_BSP_TIM;
	gh_delay.h_tim.Init.Prescaler = 71;
	gh_delay.h_tim.Init.Period = 0xFFFF;
	gh_delay.h_tim.Init.CounterMode = TIM_COUNTERMODE_UP;
	gh_delay.h_tim.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	gh_delay.h_tim.Init.RepetitionCounter = 0;
	gh_delay.h_tim.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    if (HAL_TIM_Base_Init(&gh_delay.h_tim) != HAL_OK)
    {
    }
	sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
	if (HAL_TIM_ConfigClockSource(&gh_delay.h_tim, &sClockSourceConfig) != HAL_OK)
	{
	}
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
	if (HAL_TIMEx_MasterConfigSynchronization(&gh_delay.h_tim, &sMasterConfig) != HAL_OK)
	{
	}
    if (HAL_TIM_Base_Start(&gh_delay.h_tim) != HAL_OK)
    {
		
    }

    gh_delay.b_is_open = 1;
	
    return ZERR_OK;
}

void delay_bsp_us(uint16_t us)
{
    __HAL_TIM_SET_COUNTER(&gh_delay.h_tim, 0);

    while (__HAL_TIM_GET_COUNTER(&gh_delay.h_tim) < us)
    {
    }
}

void delay_bsp_ms(uint32_t ms)
{
    while (ms--)
    {
        delay_bsp_us(1000);
    }
}
/* Private function bodies -----------------------------------------------------------------------*/
/* END OF FILE ************************************************************************************/
