/********************************************************************************************************
 * @file     aaa_public.c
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
 *
 *******************************************************************************************************/

#include "AAA_public_config.h"
#if MUTI_DEVICE_SWITCH_DEBUG
	#define COMB_BTN_PAIR  (MS_BTN_LEFT)
#else
#define COMB_BTN_PAIR  (MS_BTN_LEFT|MS_BTN_MIDDLE|MS_BTN_RIGHT)
#endif
#if DOUBLE_CLICK_LEFT_FUN_ENABLE

    _attribute_data_retention_user static u32 double_click_left_tick;
    _attribute_data_retention_user static u8 has_double_click_cnt;
    _attribute_data_retention_user u8 has_double_click_left = 0;
    #define DOUBLE_CLICK_LEFT_INTERVAL  40000

#endif
u8 auto_draw_flag=0;
_attribute_data_retention_user  u8 switch_type=TWO_SPEED_SWITCH;
_attribute_data_retention_user  u8 active_disconnect_reason=0;

_attribute_data_retention_user  u32 power_on_tick = 0;
_attribute_data_retention_user  u8 device_name_len = 0;
_attribute_data_retention_user  u8 connect_ok = 0;


_attribute_data_retention_user custom_cfg_t   user_cfg;
_attribute_data_retention_user u8 fun_mode = RF_1M_BLE_MODE;
_attribute_data_retention_user FLASH_DEV_INFO_AAA flash_dev_info;
_attribute_data_retention_user FLASH_DPI_INFO_AAA flash_dpi_info;
_attribute_data_retention_user FLASH_bte_INFO_AAA flash_mode_info;
_attribute_data_retention_user FLASH_USER_DATA_INFO_AAA user_data;

_attribute_data_retention_user u8 suspend_wake_up_enable = 1;
_attribute_data_retention_user u8 deep_flag = POWER_ON_ANA_AAA;
_attribute_data_retention_user u8 pair_flag = 0;
_attribute_data_retention_user u8 ana_reg1_aaa = 0;
_attribute_data_retention_user u8 has_been_paired_flag = 0;


_attribute_data_retention_user u8 has_new_report_aaa;
_attribute_data_retention_user u8 has_new_key_event = 0;


_attribute_data_retention_user u8 combination_flag = 0;
_attribute_data_retention_user TX_FIFO_AAA_STRUCT tx_fifo_aaa;


_attribute_data_retention_user u16 btn_value = 0;
_attribute_data_retention_user u16 last_btn_value = 0;
_attribute_data_retention_user u8 mouse_btn_in_sensor;
//u8 last_mosue_btn_in_sensor;
_attribute_data_retention_user mouse_data_t ms_data;
_attribute_data_retention_user mouse_data_t ms_buf;

_attribute_data_retention_user u8 wheel_pre = 0;
_attribute_data_retention_user u8 wheel_status;

_attribute_data_retention_user u8 hold_ret=0;
_attribute_data_retention_user u8 m_hold_ret=0;


_attribute_data_retention_user u8 smart_long_press_flag = 0;
_attribute_data_retention_user u8 voice_long_press_flag = 0;
_attribute_data_retention_user u8 meeting_single_flag = 0;
_attribute_data_retention_user u8 m_long_press_flag = 0;
_attribute_data_retention_user u8 meeting_mode=0;

_attribute_data_retention_user u8 fast_mode=0;

u16 pair_cnt = 0;
u16 pair_count=0;
u8 cloud_mode=0;
u8 not_need=1;
u16 ai_hold_ret=0;
extern u32 left_flag;
extern u32 right_flag;
extern u32 middle_flag;
extern u32 middle_tick;
extern u8 sncode[8];
extern u8 ota_start;
extern u16 next_p_ok;

void flash_write_page_user(unsigned long addr, unsigned long len, unsigned char *buf)
{

    u16 write_cnt = len / 8;
    u8 last_write_len = len % 8;

    for(int i = 0; i < write_cnt; i++) {
        flash_write_page((addr + 8 * i), 8, (buf + 8 * i));
        sleep_us(20);
    }

    if (last_write_len > 0)
        flash_write_page((addr + 8 * write_cnt), last_write_len, (buf + 8 * write_cnt));
}

void save_dev_info_flash()
{
#if (ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG==0)

    dev_info_idx += SAVE_MAX_IN_FLASH;
	if(dev_info_idx>4000)
	{
		if(fun_mode == RF_1M_BLE2_MODE)
			flash_erase_sector(CFG_DEVICE2_MODE_ADDR);
		else
			flash_erase_sector(CFG_DEVICE_MODE_ADDR);
		dev_info_idx=0;	
	}
		
	if(fun_mode == RF_1M_BLE2_MODE)
	{
		 flash_write_page_user(CFG_DEVICE2_MODE_ADDR + dev_info_idx, SAVE_MAX_IN_FLASH, (u8 *)&flash_dev_info.dongle_id);
		 flash_info_load_aaa(CFG_DEVICE2_MODE_ADDR, (u8 *)&flash_dev_info.dongle_id, SAVE_MAX_IN_FLASH);
	}
	else
	{
		flash_write_page_user(CFG_DEVICE_MODE_ADDR + dev_info_idx, SAVE_MAX_IN_FLASH, (u8 *)&flash_dev_info.dongle_id);
		flash_info_load_aaa(CFG_DEVICE_MODE_ADDR, (u8 *)&flash_dev_info.dongle_id, SAVE_MAX_IN_FLASH);
	}

	printf("*****slave_mac:%02x\r\n",flash_dev_info.slave_mac_addr[flash_dev_info.mast_id]);
    //sleep_us(50000);
#endif
}

#if BUTTON_FUN_ENABLE_AAA

_attribute_data_retention_user  u32 btn_tick = 0;
_attribute_data_retention_user 	u32 btn_pins[BTN_NUM_AAA] = BTN_MATRIX;

void btn_set_wakeup_level_suspend(u8 enable)
{
    for (u8 i = 0; i < BTN_NUM_AAA; i++)
    {
        if (gpio_read(btn_pins[i]))
        {
            cpu_set_gpio_wakeup(btn_pins[i], 0, enable); //low wakeup suspend

        }
        else
        {
            cpu_set_gpio_wakeup(btn_pins[i], 1, enable);
        }
    }

}


void btn_set_wakeup_level_deep()
{
    for (u8 i = 0; i < BTN_NUM_AAA; i++)
    {
        if (gpio_read(btn_pins[i]))
        {
            cpu_set_gpio_wakeup(btn_pins[i], 0, 1); //low wakeup suspend
            //connected_idle_time_count_ykq=0;
        }
        else
        {
            cpu_set_gpio_wakeup(btn_pins[i], 1, 1);
        }
    }

}


