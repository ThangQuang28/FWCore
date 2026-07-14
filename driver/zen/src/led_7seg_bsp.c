
/**
  **************************************************************************************************
  * @file   led7_seg_bsp.c
  * @brief  7-segment LED display driver (BSP layer)
  * @by     duonghd | 31-Dec-2024 | Launch for WhiteCat-FWCore.
  **************************************************************************************************
  * Fiverr: https://www.fiverr.com/duonghd_catw
  *******************************************************************************/
 
/*  Indent using spaces
    Tab width   : 4 spaces
    Line width  : 100 characters
    Line ending : LF (0x0A) */

/* Includes --------------------------------------------------------------------------------------*/

/* Global configuration. */
#include "zcfg.h"

/* Middleware. */
#include "esp.h"
/* BSP. */
#include "led7_seg_bsp.h"

/* ST driver. */
#include "stm32f1xx_hal.h"

/* Private macros --------------------------------------------------------------------------------*/

#define LED7_SEG_MODE_74HC595	1
#define LED7_SEG_MODE_GPIO		0
#if LED7_SEG_MODE_GPIO
    #define LED7_MODE_74HC595                   0u  /* Disable in Release mode, DON'T EDIT. */
#else
    /* Enable or disable printing error messages globally. */
    #define LED7_MODE_GPIO                      1u  /* 1: Enable, 0: Disable. */
#endif /* NDEBUG */

/* GPIO and pins for 7-segment segments */
#if defined (LED7_MODE_GPIO)
	#define LED7_SEG_ABCEG_BSP_CLK_ENB()        	__GPIOB_CLK_ENABLE();
	#define LED7_SEG_ABCEG_BSP_PORT             	GPIOB

	#define LED7_SEG_DF_BSP_CLK_ENB()        	__GPIOA_CLK_ENABLE();
	#define LED7_SEG_DF_BSP_PORT             	GPIOA

/* GPIOB */
	#define LED7_SEG_A_BSP_PIN           		GPIO_PIN_7
	#define LED7_SEG_B_BSP_PIN           		GPIO_PIN_10
	#define LED7_SEG_C_BSP_PIN           		GPIO_PIN_1
	#define LED7_SEG_E_BSP_PIN           		GPIO_PIN_0
	#define LED7_SEG_G_BSP_PIN           		GPIO_PIN_6

/* GPIOA */
	#define LED7_SEG_D_BSP_PIN           		GPIO_PIN_7
	#define LED7_SEG_F_BSP_PIN           		GPIO_PIN_6


/* -------- DIGITS -------- */

	#define LED7_SEG_DIGI1_BSP_CLK_ENB()        	__GPIOB_CLK_ENABLE();
	#define LED7_SEG_DIGI1_BSP_PORT             	GPIOB
	#define LED7_SEG_DIGI1_BSP_PIN           		GPIO_PIN_11

	#define LED7_SEG_DIGI2_BSP_CLK_ENB()        	__GPIOA_CLK_ENABLE();
	#define LED7_SEG_DIGI2_BSP_PORT             	GPIOA
	#define LED7_SEG_DIGI2_BSP_PIN           		GPIO_PIN_5

/* -------- MASK -------- */

	#define GPIOB_SEG_MASK   (LED7_SEG_A_BSP_PIN | LED7_SEG_B_BSP_PIN | LED7_SEG_C_BSP_PIN | LED7_SEG_E_BSP_PIN | LED7_SEG_G_BSP_PIN)
	#define GPIOA_SEG_MASK   (LED7_SEG_D_BSP_PIN | LED7_SEG_F_BSP_PIN)

//	
//	// "S"&"P"
//	#define LED7_CHAR_S  (LED7_SEG_A_BSP_PIN | LED7_SEG_C_BSP_PIN | LED7_SEG_D_BSP_PIN | LED7_SEG_F_BSP_PIN | LED7_SEG_G_BSP_PIN)
//	#define LED7_CHAR_P  (LED7_SEG_A_BSP_PIN | LED7_SEG_B_BSP_PIN | LED7_SEG_D_BSP_PIN | LED7_SEG_E_BSP_PIN | LED7_SEG_F_BSP_PIN | LED7_SEG_G_BSP_PIN)
	
	#define LED7_INDEX_S 11
	#define LED7_INDEX_P 12

#endif

