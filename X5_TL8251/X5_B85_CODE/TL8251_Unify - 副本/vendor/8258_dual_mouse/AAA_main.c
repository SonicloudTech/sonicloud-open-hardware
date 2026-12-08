/********************************************************************************************************
 * @file     aaa_main.c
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
 *  cpu_sleep_wakeup
 * 			 Licensees are granted free, non-transferable use of the information in this
 *			 file under Mutual Non-Disclosure Agreement. NO WARRENTY of ANY KIND is provided.
 *	ssp_send  while(1);  cpu_wakeup_no_deepretn_back_init    ,interval:    dpi_led2
task_terminate  bonded a public add  �������  receive confirm  task_terminate  DLE   23  0xf3  txFifo small  cpu_sleep
 **************************************Telink mouse Demo*****************************************************************/

#include "AAA_public_config.h"


_attribute_data_retention_user u8 report_rate=1;

_attribute_data_retention_user int dev_info_idx;

//�жϱ�־λ
_attribute_data_retention_user u8 url_flag=0;
//url�жϼ�ʱ��
_attribute_data_retention_user u32 url_tick;

_attribute_data_retention_user u32 tick = 0;

_attribute_data_retention_user u8 sncode[8];

_attribute_data_retention_user u8 model_cnt=0;

u8 bat_check=1;
u8 model_flag=0;
u32 right_flag =0;
u32 left_flag =0;
u32 middle_flag =0;
u32 middle_tick = 0;

u8 meeting_mode_cnt=0;
u8 server_cnt=0;
extern u8 not_need;

_attribute_data_retention_user u8 pub_key[16] =
{
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10
};


_attribute_data_retention_user OUTPUT_DEV_INFO_AAA output_dev_info =
{
    0,//u32 bin_crc;
    {3, 4, 2,1,4,15}, //u8
    0,//u8 sensor_type;
    0,//u8 sensor_pd1;
    0,//u8 sensor_pd2;
    0,//u8 sensor_pd3;
};
_attribute_data_retention_user u8 ic_inf[20];



_attribute_ram_code_ void irq_handler(void)
{

	if(reg_irq_en != 0){
    if (fun_mode == RF_2M_2P4G_MODE)
    {

    		irq_handle_private_2m();

    }
    else
    {
        irq_blt_sdk_handler();
    }

	}
}

//len must 4 bytes bei beisu  beacuse *(volatile u32 *)(s_addr + idx) must 4 bytes bei beisu  the cmd is
int flash_info_load_aaa(u32 s_addr, u8 *d_addr,  int len)
{
    int idx;
    u32 buf;
    for (idx = 0; idx < (4096 - len); idx += len)
    {
        flash_read_page((u32)(s_addr + idx), 4, (u8 *)(&buf));
        if (buf == U32_MAX)
        {
            break;
        }
    }
    idx -= len;
    if (idx < 0) 		// no binding
    {
        return idx;
    }
    flash_read_page((u32)(s_addr + idx), len, d_addr);

    if (idx > 3000) 			//3k, erase flash
    {
        flash_erase_sector((u32)s_addr);

        sleep_us(10);

        flash_write_page((u32)s_addr, len, d_addr);
        idx = 0;
    }
    return idx;
}

#if IS_SINGLE_GPIO_CHANGE_MODE

void three_switch_mode_change()
{

    //gpio_setup_up_down_resistor(PIN_MODE_SWITCH,PM_PIN_PULLUP_1M);
    //sleep_us(20);
    if (IS_BLE_MODE_AAA)
    {
        flash_dev_info.mode = RF_1M_BLE_MODE;
        //gpio_set_input_en(GPIO_MODE_SWITCH,0);

    }
    else
    {
        flash_dev_info.mode = RF_2M_2P4G_MODE;
    }
    //gpio_setup_up_down_resistor(PIN_MODE_SWITCH,PM_PIN_UP_DOWN_FLOAT);
#if 0 //test switch is good
    gpio_set_output_en(PIN_BLE_LED, 1);
    while (1)
    {
        if (IS_BLE_MODE_AAA)
        {

            gpio_write(PIN_BLE_LED, LED_ON_AAA);
        }
        else
        {
            gpio_write(PIN_24G_LED, LED_ON_AAA);
        }
    }

#endif
}
#endif

