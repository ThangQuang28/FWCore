
/* Includes --------------------------------------------------------------------------------------*/

/* Global configuration */
#include "zcfg.h"

/* Middle */
#include "lcd1602.h"
#include "delay.h"

/* BSP */
#include "lcd1602_bsp.h"


/* Private macros --------------------------------------------------------------------------------*/

#define LCD1602_COLS   16

/* Private data types ----------------------------------------------------------------------------*/

typedef struct {
    uint8_t b_is_open;
} lcd1602_t;

/* Private variables -----------------------------------------------------------------------------*/

static lcd1602_t gh_lcd = {0};

/* Static buffer (NO malloc) */
static char lcd_buf[LCD1602_COLS + 1];

/* Public function bodies ------------------------------------------------------------------------*/

/**
  * @brief  Open LCD1602 driver
  */
zerr_t lcd1602_open(void)
{
    zerr_t ret = ZERR_OK;

    ZTRACE_DBG(TR_LCD1602,
        ("DEBUG: %s: open lcd1602 driver .. \n", __FUNCTION__));

    if (gh_lcd.b_is_open) {
        return ZERR_OPEN_ALREADY;
    }

    ret = lcd1602_bsp_open();
    if (ret != ZERR_OK) {
        return ret;
    }

    lcd1602_bsp_on();
    lcd1602_bsp_clear();

    gh_lcd.b_is_open = 1;

    return ZERR_OK;
}

/**
  * @brief  Print formatted text to row 0
  */
void lcd1602_first_row(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    vsnprintf(lcd_buf, sizeof(lcd_buf), fmt, args);
    va_end(args);

    lcd1602_bsp_put_cur(0, 0);
    lcd1602_bsp_send_string(lcd_buf);
}

/**
  * @brief  Print formatted text to row 1
  */
void lcd1602_second_row(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    vsnprintf(lcd_buf, sizeof(lcd_buf), fmt, args);
    va_end(args);

    lcd1602_bsp_put_cur(1, 0);
    lcd1602_bsp_send_string(lcd_buf);
}

/**
  * @brief  Clear LCD
  */
void lcd1602_cls(void)
{
    lcd1602_bsp_clear();
}

/* END OF FILE ************************************************************************************/