static void btn_init_hw()
{
#if 1
    for (u8 i = 0; i < BTN_NUM_AAA; i++)
    {

        gpio_set_input_en(btn_pins[i], 1);
        gpio_set_output_en(btn_pins[i], 0);
        gpio_setup_up_down_resistor(btn_pins[i], PM_PIN_PULLUP_1M);
        gpio_set_func(btn_pins[i],AS_GPIO);

    }
    //��������ⰴ����ʼ��
    refer_voice_btn.button_type=PRESS_UP;
    refer_smart_btn.button_type=PRESS_UP;
    refer_m_btn.button_type=PRESS_UP;
    refer_pair_btn.button_type=PRESS_UP;
    refer_translate_btn.button_type=PRESS_UP;

    //�����¼���ʼ��
    my_btn.voice_ev.event_type=PRESS_UP;

    my_btn.smart_ev.event_type=PRESS_UP;

    my_btn.m_ev.event_type=PRESS_UP;

    my_btn.pair_ev.event_type=PRESS_UP;

    my_btn.translate_ev.event_type=PRESS_UP;
//    mode_ev.event_type=PRESS_UP;
//    mode_ev.button_index=BTN_MODE;


#endif
    //btn_set_wakeup_level_suspend();
}
void ble_start_pair()
{
	set_pair_flag();
	if(connect_ok)
	{
		active_disconnect_reason=BLE_PAIR_REBOOT_ANA_AAA;
	}
	else
	{
		user_reboot(BLE_PAIR_REBOOT_ANA_AAA);
	}
//telink public
}
void three_speed_switch_pair()
{
	if(!user_data.url_on_off){
		user_data.url_on_off = 1;
		save_user_data();
	}
	if(fun_mode==RF_1M_BLE_MODE || fun_mode == RF_1M_BLE2_MODE)
	{
		ble_start_pair();
	}
	else if(fun_mode==RF_2M_2P4G_MODE)
	{
		d24_start_pair();
	}
}
void two_speed_switch_pair()
{
	if(!user_data.url_on_off){
		user_data.url_on_off = 1;
		save_user_data();
	}
	if(fun_mode==RF_1M_BLE_MODE || fun_mode == RF_1M_BLE2_MODE)
	{
		if ((((btn_value&COMB_BTN_PAIR)==COMB_BTN_PAIR)||((btn_value&MS_BTN_MODE)==MS_BTN_MODE)) && (clock_time_exceed(btn_tick, 2100000))) 
		{
			ble_start_pair();
		}
	}
	else 
	{
		if ((((btn_value&COMB_BTN_PAIR)==COMB_BTN_PAIR)) && (clock_time_exceed(btn_tick, 2100000))) 
		{
			d24_start_pair();
		}
	}
}
void three_switch_mode_change_poll()
{
    _attribute_data_retention_user static u32 tick;
    if (IS_BLE_MODE_AAA)
    {
        flash_dev_info.mode = RF_1M_BLE_MODE || fun_mode == RF_1M_BLE2_MODE;
    }
    else
    {
        flash_dev_info.mode = RF_2M_2P4G_MODE;
    }
    if (fun_mode != flash_dev_info.mode)
    {
        if (clock_time_exceed(tick, 300000))
        {
            user_reboot(MODE_CHANGE_REBOOT_ANA_AAA);
        }
    }
    else
    {
        tick = clock_time();
    }
}
void two_switch_mode_change_poll(u8 event_new)
{
//	attribute_data_retention_user static u8 mode_btn_release_cnt = 0;
   u8 need_change_mode=0;
if (event_new)
{
		if ((pair_flag == 1))
		{
				need_change_mode=1;
        }
		else
		{
			need_change_mode=1;
		}
		if(need_change_mode)
		{
			clear_pair_flag();
			if (fun_mode == RF_1M_BLE_MODE)
            {
              	if(connect_ok)
				{
              		printf("ble_connect_ok\r\n");
					active_disconnect_reason=MODE_CHANGE_REBOOT_ANA_AAA;
					flash_mode_info.bte_mode = 	RF_2M_2P4G_MODE;
					flash_mode_info.idx += 4;
					flash_write_page(MODE_ADDR + flash_mode_info.idx, 4, (u8 *)&flash_mode_info.bte_mode);
					user_reboot(MODE_CHANGE_REBOOT_ANA_AAA);
				}
				else
				{
					printf("ble_connect_on\r\n");
					flash_dev_info.mode = RF_2M_2P4G_MODE;
					flash_mode_info.bte_mode = 	RF_2M_2P4G_MODE;
					flash_mode_info.idx += 4;
					flash_write_page(MODE_ADDR + flash_mode_info.idx, 4, (u8 *)&flash_mode_info.bte_mode);

    				save_dev_info_flash();
    				user_reboot(MODE_CHANGE_REBOOT_ANA_AAA);
				}
            }
            else if (fun_mode == RF_2M_2P4G_MODE)
            {
            	if(connect_ok)
            	{
            		printf("ble2_connect_ok\r\n");
            		active_disconnect_reason=MODE_CHANGE_REBOOT_ANA_AAA;
            		flash_mode_info.bte_mode = 	RF_1M_BLE_MODE;
					flash_mode_info.idx += 4;
					flash_write_page(MODE_ADDR + flash_mode_info.idx, 4, (u8 *)&flash_mode_info.bte_mode);
					user_reboot(MODE_CHANGE_REBOOT_ANA_AAA);
            	}
            	else
            	{
            		printf("ble2_connect_on\r\n");
            		flash_dev_info.mode = RF_1M_BLE_MODE;
            		flash_mode_info.bte_mode = 	RF_1M_BLE_MODE;
            		flash_mode_info.idx += 4;
            		flash_write_page(MODE_ADDR + flash_mode_info.idx, 4, (u8 *)&flash_mode_info.bte_mode);
            	    save_dev_info_flash();
            	    user_reboot(MODE_CHANGE_REBOOT_ANA_AAA);
            	}
            }
    	}
	}
}
//void muti_device_change()
//{
//    if (fun_mode == RF_1M_BLE_MODE)
//    {
//        if (last_btn_value == MS_BTN_DEVICE_1)
//        {
//            if (flash_dev_info.mast_id != 0) //1
//            {
//                flash_dev_info.mast_id = 0;
//                if (connect_ok)
//                {
//                    active_disconnect_reason=MUTI_DEVICE_REBOOT_ANA_AAA;
//                }
//                else
//                {
//					clear_pair_flag();
//                    save_dev_info_flash();
//                    user_reboot(MUTI_DEVICE_REBOOT_ANA_AAA);
//                }
//            }
//        }
//        else if (last_btn_value == MS_BTN_DEVICE_2)
//        {
//            if (flash_dev_info.mast_id != 1) //2
//            {
//                flash_dev_info.mast_id = 1;
//                if (connect_ok)
//                {
//                    active_disconnect_reason=MUTI_DEVICE_REBOOT_ANA_AAA;
//                }
//                else
//                {
//					clear_pair_flag();
//                    save_dev_info_flash();
//                    user_reboot(MUTI_DEVICE_REBOOT_ANA_AAA);
//                }
//            }
//        }
//		 else if (last_btn_value == MS_BTN_DEVICE_3)
//        {
//            if (flash_dev_info.mast_id != 2) //2
//            {
//                flash_dev_info.mast_id = 2;
//                if (connect_ok)
//                {
//                    active_disconnect_reason=MUTI_DEVICE_REBOOT_ANA_AAA;
//    }
//                else
//                {
//					clear_pair_flag();
//                    save_dev_info_flash();
//                    user_reboot(MUTI_DEVICE_REBOOT_ANA_AAA);
//                }
//            }
//        }
//		  else if (last_btn_value == MS_BTN_DEVICE_4)
//        {
//            if (flash_dev_info.mast_id != 3) //2
//            {
//                flash_dev_info.mast_id = 3;
//                if (connect_ok)
//                {
//                    active_disconnect_reason=MUTI_DEVICE_REBOOT_ANA_AAA;
//                }
//                else
//                {
//					clear_pair_flag();
//                    save_dev_info_flash();
//                    user_reboot(MUTI_DEVICE_REBOOT_ANA_AAA);
//                }
//            }
//        }
//    }
//}
//void button_process_telink_v21a(u8 event_new)
//{
//#if 1 //for test
//    if((last_btn_value & MS_BTN_K4) && event_new)
//    {
//		auto_draw_flag^=0x01;
//    }
//
//	if((last_btn_value & MS_BTN_K5) && event_new)
//    {
//		report_rate=(report_rate&0xf)>>1;
//		if(report_rate==1)
//		{
//			report_rate=8;//125
//		}
//    }
//#endif
//    //attribute_data_retention_user static u8 d24g_power_on_Pair_flag = 0;
//    //-----------------cpi ------------------------
//
//    if ((last_btn_value & MS_BTN_CPI) && event_new)
//    {
//#if SENSOR_FUN_ENABLE_AAA
//        if (connect_ok)
//        {
//        	printf("dpi_led_show\n");
//            btn_dpi_set();
//        }
//#endif
//    }
//    //-----------------pair ------------------------
//    if(pair_flag==0)
//    {
//		if(switch_type==THREE_SPEED_SWITCH)
//        {
//			 three_speed_switch_pair();
//		}
//		else
//		{
//			two_speed_switch_pair();
//        }
//
//    }
//
//    //-----------------mode change ------------------------
//	if(switch_type==THREE_SPEED_SWITCH)
//    {
//		three_switch_mode_change_poll();
//            }
//            else
//     {
//		two_switch_mode_change_poll(event_new);
//	}
//    //-----------------muti_device switch ------------------------
//	muti_device_change();
//
//}
void change_mode(void)
{
	two_switch_mode_change_poll(1);
}
void disconnect_button_handle(void)
{
	voice_long_press_flag = 0;
	smart_long_press_flag = 0;
	m_long_press_flag = 0;
	meeting_mode = 0;
	ui_enable_mic(0);
}


static inline u8 button_get_status(u32 pin)
    {
    u8 value = 0; //no button press

    if (!gpio_read(pin)) //connect gnd creat led adv task
        {
        value = 1;

                }
                else
                {
        gpio_setup_up_down_resistor(pin, PM_PIN_PULLDOWN_100K);
        gpio_write(pin, 0);
        sleep_us(10);
        if (gpio_read(pin))
            {
            value = 2;
        }
        gpio_write(pin, 1);
        gpio_setup_up_down_resistor(pin, PM_PIN_PULLUP_1M);
    }

    //-----------------muti_device switch ------------------------
    return value;
}
u16 btn_scan()
{
    u16 now_value = 0;
    //������������������ԭ��������
    if (!gpio_read(PIN_BTN_LEFT))
    {
    	left_flag++;
        now_value |= MS_BTN_LEFT;
    }else
    {
    	left_flag=0;
    }
    if (!gpio_read(PIN_BTN_RIGHT))
    {
		right_flag++;
        now_value |= MS_BTN_RIGHT;

    }else
    {
    	right_flag=0;
    }
    if (!gpio_read(PIN_BTN_MIDDLE))
    {
		middle_flag++;
		middle_tick=clock_time();
		now_value |= MS_BTN_MIDDLE;
    }else
    {
    	middle_flag=0;
    	middle_tick=0;
    }


    //M����DPI����AI�����������Զ����¼���
#ifdef PIN_BTN_AI
    {
    	//AI����־λ
    	if(gpio_read(PIN_BTN_AI))
    		smart_btn.button_type=PRESS_UP;
    	else
    	{
    		now_value |= MS_BTN_AI;
    		smart_btn.button_type=PRESS_DOWN;
    	}
    }
#endif

#ifdef PIN_BTN_VOICE
    {
    	//��������־λ
    	if(gpio_read(PIN_BTN_VOICE))
    	    voice_btn.button_type=PRESS_UP;
    	else
    	{
    		now_value |= MS_BTN_VOICE;
    	    voice_btn.button_type=PRESS_DOWN;
    	}
    }
#endif

#ifdef PIN_BIN_M
    {
        //M����־λ
    	if(gpio_read(PIN_BIN_M))
    	    m_btn.button_type=PRESS_UP;
    	else
    	{
    		now_value |= MS_BTN_M;
    	    m_btn.button_type=PRESS_DOWN;
    	}
    }
#endif

#ifdef PIN_BTN_PAIR
    {
        //��Լ���־λ
    	if(gpio_read(PIN_BTN_PAIR))
    	    pair_btn.button_type=PRESS_UP;
    	else
    	{
    		now_value |= MS_BTN_PAIR;
    	    pair_btn.button_type=PRESS_DOWN;
    	}
    }
#endif

#ifdef PIN_BIN_TRANSLATE
    {
        //�������־λ
    	if(gpio_read(PIN_BIN_TRANSLATE))
    	    translate_btn.button_type=PRESS_UP;
    	else
    	{
    		now_value |= MS_BTN_DPI;
    	    translate_btn.button_type=PRESS_DOWN;
    	}
    }
#endif

    if(left_flag>195 &&  right_flag>195 && middle_flag>195)
            now_value=0;

    return  now_value;
}

