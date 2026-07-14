/**
  **************************************************************************************************
  * @file   dht.c
  * @brief  Starting point of this project.
  * @by     phucdh | 30-Jun-2026 | Launch for WhiteCat-FWCore.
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

#include "dht.h"
#include "dht_bsp.h"

/* Private macros --------------------------------------------------------------------------------*/
#define DHT_LOW     			0
#define DHT_HIGH    			1
#define DHT_TIMER_INTERVAL      1000     /* 1 second */
/* Private data types ----------------------------------------------------------------------------*/

typedef struct {
		uint8_t 				b_is_open; 	/* Flag for initializing */
	    float 					temperature;
		float 					humidity;
		TimerHandle_t   		dht_timer;
} dht_h_t;

/* Private variables ----------------------------------------------------------------------------*/
static dht_h_t gh_dht = {0};

/* Private function bodies -----------------------------------------------------------------------*/
static void dht_timer_hdl(TimerHandle_t xTimer);
/* Public function bodies ------------------------------------------------------------------------*/
zerr_t dht_open (void) {
	zerr_t ret = ZERR_OK;
	ZTRACE_DBG(TR_DHT, ("DEBUG: %s: open dht driver .. \n", __FUNCTION__));
	ret = dht_bsp_open();
	if (ZERR_OK != ret){
		ZTRACE_DBG(TR_DHT, ("ERROR: %s: %d : FAIL .. \n", __FUNCTION__, __LINE__));
	}
	gh_dht.dht_timer = xTimerCreate(
							"DHT",
							DHT_TIMER_INTERVAL,
							pdTRUE,
							NULL,
							dht_timer_hdl);
	
	if (NULL == gh_dht.dht_timer){
		ret = ZERR_NOT_OPEN;
	}
	/* Start periodic timer */
	if (pdPASS != xTimerStart(gh_dht.dht_timer, 2)) {
		ret = ZERR_NOT_OPEN;
	}
	
	return ret;
}

//********************************* Middle level Layer *******************************************//
static uint8_t dht_start(void)
{
    uint8_t response = 0;

    dht_bsp_set_pin_out();
    dht_bsp_write_pin(0);

    dht_bsp_delay_us(18000);

    dht_bsp_set_pin_in();

    dht_bsp_delay_us(60);

    uint8_t pin1 = dht_bsp_read_pin();
//    ZTRACE_DBG(TR_APP, ("DHT: RESP CHECK 1 pin=%d\r\n", pin1));

    if (!pin1)
    {
        dht_bsp_delay_us(60);

        uint8_t pin2 = dht_bsp_read_pin();
//        ZTRACE_DBG(TR_APP, ("DHT: RESP CHECK 2 pin=%d\r\n", pin2));

        if (pin2)
        {
            response = 1;
        }
        else
        {
            ZTRACE_DBG(TR_DHT, ("DHT: START FAIL (NO HIGH)\r\n"));
            response = 0;
        }
    }
    else
    {
        ZTRACE_DBG(TR_DHT, ("DHT: START FAIL (NO LOW)\r\n"));
    }

    uint32_t timeout = 10000;
    while (dht_bsp_read_pin())
    {
        if (--timeout == 0)
        {
            ZTRACE_DBG(TR_DHT, ("DHT: WAIT RELEASE TIMEOUT\r\n"));
            break;
        }
    }

    return response;
}

static uint8_t dht_read()
{
	uint8_t value = 0;
	dht_bsp_set_pin_in();
	for(int i = 0; i<8; i++)
	{
		while(!dht_bsp_read_pin());
		dht_bsp_delay_us(40);
		if(!dht_bsp_read_pin())
		{
			value &= ~(1<<(7-i));	
		}
		else value |= 1<<(7-i);
		while(dht_bsp_read_pin());
	}
	return value;
}

uint8_t dht_read_temp_hum(void)
{
    uint8_t temp1, temp2, rh1, rh2, sum;

    if (!dht_start())
    {
        ZTRACE_DBG(TR_APP, ("DHT: START FAIL\r\n"));
        return 0;
    }


    rh1   = dht_read();
    rh2   = dht_read();
    temp1 = dht_read();
    temp2 = dht_read();
    sum   = dht_read();

//	ZTRACE_DBG(TR_DHT,
//           ("RAW: RH1=%u RH2=%u T1=%u T2=%u SUM=%u\r\n",
//            rh1, rh2, temp1, temp2, sum));

    if (((rh1 + rh2 + temp1 + temp2) & 0xFF) != sum)
    {
        ZTRACE_DBG(TR_APP, ("DHT: CHECKSUM FAIL\r\n"));
        return 0;
    }

    gh_dht.humidity    = rh1 + (float)rh2 / 100.0f;
    gh_dht.temperature = temp1 + (float)temp2 / 100.0f;

    return 1;
}
static void dht_timer_hdl(TimerHandle_t xTimer)
{
	(void)xTimer;
	
	if (dht_read_temp_hum())
	{
		int temp_i = (int)(gh_dht.temperature * 100);
		int hum_i  = (int)(gh_dht.humidity * 100);
				ZTRACE_DBG(TR_DHT,
						   ("Temp: %d.%02d C | Hum: %d.%02d %%\r\n",
							temp_i / 100,
							temp_i % 100,
							hum_i / 100,
							hum_i % 100));
	}
}

zerr_t
dht_get_data(dht_data_t *p_data)
{
    if (NULL == p_data)
    {
        return ZERR_INVALID_PARAM;
    }

    p_data->temperature = gh_dht.temperature;
    p_data->humidity    = gh_dht.humidity;

    return ZERR_OK;
}

/* END OF FILE ************************************************************************************/
