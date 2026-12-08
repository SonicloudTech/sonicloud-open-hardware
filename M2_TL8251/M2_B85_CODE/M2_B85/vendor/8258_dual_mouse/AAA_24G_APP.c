/********************************************************************************************************
 * @file     AAA_24G_APP.c
 *
 * @brief    This is the source file for KMD SDK
 *
 * @author	 KMD GROUP
 * @date         01,2022
 *
 * @par     Copyright (c) 2022, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
 *
 *          Licensed under the Apache License, Version 2.0 (the "License");
 *          you may not use this file except in compliance with the License.
 *          You may obtain a copy of the License at
 *
 *              http://www.apache.org/licenses/LICENSE-2.0
 *
 *          Unless required by applicable law or agreed to in writing, software
 *          distributed under the License is distributed on an "AS IS" BASIS,
 *          WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *          See the License for the specific language governing permissions and
 *          limitations under the License.
 *******************************************************************************************************/

#include "AAA_public_config.h"
#include "AAA_app_config.h"
#include "AAA_project_config.h"
#define A_SOLUTION   0
//#define B_SOLUTION   1
#define C_SOLUTION   2

#define SOLUTION_METHOD   C_SOLUTION

extern void mouse_task_when_rf();
extern u8		ui_mic_enable;
extern u8 		caps_lock_flag;

#define DEVICE_TYPE_INDEX  1// 1 mouse  ,2 keyboard

#define  DATA_3_CHOOSE_1_ENABLE   0

#define IDLE_TIME_S    3

typedef enum
{
    STATE_POWERON = 0,
    STATE_PAIRING,
    STATE_NORMAL,
    STATE_OTA,

} MOUSE_MODE;


 u8 device_status = 0;
 u32 dongle_id;
 u8 mouse_send_need_f = 0;
 volatile u32 no_ack = 0;

 volatile u32 start_rf_tick = 0; //start rf tick
 u8 send_kb_flag =0;
 u8 D24G_APP_cmd[42]={0x0a,0,0};
 u8 has_d24g_app_cmd = 0;
 u8 rf_loop_time =0;
 u8 has_receive_pc_data_flag =0;

 u8 g24_frist_f=1;
 u8 ota_start=0;
 u16 next_p_ok=1;

 rf_packet_t rf_txBuf =
 {
	 65,//14,	 // dma_len
	 64, // rf_len

 };
 rf_packet_t	rf_pair_buf =
{
    20,	// dma_len
    19,	// rf_len
};
//pair_data_t *p_pair_dat=(pair_data_t*)&rf_pair_buf.dat[0];

 rf_packet_t rf_km_buf =
{
    sizeof(km_3_c_1_data_t)+1,//14,	// dma_len
    sizeof(km_3_c_1_data_t),	// rf_len


 };

//km_3_c_1_data_t *p_km_data=(km_3_c_1_data_t*)&rf_km_buf.dat[0];

 u32 wakeup_next_tick = 0;// wake up tick next time
 u8 pair_success_flag = 0;//use to assure pair success
 u32 pair_success_tick = 0;
 u8 has_mouse_data_flag = 0;
 u8 RF_usb_mode_flag = 0;

 extern u8 ui_mic_enable;

//MYFIFO_INIT (fifo_km, 12, 8);//The size must be a multiple of 4 bytes

#define TX_FIFO_SIZE	64
#define TX_FIFO_NUM		16

 _attribute_data_retention_  u8 		 	d24g_txfifo_b[TX_FIFO_SIZE * TX_FIFO_NUM] = {0};
 _attribute_data_retention_user	my_fifo_t	d24g_txfifo =
 {
     TX_FIFO_SIZE,
     TX_FIFO_NUM,
     0,
     0,
     d24g_txfifo_b,
 };


_attribute_data_retention_user u8 private_key[16] =
{
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10
};

_attribute_data_retention_user u32 dongle_id;
_attribute_data_retention_user u32 golden_dongle_test = 0;

unsigned short 	crc16_poly1[2] = {0, 0xa001};
/**
 * @brief       This function crs 16
 * @param[in]   len	- data len
 * @param[in]   pD	- data
 * @return     crc
 * @note
 */