//�Զ��尴������
void btn_event_handle()
{
	if(smart_btn.button_type!=refer_smart_btn.button_type)
	{
		if(smart_btn.button_type==PRESS_DOWN)
		{//�����¼�
			my_btn.smart_ev.event_type=PRESS_DOWN;
			my_btn.smart_ev.event_flag.press_down_f=1;
			refer_smart_btn.button_type=PRESS_DOWN;

			//������ʱ�жϼ�ʱ��
			smart_btn.button_flag.long_press_t=clock_time();
			smart_btn.button_flag.long_start_tf=1;

			if(smart_btn.button_flag.double_press_f)
			{//�ڶ��ΰ��£���Ϊ˫��
				my_btn.smart_ev.event_type=DOUBLE_CLICK;
				my_btn.smart_ev.event_flag.double_click_f=1;
				smart_btn.button_flag.double_press_tf=0;
			}

		}
		else
		{//�ɿ��¼�
			refer_smart_btn.button_type=PRESS_UP;
			my_btn.smart_ev.event_type=PRESS_UP;
			my_btn.smart_ev.event_flag.press_up_f=1;
			my_btn.smart_ev.event_flag.long_press_hold_f=0;


			//��˫����ʱ��
			if(!smart_btn.button_flag.double_press_f)
			{

				if(!smart_btn.button_flag.long_hold_tf)
				{
					smart_btn.button_flag.double_press_t=clock_time();
					smart_btn.button_flag.double_press_tf=1;
					smart_btn.button_flag.double_press_f=1;
				}
			}
			else
				smart_btn.button_flag.double_press_f=0;

			smart_btn.button_flag.long_start_tf=0;
			smart_btn.button_flag.long_hold_tf=0;

		}
	}
	if(voice_btn.button_type!=refer_voice_btn.button_type)
	{
		if(voice_btn.button_type==PRESS_DOWN)
		{//����
			my_btn.voice_ev.event_type=PRESS_DOWN;
			my_btn.voice_ev.event_flag.press_down_f=1;
			refer_voice_btn.button_type=PRESS_DOWN;

			//������ʱ�жϼ�ʱ��
			voice_btn.button_flag.long_press_t=clock_time();
			voice_btn.button_flag.long_start_tf=1;

			if(voice_btn.button_flag.double_press_f)
			{//�ڶ��ΰ��£���Ϊ˫��
				my_btn.voice_ev.event_type=DOUBLE_CLICK;
				my_btn.voice_ev.event_flag.double_click_f=1;
				voice_btn.button_flag.double_press_tf=0;
			}
		}
		else
		{//�ɿ�
			refer_voice_btn.button_type=PRESS_UP;
			my_btn.voice_ev.event_type=PRESS_UP;
			my_btn.voice_ev.event_flag.press_up_f=1;
			my_btn.voice_ev.event_flag.long_press_hold_f=0;


			//��˫����ʱ��
			if(!voice_btn.button_flag.double_press_f)
			{

				if(!voice_btn.button_flag.long_hold_tf)
				{
					voice_btn.button_flag.double_press_t=clock_time();
					voice_btn.button_flag.double_press_tf=1;
					voice_btn.button_flag.double_press_f=1;
				}
			}
			else
				voice_btn.button_flag.double_press_f=0;

			voice_btn.button_flag.long_start_tf=0;
			voice_btn.button_flag.long_hold_tf=0;

		}
	}
	if(m_btn.button_type!=refer_m_btn.button_type)
	{
		if(m_btn.button_type==PRESS_DOWN)
		{//����
			my_btn.m_ev.event_type=PRESS_DOWN;
			my_btn.m_ev.event_flag.press_down_f=1;
			refer_m_btn.button_type=PRESS_DOWN;

			//������ʱ�жϼ�ʱ��
			m_btn.button_flag.long_press_t=clock_time();
			m_btn.button_flag.long_start_tf=1;

			if(m_btn.button_flag.double_press_f)
			{//�ڶ��ΰ��£���Ϊ˫��
				my_btn.m_ev.event_type=DOUBLE_CLICK;
				my_btn.m_ev.event_flag.double_click_f=1;
				m_btn.button_flag.double_press_tf=0;
			}
		}
		else
		{//�ɿ�
			refer_m_btn.button_type=PRESS_UP;
			my_btn.m_ev.event_type=PRESS_UP;
			my_btn.m_ev.event_flag.press_up_f=1;
			my_btn.m_ev.event_flag.long_press_hold_f=0;


			//��˫����ʱ��
			if(!m_btn.button_flag.double_press_f)
			{

				if(!m_btn.button_flag.long_hold_tf)
				{
					m_btn.button_flag.double_press_t=clock_time();
					m_btn.button_flag.double_press_tf=1;
					m_btn.button_flag.double_press_f=1;
				}
			}
			else
				m_btn.button_flag.double_press_f=0;

			m_btn.button_flag.long_start_tf=0;
			m_btn.button_flag.long_hold_tf=0;
		}
	}
	if(pair_btn.button_type!=refer_pair_btn.button_type)
	{
		if(pair_btn.button_type==PRESS_DOWN)
		{//����
			my_btn.pair_ev.event_type=PRESS_DOWN;
			my_btn.pair_ev.event_flag.press_down_f=1;
			refer_pair_btn.button_type=PRESS_DOWN;

			//������ʱ�жϼ�ʱ��
			pair_btn.button_flag.long_press_t=clock_time();
			pair_btn.button_flag.long_start_tf=1;

			if(pair_btn.button_flag.double_press_f)
			{//�ڶ��ΰ��£���Ϊ˫��
				my_btn.pair_ev.event_type=DOUBLE_CLICK;
				my_btn.pair_ev.event_flag.double_click_f=1;
				pair_btn.button_flag.double_press_tf=0;
			}
		}
		else
		{//�ɿ�
			refer_pair_btn.button_type=PRESS_UP;
			my_btn.pair_ev.event_type=PRESS_UP;
			my_btn.pair_ev.event_flag.press_up_f=1;
			my_btn.pair_ev.event_flag.long_press_hold_f=0;


			//��˫����ʱ��
			if(!pair_btn.button_flag.double_press_f)
			{

				if(!pair_btn.button_flag.long_hold_tf)
				{
					pair_btn.button_flag.double_press_t=clock_time();
					pair_btn.button_flag.double_press_tf=1;
					pair_btn.button_flag.double_press_f=1;
				}
			}
			else
				pair_btn.button_flag.double_press_f=0;

			pair_btn.button_flag.long_start_tf=0;
			pair_btn.button_flag.long_hold_tf=0;
		}

	}

	if(translate_btn.button_type!=refer_translate_btn.button_type)
		{
			if(translate_btn.button_type==PRESS_DOWN)
			{//����
				my_btn.translate_ev.event_type=PRESS_DOWN;
				my_btn.translate_ev.event_flag.press_down_f=1;
				refer_translate_btn.button_type=PRESS_DOWN;

				//������ʱ�жϼ�ʱ��
				translate_btn.button_flag.long_press_t=clock_time();
				translate_btn.button_flag.long_start_tf=1;

				if(translate_btn.button_flag.double_press_f)
				{//�ڶ��ΰ��£���Ϊ˫��
					my_btn.translate_ev.event_type=DOUBLE_CLICK;
					my_btn.translate_ev.event_flag.double_click_f=1;
					translate_btn.button_flag.double_press_tf=0;
				}
			}
			else
			{//�ɿ�
				refer_translate_btn.button_type=PRESS_UP;
				my_btn.translate_ev.event_type=PRESS_UP;
				my_btn.translate_ev.event_flag.press_up_f=1;
				my_btn.translate_ev.event_flag.long_press_hold_f=0;


				//��˫����ʱ��
				if(!translate_btn.button_flag.double_press_f)
				{

					if(!translate_btn.button_flag.long_hold_tf)
					{
						translate_btn.button_flag.double_press_t=clock_time();
						translate_btn.button_flag.double_press_tf=1;
						translate_btn.button_flag.double_press_f=1;
					}
				}
				else
					translate_btn.button_flag.double_press_f=0;

				translate_btn.button_flag.long_start_tf=0;
				translate_btn.button_flag.long_hold_tf=0;
			}

		}

}

//�ŵ�main��ѭ���к����У���Ϊ��ʱ�жϺ���
void btn_event()
{
	//smart button**************************
	if(smart_btn.button_flag.long_start_tf && clock_time_exceed(smart_btn.button_flag.long_press_t,2 *300 * 1000))//��λus��300ms
	{

		//����300msû��̧����Ϊ������ʼ
		my_btn.smart_ev.event_type=LONG_PRESS_START;
		my_btn.smart_ev.event_flag.long_press_start_f=1;
		smart_btn.button_flag.double_press_tf=0;

	}
	if(smart_btn.button_flag.long_hold_tf && clock_time_exceed(smart_btn.button_flag.long_press_t,2 *300 * 1000))//��λus��300ms
	{
		//����300msû��̧����Ϊ����������
		my_btn.smart_ev.event_type=LONG_PRESS_HOLD;
		my_btn.smart_ev.event_flag.long_press_hold_f=1;
	}
	if(smart_btn.button_flag.double_press_tf && clock_time_exceed(smart_btn.button_flag.double_press_t,2*300*1000))
	{
		smart_btn.button_flag.double_press_tf=0;
		//̧��300ms����Ϊ����
		smart_btn.button_flag.double_press_f=0;
		my_btn.smart_ev.event_type=SINGLE_CLICK;
		my_btn.smart_ev.event_flag.single_click_f=1;
	}

	//voice button*******************************
	if(voice_btn.button_flag.long_start_tf && clock_time_exceed(voice_btn.button_flag.long_press_t,2 *300 * 1000))//��λus��300ms
	{

		//����300msû��̧����Ϊ������ʼ
		my_btn.voice_ev.event_type=LONG_PRESS_START;
		my_btn.voice_ev.event_flag.long_press_start_f=1;
		voice_btn.button_flag.double_press_tf=0;

	}
	if(voice_btn.button_flag.long_hold_tf && clock_time_exceed(voice_btn.button_flag.long_press_t,2 *300 * 1000))//��λus��300ms
	{
		//����300msû��̧����Ϊ����������
		my_btn.voice_ev.event_type=LONG_PRESS_HOLD;
		my_btn.voice_ev.event_flag.long_press_hold_f=1;
	}
	if(voice_btn.button_flag.double_press_tf && clock_time_exceed(voice_btn.button_flag.double_press_t,2*300*1000))
	{
		voice_btn.button_flag.double_press_tf=0;
		//̧��300ms����Ϊ����
		voice_btn.button_flag.double_press_f=0;
		my_btn.voice_ev.event_type=SINGLE_CLICK;
		my_btn.voice_ev.event_flag.single_click_f=1;
	}

	//m button***************************************8
	if(m_btn.button_flag.long_start_tf && clock_time_exceed(m_btn.button_flag.long_press_t,2 *300 * 1000))//��λus��300ms
	{

		//����300msû��̧����Ϊ������ʼ
		my_btn.m_ev.event_type=LONG_PRESS_START;
		my_btn.m_ev.event_flag.long_press_start_f=1;
		m_btn.button_flag.double_press_tf=0;

	}
	if(m_btn.button_flag.long_hold_tf && clock_time_exceed(m_btn.button_flag.long_press_t,2 *300 * 1000))//��λus��300ms
	{
		//����300msû��̧����Ϊ����������
		my_btn.m_ev.event_type=LONG_PRESS_HOLD;
		my_btn.m_ev.event_flag.long_press_hold_f=1;
	}
	if(m_btn.button_flag.double_press_tf && clock_time_exceed(m_btn.button_flag.double_press_t,2*300*1000))
	{
		m_btn.button_flag.double_press_tf=0;
		//̧��300ms����Ϊ����
		m_btn.button_flag.double_press_f=0;
		my_btn.m_ev.event_type=SINGLE_CLICK;
		my_btn.m_ev.event_flag.single_click_f=1;
	}

	//pair button********************************
	if(pair_btn.button_flag.long_start_tf && clock_time_exceed(pair_btn.button_flag.long_press_t,2 *300 * 1000))//��λus��300ms
	{

		//����300msû��̧����Ϊ������ʼ
		my_btn.pair_ev.event_type=LONG_PRESS_START;
		my_btn.pair_ev.event_flag.long_press_start_f=1;
		pair_btn.button_flag.double_press_tf=0;

	}
	if(pair_btn.button_flag.long_hold_tf && clock_time_exceed(pair_btn.button_flag.long_press_t,2 *300 * 1000))//��λus��300ms
	{
		//����300msû��̧����Ϊ����������
		my_btn.pair_ev.event_type=LONG_PRESS_HOLD;
		my_btn.pair_ev.event_flag.long_press_hold_f=1;
	}
	if(pair_btn.button_flag.double_press_tf && clock_time_exceed(pair_btn.button_flag.double_press_t,2*300*1000))
	{
		pair_btn.button_flag.double_press_tf=0;
		//̧��300ms����Ϊ����
		pair_btn.button_flag.double_press_f=0;
		my_btn.pair_ev.event_type=SINGLE_CLICK;
		my_btn.pair_ev.event_flag.single_click_f=1;
	}

	//dpi button********************************
		if(translate_btn.button_flag.long_start_tf && clock_time_exceed(translate_btn.button_flag.long_press_t,2 *300 * 1000))//��λus��300ms
		{

			//����300msû��̧����Ϊ������ʼ
			my_btn.translate_ev.event_type=LONG_PRESS_START;
			my_btn.translate_ev.event_flag.long_press_start_f=1;
			translate_btn.button_flag.double_press_tf=0;

		}
		if(translate_btn.button_flag.long_hold_tf && clock_time_exceed(translate_btn.button_flag.long_press_t,2 *300 * 1000))//��λus��300ms
		{
			//����300msû��̧����Ϊ����������
			my_btn.translate_ev.event_type=LONG_PRESS_HOLD;
			my_btn.translate_ev.event_flag.long_press_hold_f=1;
		}
		if(translate_btn.button_flag.double_press_tf && clock_time_exceed(translate_btn.button_flag.double_press_t,2*300*1000))
		{
			translate_btn.button_flag.double_press_tf=0;
			//̧��300ms����Ϊ����
			translate_btn.button_flag.double_press_f=0;
			my_btn.translate_ev.event_type=SINGLE_CLICK;
			my_btn.translate_ev.event_flag.single_click_f=1;
		}

	btn_callback();
}