void user_config_ykq()
{
    random_generator_init();  //this is must
    flash_read_page(CFG_ADR_MAC, sizeof(custom_cfg_t), &user_cfg.dev_mac[0]);
    if (user_cfg.dev_mac[0] == U8_MAX && user_cfg.dev_mac[1] == U8_MAX && user_cfg.dev_mac[2] == U8_MAX)
    {
        generateRandomNum(4, &user_cfg.dev_mac[0]);
        flash_write_page(CFG_ADR_MAC, 4, &user_cfg.dev_mac[0]);
        printf("mac:");
        for(u8 i=0;i<4;i++)
        {
            printf("%02x ",user_cfg.dev_mac[i]);
        }
        printf("\r\n");
    }

    if (user_cfg.paring_tx_power == U8_MAX)
    {
        user_cfg.paring_tx_power = DEFAULT_PAIR_TX_POWER;
    }
    if (user_cfg.tx_power == U8_MAX)
    {
        user_cfg.tx_power = DEFAULT_NORMAL_TX_POWER;
    }
    if (user_cfg.emi_tx_power == U8_MAX)
    {
        user_cfg.emi_tx_power = DEFAULT_EMI_TX_POWER;
    }

    user_cfg.sensor_direct=3;//1
    if ((user_cfg.sensor_direct == U8_MAX))
    {
        user_cfg.sensor_direct = SENSOR_DIRECTION_CLOCK_3;
    }
    else if (user_cfg.sensor_direct == 0)
    {
        user_cfg.sensor_direct = SENSOR_DIRECTION_CLOCK_3;
    }
    else if (user_cfg.sensor_direct == 1)
    {
        user_cfg.sensor_direct = SENSOR_DIRECTION_CLOCK_6;
    }
    else if (user_cfg.sensor_direct == 2)
    {
        user_cfg.sensor_direct = SENSOR_DIRECTION_CLOCK_9;
    }
    else if (user_cfg.sensor_direct == 3)
    {
        user_cfg.sensor_direct = SENSOR_DIRECTION_CLOCK_12;
    }
     //if(user_cfg.internal_cap!=0)
     {
	 	//blc_app_setExternalCrystalCapEnable(1);
     }
    //aes Key

     for (u8 i = 0; i < 16; i++)
     {
        if (user_cfg.pub_key[i] != 0xff)
        {
        	memcpy(pub_key, &user_cfg.pub_key[0], 16);
        	break;
        }
     }

     for (u8 i = 0; i < 18; i++)
     {
        if (user_cfg.device_name[i] != 0xff)
        {
        	device_name_len++;
        }
        else
        {
        	break;
        }
     }

}

int deepRetWakeUp;