_attribute_ram_code_ unsigned short crc16_user (unsigned char *pD, int len)
{
	unsigned short crc = 0xffff;//crc16 init ffff
	int i,j;

	for(j=len; j>0; j--)//for every data
	{
		unsigned char ds = *pD++;//pointer pd
		for(i=0; i<8; i++)
		{
			crc = (crc >> 1) ^ crc16_poly1[(crc ^ ds ) & 1];//deal every bit
			ds = ds >> 1;//right move 1 bit
		}
	}

	return crc;//return crc
}

 _attribute_ram_code_ u8  rf_rx_process(rf_packet_t *rf_ack)
 {

	 //printf("rx:%d\r\n",rf_ack->dat[3]);
 	if(device_status == STATE_PAIRING) //pair status
 	{
        if ((rf_ack->cmd == PAIR_ACK_CMD) && (memcmp((u8*)&rf_ack->did, (u8*)&(rf_txBuf.did),ID_LEN)==0))//if cmd ==pair_ack_cmd, and ack data did == pair data did
 		{
 			memcpy((u8*)&dongle_id, (u8*)&rf_ack->dat[0], 4);

         	pair_success_flag = 1;//pair success flag set 1
         	pair_success_tick = clock_time();
 			printf("pair successful now\n");
 			memcpy (&D24G_APP_cmd[1], (u8*)&rf_ack->dat,5);
 			//printf("*%x*\r\n",D24G_APP_cmd[2]);
         	return 1;
     	}

 	}
 	else if(device_status == STATE_NORMAL)//normal status
 	{

 		if(rf_ack->cmd == APP_DATA_CMD)
 		{
 			//printf("rx:%d\r\n",rf_ack->dat[3]);

 		}
 		if((mouse_send_need_f == 2))//mouse ack
 		{
 #if (DEVICE_TYPE_INDEX==1)//mouse
             //my_printf_aaa("cmd %d\n", km_ack_dat_ptr->cmd);
             //printf("app %x %x %x %x %x\r\n",rf_ack->cmd,rf_ack->dma_len,rf_ack->rf_len,rf_ack->seq,rf_ack->did);
            if((rf_ack->cmd&0x40) !=0)
 			{
 				 has_receive_pc_data_flag =1;

 				 memcpy (&D24G_APP_cmd[1], (u8*)&rf_ack->dat,40);
// 				 if(memcmp(&last_D24G_APP_cmd[1],&D24G_APP_cmd[1],5))
// 				 {
 					 has_d24g_app_cmd = 1;
 					 //printf("the cmd is %01x,%01x, %01x, %01x,%01x\n",rf_ack->dat[23],rf_ack->dat[24],rf_ack->dat[25],rf_ack->dat[38],rf_ack->dat[39]);
 					 if(D24G_APP_cmd[0]==0x0a && D24G_APP_cmd[1]==0x0a)
 					 {
 						 caps_lock_flag=D24G_APP_cmd[2];
 						if(caps_lock_flag & 0x02)
 						 	printf("cap_lock on\r\n");
 						else
 						 	printf("cap_lock off\r\n");

 						if(caps_lock_flag & 0x01)
 						 	printf("num_lock on\r\n");
 						else
 						 	printf("num_lock off\r\n");

 						if(caps_lock_flag & 0x04)
 						 	printf("scr_lock on\r\n");
 						else
 						 	printf("scr_lock off\r\n");
 					 }
 					 if(D24G_APP_cmd[0]==0x0a && D24G_APP_cmd[1]==0x03)
 					 {
 						ble_rx_data_cope(D24G_APP_cmd,23);
 					 }
 					 else if(D24G_APP_cmd[1]==0x04 ||D24G_APP_cmd[1]==0x05 )
 					 {
 						ble_rx_data_cope(D24G_APP_cmd,40);
 					 }

 			}
 			else
 			{
 				has_receive_pc_data_flag =0;
 			}
 			if((rf_ack->cmd&0x0f) == (rf_txBuf.cmd&0x0f))//ack data cmd == mouse ack cmd
 			{
 				return 1;
 			}
 #endif
 		}
 	}
     return 0;
 }


void d24_start_pair()
{
    set_pair_flag();
    user_reboot(CLEAR_FLAG_ANA_AAA);
	adv_count=0;
	adv_begin_tick=clock_time()|1;
}