//�ŵ�main����while(1)ѭ���У������������¼�����û�����
void btn_callback()
{

	switch(my_btn.smart_ev.event_type)
	{
		case PRESS_UP:
			if(my_btn.smart_ev.event_flag.press_up_f)
			{
				my_btn.smart_ev.event_flag.press_up_f=0;
				//printf("\r\n ai UP\r\n");
				if (connect_ok && (smart_long_press_flag == 1))
				{
					smart_long_press_flag = 0;
					if(!cloud_mode)
					{
						device_key_send(0x24);
						ui_enable_mic(0);
					}else{
						cloud_key_send(0x05,0x07);
						WaitMs(8);
						cloud_key_send(0x00,0x00);
					}
				}
			}
			break;
		case PRESS_DOWN:
			if(my_btn.smart_ev.event_flag.press_down_f)
			{
				my_btn.smart_ev.event_flag.press_down_f=0;
				//printf("\r\n ai DOWN\r\n");
				ai_hold_ret=0;
			}
			break;
		case LONG_PRESS_START:
			if(my_btn.smart_ev.event_flag.long_press_start_f)
			{
				my_btn.smart_ev.event_flag.long_press_start_f=0;
				smart_btn.button_flag.long_start_tf=0;
				smart_btn.button_flag.long_hold_tf=1;
				//printf("\r\n ai LONG_START\r\n");
				if (connect_ok && (smart_long_press_flag == 0))
				{
					smart_long_press_flag = 1;
					if(!cloud_mode)
					{
						device_key_send(0x23);
						ui_enable_mic(1);
					}else{
						if(voice_long_press_flag)
							voice_long_press_flag=1;
						else{
							cloud_key_send(0x04,0x07);
							WaitMs(8);
							cloud_key_send(0x00,0x00);
						}
					}
				}
			}
			break;
		case LONG_PRESS_HOLD:
			if(my_btn.smart_ev.event_flag.long_press_hold_f)
			{
				if(hold_ret>3)
				{
					//my_btn.smart_ev.event_flag.long_press_hold_f=0;   rx:
					//printf("\r\nai LONG_HOLD\r\n");
					hold_ret=0;
				}
				if(!cloud_mode && not_need && (ai_hold_ret==550))
					user_url_send();
				smart_btn.button_flag.double_press_tf=0;
				hold_ret++;
				ai_hold_ret++;
			}
			break;
		case SINGLE_CLICK:
			if(my_btn.smart_ev.event_flag.single_click_f)
			{
				my_btn.smart_ev.event_flag.single_click_f=0;
				//printf("\r\n ai SINGLE\r\n");
				if(!cloud_mode)
				{
					device_key_send(0x31);
					//device_key_send(0x32);
				}else{
					cloud_key_send(0x06,0x07);
					WaitMs(8);
					cloud_key_send(0x00,0x00);
					break;
				}
			}

			break;
		case DOUBLE_CLICK:
			if(my_btn.smart_ev.event_flag.double_click_f)
			{
				my_btn.smart_ev.event_flag.double_click_f=0;
				//printf("\r\n ai DOUBLE\r\n");
				if(!cloud_mode)
				{
					device_key_send(0x31);
					//device_key_send(0x32);
				}else{
					cloud_key_send(0x06,0x07);
					WaitMs(8);
					cloud_key_send(0x00,0x00);
					break;
				}
			}

			break;

	}

	switch(my_btn.voice_ev.event_type)
	{
		case PRESS_UP:
			if(my_btn.voice_ev.event_flag.press_up_f)
			{
				my_btn.voice_ev.event_flag.press_up_f=0;
				//printf("\r\n voice UP\r\n");
				if (voice_long_press_flag == 1)
				{
					voice_long_press_flag=0;
					if(!cloud_mode)
					{
						device_key_send(0x22);
						ui_enable_mic(0);
					}else{
						cloud_key_send(0x08,0x07);
						WaitMs(8);
						cloud_key_send(0x00,0x00);
					}
				}
			}
			break;
		case PRESS_DOWN:
			if(my_btn.voice_ev.event_flag.press_down_f)
			{
				my_btn.voice_ev.event_flag.press_down_f=0;
				//printf("\r\n voice DOWN\r\n");

			}
			break;
		case LONG_PRESS_START:
			if(my_btn.voice_ev.event_flag.long_press_start_f)
			{
				my_btn.voice_ev.event_flag.long_press_start_f=0;
				voice_btn.button_flag.long_start_tf=0;
				voice_btn.button_flag.long_hold_tf=1;
				//printf("\r\n voice LONG_START\r\n");
				if (connect_ok && (voice_long_press_flag == 0))
				{
					voice_long_press_flag=1;
					if(!cloud_mode)
					{
						device_key_send(0x21);
						ui_enable_mic(1);
					}else{
						if(smart_long_press_flag)
							voice_long_press_flag=1;
						else{
							cloud_key_send(0x07,0x07);
							WaitMs(8);
							cloud_key_send(0x00,0x00);
						}
					}
				}
			}

			break;
		case LONG_PRESS_HOLD:
			if(my_btn.voice_ev.event_flag.long_press_hold_f)
			{
				if(hold_ret>3)
				{
					//my_btn.smart_ev.event_flag.long_press_hold_f=0;
					//printf("\r\n voice LONG HOLD\r\n");
					hold_ret=0;
				}
				voice_btn.button_flag.double_press_tf=0;
				hold_ret++;

			}
			break;
		case SINGLE_CLICK:
			if(my_btn.voice_ev.event_flag.single_click_f)
			{
				my_btn.voice_ev.event_flag.single_click_f=0;
				printf("\r\n voice SINGLE\r\n");
			}

			break;
		case DOUBLE_CLICK:
			if(my_btn.voice_ev.event_flag.double_click_f)
			{
				my_btn.voice_ev.event_flag.double_click_f=0;
				//printf("\r\n voice DOUBLE\r\n");
			}

			break;
	}

	switch(my_btn.m_ev.event_type)
	{
			case PRESS_UP:
				if(my_btn.m_ev.event_flag.press_up_f)
				{
					my_btn.m_ev.event_flag.press_up_f=0;
					printf("\r\n m UP\r\n");
					if (connect_ok && (m_long_press_flag == 1))
					{
						m_long_press_flag=0;
						if(!cloud_mode)
						{
							device_key_send(0x2B);
							ui_enable_mic(0);
						}else{
							cloud_key_send(0x09,0x07);
							WaitMs(8);
							cloud_key_send(0x00,0x00);
						}
					}
				}
				break;
			case PRESS_DOWN:
				if(my_btn.m_ev.event_flag.press_down_f)
				{
					my_btn.m_ev.event_flag.press_down_f=0;
					printf("\r\n m DOWN\r\n");
					if (connect_ok && (m_long_press_flag == 0))
					{
						m_long_press_flag=1;
						if(!cloud_mode)
						{
							device_key_send(0x2A);
							ui_enable_mic(1);
						}else{
							cloud_key_send(0x0a,0x07);
							WaitMs(8);
							cloud_key_send(0x00,0x00);
						}
					}

				}
				break;
			case LONG_PRESS_START:
				if(my_btn.m_ev.event_flag.long_press_start_f)
				{
					my_btn.m_ev.event_flag.long_press_start_f=0;
					m_btn.button_flag.long_start_tf=0;
					m_btn.button_flag.long_hold_tf=1;
					printf("\r\n m LONG_START\r\n");

				}
				break;
			case LONG_PRESS_HOLD:
				if(my_btn.m_ev.event_flag.long_press_hold_f)
				{
					if(hold_ret>7)
					{
						//my_btn.smart_ev.event_flag.long_press_hold_f=0;
						//printf("\r\n m LONG_HOLD\r\n");
						hold_ret=0;
//						if(!cloud_mode)
//							device_key_send(0x29);
					}
					m_btn.button_flag.double_press_tf=0;
					hold_ret++;

				}
				break;
			case SINGLE_CLICK:
				if(my_btn.m_ev.event_flag.single_click_f)
				{
					my_btn.m_ev.event_flag.single_click_f=0;
					printf("\r\n m SINGLE\r\n");
				}

				break;
			case DOUBLE_CLICK:
				if(my_btn.m_ev.event_flag.double_click_f)
				{
					my_btn.m_ev.event_flag.double_click_f=0;
					//�ڶ��ΰ�����Ϊ˫��
					printf("\r\n m DOUBLE\r\n");
					if (connect_ok && (m_long_press_flag == 0))
					{
						m_long_press_flag=1;
						if(!cloud_mode)
						{
							device_key_send(0x2A);
							ui_enable_mic(1);
						}else{
							cloud_key_send(0x0a,0x07);
							WaitMs(8);
							cloud_key_send(0x00,0x00);
						}
					}

				}

				break;

	}

	switch(my_btn.pair_ev.event_type)
		{

				case PRESS_UP:
					if(my_btn.pair_ev.event_flag.press_up_f)
					{

						my_btn.pair_ev.event_flag.press_up_f=0;
						if(!pair_count && user_data.pair != 1 && fun_mode != USB_MODE)
						{
							change_mode();
						}
						if(user_data.pair == 1) {
							user_data.pair = 0;
							save_user_data();
						}

						//printf("\r\n pair UP\r\n");
						pair_count=0;
					}
					break;
				case PRESS_DOWN:
					if(my_btn.pair_ev.event_flag.press_down_f)
					{
						my_btn.pair_ev.event_flag.press_down_f=0;
						//printf("\r\n pair DOWN\r\n");
					}
					break;
				case LONG_PRESS_START:
					if(my_btn.pair_ev.event_flag.long_press_start_f)
					{
						my_btn.pair_ev.event_flag.long_press_start_f=0;
						pair_btn.button_flag.long_start_tf=0;
						pair_btn.button_flag.long_hold_tf=1;
						//printf("\r\n pair LONG_START\r\n");
						//three_speed_switch_pair();
					}
					break;
				case LONG_PRESS_HOLD:
					if(my_btn.pair_ev.event_flag.long_press_hold_f)
					{
						if(hold_ret>3)
						{
							//my_btn.smart_ev.event_flag.long_press_hold_f=0;
							//printf("\r\n pair LONG HOLD\r\n");
							hold_ret=0;
							pair_count++;
							if(pair_count == pair_cnt && fun_mode != USB_MODE) {
								user_data.pair = 1;
								save_user_data();
								three_speed_switch_pair();
							}
						}
						pair_btn.button_flag.double_press_tf=0;
						hold_ret++;

					}
					break;
				case SINGLE_CLICK:
					if(my_btn.pair_ev.event_flag.single_click_f)
					{
						my_btn.pair_ev.event_flag.single_click_f=0;
						//printf("\r\n pair SINGLE\r\n");

					}

					break;
				case DOUBLE_CLICK:
					if(my_btn.pair_ev.event_flag.double_click_f)
					{
						my_btn.pair_ev.event_flag.double_click_f=0;
						//printf("\r\n pair DOUBLE\r\n");
					}

					break;
		}

		switch(my_btn.translate_ev.event_type)
		{
					case PRESS_UP:
						if(my_btn.translate_ev.event_flag.press_up_f)
						{
							my_btn.translate_ev.event_flag.press_up_f=0;
							printf("\r\n ts UP\r\n");
							// btn_dpi_set();

							if (connect_ok)
							{
								m_long_press_flag=0;
								if(!cloud_mode)
								{
									device_key_send(0x25);
								}else{
									if(m_hold_ret<=10)
									{
										cloud_key_send(0x0c,0x07);
										WaitMs(8);
										cloud_key_send(0x00,0x00);
									}
								}
							}
						}
						break;
					case PRESS_DOWN:
						if(my_btn.translate_ev.event_flag.press_down_f)
						{
							my_btn.translate_ev.event_flag.press_down_f=0;
							printf("\r\n ts DOWN\r\n");
							m_hold_ret=0;

						}
						break;
					case LONG_PRESS_START:
						if(my_btn.translate_ev.event_flag.long_press_start_f)
						{
							my_btn.translate_ev.event_flag.long_press_start_f=0;
							translate_btn.button_flag.long_start_tf=0;
							translate_btn.button_flag.long_hold_tf=1;
							printf("\r\n ts LONG_START\r\n");
							if (connect_ok && (m_long_press_flag == 0))
							{
								m_long_press_flag=1;
	//							device_key_send(0x2A);
	//							ui_enable_mic(1);
							}

						}
						break;
					case LONG_PRESS_HOLD:
						if(my_btn.translate_ev.event_flag.long_press_hold_f)
						{
							if(hold_ret>3)
							{
								//my_btn.smart_ev.event_flag.long_press_hold_f=0;
								//printf("\r\n dpi LONG HOLD\r\n");
								hold_ret=0;
							}
							translate_btn.button_flag.double_press_tf=0;
							hold_ret++;
							m_hold_ret++;
						}
						break;
					case SINGLE_CLICK:
						if(my_btn.translate_ev.event_flag.single_click_f)
						{
							my_btn.translate_ev.event_flag.single_click_f=0;
							//printf("\r\n dpi SINGLE\r\n");
							#if SENSOR_FUN_ENABLE_AAA
							   if (connect_ok)
							    {
								   //printf("dpi_led_show\n");
							        //btn_dpi_set();

							    }
							#endif
						}

						break;
					case DOUBLE_CLICK:
						if(my_btn.translate_ev.event_flag.double_click_f)
						{
							my_btn.translate_ev.event_flag.double_click_f=0;
							//printf("\r\n dpi DOUBLE\r\n");
						}

						break;
		}

}