#if defined (LED7_MODE_74HC595)

	#define LED7_MSBFIRST   0
	#define LED7_LSBFIRST   1

	#define LED7_SEG_DIGI1_BSP_CLK_ENB()        	__GPIOA_CLK_ENABLE();
	#define LED7_SEG_DIGI1_BSP_PORT             	GPIOA
	#define LED7_SEG_DIGI1_BSP_PIN           		GPIO_PIN_15

	#define LED7_SEG_DIGI2_BSP_CLK_ENB()        	__GPIOB_CLK_ENABLE();
	#define LED7_SEG_DIGI2_BSP_PORT             	GPIOB
	#define LED7_SEG_DIGI2_BSP_PIN           		GPIO_PIN_3
	
	#define LED7_SEG_DS_BSP_CLK_ENB()				__GPIOB_CLK_ENABLE();
	#define LED7_SEG_DS_BSP_PORT					GPIOB
	#define LED7_SEG_DS_BSP_PIN						GPIO_PIN_4
	
	#define LED7_SEG_STCP_BSP_CLK_ENB()				__GPIOB_CLK_ENABLE();
	#define LED7_SEG_STCP_BSP_PORT					GPIOB
	#define LED7_SEG_STCP_BSP_PIN					GPIO_PIN_5

	#define LED7_SEG_SHCP_BSP_CLK_ENB()				__GPIOB_CLK_ENABLE();
	#define LED7_SEG_SHCP_BSP_PORT					GPIOB
	#define LED7_SEG_SHCP_BSP_PIN					GPIO_PIN_6

	#define LED7_NUM_0    0x3F  // 0b00111111
	#define LED7_NUM_1    0x06  // 0b00000110
	#define LED7_NUM_2    0x5B  // 0b01011011
	#define LED7_NUM_3    0x4F  // 0b01001111
	#define LED7_NUM_4    0x66  // 0b01100110
	#define LED7_NUM_5    0x6D  // 0b01101101
	#define LED7_NUM_6    0x7D  // 0b01111101
	#define LED7_NUM_7    0x07  // 0b00000111
	#define LED7_NUM_8    0x7F  // 0b01111111
	#define LED7_NUM_9    0x6F  // 0b01101111

	#define LED7_CHAR_H   0x76  // 0b01110110

	#define LED7_DOT      0x80  // bit7 = DP
	
	#define SEG_A   (1 << 0)
	#define SEG_B   (1 << 1)
	#define SEG_C   (1 << 2)
	#define SEG_D   (1 << 3)
	#define SEG_E   (1 << 4)
	#define SEG_F   (1 << 5)
	#define SEG_G   (1 << 6)

	// "S"&"P"
	#define LED7_CHAR_S  (SEG_A | SEG_C | SEG_D | SEG_F | SEG_G)
	#define LED7_CHAR_P  (SEG_A | SEG_B | SEG_E | SEG_F | SEG_G)
	
	#define LED7_INDEX_S 11
	#define LED7_INDEX_P 12

#endif

#define LED7_SEG_INTERVAL            		2 /**< Timer interval for multiplexing digits (ms) */

/* Private data types ----------------------------------------------------------------------------*/

typedef struct {
	uint8_t is_open;                   /**< Flag: BSP opened */
	uint8_t cnt;                       /**< Multiplex counter */
	
	uint8_t num;                       /**< Current number to display */
	char    ch[3];                     /**< Optional 7-segment character (e.g., "1H") */
	
	uint8_t symbol[2];
	
	 uint8_t enable; 				   /* 1 = display ON, 0 = display OFF */
	
	TimerHandle_t gh_led7_timer;       /**< FreeRTOS timer for display multiplexing */
} led7_bsp_h_t;

/* Private variables -----------------------------------------------------------------------------*/

static led7_bsp_h_t gh_led7_seg = {0};


