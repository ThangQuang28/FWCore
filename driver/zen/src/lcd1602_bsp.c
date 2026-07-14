

/* Include ---------------------------------------------------------------------------------------*/

/* Global configuration. */
#include "zcfg.h"
#include "lcd1602_bsp.h"
/* ST driver */
#include "stm32f1xx_hal.h"

/* Private Macros --------------------------------------------------------------------------------*/

#define LCD1602_GPIO_CLK_ENB()			__HAL_RCC_GPIOB_CLK_ENABLE()
#define LCD1602_I2C_CLK_ENB()			__HAL_RCC_I2C1_CLK_ENABLE()

#define LCD_BSP_I2C                     I2C1
#define SLAVE_BSP_ADDRESS_LCD           0x27
#define LCD1602_ADDR_WRITE_SLAVE        (SLAVE_BSP_ADDRESS_LCD << 1 | 0) /* Write */
#define LCD1602_ADDR_READ_SLAVE         (SLAVE_BSP_ADDRESS_LCD << 1 | 1) /* Read */

#define LCD1602_BSP_TIMOUT				100

typedef struct {
    uint8_t      		is_open;
	I2C_HandleTypeDef 	hi2c;
    char        		data_u;
    char        		data_l;
    uint8_t     		data_t[4];
} lcd_bsp_hdl_t;

/* Private variables ----------------------------------------------------------------------------*/

static lcd_bsp_hdl_t gh_lcd = {0};

zerr_t
lcd1602_bsp_open () {
    zerr_t ret = ZERR_OK;
	
	GPIO_InitTypeDef GPIO_InitStruct = {0};
    LCD1602_GPIO_CLK_ENB();
    /**I2C1 GPIO Configuration
    PB6     ------> I2C1_SCL
    PB7     ------> I2C1_SDA
    */
    GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* Peripheral clock enable */
    LCD1602_I2C_CLK_ENB();
	
	gh_lcd.hi2c.Instance = LCD_BSP_I2C;
	gh_lcd.hi2c.Init.ClockSpeed = 100000;
	gh_lcd.hi2c.Init.DutyCycle = I2C_DUTYCYCLE_2;
	gh_lcd.hi2c.Init.OwnAddress1 = 0;
	gh_lcd.hi2c.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
	gh_lcd.hi2c.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
	gh_lcd.hi2c.Init.OwnAddress2 = 0;
	gh_lcd.hi2c.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
	gh_lcd.hi2c.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
	if (HAL_I2C_Init(&gh_lcd.hi2c) != HAL_OK)
	{
		ret = ZERR_NOT_OPEN;
	}
	
#if 0 /* Saning address i2c device */

#endif
    if (ZERR_OK == ret) {
		lcd1602_bsp_on();
    }
    return ret;
}

zerr_t
lcd1602_bsp_on (void) {
	zerr_t ret = ZERR_OK;
	lcd1602_bsp_send_cmd(0x33); /* set 4-bits interface */
	lcd1602_bsp_send_cmd(0x32);
	
	vTaskDelay(50 / portTICK_PERIOD_MS);
	lcd1602_bsp_send_cmd(0x28); /* start to set LCD function */
	
	vTaskDelay(50 / portTICK_PERIOD_MS);
	lcd1602_bsp_send_cmd(0x01); /* clear display */

	vTaskDelay(50 / portTICK_PERIOD_MS);
	lcd1602_bsp_send_cmd(0x06); /* set entry mode */
	
	vTaskDelay(50 / portTICK_PERIOD_MS);
	lcd1602_bsp_send_cmd(0x0c); /* set display to on */

	vTaskDelay(50 / portTICK_PERIOD_MS);
	lcd1602_bsp_send_cmd(0x02); /* move cursor to home and set data address to 0 */
	
	vTaskDelay(50 / portTICK_PERIOD_MS);
	lcd1602_bsp_send_cmd(0x80);
	return ret;
}

void 
lcd1602_bsp_send_cmd(char cmd) {
	char data_u, data_l;
	uint8_t data_t[4];
	data_u = (cmd&0xf0);
	data_l = ((cmd<<4)&0xf0);
	data_t[0] = data_u|0x0C;  //en=1, rs=0 -> bxxxx1100
	data_t[1] = data_u|0x08;  //en=0, rs=0 -> bxxxx1000
	data_t[2] = data_l|0x0C;  //en=1, rs=0 -> bxxxx1100
	data_t[3] = data_l|0x08;  //en=0, rs=0 -> bxxxx1000
#if defined(LCD_BSP_I2C_POLLING_MODE)
	vTaskDelay(5 / portTICK_PERIOD_MS);
	if ( HAL_OK != HAL_I2C_Master_Transmit (&gh_lcd.hi2c, LCD1602_ADDR_WRITE_SLAVE,(uint8_t *) data_t, 4, LCD1602_BSP_TIMOUT)) {
		ZTRACE_DBG(TR_LCD1602_BSP, ("ERROR: %s: fail ! .. \n", __FUNCTION__));
		lcd1602_bsp_on();
	}
#endif
#if defined (LCD_BSP_I2C_INTERRUPT_MODE)
	if (HAL_OK != HAL_I2C_Master_Transmit_IT(&gh_lcd.hiic, LCD1602_ADDR_WRITE_SLAVE, (uint8_t *) data_t, 4)) {
		ZTRACE_DBG(TR_LCD1602_BSP, ("ERROR: %s: fail %c ! .. \n", __FUNCTION__, cmd));
	}
#endif
	return;
}

void 
lcd1602_bsp_send_data(char data)  {
	char data_u, data_l;
	uint8_t data_t[4];
	data_u = (data&0xf0);
	data_l = ((data<<4)&0xf0);
	data_t[0] = data_u|0x0D;  //en=1, rs=0 -> bxxxx1101
	data_t[1] = data_u|0x09;  //en=0, rs=0 -> bxxxx1001
	data_t[2] = data_l|0x0D;  //en=1, rs=0 -> bxxxx1101
	data_t[3] = data_l|0x09;  //en=0, rs=0 -> bxxxx1001
#if defined(LCD_BSP_I2C_POLLING_MODE)
	vTaskDelay(5 / portTICK_PERIOD_MS);
	if ( HAL_OK != HAL_I2C_Master_Transmit (&gh_lcd.hi2c, LCD1602_ADDR_WRITE_SLAVE,(uint8_t *) data_t, 4, LCD1602_BSP_TIMOUT)) 
	{
		ZTRACE_DBG(TR_LCD1602_BSP, ("ERROR: %s: fail ! .. \n", __FUNCTION__));
		lcd1602_bsp_on();
	}
#endif
}

void 
lcd1602_bsp_send_string(char *str) {
	while(*str) lcd1602_bsp_send_data(*str++);
	return;
}

void 
lcd1602_bsp_put_cur(int row, int col) {
    switch(row)
    {
		case 0:
			col |= 0x80;
        break;
		case 1:
			col |= 0xC0;
        break;
		default:
		break;
    }
    lcd1602_bsp_send_cmd(col);
	return;
}

void 
lcd1602_bsp_clear(void) {
	lcd1602_bsp_send_cmd(0x80);
	for (int i=0; i < 70; i++)
	{
		lcd1602_bsp_send_data(' ');
	}
	return;
}