u8 btn_get_value()
{
    u8 ret = 0;
    _attribute_data_retention_user  static u8 debounce = 0;
    u16 now_value = 0;
    _attribute_data_retention_user static u16 last_value = 0;


    now_value = btn_scan();

    if (last_value != now_value)
    {
        reset_idle_status();
        debounce = 1;
        last_value = now_value;
    }

    if (debounce)//ԭ��������������������
    {
    	//while(1)ѭ��5�Σ����20ms�������ڷ�����
        debounce++;
        if (debounce == 3)
        {
            ret = NEW_KEY_EVENT_AAA;
            ms_data.btn = now_value & 0X1F;

            btn_event_handle();

            btn_value = now_value;
            btn_tick = clock_time();
#if DOUBLE_CLICK_LEFT_FUN_ENABLE
            if (btn_value == MS_BTN_DOUBLE_LEFT)
            {
                has_double_click_left = 1;
                double_click_left_tick = 0;
            }
#endif
            debounce = 0;
        }
    }

    //button_process_telink_v21a(ret);



    //btn_set_wakeup_level_suspend(1);
    return ret;

}

#endif

#if WHEEL_FUN_ENABLE_AAA


void wheel_set_wakeup_level_suspend(u8 enable)
{
#if 1

    if (gpio_read(PIN_WHEEL_1))
    {
        cpu_set_gpio_wakeup(PIN_WHEEL_1, 0, enable); //low wakeup suspend
        //connected_idle_time_count_ykq=0;
    }
    else
    {
        cpu_set_gpio_wakeup(PIN_WHEEL_1, 1, enable);
    }

    if (gpio_read(PIN_WHEEL_2))
    {
        cpu_set_gpio_wakeup(PIN_WHEEL_2, 0, enable); //low wakeup suspend
        //connected_idle_time_count_ykq=0;
    }
    else
    {
        cpu_set_gpio_wakeup(PIN_WHEEL_2, 1, enable);
    }
#endif
}

void wheel_set_wakeup_level_deep()
{

#if 1
    if (gpio_read(PIN_WHEEL_1))
    {

        cpu_set_gpio_wakeup(PIN_WHEEL_1, 0, 1);
    }
    else
    {
        cpu_set_gpio_wakeup(PIN_WHEEL_1, 1, 1);
    }

    if (gpio_read(PIN_WHEEL_2))
    {
        cpu_set_gpio_wakeup(PIN_WHEEL_2, 0, 1);
    }
    else
    {
        cpu_set_gpio_wakeup(PIN_WHEEL_2, 1, 1);
    }
#endif
}
static void wheel_init_hw()
{
#if 1
    gpio_set_input_en(PIN_WHEEL_1, 1);
    gpio_set_output_en(PIN_WHEEL_1, 0);
    gpio_setup_up_down_resistor(PIN_WHEEL_1, PM_PIN_PULLUP_1M);

    gpio_set_input_en(PIN_WHEEL_2, 1);
    gpio_set_output_en(PIN_WHEEL_2, 0);
    gpio_setup_up_down_resistor(PIN_WHEEL_2, PM_PIN_PULLUP_1M);


#endif


    write_reg8(0xd2, WHEEL_ADDRES_D2); // different gpio different value
    write_reg8(0xd3, WHEEL_ADDRES_D3);


    write_reg8(0xd7, 0x01);  //BIT(0) 0: 1¸ñ        1:  2¸ñ      	BIT(1)  wakeup enable

    write_reg8(0xd1, 0x01);  //filter   00-07     00 is best

	

#if 0
    u8 core_reg65 = read_reg8(0x65);
    core_reg65 |= (BIT(0) | BIT(5));
    write_reg8(0x65, core_reg65);  //wheel clk enable
#else
	reg_rst0 |= FLD_RST0_QDEC;   // for8258  power on 
	reg_rst0 &= (~FLD_RST0_QDEC);
    rc_32k_cal();
    BM_SET(reg_clk_en0, FLD_CLK0_QDEC_EN);
#endif


}
u32 mouse_wheel_prepare_tick(void)
{

    write_reg8(0xd8, 0x01);
    return clock_time();
}

_attribute_ram_code_ s8 mouse_wheel_process(u32 wheel_prepare_tick)
{
    s8 ret = 0;
    while (read_reg8(0xd8) & 0x01)
    {
#if (MODULE_WATCHDOG_ENABLE)
		wd_clear(); //clear watch dog
#endif
        if (clock_time_exceed(wheel_prepare_tick, 260))  //4 cylce is enough: 4*1/32k = 1/8 ms
        {
            write_reg8(0xd6, 0x01); //reset  d6[0]
            write_reg8(0xd6, 0x00);
            break;
        }
    }

#if 1//(WHEEL_TWO_STEP_PROC)
    _attribute_data_retention_user static signed char accumulate_wheel_cnt;
    _attribute_data_retention_user static signed char wheel_cnt;
    wheel_cnt = read_reg8(0xd0);

    wheel_cnt += accumulate_wheel_cnt;

    if (wheel_cnt & 1) //Ææ
    {
        accumulate_wheel_cnt = wheel_cnt > 0 ? 1 : -1;
    }
    else  //Å¼
    {
        accumulate_wheel_cnt = 0;
    }
    ret = (wheel_cnt / 2);
#else
    ret = read_reg8(0xd0);
#endif
    return ret;
}
#if PM_DEEPSLEEP_RETENTION_ENABLE
s8 wheel_vaule = 0;
_attribute_ram_code_ u8 wheel_get_value_1()
{
    u8 ret = 0;

    u8 wheel_now = 0;
    wheel_vaule = 0;

    if (!gpio_read(PIN_WHEEL_1)) //left
    {
        wheel_now |= 0x01;
    }
    if (!gpio_read(PIN_WHEEL_2)) //left
    {
        wheel_now |= 0x02;
    }
    if (wheel_now != wheel_pre)
    {
        wheel_pre = wheel_now;
        ret = WHEEL_DATA_EVENT_AAA;
        wheel_status = ((wheel_status << 2) & 0x3F) + wheel_now;
        if ((wheel_status == 0x07) || (wheel_status == 0x38))
        {
            wheel_vaule++;
        }
        else if ((wheel_status == 0x0b) || (wheel_status == 0x34))
        {
            wheel_vaule--;

        }

    }
    return ret;
}
#endif
_attribute_ram_code_ u8 wheel_get_value(u32 wheel_prepare_tick)
{
    u8 ret = 0;

    s8 wheel_now = 0;
#if PM_DEEPSLEEP_RETENTION_ENABLE

    ret = wheel_get_value_1();
#endif
    wheel_now = mouse_wheel_process(wheel_prepare_tick);

#if PM_DEEPSLEEP_RETENTION_ENABLE
    if (wheel_now == 0)
    {
        wheel_now = wheel_vaule;
    }
#endif

    if (user_cfg.wheel_direct != U8_MAX)
    {
        wheel_now = -wheel_now;
    }



    ms_data.wheel = wheel_now;
    if (wheel_now != 0)
    {
        ret = WHEEL_DATA_EVENT_AAA;
    }

    //wheel_set_wakeup_level_suspend(1);   my_fifo_number
    return ret;
}