/* GPIOC segments (A B C E G) */
static const uint16_t seg_table_gpioB[13] =
{
    LED7_SEG_A_BSP_PIN | LED7_SEG_B_BSP_PIN | LED7_SEG_C_BSP_PIN | LED7_SEG_E_BSP_PIN,     			/* 0 */
    LED7_SEG_B_BSP_PIN | LED7_SEG_C_BSP_PIN,                                         				/* 1 */
    LED7_SEG_A_BSP_PIN | LED7_SEG_B_BSP_PIN | LED7_SEG_G_BSP_PIN | LED7_SEG_E_BSP_PIN,             	/* 2 */
    LED7_SEG_A_BSP_PIN | LED7_SEG_B_BSP_PIN | LED7_SEG_C_BSP_PIN | LED7_SEG_G_BSP_PIN,              /* 3 */
    LED7_SEG_B_BSP_PIN | LED7_SEG_C_BSP_PIN | LED7_SEG_G_BSP_PIN,                 					/* 4 */
    LED7_SEG_A_BSP_PIN | LED7_SEG_C_BSP_PIN | LED7_SEG_G_BSP_PIN,                 					/* 5 */
    LED7_SEG_A_BSP_PIN | LED7_SEG_C_BSP_PIN | LED7_SEG_E_BSP_PIN | LED7_SEG_G_BSP_PIN,              /* 6 */
    LED7_SEG_A_BSP_PIN | LED7_SEG_B_BSP_PIN | LED7_SEG_C_BSP_PIN,                             		/* 7 */
    GPIOB_SEG_MASK,                                    												/* 8 */
    LED7_SEG_A_BSP_PIN | LED7_SEG_B_BSP_PIN | LED7_SEG_C_BSP_PIN | LED7_SEG_G_BSP_PIN,    			/* 9 */
	LED7_SEG_C_BSP_PIN | LED7_SEG_E_BSP_PIN | LED7_SEG_G_BSP_PIN,									/* H */
	LED7_SEG_A_BSP_PIN | LED7_SEG_C_BSP_PIN | LED7_SEG_G_BSP_PIN,									/* S */
	LED7_SEG_A_BSP_PIN | LED7_SEG_B_BSP_PIN | LED7_SEG_E_BSP_PIN | LED7_SEG_G_BSP_PIN				/* P */
};

/* GPIOD segments (D F) */
static const uint16_t seg_table_gpioA[13] =
{
    LED7_SEG_D_BSP_PIN | LED7_SEG_F_BSP_PIN,   			 				/* 0 */
    0,                           										/* 1 */
    LED7_SEG_D_BSP_PIN,               			 						/* 2 */
    LED7_SEG_D_BSP_PIN,               			 						/* 3 */
    LED7_SEG_F_BSP_PIN,                           						/* 4 */
    LED7_SEG_D_BSP_PIN | LED7_SEG_F_BSP_PIN,               			 	/* 5 */
    LED7_SEG_D_BSP_PIN | LED7_SEG_F_BSP_PIN,   			 				/* 6 */
    0,                           										/* 7 */
    GPIOA_SEG_MASK,                      								/* 8 */
    LED7_SEG_D_BSP_PIN | LED7_SEG_F_BSP_PIN, 			                /* 9 */
	LED7_SEG_F_BSP_PIN,													/* H */
	LED7_SEG_D_BSP_PIN | LED7_SEG_F_BSP_PIN,							/* S */
	LED7_SEG_F_BSP_PIN													/* P */
};	

typedef enum {
    LED7_0 = 0,
    LED7_1,
    LED7_2,
    LED7_3,
    LED7_4,
    LED7_5,
    LED7_6,
    LED7_7,
    LED7_8,
    LED7_9,
    LED7_H,
    LED7_S,
    LED7_P,
    LED7_BLANK
} led7_symbol_t;

/* Private function prototypes -------------------------------------------------------------------*/

static void led7_seg_bsp_signal_num(uint8_t num);

static void led7_seg_hdl(TimerHandle_t xTimer);

static void led7_write_digit(uint8_t num);

static uint8_t led7_char_to_symbol(char c);

//static inline void write_bsp_bit(uint8_t bit);

//static void shift_bsp_out(uint8_t bit_order, uint8_t val);

//static void latch_bsp_595(void);

/* Public function bodies ------------------------------------------------------------------------*/

/**
 * @brief   Initialize 7-segment GPIOs and start multiplex timer.
 *
 * Configures:
 *   - GPIOA: A/B/C segments
 *   - GPIOB: D/E/F/G segments + DP + digit select pins
 *   - FreeRTOS timer for multiplexing two digits
 *
 * @retval  ZERR_OK       Initialization successful
 * @retval  ZERR_NOT_OPEN Timer creation/start failed
 */