/**
 * @brief       This function encrypt data
 * @param[in]   encrypted_data	-
 * @param[in]   key	-
 * @param[in]   plaintext	-
 * @return
 * @note
 */
void aes_user_encryption(u8 *key, u8 *plaintext, u8 *encrypted_data)
{
	aes_encrypt(key, plaintext, encrypted_data); //aes encrypt
}

/**
 * @brief       This function decrypt data
 * @param[in]   decrypted_data	-
 * @param[in]   encrypted_data	-
 * @param[in]   key	-
 * @return
 * @note
 */
void aes_user_decryption(u8 *key, u8 *encrypted_data, u8 *decrypted_data)
{
	aes_decrypt(key, encrypted_data, decrypted_data); //aes discrypt
}


u8 device_id;
void d24_user_init()
{
	printf("---d24_user_init\r\n"); //user init debug
	device_id= (user_cfg.dev_mac[0]|DEVICE_TYPE_INDEX);//did set

	for(u8 i=0; i<4;i++)
	{
		rf_txBuf.did = ( user_cfg.dev_mac[i] | DEVICE_TYPE_INDEX);
		if(rf_txBuf.did != 0xff && rf_txBuf.did != 0x01)
			break;
	}
	if(rf_txBuf.did == 0xff)
	   rf_txBuf.did=0x01;

    printf("---did=0x%x\r\n", rf_txBuf.did); //debug did
//	p_pair_dat->cmd = PAIR_CMD; //pair cmd
//	p_pair_dat->did = device_id; //did
//	p_km_data->did = device_id; //did
//    p_km_data->cmd = MOUSE_CMD; //mouse cmd

	printf("---device_id=0x%x\r\n",device_id); //debug did

    dongle_id = flash_dev_info.dongle_id; //dongleid

#if  ENTER_PAIR_WHEN_NEVER_PAIRED_ENABLE //pair flag
    if ((dongle_id == U32_MAX) || (dongle_id == 0)) { // no valid dongle id
        set_pair_flag(); //set pair
    } else {
        has_been_paired_flag = 1; //record have pair flag
    }
#endif

#if ((ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG==1))//auto draw adapt en
	set_pair_flag();//set pair
#endif

    if (pair_flag) // pair flag 1
	{
        device_status = STATE_PAIRING; //device into pair status
		rf_rx_timeout_us = D24G_PAIR_TIMER_OUT; //pair time out
    }
	else
	{
        device_status = STATE_NORMAL; //device normal
		rf_rx_timeout_us = D24G_COMMUNICATION_TIMER_OUT; // communication time out
    }

    wakeup_next_tick = clock_time(); //next wake up tick update
    reset_idle_status(); //reset idle paras
}

////////////////////////////////////////////////////////////////////
u8 need_suspend_flag=0;
u8 suspend_wake_up_enable; // suspend wake up en
u8 rptr = 0;
u8 rx_fifo_count=0;
void check_rf_complet_status()
{
	static u32 ack_miss_no = 0; // ack miss no

	rf_state = RF_IDLE_STATUS; //rf reset to idle status

	if (device_ack_received) { // receive ack
		check_rf_fast_setting_flag(); // rf fasting flag check
		ack_miss_no = 0; //reset ack miss 0
		no_ack = 0; //reset no ack  0
		start_rf_tick = 0; //reset start rf tick 0 task_terminate

		if(device_status <= STATE_PAIRING) { // pair status
			if(pair_success_flag) { //pair success
				device_status = STATE_NORMAL; // state normal
				rf_rx_timeout_us = D24G_COMMUNICATION_TIMER_OUT; //rx timout
                connect_ok=1; // connect ok 1

    		    if (flash_dev_info.dongle_id != dongle_id) // new dongle id
		        {
		            flash_dev_info.dongle_id = dongle_id; //update dongle id
                    my_printf_aaa("pairing success------------\n"); // debug pair success
				#if (AES_METHOD == 1)//aes method 1
                    memcpy((u8*)&flash_dev_info.key[0], (u8*)&private_key[4], 12);//update pri key
				#endif
					if (golden_dongle_test == 0x00)//when golden_dongle_test == 0xff, is golden dongle paired ,not save info to flash
		            	save_dev_info_flash(); // save dev
		        }
				clear_pair_flag(); // clear pair flag
        		reset_idle_status(); //reset idle params

			}
            my_fifo_reset(&d24g_txfifo); //reset fifo
		}
        else if(device_status == STATE_NORMAL)//normal status
        {
			if (mouse_send_need_f)//need send data
			{
				my_fifo_pop(&d24g_txfifo);//rprt ++
			}
            connect_ok=1;//update connect ok  0xf3
            //printf("the rf loop time is %d\n", rf_loop_time);
			rf_loop_time =0;
		}

		mouse_send_need_f = 0;//reset mouse need send flag
	}
	else
	{
		no_ack++;//noack ++
        ack_miss_no ++; //ack miss no ++

        if (ack_miss_no >=8) {//ack miss >=3
            device_channel = get_next_channel_with_mask(0, device_channel);//update channel
        }

        if(no_ack>125) {//noack times over 250
            connect_ok=0;//connect not ok
            //printf("no ack over 125\n");
        }
	}
}

