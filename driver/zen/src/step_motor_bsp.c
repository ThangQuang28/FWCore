/*  Indent using spaces
    Tab width: 4 spaces
    Line width: 100 characters
    Line ending: LF (0x0A) */

/* Includes --------------------------------------------------------------------------------------*/

/* Global configuration. */
#include "zcfg.h"

#include "step_motor_bsp.h"



/* Private macros --------------------------------------------------------------------------------*/

#define STEP_MOTOR_BSP_GPIO_CLK_ENB()		__HAL_RCC_GPIOA_CLK_ENABLE()

#define STEP_MOTOR_BSP_IN1_PIN    GPIO_PIN_1

#define STEP_MOTOR_BSP_IN2_PIN    GPIO_PIN_2

#define STEP_MOTOR_BSP_IN3_PIN    GPIO_PIN_3

#define STEP_MOTOR_BSP_IN4_PIN    GPIO_PIN_4

#define STEP_MOTOR_BSP_PORT			   GPIOA

zerr_t step_motor_bsp_open(void)
{
	zerr_t ret = ZERR_OK;
    STEP_MOTOR_BSP_GPIO_CLK_ENB();

    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin   = STEP_MOTOR_BSP_IN1_PIN |
							STEP_MOTOR_BSP_IN2_PIN | 
							STEP_MOTOR_BSP_IN3_PIN | 
							STEP_MOTOR_BSP_IN4_PIN;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    HAL_GPIO_Init(STEP_MOTOR_BSP_PORT, &GPIO_InitStruct);

    HAL_GPIO_WritePin(STEP_MOTOR_BSP_PORT,
						STEP_MOTOR_BSP_IN1_PIN | 
						STEP_MOTOR_BSP_IN2_PIN | 
						STEP_MOTOR_BSP_IN3_PIN | 
						STEP_MOTOR_BSP_IN4_PIN,
        GPIO_PIN_RESET);
	return ret;
}

void step_motor_bsp_set(uint8_t in1, uint8_t in2, uint8_t in3, uint8_t in4)
{
    HAL_GPIO_WritePin(STEP_MOTOR_BSP_PORT, STEP_MOTOR_BSP_IN1_PIN, in1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEP_MOTOR_BSP_PORT, STEP_MOTOR_BSP_IN2_PIN, in2 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEP_MOTOR_BSP_PORT, STEP_MOTOR_BSP_IN3_PIN, in3 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEP_MOTOR_BSP_PORT, STEP_MOTOR_BSP_IN4_PIN, in4 ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