zerr_t led7_seg_bsp_open(void) {	
	
	GPIO_InitTypeDef  GPIO_InitStruct;

#if defined (LED7_MODE_GPIO)
	
	/* Enable GPIOA clock and configure D/F, DP, DIG1/DIG2 pins */
	LED7_SEG_DF_BSP_CLK_ENB();
	
	GPIO_InitStruct.Pin = LED7_SEG_D_BSP_PIN | LED7_SEG_F_BSP_PIN | LED7_SEG_DIGI2_BSP_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(LED7_SEG_DF_BSP_PORT, &GPIO_InitStruct);
	
	/* Enable GPIOB clock and configure A/B/C/E/G pins */
	LED7_SEG_ABCEG_BSP_CLK_ENB();

	GPIO_InitStruct.Pin = LED7_SEG_A_BSP_PIN | LED7_SEG_B_BSP_PIN | LED7_SEG_C_BSP_PIN | LED7_SEG_E_BSP_PIN | LED7_SEG_G_BSP_PIN | LED7_SEG_DIGI1_BSP_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(LED7_SEG_ABCEG_BSP_PORT, &GPIO_InitStruct);

	HAL_GPIO_WritePin(LED7_SEG_ABCEG_BSP_PORT, LED7_SEG_A_BSP_PIN , GPIO_PIN_SET);
	HAL_GPIO_WritePin(LED7_SEG_ABCEG_BSP_PORT, LED7_SEG_B_BSP_PIN , GPIO_PIN_SET);
	
	HAL_GPIO_WritePin(LED7_SEG_ABCEG_BSP_PORT, LED7_SEG_C_BSP_PIN , GPIO_PIN_SET);
	HAL_GPIO_WritePin(LED7_SEG_DF_BSP_PORT, LED7_SEG_D_BSP_PIN , GPIO_PIN_SET);
	HAL_GPIO_WritePin(LED7_SEG_ABCEG_BSP_PORT, LED7_SEG_E_BSP_PIN , GPIO_PIN_SET);
	HAL_GPIO_WritePin(LED7_SEG_DF_BSP_PORT, LED7_SEG_F_BSP_PIN , GPIO_PIN_SET);
	HAL_GPIO_WritePin(LED7_SEG_ABCEG_BSP_PORT, LED7_SEG_G_BSP_PIN , GPIO_PIN_SET);
#endif
#if defined (LED7_MODE_74HC595)
	
	/* Enable clocks */
    LED7_SEG_DIGI1_BSP_CLK_ENB();
    LED7_SEG_DIGI2_BSP_CLK_ENB();
    LED7_SEG_DS_BSP_CLK_ENB();
    LED7_SEG_STCP_BSP_CLK_ENB();
    LED7_SEG_SHCP_BSP_CLK_ENB();
	
    /* -------- DIGIT 1 (PA15) -------- */
    GPIO_InitStruct.Pin   = LED7_SEG_DIGI1_BSP_PIN;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(LED7_SEG_DIGI1_BSP_PORT, &GPIO_InitStruct);

    /* -------- DIGIT 2 (PB3) -------- */
    GPIO_InitStruct.Pin = LED7_SEG_DIGI2_BSP_PIN;
    HAL_GPIO_Init(LED7_SEG_DIGI2_BSP_PORT, &GPIO_InitStruct);

    /* -------- DS (PB4) -------- */
    GPIO_InitStruct.Pin = LED7_SEG_DS_BSP_PIN;
    HAL_GPIO_Init(LED7_SEG_DS_BSP_PORT, &GPIO_InitStruct);

    /* -------- STCP (Latch) PB5 -------- */
    GPIO_InitStruct.Pin = LED7_SEG_STCP_BSP_PIN;
    HAL_GPIO_Init(LED7_SEG_STCP_BSP_PORT, &GPIO_InitStruct);

    /* -------- SHCP (Clock) PB6 -------- */
    GPIO_InitStruct.Pin = LED7_SEG_SHCP_BSP_PIN;
    HAL_GPIO_Init(LED7_SEG_SHCP_BSP_PORT, &GPIO_InitStruct);

    /* Set default states */
    HAL_GPIO_WritePin(LED7_SEG_DIGI1_BSP_PORT, LED7_SEG_DIGI1_BSP_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED7_SEG_DIGI2_BSP_PORT, LED7_SEG_DIGI2_BSP_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED7_SEG_DS_BSP_PORT,    LED7_SEG_DS_BSP_PIN,    GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED7_SEG_STCP_BSP_PORT,  LED7_SEG_STCP_BSP_PIN,  GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED7_SEG_SHCP_BSP_PORT,  LED7_SEG_SHCP_BSP_PIN,  GPIO_PIN_RESET);
	
#endif

	/* Create FreeRTOS timer for multiplexing */
	gh_led7_seg.gh_led7_timer = xTimerCreate("LED7SEG",
								  LED7_SEG_INTERVAL,
								  pdTRUE,
								  NULL,
								  led7_seg_hdl);
	
	if (NULL == gh_led7_seg.gh_led7_timer) {
		return ZERR_NOT_OPEN;
	}
	
	if (pdPASS != xTimerStart(gh_led7_seg.gh_led7_timer, 2)){
		return ZERR_NOT_OPEN;
	}
	
	gh_led7_seg.enable = 1;
	
	return ZERR_OK;
}

