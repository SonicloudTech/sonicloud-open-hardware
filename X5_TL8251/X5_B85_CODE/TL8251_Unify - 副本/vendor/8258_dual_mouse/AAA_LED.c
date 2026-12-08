/********************************************************************************************************
 * @file     aaa_led.c
 *
 * @brief    for TLSR chips
 *
 * @author	 telink
 * @date     Sep. 30, 2010
 *
 * @par      Copyright (c) 2010, Telink Semiconductor (Shanghai) Co., Ltd.
 *           All rights reserved.
 *
 *			 The information contained herein is confidential and proprietary property of Telink
 * 		     Semiconductor (Shanghai) Co., Ltd. and is available under the terms
 *			 of Commercial License Agreement between Telink Semiconductor (Shanghai)
 *			 Co., Ltd. and the licensee in separate contract or the terms described here-in.
 *           This heading MUST NOT be removed from this file.
 *
 * 			 Licensees are granted free, non-transferable use of the information in this
 *			 file under Mutual Non-Disclosure Agreement. NO WARRENTY of ANY KIND is provided.
 *		app_dpi_set led_hw_init   device_led
 *******************************************************************************************************/

#include "AAA_public_config.h"

typedef struct{
	unsigned short onTime_ms;
	unsigned short offTime_ms;
	unsigned char  repeatCount;  //0xff special for long on(offTime_ms=0)/long off(onTime_ms=0)
	 unsigned int  gpio;
} led_cfg_m;


led_cfg_m adv_24g_led = {200,	200, 1, PIN_24G_LED};
led_cfg_m adv_ble_led = {200,	200, 1, PIN_BLE_LED};
led_cfg_m adv_ble2_led = {200,	200, 1, PIN_BLE2_LED};

led_cfg_m bat_lvd_led = {500,	500, 5, PIN_BAT_LED};

led_cfg_m reconn_24g_led = {1000, 1000, 1, PIN_24G_LED};
led_cfg_m reconn_ble_led = {1000, 1000, 1, PIN_BLE_LED};
led_cfg_m reconn_ble2_led = {1000, 1000, 1, PIN_BLE2_LED};

led_cfg_m connected_led = {0, 1500,	0xFF};

_attribute_data_retention_user u8 led_time_f=0;
_attribute_data_retention_user u32 led_startTick=1;

_attribute_data_retention_user u8 led_time_f2=0;
_attribute_data_retention_user u32 led_startTick2=1;


void led_on_off(led_cfg_m* my_device_led, u8 ison)
{
#if (DEVICE_USB_MODE)
	if(IS_usb_MODE_AAA)
		return ;
#endif

	if(ison && my_device_led->onTime_ms)
	{
		gpio_write( my_device_led->gpio, 1);
		gpio_set_output_en(my_device_led->gpio, 1);
	}
	else
	{
		gpio_write(my_device_led->gpio, 0);
		gpio_set_output_en(my_device_led->gpio, 0);
	}
}

int my_device_led_setup(led_cfg_m* led_cfg)
{
        if(led_cfg->repeatCount == 0xff)
        {
        	led_on_off(led_cfg,0);
        	return 1;
        }
        else if(led_cfg->repeatCount == 0)
        	return 1;
        else
        {

        	if(led_time_f==0)
        	{
        		if(led_startTick==1 || clock_time_exceed(led_startTick, led_cfg->onTime_ms*1000))
        		{
        			led_time_f = 1;
        			led_startTick = clock_time();
        			led_on_off(led_cfg,1);
        			 //led_cfg->repeatCount--;
        		}
        	}
        	else
        	{
        		if(clock_time_exceed(led_startTick, led_cfg->onTime_ms*1000))
        		{
        			led_time_f = 0;
        			led_startTick = clock_time();
        			led_on_off(led_cfg,0);
        			//led_cfg->repeatCount--;
        		}
        	}

		return 1;
        }
}

int my_bat_led_setup2(led_cfg_m* led_cfg)
{
        if(led_cfg->repeatCount == 0xff)
        {
        	led_on_off(led_cfg,0);
        	return 1;
        }
        else if(led_cfg->repeatCount == 0)
        	return 1;
        else
        {

        	if(led_time_f2==0)
        	{
        		if(led_startTick2==1 || clock_time_exceed(led_startTick2, led_cfg->onTime_ms*1000))
        		{
        			led_time_f2 = 1;
        			led_startTick2 = clock_time();
        			led_on_off(led_cfg,1);
        			 //led_cfg->repeatCount--;
        		}
        	}
        	else
        	{
        		if(clock_time_exceed(led_startTick2, led_cfg->onTime_ms*1000))
        		{
        			led_time_f2 = 0;
        			led_startTick2 = clock_time();
        			led_on_off(led_cfg,0);
        			//led_cfg->repeatCount--;
        		}
        	}

		return 1;
        }
}