_attribute_ram_code_ int main(void)     //must run in ramcode
{

    blc_pm_select_internal_32k_crystal();

	#if(MCU_CORE_TYPE == MCU_CORE_825x)
		cpu_wakeup_init();
	#elif(MCU_CORE_TYPE == MCU_CORE_827x)
		cpu_wakeup_init(LDO_MODE,EXTERNAL_XTAL_24M);
	#endif

   // cpu_wakeup_init();

    deepRetWakeUp = pm_is_MCU_deepRetentionWakeup();  //MCU deep retention wakeUp

    gpio_init(!deepRetWakeUp);    //analog resistance will keep available in deepSleep mode, so no need initialize again

#if (CLOCK_SYS_CLOCK_HZ == 16000000)
    clock_init(SYS_CLK_16M_Crystal);
#elif (CLOCK_SYS_CLOCK_HZ == 24000000)
    clock_init(SYS_CLK_24M_Crystal);
#elif (CLOCK_SYS_CLOCK_HZ == 32000000)
	clock_init(SYS_CLK_32M_Crystal);
#elif (CLOCK_SYS_CLOCK_HZ == 48000000)
	clock_init(SYS_CLK_48M_Crystal);
#endif

	if(!deepRetWakeUp){//read flash size
		blc_readFlashSize_autoConfigCustomFlashSector();
	}

	u32 offset=ota_program_bootAddr-ota_program_offset;
	u32 bin_size = 0;
	flash_read_page(offset+0x18, 4, (u8 *)&bin_size);
	flash_read_page(offset+(bin_size - 4), 4, (u8 *)&output_dev_info.bin_crc);

    if (!deepRetWakeUp)
    {
        deep_flag = analog_read(DEEP_ANA_REG0);
        ana_reg1_aaa = analog_read(USED_DEEP_ANA_REG1);
        pair_flag = ana_reg1_aaa ;//& PAIR_ANA_FLG;

        user_config_ykq();
        switch_type_init();
//        if(fun_mode == RF_1M_BLE2_MODE)
//           dev_info_idx = flash_info_load_aaa(CFG_DEVICE2_MODE_ADDR, (u8 *)&flash_dev_info.dongle_id, SAVE_MAX_IN_FLASH);
//        else
        	dev_info_idx = flash_info_load_aaa(CFG_DEVICE_MODE_ADDR, (u8 *)&flash_dev_info.dongle_id, SAVE_MAX_IN_FLASH);
        if (dev_info_idx < 0)
        {
            flash_dev_info.mast_id = 0;
            flash_dev_info.slave_mac_addr[0] = 0;
            flash_dev_info.slave_mac_addr[1] = 0;
            flash_dev_info.slave_mac_addr[2] = 0;
            flash_dev_info.slave_mac_addr[3] = 0;
            flash_dev_info.dongle_id = 0;
        }
	    blc_app_loadCustomizedParameters();  //load customized freq_offset cap value

#if DPI_SAVE_FLASH

        flash_dpi_info.idx = flash_info_load_aaa((MOUSE_DPI_ADDR), (u8 *)&flash_dpi_info.bt_dpi, 4);

        if (flash_dpi_info.idx < 0)
#endif
        {
            flash_dpi_info.bt_dpi = 1;//default
            flash_dpi_info.bt2_dpi = 1;//default
#if DPI_SAVE_FLASH
            flash_dpi_info.d24g_dpi = 1;//default
            flash_dpi_info.usb_dpi = 1;//default
#endif
        }


#if (BLE_SNIFF_DEBUG)
				flash_dev_info.mode = RF_1M_BLE_MODE;
#endif
#if (ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG==1)
				flash_dev_info.mode = RF_1M_BLE_MODE;
#endif
		//flash_dev_info.mode=RF_1M_BLE_MODE;//for test mode

    }

    hw_init();

	if (deep_flag == POWER_ON_ANA_AAA)
    {
        power_on_tick = clock_time() | 1;
#if EMI_TEST_FUN_ENABLE_AAA
        emi_process();
#endif
    }

#if (BATT_CHECK_ENABLE)  //battery check must do before OTA relative operation
    user_batt_check_init();
#endif

    blc_pm_setDeepsleepRetentionType(DEEPSLEEP_MODE_RET_SRAM_LOW32K);

	flash_read_mid_uid_with_check((u32 *)&ic_inf[0], (u8*)&ic_inf[4]);

    {u16 n=DEVICE_VERSION; printf("****init ok ****%d****v %04x**\r\n",fun_mode,n);	}
    if (fun_mode == RF_1M_BLE_MODE || fun_mode == RF_1M_BLE2_MODE)
    {
        rf_drv_init(RF_MODE_BLE_1M);
        if (deepRetWakeUp)
            user_init_deepRetn();
        else
        {
        	printf("ble\r\n");
            user_init_normal();
        }
    }
    else
    {
    	printf("2.4G\r\n");
        rf_drv_private_2m_init();//ykq change   connect ok
        if (!deepRetWakeUp)
            d24_user_init();
    }
#if(DEVICE_USB_MODE)
    //if(fun_mode == USB_MODE)
    	usb_mode_init();
#endif
    start_tick = clock_time();
    tick = clock_time();
    irq_enable();
//printf("fun_mode %d\r\n",fun_mode);

    while (1)
    {

#if (MODULE_WATCHDOG_ENABLE)
        wd_clear(); //clear watch dog   mouse_data_len  connect
#endif
#if DEBUG_TOGGLE_GPIO_ENABLE
        debug_loop_toggle();
#endif
        if (fun_mode == RF_1M_BLE_MODE || fun_mode == RF_1M_BLE2_MODE )
        {
            main_loop();
        }
        else if(fun_mode == RF_2M_2P4G_MODE)
        {
            d24_main_loop();
        }
#if(DEVICE_USB_MODE)
        else
        {
        	usb_main_loop();
        }
#endif
#if (BATT_CHECK_ENABLE)
        user_batt_check_proc();
        if (my_batVal[0]<10)
            //printf("bat_led show\n");
            led_bat_lvd();
#endif
        //deepRetWakeUp = 0;״̬
        last_btn_value = btn_value;

        if (clock_time_exceed(tick, 1000*1000))
        {
            tick = clock_time();
            device_key_send(0x55);
            server_cnt++;//上位机一段时间不交互后，重置 not_need;
            if(server_cnt>250)
            	server_cnt=61;
            if(server_cnt>60)
            	not_need=1;
            if(fun_mode == RF_2M_2P4G_MODE)
            	loop_cnt = 0;
            //my_printf_aaa("poll mode=%x,ble_status=%x,fifoNum=%x,interval=%x,latency=%x,timeout=%x\r\n", IS_BLE_MODE_AAA, ble_status_aaa, blc_ll_getTxFifoNumber(), bls_ll_getConnectionInterval(), bls_ll_getConnectionLatency(), bls_ll_getConnectionTimeout());
            //printf("%d\r\n",idle_count);
            if(meeting_mode==1)
            {
            	meeting_mode_cnt--;
            	if(meeting_mode_cnt==0)
            	{
            		unsigned char buf[8]={0x0a,0x03,0x2b};
            		ble_rx_data_cope(buf,sizeof(buf));
            	}
            }
        }
        //url
        if(url_flag)
        {
        	if(clock_time_exceed(url_tick, 20*1000))//20ms
        	{
        		//printf("\r\n time\r\n");
        		url_send_timer_handle();
        		url_tick=clock_time();
        	}
        }
        if (fun_mode == RF_1M_BLE_MODE || fun_mode == RF_1M_BLE2_MODE )
        {
        	if(right_flag>200 && left_flag>200 && middle_flag>200)
        	{
        		three_speed_switch_pair();
        		middle_flag=0;
        	}
			if((user_data.url_on_off) && middle_flag == 400)
				user_url_send();
        }else if (fun_mode == USB_MODE){
        	if(right_flag>800 && left_flag>800 && middle_flag>800)
        	{
        	    three_speed_switch_pair();
        	    middle_flag=0;
        	}
        	if((user_data.url_on_off) && middle_flag == 1300)
        		user_url_send();
        }else{
        	if(right_flag>400 && left_flag>400&& middle_flag>400)
        	{
        	    three_speed_switch_pair();
        	    middle_flag=0;
        	}
        	if((user_data.url_on_off) && middle_flag == 500)
        		user_url_send();
        }

        if(bat_check && connect_ok)
        {
        	bat_check++;
        	if(bat_check>200)
        	{
        		bat_check=0;
        		user_battery_power_check();
        	}
        }
    }

}