/**
 * @brief   Set number to display on 7-segment.
 *
 * @param   num  Number (0-99)
 */
void led7_seg_bsp_num(uint8_t num) {

    if (num > 99) num = 0;

    gh_led7_seg.symbol[0] = num / 10;
    gh_led7_seg.symbol[1] = num % 10;
}

static uint8_t led7_char_to_symbol(char c)
{
    switch(c)
    {
        case '0': return LED7_0;
        case '1': return LED7_1;
        case '2': return LED7_2;
        case '3': return LED7_3;
        case '4': return LED7_4;
        case '5': return LED7_5;
        case '6': return LED7_6;
        case '7': return LED7_7;
        case '8': return LED7_8;
        case '9': return LED7_9;
        case 'H': return LED7_H;
        case 'S': return LED7_S;
        case 'P': return LED7_P;
        case ' ': return LED7_BLANK;
        default:  return LED7_BLANK;
    }
}

/**
 * @brief   Display a 7-segment character string (e.g., "1H", "2H")
 *
 * @param   ch  Pointer to string (max 2 characters)
 */
void led7_seg_bsp_char(char * ch) 
{
    gh_led7_seg.symbol[0] = led7_char_to_symbol(ch[0]);
    gh_led7_seg.symbol[1] = led7_char_to_symbol(ch[1]);
}

void led7_seg_bsp_off(void)
{
    gh_led7_seg.enable = 0;

    /* Disable both digits */
    HAL_GPIO_WritePin(LED7_SEG_DIGI1_BSP_PORT,
                      LED7_SEG_DIGI1_BSP_PIN,
                      GPIO_PIN_SET);

    HAL_GPIO_WritePin(LED7_SEG_DIGI2_BSP_PORT,
                      LED7_SEG_DIGI2_BSP_PIN,
                      GPIO_PIN_SET);

    /* Turn OFF all segments */
    HAL_GPIO_WritePin(LED7_SEG_ABCEG_BSP_PORT,
                      GPIOB_SEG_MASK,
                      GPIO_PIN_SET);

    HAL_GPIO_WritePin(LED7_SEG_DF_BSP_PORT,
                      GPIOA_SEG_MASK,
                      GPIO_PIN_SET);
}

void led7_seg_bsp_on(void)
{
    gh_led7_seg.enable = 1;
}

void led7_seg_bsp_toggle(void)
{
	if (gh_led7_seg.enable)
    {
        led7_seg_bsp_off();
		esp_event_light_off();
    }
    else
    {
        led7_seg_bsp_on();
		esp_event_light_on();
    }
}

/* Private function bodies -----------------------------------------------------------------------*/


/**
 * @brief   Multiplex timer handler for 2-digit 7-segment display.
 *
 * @param   xTimer  Timer handle (unused)
 */
static void led7_seg_hdl(TimerHandle_t xTimer)
{
	if (0 == gh_led7_seg.enable)
    {
        return;
    }
	
	gh_led7_seg.cnt ^= 1;

    HAL_GPIO_WritePin(LED7_SEG_DIGI1_BSP_PORT, LED7_SEG_DIGI1_BSP_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED7_SEG_DIGI2_BSP_PORT, LED7_SEG_DIGI2_BSP_PIN, GPIO_PIN_SET);

    if (gh_led7_seg.cnt == 0)
    {
        led7_seg_bsp_signal_num(gh_led7_seg.symbol[0]);
        HAL_GPIO_WritePin(LED7_SEG_DIGI1_BSP_PORT, LED7_SEG_DIGI1_BSP_PIN, GPIO_PIN_RESET);
    }
    else
    {
        led7_seg_bsp_signal_num(gh_led7_seg.symbol[1]);
        HAL_GPIO_WritePin(LED7_SEG_DIGI2_BSP_PORT, LED7_SEG_DIGI2_BSP_PIN, GPIO_PIN_RESET);
    }
}