/**
 * @brief       This function deal rf machine loop
 * @return
 * @note
 */
void d24g_rf_loop()//rf state machine loop
{

	check_rf_fast_setting_time();//check fast setting time

	if (rf_state == RF_IDLE_STATUS)//rf status idle
	{
		if (device_status <= STATE_PAIRING)//device status not normal
		{
            if (user_cfg.rf_vid != U16_MAX) {//have rf vid
				set_pair_access_code(rf_access_code_16to32(user_cfg.rf_vid));//vid access code
            } else {
				set_pair_access_code(0x39517695);//set defualt access code
            }

			pair_success_flag = 0;//pair success flag set to 0
			if (device_status == STATE_PAIRING) {//pair status
			    rf_set_power_level_index(user_cfg.paring_tx_power);//set pair tx power
			}

			connect_ok = 0;//no connect

			rf_txBuf.rf_len=16+HEAD_LENGTH;
			rf_txBuf.cmd=PAIR_CMD;
			rf_txBuf.seq=0;

			//memcpy(&rf_txBuf.dat[0], (u8*)&device_id, 4);
			memcpy(&rf_txBuf.dat[0], (u8*)&private_key, 16);

			mouse_send_need_f = 1;//pairing
			start_rf_tick=0;//reset start rf tick
		}
		else if(device_status == STATE_NORMAL) //status normal
		{

			set_data_access_code(flash_dev_info.dongle_id);//dongle id to be data access code
			rf_set_power_level_index(user_cfg.tx_power);//set data tx power

            if(mouse_send_need_f == 0)//mouse need send f
            {
                u8 *p =  my_fifo_get (&d24g_txfifo);//get data

				if (p)//if have data
                {
					rf_txBuf.rf_len=p[0]+HEAD_LENGTH;
					rf_txBuf.cmd=p[1];
					if(has_receive_pc_data_flag)
					{
						rf_txBuf.cmd = (p[1]|0x20);
					}
					rf_txBuf.seq++;//seq_no ++
                    memcpy(&rf_txBuf.dat[0], (u8*)&p[2], p[0]);
					mouse_send_need_f=2;
				}
        	}
		}

		if (mouse_send_need_f) //send
		{
			rf_loop_time ++;
			rf_state=RF_TX_START_STATUS;//rf state to TX status
			rf_set_tx_rx_off();//must add
			device_ack_received = 0;//ack receive reset to 0
            PIN_DEBUG_UI_TIME_LEVEL(1);
            rf_txBuf.dma_len=rf_txBuf.rf_len+1;
		    rf_stx_to_rx((u8*)&rf_txBuf.dma_len, rf_rx_timeout_us);//rf tx send data then enter rx mode
			reg_rf_irq_status = 0xffff;//irq status reset to ffff

		}

	}
	else if (rf_state==RF_RX_END_STATUS)//rf status is rf_rx end
	{
		//2.4G������յ�������

        irq_device_rx();//deal rx receive packet
		check_rf_complet_status();//check rf complet
	}
	else if (rf_state==RF_RX_TIMEOUT_STATUS)//rf status is timeout status
	{
		check_rf_complet_status();//check rf complet
	}
}


/**
 * @brief       This function deal ui_loop
 * @return
 * @note
 */