int my_device_led2_setup(led_cfg_m* led_cfg)
{
        if(led_cfg->repeatCount == 0xff)
        {
        	led_cfg->gpio=PIN_BLE_LED;
        	led_on_off(led_cfg, 0);
        	led_cfg->gpio=PIN_24G_LED;
        	led_on_off(led_cfg, 0);
        	return 1;
        }
        else if(led_cfg->repeatCount == 0)
        	return 1;
        else
        {

        	if(led_time_f==0)
        	{
        		if(led_startTick==1 || clock_time_exceed(led_startTick, led_cfg->onTime_ms*1000))
        		{
        			led_time_f = 1;
        			led_startTick = clock_time();
        			led_cfg->gpio=PIN_BLE_LED;
        			led_on_off(led_cfg, 1);
        			led_cfg->gpio=PIN_24G_LED;
        			led_on_off(led_cfg, 1);
        			 //led_cfg->repeatCount--;
        		}
        	}
        	else
        	{
        		if(clock_time_exceed(led_startTick, led_cfg->onTime_ms*1000))
        		{
        			led_time_f = 0;
        			led_startTick = clock_time();
        			led_cfg->gpio=PIN_BLE_LED;
        			led_on_off(led_cfg, 0);
        			led_cfg->gpio=PIN_24G_LED;
        			led_on_off(led_cfg, 0);
        			//led_cfg->repeatCount--;
        		}
        	}

		return 1;
        }
}


void led_2p4_Adv_poll()
{
    if (pair_flag)
    {
    	adv_24g_led.repeatCount=1;
    	my_device_led_setup(&adv_24g_led);
    }
    else
    {
    	reconn_24g_led.repeatCount=1;
    	my_device_led_setup(&reconn_24g_led);
    }
}
void led_ble_Adv_poll()
{
   if(fun_mode == RF_1M_BLE_MODE) {
	   if (pair_flag)
	   {
		   adv_ble_led.repeatCount=1;
		   my_device_led_setup(&adv_ble_led);
	   }
	   else
	   {
		   reconn_ble_led.repeatCount=1;
		   my_device_led_setup(&reconn_ble_led);
	   }
   }
//   else if(fun_mode == RF_1M_BLE2_MODE)
//   {
//	   if (pair_flag)
//	   {
//		   adv_ble2_led.repeatCount=1;
//		   my_device_led2_setup(&adv_ble2_led);
//	   }
//	   else
//	   {
//	       reconn_ble2_led.repeatCount=1;
//	       my_device_led2_setup(&reconn_ble2_led);
//	   }
//   }
   else{
	    if (pair_flag)
	    {
	    	adv_ble_led.repeatCount=1;
	    	my_device_led_setup(&adv_24g_led);
	    }
	    else
	    {
	    	reconn_ble_led.repeatCount=1;
	    	my_device_led_setup(&reconn_24g_led);
	    }
   }
}


void led_bat_lvd()
{
	bat_lvd_led.repeatCount=1;
	my_bat_led_setup2(&bat_lvd_led);//bat_hw_led
}

void led_ConnectedStatus()
{
    if (fun_mode == RF_1M_BLE_MODE)
    {
    	connected_led.gpio=PIN_BLE_LED;
    	connected_led.repeatCount=0xff;
    	my_device_led_setup(&connected_led);
    }
//    else if (fun_mode == RF_1M_BLE2_MODE)
//    {
//    	connected_led.gpio=PIN_BLE2_LED;
//        connected_led.repeatCount=0xff;
//        my_device_led2_setup(&connected_led);
//    }
    else
    {
    	connected_led.gpio=PIN_24G_LED;
    	connected_led.repeatCount=0xff;
    	my_device_led_setup(&connected_led);
    }
}

void led_close(led_cfg_m* led_cfg)
{
	gpio_write(led_cfg->gpio, 0);
	gpio_set_output_en(led_cfg->gpio, 0);
}

void led_init()
{
	led_close(&adv_ble_led);
	led_close(&adv_ble2_led);
	led_close(&adv_24g_led);
	led_close(&bat_lvd_led);
}