#endif

void switch_type_init();

void hw_init()
{
    switch_type_init();

#if BLT_APP_LED_ENABLE
    led_open();
#endif

#if WHEEL_FUN_ENABLE_AAA
    wheel_init_hw();
#endif

#if BUTTON_FUN_ENABLE_AAA
    btn_init_hw();
#endif

    //user flash
    user_data.idx = flash_info_load_aaa((USER_DATA_ADDR), (u8 *)&user_data.url_on_off, 8);

    if(user_data.idx<0){
     	user_data.url_on_off=1;
     	user_data.pair=0;
     	user_data.alarm_bat = 0;
    }

#if SENSOR_FUN_ENABLE_AAA

    if(user_data.alarm_bat == 0)
    	OPTSensor_Init(1);
    else
    	sensor_powerdown();

    if (!deepRetWakeUp)
    {
#if DPI_SAVE_FLASH
        if (fun_mode == RF_1M_BLE_MODE)
        {
            sensor_dpi_set(flash_dpi_info.bt_dpi);
        }
        else if (fun_mode == RF_1M_BLE2_MODE)
        {
            sensor_dpi_set(flash_dpi_info.bt2_dpi);
        }
        else if(fun_mode == RF_2M_2P4G_MODE)
        {
            sensor_dpi_set(flash_dpi_info.d24g_dpi);
        }
        else
        	sensor_dpi_set(flash_dpi_info.usb_dpi);
#endif
    }

    output_dev_info.sensor_type = sensor_type;
    output_dev_info.sensor_pd1 = product_id1;
    output_dev_info.sensor_pd2 = product_id2;
    output_dev_info.sensor_pd3 = product_id3;


#endif

     //SN flash
    flash_read_page(MY_SN_ADDR, sizeof(sncode), &sncode[0]);

     for(u8 i=0;i<8;i++)
     	printf("sn:%x ",sncode[i]);
     printf("\r\n");

#if BLT_APP_LED_ENABLE
    led_init();
#endif
}


u8 push_data_fifo_aaa(u8 *buf, u8 data_type, u8 len)
{
    TX_PACKET_AAA *p = (TX_PACKET_AAA *)tx_fifo_aaa.fifo[tx_fifo_aaa.wptr & (TX_FIFO_NUM_AAA - 1)];
    p->type = data_type;
    p->len = len;
    memcpy(p->buf, buf, len);
    tx_fifo_aaa.wptr++;
    int fifo_use = (tx_fifo_aaa.wptr - tx_fifo_aaa.rptr) & (TX_FIFO_NUM_AAA * 2 - 1);
    if (fifo_use > TX_FIFO_NUM_AAA)
    {
        tx_fifo_aaa.rptr++;
    }
    return 1;
}
void push_report_fifo()
{

    if (has_new_report_aaa & HAS_MOUSE_REPORT)
    {
        // ms_data.sn++;
		 
            if (push_data_fifo_aaa(&ms_data.btn, HAS_MOUSE_REPORT, sizeof(mouse_data_t)))
            {
                has_new_report_aaa &= ~HAS_MOUSE_REPORT;
            }
    }
}

void ble_notify_data_proc_aaa()
{
    u8 need_ms_notify = 0;
    mouse_data_t buf;

    if (check_fifo_has_data() || ms_data.x || ms_data.y || ms_data.wheel)
    {

        loop_cnt = 0;
        if (tx_fifo_aaa.wptr != tx_fifo_aaa.rptr)
        {
            buf.btn = tx_fifo_aaa.fifo[tx_fifo_aaa.rptr & (TX_FIFO_NUM_AAA - 1)][2];
        }
        else
        {
            buf.btn = ms_data.btn;
        }
        buf.x = ms_data.x;
        buf.y = ms_data.y;
        buf.wheel = ms_data.wheel;
        need_ms_notify = 1;
    }
	if(active_disconnect_reason)
	{

		 buf.btn =0;
		 need_ms_notify = 1;

		bls_att_pushNotifyData(HID_MOUSE_REPORT_INPUT_DP_H, &buf.btn, MOUSE_DATA_LEN_AAA);

		 bls_ll_terminateConnection(HCI_ERR_REMOTE_USER_TERM_CONN);
		 return;
    }
    u8 txFifoNumber = blc_ll_getTxFifoNumber();
    if (need_ms_notify)
    {
        if (txFifoNumber < RF_TX_FIFO_ALLOW_NUM)
        {
        	u8 status = bls_att_pushNotifyData(HID_MOUSE_REPORT_INPUT_DP_H, &buf.btn, MOUSE_DATA_LEN_AAA);
			pc_no_sleep_status = 1;
			if (status == BLE_SUCCESS)
            {
                if (tx_fifo_aaa.wptr != tx_fifo_aaa.rptr)
                {
                    tx_fifo_aaa.rptr++;
                }
                ms_data.wheel = 0;

            }
#if UART_PRINT_DEBUG_ENABLE
            else
            {
                //my_printf_aaa("notify_fail_reason=%x\r\n", status);
            }
#endif
        }
#if UART_PRINT_DEBUG_ENABLE
        else
        {
            my_printf_aaa("txFifo small=%x\r\n", txFifoNumber);
        }
#endif
    }
#if BATT_CHECK_ENABLE
#if 1
    else if (need_batt_data_notify)
    {
        if (txFifoNumber < RF_TX_FIFO_ALLOW_NUM&&(pc_no_sleep_status != 0))
        {
            u8 status = bls_att_pushNotifyData(BATT_LEVEL_INPUT_DP_H, my_batVal, 1);
            if (status == BLE_SUCCESS)
            {
                need_batt_data_notify = 0;
            }
        }
    }
#endif
#endif

}
u8 check_fifo_has_data()
{
    return (tx_fifo_aaa.wptr != tx_fifo_aaa.rptr);
}
void clear_fifo()
{
    tx_fifo_aaa.wptr = 0;
    tx_fifo_aaa.rptr = 0;
}
u8 clear_press_key_aaa()
{
    u8 buf[sizeof(mouse_data_t)] = {0, 0, 0, 0};
    push_data_fifo_aaa(buf, HAS_MOUSE_REPORT, sizeof(mouse_data_t));
    return 1;
}


void switch_type_init()
{
#if BUTTON_FUN_ENABLE_AAA
//	 gpio_set_input_en(PIN_MODE_SWITCH, 1);
//	 gpio_set_output_en(PIN_MODE_SWITCH, 0);
//	 gpio_setup_up_down_resistor(PIN_MODE_SWITCH, PM_PIN_UP_DOWN_FLOAT);
//	 gpio_set_func(PIN_MODE_SWITCH,AS_GPIO);
#if(DEVICE_USB_MODE)
	 gpio_set_input_en(PIN_usb_MODE, 1);
	 gpio_set_output_en(PIN_usb_MODE, 0);
	 gpio_setup_up_down_resistor(PIN_usb_MODE, PM_PIN_PULLUP_10K);
	 gpio_set_func(PIN_usb_MODE,AS_GPIO);
	 WaitMs(100);

	switch_type=THREE_SPEED_SWITCH; //three swhtich 
	//printf("flash_dev_info:%d\r\n",flash_dev_info.mode);

	 if (IS_usb_MODE_AAA && user_init())
	    {
	    	connect_ok=1;
	        flash_dev_info.mode = USB_MODE;
	        fun_mode = flash_dev_info.mode;
	        printf("usb mode init ok\r\n");
	        return;

	   }
#endif
	flash_mode_info.idx = flash_info_load_aaa((MODE_ADDR), (u8 *)&flash_mode_info.bte_mode, 4);

//	printf("mode:%d\r\n",IS_BLE_MODE_AAA);
//    if (IS_BLE_MODE_AAA)
//    	cloud_mode=1;
//    else
//    	cloud_mode=0;


	if(flash_mode_info.idx < 0)
	{
		flash_dev_info.mode = RF_2M_2P4G_MODE;
		fun_mode = flash_dev_info.mode;
		pair_cnt = 300;
		return;
	}
	if(flash_mode_info.bte_mode == 0)
	{
		flash_dev_info.mode = RF_1M_BLE_MODE;
		pair_cnt = 120;
	}
//	else if((flash_mode_info.bte_mode == 1))
//	{
//		flash_dev_info.mode = RF_1M_BLE2_MODE;
//		pair_cnt = 120;
//    }
	else
	{
		flash_dev_info.mode = RF_2M_2P4G_MODE;
		pair_cnt = 300;
	}

   // flash_dev_info.mode = RF_2M_2P4G_MODE;
    fun_mode = flash_dev_info.mode;
    //gpio_setup_up_down_resistor(PIN_MODE_SWITCH,PM_PIN_UP_DOWN_FLOAT);
#endif
}


void mouse_task_when_rf()
{
#if SENSOR_FUN_ENABLE_AAA

    if (OPTSensor_motion_report(0))
    {
        //printf("myrf:%d\r\n",wjrrf_flag);
		if(ms_data.x||ms_data.y)
		{
			has_new_key_event |= SENSOR_DATA_EVENT_AAA;
			//����ƶ��������
			check_sensor_dircet(user_cfg.sensor_direct);

		}
    }
    else
    {
        ms_data.x = 0;
        ms_data.y = 0;
    }
#endif

}
u8  Draw_a_square_test()
{
    _attribute_data_retention_user static int x = 0;
    _attribute_data_retention_user static u8 flag = 0;
    int step = 4;
   if(auto_draw_flag==0)
   {
   		return 0;
   }
    x++;
    if (x >= 50)
    {
        x = 0;
        flag++;
        if (flag > 3)
        {
            flag = 0;
        }

    }
    if (flag == 0)
    {
        ms_data.x = step;
        ms_data.y = 0;
    }
    else if (flag == 1)
    {
        ms_data.x = 0;
        ms_data.y = step;
    }
    else if (flag == 2)
    {
        ms_data.x = -step;
        ms_data.y = 0;
    }
    else if (flag == 3)
    {
        ms_data.x = 0;
        ms_data.y = -step;
    }
    return SENSOR_DATA_EVENT_AAA;

}