void ui_loop_24g()
{//usb�Ȳ�μ��
#if(DEVICE_USB_MODE)
	 if (IS_usb_MODE_AAA && RF_usb_mode_flag == 0) {
		 u8 usb_RF_data = 0;
		 usb_handle_irq();
		 //printf("IS_usb_MODE_AAA %d\r\n",usb_mouse_hid_report_aaa(1, &usb_RF_data, 1));
	     if(usb_mouse_hid_report_aaa(1, &usb_RF_data, 1)){
	    	 WaitMs(1);
	    	 if(usb_mouse_hid_report_aaa(1, &usb_RF_data, 1)) {
	    		 RF_usb_mode_flag = 1;
	    		 printf("usb_init yes\r\n");
	    		 user_reboot(MODE_CHANGE_REBOOT_ANA_AAA);
	    	 }
	     }
	 }
	 else if(!IS_usb_MODE_AAA)
		 RF_usb_mode_flag = 0;
#endif

	//�����¼�����
	btn_event();

    static u32 tick_loop_24g;//tick 24g loop
    u8 wheel_flag = 0; //wheel flag init 0
    u32 wheel_prepare_tick; //wheel prepare tick

    ms_data.wheel=0;//wheel data set 0
	//kb_data_event();
	//kb_special_keys_event();
	if(clock_time_exceed(tick_loop_24g, 7000)) // 7ms ui loop
	{
		tick_loop_24g=clock_time();//update time

#if WHEEL_FUN_ENABLE_AAA//wheel fun en
         wheel_flag = 1; //wheel falg set 1
		wheel_prepare_tick = mouse_wheel_prepare_tick();//prepare wheel tick
#endif

#if BUTTON_FUN_ENABLE_AAA //button fun en
		has_new_key_event |= btn_get_value();//btn scan
#endif
	idle_status_poll();//poll idle status parameters
	//device_led_process();// led process
	 }

#if WHEEL_FUN_ENABLE_AAA //wheel en
     if (wheel_flag) //wheel flag en
         has_new_key_event |= wheel_get_value(wheel_prepare_tick);//get wheel data
#endif

	 mouse_task_when_rf();//get sensor data

 	 if ((device_status == STATE_NORMAL)) {//state normal
        if (has_new_key_event) {//has new key
			has_new_key_event = 0;//reset has new mouse action flag 0
			reset_idle_status();//reset idle parameters
			if(my_fifo_number(&d24g_txfifo)<13){
				my_fifo_push_app(&d24g_txfifo, &ms_data.btn, sizeof(mouse_data_t),MOUSE_CMD);
			}

        }else{
        	if((idle_count < 10) && (my_fifo_number(&d24g_txfifo) < 2)){//空闲时10s内锁频
				my_fifo_push_app(&d24g_txfifo, &ms_data.btn, sizeof(mouse_data_t),MOUSE_CMD);
			}
        }
	 }
}


/**
 * @brief       This function deal 24g pm
 * @return
 * @note
 */
