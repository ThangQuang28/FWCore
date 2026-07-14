/*  Indent using spaces
    Tab width: 4 spaces
    Line width: 100 characters
    Line ending: LF (0x0A) */

#ifndef _STEP_MOTOR_BSP_H
#define _STEP_MOTOR_BSP_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes --------------------------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"
/* Global configuration. */
#include "zerr.h"

/* C Library */
#include "stdint.h"

/* Public macros ---------------------------------------------------------------------------------*/

/* Public data types -----------------------------------------------------------------------------*/

/* Public function prototypes --------------------------------------------------------------------*/

zerr_t step_motor_bsp_open(void);
void step_motor_bsp_set(uint8_t in1, uint8_t in2, uint8_t in3, uint8_t in4);

#ifdef __cplusplus
}
#endif

#endif /* _STEP_MOTOR_BSP_H */

/* END OF FILE ************************************************************************************/