/**
 * @brief   Output the segment pins corresponding to number.
 *
 * @param   num  Digit (0-9) or special char index (10 = 'H')
 */
static void led7_seg_bsp_signal_num(uint8_t num) {

#if defined (LED7_MODE_GPIO)
	
	    /* Clear all segments */
    HAL_GPIO_WritePin(LED7_SEG_ABCEG_BSP_PORT, GPIOB_SEG_MASK, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED7_SEG_DF_BSP_PORT,    GPIOA_SEG_MASK,    GPIO_PIN_SET);

    /* Set required segments */
    HAL_GPIO_WritePin(LED7_SEG_ABCEG_BSP_PORT, seg_table_gpioB[num], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED7_SEG_DF_BSP_PORT,    seg_table_gpioA[num],    GPIO_PIN_RESET);
#endif

#if defined (LED7_MODE_74HC595)
	switch (num) {
        case 0: 
			shift_bsp_out(LED7_MSBFIRST, LED7_NUM_0);
			latch_bsp_595();
		break;
        case 1: 
			shift_bsp_out(LED7_MSBFIRST, LED7_NUM_1);
			latch_bsp_595();
		break;
        case 2: 
			shift_bsp_out(LED7_MSBFIRST, LED7_NUM_2);
			latch_bsp_595(); 
		break;
        case 3: 
			shift_bsp_out(LED7_MSBFIRST, LED7_NUM_3);
			latch_bsp_595(); 
		break;
        case 4: 
			shift_bsp_out(LED7_MSBFIRST, LED7_NUM_4);
			latch_bsp_595();
		break;
        case 5: 
			shift_bsp_out(LED7_MSBFIRST, LED7_NUM_5);
			latch_bsp_595();
		break;
        case 6: 
			shift_bsp_out(LED7_MSBFIRST, LED7_NUM_6);
			latch_bsp_595();
		break;
        case 7: 
			shift_bsp_out(LED7_MSBFIRST, LED7_NUM_7);
			latch_bsp_595(); 
		break;
        case 8: 
			shift_bsp_out(LED7_MSBFIRST, LED7_NUM_8);
			latch_bsp_595();
		break;
        case 9: 
			shift_bsp_out(LED7_MSBFIRST, LED7_NUM_9);
			latch_bsp_595();
		break;
		case 10: 
			shift_bsp_out(LED7_MSBFIRST, LED7_CHAR_H);
			latch_bsp_595(); 
		break;
		case LED7_INDEX_S: 
			shift_bsp_out(LED7_MSBFIRST, LED7_CHAR_S);
			latch_bsp_595(); 
		break;
		case LED7_INDEX_P: 
			shift_bsp_out(LED7_MSBFIRST, LED7_CHAR_P);
			latch_bsp_595(); 
		break;
        default: 
			break;
    }
#endif

}
static void led7_write_digit(uint8_t num)
{
	
}
#if defined (LED7_MODE_74HC595)
void shift595_write(uint8_t data)
{
    shift_bsp_out(LED7_MSBFIRST, data);
    latch_bsp_595();
}

/* Private function prototypes -------------------------------------------------------------------*/

static inline void write_bsp_bit(uint8_t bit)
{
    HAL_GPIO_WritePin(LED7_SEG_DS_BSP_PORT, LED7_SEG_DS_BSP_PIN, bit ? GPIO_PIN_SET : GPIO_PIN_RESET);

    // Clock Of SHCP
    HAL_GPIO_WritePin(LED7_SEG_SHCP_BSP_PORT, LED7_SEG_SHCP_BSP_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED7_SEG_SHCP_BSP_PORT, LED7_SEG_SHCP_BSP_PIN, GPIO_PIN_RESET);
}

static void shift_bsp_out(uint8_t bit_order, uint8_t value)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        uint8_t bit;

        if (bit_order == LED7_LSBFIRST)
            bit = (value & (1 << (7 - i))) != 0;
        else
            bit = (value & (1 << i)) != 0;

        write_bsp_bit(bit);
    }
}

static void latch_bsp_595(void)
{
    HAL_GPIO_WritePin(LED7_SEG_STCP_BSP_PORT, LED7_SEG_STCP_BSP_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED7_SEG_STCP_BSP_PORT, LED7_SEG_STCP_BSP_PIN, GPIO_PIN_RESET);
}
#endif
/* END OF FILE ************************************************************************************/