void clear_pair_flag()
{
    pair_flag = 0;
    analog_write(USED_DEEP_ANA_REG1, ana_reg1_aaa & CLEAR_PAIR_ANA_FLAG);
//    printf("clear\r\n");
//    if(fun_mode == RF_1M_BLE2_MODE)
//       	analog_write(USED_DEEP_ANA_REG1, ana_reg1_aaa & 5);
//    else if(fun_mode == RF_1M_BLE_MODE)
//       	analog_write(USED_DEEP_ANA_REG1, ana_reg1_aaa & 6);
//    else
//       	analog_write(USED_DEEP_ANA_REG1, ana_reg1_aaa & 3);
}
void set_pair_flag()
{
    pair_flag = 1;
    analog_write(USED_DEEP_ANA_REG1, ana_reg1_aaa | PAIR_ANA_FLG);
//    printf("set\r\n");
//    if(fun_mode == RF_1M_BLE2_MODE)
//    	analog_write(USED_DEEP_ANA_REG1, ana_reg1_aaa | 2);
//    else if(fun_mode == RF_1M_BLE_MODE)
//    	analog_write(USED_DEEP_ANA_REG1, ana_reg1_aaa | 1);
//    else
//    	analog_write(USED_DEEP_ANA_REG1, ana_reg1_aaa | 4);
}
void write_deep_ana0(u8 buf)
{
    deep_flag = buf;
    analog_write(DEEP_ANA_REG0, buf);
}
void user_reboot(u8 reason)
{
    write_deep_ana0(reason);
    start_reboot();

}
#if DOUBLE_CLICK_LEFT_FUN_ENABLE

void  double_click_left_24G_mode()
{

    if (double_click_left_tick == 0)
    {
        ms_buf.btn = MS_BTN_LEFT;
        double_click_left_tick = clock_time() | 1;
        has_double_click_cnt = 1;
    }
    if ((has_double_click_cnt == 1) && clock_time_exceed(double_click_left_tick, DOUBLE_CLICK_LEFT_INTERVAL))
    {
        has_double_click_cnt = 2;
        ms_buf.btn = 0;
        double_click_left_tick = clock_time() | 1;
    }
    else if ((has_double_click_cnt == 2) && clock_time_exceed(double_click_left_tick, DOUBLE_CLICK_LEFT_INTERVAL))
    {
        has_double_click_cnt = 3;
        ms_buf.btn = MS_BTN_LEFT;
        double_click_left_tick = clock_time() | 1;
    }
    else if ((has_double_click_cnt == 3) && clock_time_exceed(double_click_left_tick, DOUBLE_CLICK_LEFT_INTERVAL))
    {
        has_double_click_cnt = 4;
        ms_buf.btn = 0;
        double_click_left_tick = clock_time() | 1;
    }
    else if ((has_double_click_cnt == 4) && clock_time_exceed(double_click_left_tick, DOUBLE_CLICK_LEFT_INTERVAL))
    {
        double_click_left_tick = 0;
        ms_buf.btn = 0;
        has_double_click_left = 0;
    }
}
void  double_click_left_ble_mode()
{

    if (double_click_left_tick == 0)
    {
        ms_buf.btn = MS_BTN_LEFT;
        ms_buf.x = 0;
        ms_buf.y = 0;
        ms_buf.wheel = 0;
        double_click_left_tick = clock_time() | 1;
        has_double_click_cnt = 1;
        push_data_fifo_aaa(&ms_buf.btn, HAS_MOUSE_REPORT, sizeof(mouse_data_t));
    }
    if ((has_double_click_cnt == 1) && clock_time_exceed(double_click_left_tick, DOUBLE_CLICK_LEFT_INTERVAL))
    {
        has_double_click_cnt = 2;
        ms_buf.btn = 0;
        double_click_left_tick = clock_time() | 1;
        push_data_fifo_aaa(&ms_buf.btn, HAS_MOUSE_REPORT, sizeof(mouse_data_t));
    }
    else if ((has_double_click_cnt == 2) && clock_time_exceed(double_click_left_tick, DOUBLE_CLICK_LEFT_INTERVAL))
    {
        has_double_click_cnt = 3;
        ms_buf.btn = MS_BTN_LEFT;
        double_click_left_tick = clock_time() | 1;
        push_data_fifo_aaa(&ms_buf.btn, HAS_MOUSE_REPORT, sizeof(mouse_data_t));
    }
    else if ((has_double_click_cnt == 3) && clock_time_exceed(double_click_left_tick, DOUBLE_CLICK_LEFT_INTERVAL))
    {
        has_double_click_cnt = 4;
        ms_buf.btn = 0;
        double_click_left_tick = clock_time() | 1;
        push_data_fifo_aaa(&ms_buf.btn, HAS_MOUSE_REPORT, sizeof(mouse_data_t));
    }
    else if ((has_double_click_cnt == 4) && clock_time_exceed(double_click_left_tick, DOUBLE_CLICK_LEFT_INTERVAL))
    {
        double_click_left_tick = 0;
        ms_buf.btn = 0;
        has_double_click_left = 0;
    }
}
#endif

u8 get_ble_data_report_aaa()
{

#if WHEEL_FUN_ENABLE_AAA

    u32 wheel_prepare_tick;
    wheel_prepare_tick = mouse_wheel_prepare_tick();

#endif
#if BUTTON_FUN_ENABLE_AAA

    has_new_key_event |= btn_get_value();
#endif

#if SENSOR_FUN_ENABLE_AAA

    if (OPTSensor_motion_report(0))
    {
        has_new_key_event |= SENSOR_DATA_EVENT_AAA;
        check_sensor_dircet(user_cfg.sensor_direct);
    }
    else
    {
        ms_data.x = 0;
        ms_data.y = 0;
    }

#else
    if ((blc_ll_getCurrentState() == BLS_LINK_STATE_CONN) && ((ble_status_aaa == T5S_CONNECTED_STATUS_AAA)))
    {
        has_new_key_event |= Draw_a_square_test();
    }
#endif

#if WHEEL_FUN_ENABLE_AAA

    has_new_key_event |= wheel_get_value(wheel_prepare_tick);

    //sensor_set_wakeup_level_suspend();
#endif
    if (has_new_key_event & (NEW_KEY_EVENT_AAA))
    {
        has_new_report_aaa |= HAS_MOUSE_REPORT;

    }
#if DOUBLE_CLICK_LEFT_FUN_ENABLE

    if (has_double_click_left)
    {
        double_click_left_ble_mode();
    }
    else
#endif
    {
        push_report_fifo();
    }
    return has_new_key_event;

}

void get_24g_data_report_aaa()
{
#if WHEEL_FUN_ENABLE_AAA
    u32 wheel_prepare_tick;

    wheel_prepare_tick = mouse_wheel_prepare_tick();

#endif
    //combination_flag = 0;


#if BUTTON_FUN_ENABLE_AAA
    has_new_key_event |= btn_get_value();
#endif

#if WHEEL_FUN_ENABLE_AAA
    has_new_key_event |= wheel_get_value(wheel_prepare_tick);
#endif

#if 0
    if (has_new_key_event)
    {
        has_new_report_aaa |= HAS_MOUSE_REPORT;

    }
    push_report_fifo();
#endif

}


void device_dis_send(u8 *key_value)
{
	if(cloud_mode || not_need)
			return ;
    u8 tx_buff[16];
    u8 handle;
    u8 resend_num=0;
    u8 success;
	if(fun_mode == RF_1M_BLE_MODE || fun_mode == RF_1M_BLE2_MODE)
	{
		tx_buff[0] = 0x0A;
		tx_buff[1] = 0x0A;
		tx_buff[2] = key_value[0];
		tx_buff[3] = key_value[1];
		tx_buff[4] = key_value[2];
		tx_buff[5] = key_value[3];
		tx_buff[6] = key_value[4];
		tx_buff[7] = key_value[5];
		tx_buff[8] = key_value[6];
		tx_buff[9] = key_value[7];

		tx_buff[13]=my_batVal[0];
		handle=AUDIO_MIC_INPUT_DP_H;
		blc_gatt_pushHandleValueNotify(BLS_CONN_HANDLE, handle, tx_buff,  sizeof(tx_buff));
	}
	else
	{
		tx_buff[0] = 0x0A;
		tx_buff[1] = key_value[0];
		tx_buff[2] = key_value[1];
		tx_buff[3] = key_value[2];
		tx_buff[4] = key_value[3];
		tx_buff[5] = key_value[4];
		tx_buff[6] = key_value[5];
		tx_buff[7] = key_value[6];
		tx_buff[8] = key_value[7];

		tx_buff[12]=my_batVal[0];
		if(fun_mode == RF_2M_2P4G_MODE)
				my_fifo_push_app(&d24g_txfifo, &tx_buff[0], 16, APP_DATA_CMD);
#if(DEVICE_USB_MODE)
		else
		{
			while(1)
			{
				success = usb_app_hid_report(0x0a, (u8*)&tx_buff[0], 40);
				if(success || resend_num >= 3)
					break;
				WaitMs(1);
				resend_num++;
			}
		}
#endif
	}
}

void app_url_set(u8 *pbuff, u8 len)
{
	if(user_data.url_on_off != pbuff[3]){
		user_data.url_on_off = pbuff[3];
		save_user_data();
	}
}


#define CMD_OTA_ORDER						0x04	//client -> server
#define CMD_OTA_DATA						0x05	//client -> server

typedef struct{
	u8	report_id;
	u8 	cmd;
	u8	length;
	u8	dat[36];
}usb_ota_buff_t; //ota buff
usb_ota_buff_t usb_ota_buff;

/**
 * @brief       This function for ota write
 * @param[in]   p_usb	- ota data
 * @return
 * @note
 */