void pm_poll()
{
#if(APP_24G_AUDIO_EN)
		if (ui_mic_enable)
		{
			bls_pm_setSuspendMask(SUSPEND_DISABLE);
			return;
		}
#endif

	if(rf_state==RF_IDLE_STATUS) { //rf idle status
		if(device_status <= STATE_PAIRING) { //no normal status
#if D24G_ADV_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE_AAA //enterdeep when adv timeout en
			if(adv_count>=D24G_ADV_TIMER_OUT) {//adv count>adv time out
		   		enter_deep_aaa();//enter deep
	   		}
#endif

		} else {
			if(my_fifo_get(&d24g_txfifo)==0) { //no data
				if((idle_count < 3)) //idle count <3 and no led event
				{
//					if (report_rate==8)//if raport_rate>=4
//					{
//						need_suspend_flag = 1; //need suspend falg set 1
//				 		wake_src=PM_WAKEUP_TIMER;//timer wrc
//                        interval = report_rate; //wake up interval set to report rate
//
//                        if(suspend_wake_up_enable) {//suspend wake up en
//    					#if WHEEL_FUN_ENABLE_AAA // wheel fun en
//                            wheel_set_wakeup_level_suspend(0);      //wheel gpio wake up disable
//    					#endif //
//
//    					#if BUTTON_FUN_ENABLE_AAA //btn fun en
//                            btn_set_wakeup_level_suspend(0);//btn gpio wake up disable
//    					#endif //
//
//    					#if SENSOR_FUN_ENABLE_AAA //sensor fun en
//                            sensor_set_wakeup_level_suspend(0);//sensor gpio wake up disable
//    					#endif //
//                            suspend_wake_up_enable = 0; //reset suspend wake up en
//                        }
//
//					}
				} else {
					#if D24G_CONNECT_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE_AAA //when connect time out en
						if(idle_count>=D24G_CONNECT_TIME_OUT) { //idle cnt > connect time out
							enter_deep_aaa();//enter deep sleep
						}
					#endif

//					#if WHEEL_FUN_ENABLE_AAA //wheel fun en
//						wheel_set_wakeup_level_suspend(1);//wheel wake up
//					#endif
//
//					#if BUTTON_FUN_ENABLE_AAA //btn fun en
//				        btn_set_wakeup_level_suspend(1);//btn wake up
//					#endif //
//
//					#if SENSOR_FUN_ENABLE_AAA //sensor en
//				        sensor_set_wakeup_level_suspend(1);//sensor wake up
//					#endif //
//						need_suspend_flag = 1;//need suspen 1
//                        suspend_wake_up_enable = 1; //suspend wake up en
//						wake_src=PM_WAKEUP_TIMER|PM_WAKEUP_PAD;//gpio and timer

				}
			}
			else
			{
				if(no_ack > 2000*12) { //no ack over 2000 30S
					no_ack = 25000; //set no ack 2100
					if(btn_value == 0)//no btn press
					{
						my_printf_aaa("no ack over 2000 so enter deep in 24g\n");
						enter_deep_aaa();//enter deep sleep
					}
				}
			}
		}

	}
}


/**
 * @brief       This function 24g mouse main loop
 * @return
 * @note
 */

void d24_main_loop()
{
	u32 temp = 0;

#if (BLE_AUDIO_ENABLE)
	proc_audio();

#endif

	if(device_status <= STATE_PAIRING)
	{
		temp=8000;
	}
	else
	{
		temp = report_rate*1000;//report time
	#if (SOLUTION_METHOD == A_SOLUTION)// solution  push mic data
		if(report_rate == 1)//report rate 1
		{
			temp = 2000;//2ms
		}
	#endif
	#if APP_24G_AUDIO_EN
		if(ui_mic_enable || ota_start)
		{
			 temp = 10000;
			 bls_pm_setSuspendMask (SUSPEND_DISABLE);
		}
		else
		{
				temp =2000;
		}
		if(clock_time_exceed(pair_success_tick, 10*1000*1000)&& !ui_mic_enable)
		{
			pair_success_tick = clock_time();
			//ui_enable_mic(1);
		}
	#endif

	}

	if(clock_time_exceed(start_tick,temp))
	{
		start_tick = clock_time();
		wakeup_next_tick = clock_time();//update wakeup_next_tick
		ui_loop_24g();//ui loop APP_24G_AUDIO_EN
	}
	if(ota_start && clock_time_exceed(ota_start_tick,2000))
	{
		ota_start_tick=clock_time();
		next_p_ok++;
		if(next_p_ok>60000)
		{
			printf("time out\r\n");
			ota_start=0;
			next_p_ok=0;
		}
		//发送空包加速升级
		if(my_fifo_number(&d24g_txfifo)<1)
			my_fifo_push_app(&d24g_txfifo, &ms_data.btn, sizeof(mouse_data_t),MOUSE_CMD);
	}

    if((connect_ok==0))//no connect
    {
#if BLT_APP_LED_ENABLE //led en
		led_2p4_Adv_poll();//adv led
    	//led_ble_Adv_poll();
		adv_count_poll();//adv parameter poll
    }
    else
    {
    	if(g24_frist_f != 0)
    	{
    		g24_frist_f++;
    		if(g24_frist_f == 150)
    		{	//��ȡcap lock״̬
    			device_key_send(0xf3);
    			g24_frist_f=0;
    		}
    	}
    	led_ConnectedStatus();
#endif
    }

	d24g_rf_loop();

	pm_poll();
}