u8 usb_ota_write(usb_ota_buff_t *p_usb)
{
	static	u16 ota_index=0;
	static u16 start_index=0;
	static u8 num=0;
	static u32 flash_write_addr=0;
	static u32 fw_size=0;
	static u8 first_data_buf[32];
	static u32 real_bin_size=0;//real bin size 0
	static u8 ota_error_flag=0;
	static u8 buf[8];
	has_new_key_event=1;
//	printf("buf:");
//	for(u8 i=0;i<20;i++)
//	{
//		printf("%x ",p_usb->dat[i]);
//	}
//	printf("\r\n");
	ota_data_st *pd=(ota_data_st*)&p_usb->dat[0];//ota data
//	u16 tem_crc=(u16)(p_usb->dat[18]);//+ (p_usb->dat[19]);
//	tem_crc=(tem_crc<<8)+p_usb->dat[19];
//	//printf("temp:%04x\r\n",tem_crc);
//	//printf("cmd:%02x len:%d ",p_usb->cmd,p_usb->length);
//	u16 tem_cmd=(u16)(p_usb->dat[0]);//+ (p_usb->dat[19]);
//		tem_cmd=(tem_cmd<<8)+p_usb->dat[1];
//	for(u8 i=0;i<p_usb->length;i++)
//		printf("data:%x",p_usb->dat[i]);
//	printf("\r\n");
	if((p_usb->cmd== CMD_OTA_ORDER))	//ota order
	{
		switch(p_usb->dat[0])
		{
			case 0x11://��ȡ�汾��
				printf("st\r\n");
				ota_data_send(0x04,0x00);
				//ota_start=1;
				ota_start_tick=clock_time();
				next_p_ok=0;
				break;
			case 0x22://ɾ�������Ϣ
				printf("delete\r\n");
				flash_erase_sector(CFG_DEVICE_MODE_ADDR);
				flash_erase_sector(CFG_DEVICE2_MODE_ADDR);
				//flash_erase_sector(CFG_ADR_MAC);
				flash_erase_sector(CFG_MAST_ADDR);
				flash_erase_sector(CFG_MAST2_ADDR);
				break;
			case 0x33://��¼SN��
				//printf("sn sn\r\n");

				for(u8 i=1;i<9;i++)
				{
					buf[8-i]=p_usb->dat[i];
					//printf("%x ",p_usb->dat[i]);
				}
				//printf("\r\n");
				flash_erase_sector(MY_SN_ADDR);
				printf("%x %x\r\n",p_usb->dat[8],buf[0]);//delay 10us
				flash_write_page(MY_SN_ADDR,8,&buf[0]);

				break;
			case 0xfe://ota start
				ota_index=0;
				start_index=0;
				flash_write_addr=0;
				fw_size=0;
				flash_write_addr=0;
				ota_error_flag=OTA_SUCCESS;//ota success
				flash_erase_sector(ota_program_offset);//erase flash sector
				printf("usb_ota_start\r\n");//debug ota start
				ota_start=1;
				break;
			case 0xef://ota end

				real_bin_size=0;//real bin size 0
				real_bin_size=fw_size;//fw_size-4
				//printf("real_bin_size:%06x,start_index:%06x\r\n",real_bin_size,(start_index)*32+num);
				if(real_bin_size!=((start_index)*32 + num))//not equal start_index*16
				{
					ota_data_send(0x05,0x02);
					ota_error_flag=OTA_FW_SIZE_ERR;//size err
					//printf("real_bin_size:%d,start_index%d\r\n",real_bin_size,(++start_index)*16);
					return ota_error_flag;
				}
				flash_write_page(ota_program_offset,32,first_data_buf);//write first data buff to ota flash addr

				u8 read_flash_buf[16];  //read flash buff
				flash_read_page(ota_program_offset,16, read_flash_buf);//read first data

				if(memcmp(read_flash_buf, first_data_buf, 16))//not equal
				{  //do not equal
					ota_data_send(0x05,0x02);
					flash_erase_sector(ota_program_offset);//erase ota data
					ota_error_flag=OTA_WRITE_FLASH_ERR;//flash ota write err
					return ota_error_flag;
				}


				u8 flag=0;
				//flash_erase_sector(ota_program_bootAddr);//erase ota data
				flash_write_page((ota_program_offset ? 0 : ota_program_bootAddr) + 0x08, 1, (u8 *)&flag);	//Invalid flag
				ota_data_send(0x04,0x01);
				printf("ota end\r\n");//debug ota start
				ota_start=0;

				break;

			case 0xeb://ota end
				//user_reboot(MODE_CHANGE_REBOOT_ANA_AAA);
				break;
		}

	}
	else if((p_usb->cmd== CMD_OTA_DATA)&&(p_usb->length==36) && ota_start)	//ota data
	{
		//printf("crc:%x,%x\r\n",crc16((u8*)&pd->cmd,34),pd->crc);
//		for(u8 i=0;i<18;i++)
//		{
//			printf("%x ",((u8*)&pd->cmd)[i]);
//		}
//		printf("\r\n");

		if(crc16((u8*)&pd->cmd,34)==pd->crc) //crc16_user
		{
			if(pd->cmd==0x0000)//first_data
			{
				//printf("first ota data\r\n");
				memcpy(first_data_buf,pd->buf,32);
				fw_size=pd->buf[24] | (pd->buf[25] <<8) |(pd->buf[26]<<16) | (pd->buf[27]<<24);
				printf("fw_size:%06x, ota_program_bootAddr:%06x\r\n",fw_size,ota_program_bootAddr);
				if((fw_size)>ota_program_bootAddr)//128k
				{
					ota_data_send(0x05,0x02);
					ota_error_flag=OTA_FW_SIZE_ERR;
					return ota_error_flag;
				}
				start_index=0;

			}
			else
			{
				//printf("start_index:%04x, pd->cmd:%04x, tem_cmd:%04x\r\n",start_index+1,pd->cmd,tem_cmd);
				if((start_index+1)!=pd->cmd)
				{
					ota_data_send(0x05,0x02);
					ota_error_flag=OTA_DATA_PACKET_SEQ_ERR;
					return ota_error_flag;
				}
				start_index=pd->cmd;
				//num=p_usb->length;
				if(pd->cmd==0x0001)//second
				{
					printf("scend ota data\r\n");
				}

				if(ota_error_flag==OTA_SUCCESS)
				{
					if((flash_write_addr%4096)==0)
					{
						flash_erase_sector(flash_write_addr+ota_program_offset);
						printf("%06x\r\n",flash_write_addr+ota_program_offset);
					}
					flash_write_page(flash_write_addr+ota_program_offset,32,pd->buf);

				}
			}
			flash_write_addr+=32;
		}
		else
		{
			ota_data_send(0x05,0x00);
			printf("crc16 error");
			ota_error_flag=OTA_DATA_CRC_ERR;
			return ota_error_flag;
		}
		ota_data_send(0x05,0x01);

	}
	else if((p_usb->cmd== CMD_OTA_DATA)&&(p_usb->length<36) && ota_start)	//ota data
	{
		num = (p_usb->length)-4;
		u16 crc=p_usb->dat[num+2] + ((p_usb->dat[num+3]<<8) & 0xff00);
//		printf("crc:%x,%x\r\n",crc16((u8*)&pd->cmd,num+2),crc);
//
//		printf("\r\n");
		if(crc16((u8*)&pd->cmd,num+2)==crc) //crc16_user
		{
			{
				//printf("start_index:%04x, p_usb->length:%04x, num:%04x\r\n",start_index+1,p_usb->length,num);
				if((start_index+1)!=pd->cmd)
				{
					ota_data_send(0x05,0x02);
					ota_error_flag=OTA_DATA_PACKET_SEQ_ERR;
					return ota_error_flag;
				}
				start_index=pd->cmd;


				if(ota_error_flag==OTA_SUCCESS)
				{
					if((flash_write_addr%4096)==0)
					{
						flash_erase_sector(flash_write_addr+ota_program_offset);
						printf("%06x\r\n",flash_write_addr+ota_program_offset);
					}
					flash_write_page(flash_write_addr+ota_program_offset,32,pd->buf);

				}
			}
			flash_write_addr+=num;
		}
		else
		{
			ota_data_send(0x05,0x00);
			printf("crc16 error");
			ota_error_flag=OTA_DATA_CRC_ERR;
			return ota_error_flag;
		}
		next_p_ok=0;
		ota_data_send(0x05,0x01);
	}

	else
	{
		printf("cmd:%x,len:%x %d\r\n",p_usb->cmd,p_usb->length,ota_start);
		return OTA_DATA_PACKET_TIMEOUT;
	}

	return OTA_SUCCESS;

}


extern u16     batt_vol_mv;

void ble_rx_data_cope(u8 *p_data, u8 len)
{
//	printf("\r\n data ");
//	for(u8 i=0;i<len;i++)
//		printf("%x ",p_data[i]);
//	printf("\r\n");
	if(p_data[0] == 0x0A && (p_data[1] == 4 || p_data[1] == 5))
	{
		u8 return_data=usb_ota_write(p_data);
		if(return_data)
		{
			//ota_data_send(0x05,0x00);
			printf("ota err:%x\r\n",return_data);
		}
	}
	//
	if (p_data[0] == 0x0A && p_data[1]==0xA0 && p_data[2] == 0x0A && p_data[3]==0xA0)
	{
		if(p_data[4] == 1 && p_data[5] == 0xf5)
			fast_mode=1;
	}
	if (p_data[0] != 0x0A || p_data[1]!=3)
		return;
	not_need=0;
//	printf("\r\n data ");
//	for(u8 i=0;i<len;i++)
//		printf("%x ",p_data[i]);
//	printf("\r\n");

	u8 buf[8];
	switch (p_data[2])
	{
		case 0xA0:
			device_key_send(0x00);
			break;

		case 0xA1:
			//app_m_key_set(p_data, len);
			break;

		case 0xA2:
			reset_idle_status();
			break;

		case 0x21:
			//app_logo_led_set(p_data, len);
			break;

		case 0x22:
			app_dpi_set(p_data, len);
            //user_data_storage_do(true);
			break;

		case 0x24:
			app_url_set(p_data, len);
            //user_data_storage_do(true);
			break;

		case 0x30:
			//app_random_key(p_data, len);
            //user_data_storage_do(true);
			break;

		case 0x26://
			flash_read_page(MY_SN_ADDR, sizeof(sncode), &sncode[0]);
			buf[0]=sncode[7];
			buf[1]=sncode[6];
			buf[2]=sncode[5];
			buf[3]=sncode[4];
			buf[4]=sncode[3];
			buf[5]=sncode[2];
			buf[6]=sncode[1];
			buf[7]=sncode[0];

			device_dis_send(buf);

		break;

		case 0x2A:
			device_key_send(0x9A);
			ui_enable_mic(1);
			printf("start meeting\r\n");
			//
			voice_long_press_flag=3;
			smart_long_press_flag=3;
			m_long_press_flag=3;
			//
			meeting_mode=1;
			meeting_exit_cnt_rest();
			break;

		case 0x2B:
			device_key_send(0x9B);
			ui_enable_mic(0);
			printf("stop meeting\r\n");
			//
			voice_long_press_flag=0;
			smart_long_press_flag=0;
			m_long_press_flag=0;
			if(meeting_single_flag==1)
			{
				ui_enable_mic (0);
				device_key_send(0x52);
				meeting_single_flag=0;
			}
			//
			meeting_mode=0;
			break;

		case 0x41: //
			if(meeting_mode==1)
				meeting_exit_cnt_rest();
		break;

		case 0x52: //
			ui_enable_mic(0);
		break;

		case 0x51: //
			ui_enable_mic(1);
			break;

		case 0x88:
			not_need=0;
			//if(fun_mode == RF_2M_2P4G_MODE)
			{
				//my_pair_flag = 1;
				//flash_erase_sector(MY_PAIR);
				flash_erase_sector(CFG_DEVICE_MODE_ADDR);
				flash_erase_sector(CFG_DEVICE2_MODE_ADDR);
				//flash_erase_sector(CFG_ADR_MAC);
				flash_erase_sector(CFG_MAST_ADDR);
				flash_erase_sector(CFG_MAST2_ADDR);
				//flash_write_page(MY_PAIR, 1, (u8 *)&my_pair_flag);
			}
			break;
	}
}


