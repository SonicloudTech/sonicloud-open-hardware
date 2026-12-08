/********************************************************************************************************
 * @file     aaa_app.c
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

#include "tl_common.h"
#include "drivers.h"
#include "AAA_app_config.h"

#include "application/audio/audio_config.h"
#include "stack/ble/ble.h"

#include "vendor/common/blt_led.h"
#include "AAA_battery_check.h"

#include "application/audio/tl_audio.h"

#include "AAA_project_config.h"

#define  CUST_SAVE_MASTER_INFO_ENABLE_AAA      1
#define LENGHT_USER_BOND_INF  256


#define     MY_APP_ADV_CHANNEL					BLT_ENABLE_ADV_ALL
#define 	MY_ADV_INTERVAL_MIN					ADV_INTERVAL_20MS
#define 	MY_ADV_INTERVAL_MAX					ADV_INTERVAL_25MS
#define		USER_OWN_ADDRESS_TYPE				OWN_ADDRESS_RANDOM


#define MOUSE_TIMER_SHORT_T			8000
extern blt_soft_timer_t	blt_timer;
#define RX_FIFO_SIZE	64
#define RX_FIFO_NUM		8

#define TX_FIFO_SIZE	40
#define TX_FIFO_NUM		16

typedef enum
{
    INIT_DONE_AAA,
    BEGIN_CONNECT_AAA,
    SMP_FIRST_CONNECT_DONE_AAA,
    SMP_RECONNECT_DONE_AAA,
    CONNECTED_DONE_AAA,
    CONNECTED_LOOP_AAA,

} BLE_MODE_CONNECT_STEP_AAA;;

#define LONG_SUSPEND_TIMER_AAA 30*100//Լ21s


#define  DEFAULT_LATENCY  99

#define PARAMS_GROUP_LEN  4

#define DEFAULT_INTERVAL  6
#define DEFAULT_TIMEOUT  300

#define  REPORT_RATE_100   0  //0 =125~133

#if BLE_AUDIO_ENABLE
    _attribute_data_retention_user	int     ui_mtu_size_exchange_req = 0;
    _attribute_data_retention_user	u8		ui_mic_enable = 0;


#endif
_attribute_data_retention_user  u8 pair_success=0;


//_attribute_data_retention_user u8 exit_suspend_flag=1;
_attribute_data_retention_user u32 start_tick;
_attribute_data_retention_user u32 ota_start_tick;

_attribute_data_retention_user u8 Switch_Adv_Type = 0;
//_attribute_data_retention_user u8 bonded_peer_addr[6] = {0, 0, 0, 0, 0, 0};


_attribute_data_retention_user u32 loop_cnt;
_attribute_data_retention_user u32 connect_begin_tick;

_attribute_data_retention_user u8 ui_ota_is_working = 0;
//_attribute_data_retention_user u8 conn_params_pending = 0;
_attribute_data_retention_user u8 conn_params_cout = 0;
_attribute_data_retention_user u32 conn_params_tick;

_attribute_data_retention_user u8 conn_step = 0;
_attribute_data_retention_user u32 adv_begin_tick;
_attribute_data_retention_user u32 adv_count = 0;

//_attribute_data_retention_user u32 connect_begin_tick;

_attribute_data_retention_user u8 ble_status_aaa;
_attribute_data_retention_user u32 idle_tick;
_attribute_data_retention_user u32  idle_count;
_attribute_data_retention_user u8 soft_time_flag = 0;

_attribute_data_retention_user u8 temp_master_addr[8] = {0};
#if CUST_SAVE_MASTER_INFO_ENABLE_AAA
//_attribute_data_retention_user STRUCT_USER_BOND_INF user_bond_inf[4];//muti device addr
_attribute_data_retention_user _attribute_aligned_(4) smp_param_save_t smp_param_inf[4];//muti device addr

_attribute_data_retention_user int binding_master_addr_idx;
#endif


_attribute_data_retention_  u8 		 	blt_rxfifo_b[RX_FIFO_SIZE * RX_FIFO_NUM] = {0};
_attribute_data_retention_	my_fifo_t	blt_rxfifo =
{
    RX_FIFO_SIZE,
    RX_FIFO_NUM,
    0,
    0,
    blt_rxfifo_b,
};

_attribute_data_retention_  u8 		 	blt_txfifo_b[TX_FIFO_SIZE * TX_FIFO_NUM] = {0};
_attribute_data_retention_	my_fifo_t	blt_txfifo =
{
    TX_FIFO_SIZE,
    TX_FIFO_NUM,
    0,
    0,
    blt_txfifo_b,
};


static u32 audioProcTick = 0;
u32 	audio_stick = 0;
u8 caps_lf=0;
u8 BLE_usb_mode_flag = 0;
u8 usb_ble_data = 0;

extern u8 	   my_batVal[1];
extern u8 	url_flag;
extern u16 	url_tick;
extern u8 fast_mode;
extern  u8 sncode[8];
extern u8 not_need;
extern u8 ota_start;

static  u8 caps_lock_keyvalue_table[8] = {0x39,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static  u8 leftwin_keyvalue_table[8] = {0xe3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static  u8 r_keyvalue_table[8] = {0x15,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static  u8 leftwin_r_keyvalue_table[8] = {0xe3, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static  u8 enter_keyvalue_table[8] = {0x28, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static  u8 release_all_keyvalue_table[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};


static const u8 ble_caps_lock_keyvalue_table[8] = {0x00, 0x00, 0x39, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 ble_leftwin_keyvalue_table[8] = {0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 ble_r_keyvalue_table[8] = {0x00, 0x00, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 ble_leftwin_r_keyvalue_table[8] = {0x08, 0x00, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 ble_enter_keyvalue_table[8] = {0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x00, 0x00};


static u8 keboard_keyvalue_table[90][8];
static u8 keboard_keyvalue_table_index = 0;
static u8 keboard_keyvalue_send_index = 0;

static u8 keboard_send_delay_index = 0;
static u8 keboard_send_delay_count = 0;



//////////Adv Packet, Response Packet//////////////////////////////////////////////

#if (Microsoft_Swift_Pairing_ENABLE&&(DEVICE_NAME_INCLUDE_MAC_DEBUG==0))
#define DEV_POSITION   20
#define USER_DEVICE_NAME_MAX_LEN  11
_attribute_data_retention_user u8	tbl_advData_aaa[31] =
{

    0x02, 0x01, 0x05, 		// BLE limited discoverable mode and BR/EDR not supported
    0x03, 0x19, DEVICE_APPEARANCE&0XFF, (DEVICE_APPEARANCE>>8)&0xff, // 0xc2 mouse 0xc1 keyboard
    0x03, 0x03, 0x12, 0x18,	// incomplete list of service class UUIDs (0x1812-HID SERVICE, 180F-BATTERY)
    0x06, 0xff, 0x06, 0x00, 0x03, 0x00, 0x80,
    12, 0x09,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

u8 pc_status_through_ble = 1;
#endif

#if (DEVICE_NAME_INCLUDE_MAC_DEBUG)
void BufToHexString(u8 *rp, u8 *sp, u8 len)
{
    u8  hex[17] = "0123456789ABCDEF";
    u8 count = 0;
    u8      i;
    for (i = len; i > 0; i--)
    {
        rp[count++] = hex[sp[i - 1] >> 4];
        rp[count++] = hex[sp[i - 1] & 0x0F];
    }
}
#endif
void set_adv_scanRsp_data()
{
	memset(&user_cfg.device_name[device_name_len], 0, 18);
    if(fun_mode == RF_1M_BLE_MODE)
    {
    	memcpy(&user_cfg.device_name, DEVICE_NAME1_AAA,DEVICE_NAME1_SIZE);
    	memcpy(&tbl_advData_aaa[DEV_POSITION], &user_cfg.device_name, DEVICE_NAME1_SIZE);
    	device_name_len=DEVICE_NAME1_SIZE;
    }else{
    	memcpy(&user_cfg.device_name, DEVICE_NAME2_AAA,DEVICE_NAME2_SIZE);
    	memcpy(&tbl_advData_aaa[DEV_POSITION], &user_cfg.device_name, DEVICE_NAME2_SIZE);
    	device_name_len=DEVICE_NAME2_SIZE;
    }
    //printf("%c %c %c\r\n",tbl_advData_aaa[DEV_POSITION],tbl_advData_aaa[DEV_POSITION+1],tbl_advData_aaa[DEV_POSITION+2]);
    tbl_advData_aaa[DEV_POSITION-2]=device_name_len+1;

    bls_ll_setAdvData((u8 *)tbl_advData_aaa, device_name_len + DEV_POSITION);
    bls_ll_setScanRspData(&tbl_advData_aaa[DEV_POSITION-2], device_name_len + 2);

//    if (device_name_len == 0)
//    {
//#if (DEVICE_NAME_INCLUDE_MAC_DEBUG)
//        device_name_len = 16;
//        memcpy(user_cfg.device_name, "58m_", 4);
//        BufToHexString(&user_cfg.device_name[4], &bltMac.macAddress_public[0], 6);
//#else
//        device_name_len = sizeof(DEVICE_NAME_AAA) - 1;
//        if (device_name_len > USER_DEVICE_NAME_MAX_LEN)
//        {
//            device_name_len = USER_DEVICE_NAME_MAX_LEN;
//        }
//        memcpy(user_cfg.device_name, DEVICE_NAME_AAA, device_name_len);
//#endif
//    }
//    else
//    {
//        if (device_name_len > USER_DEVICE_NAME_MAX_LEN)
//        {
//            device_name_len = USER_DEVICE_NAME_MAX_LEN;
//        }
//    }
//    memset(&user_cfg.device_name[device_name_len], 0, 18 - device_name_len);
//
//    memcpy(&tbl_advData_aaa[DEV_POSITION], user_cfg.device_name, device_name_len);
//    tbl_advData_aaa[DEV_POSITION - 2] = device_name_len + 1;
//    bls_ll_setAdvData((u8 *)tbl_advData_aaa, device_name_len + DEV_POSITION);
//    bls_ll_setScanRspData(&tbl_advData_aaa[DEV_POSITION - 2], device_name_len + 2);
}

/**************************************AUDIO****************************************************/
#if (BLE_AUDIO_ENABLE)

void amic_gpio_reset (void)
{
	gpio_set_func(GPIO_AMIC_BIAS, AS_GPIO);
	gpio_set_input_en(GPIO_AMIC_BIAS, 0);
	gpio_set_output_en(GPIO_AMIC_BIAS, 1);
	gpio_write(GPIO_AMIC_BIAS, 0);

	gpio_set_func(GPIO_AMIC_SP, AS_GPIO);
	gpio_set_input_en(GPIO_AMIC_SP, 0);
	gpio_set_output_en(GPIO_AMIC_SP, 1);
	gpio_write(GPIO_AMIC_SP, 0);

#if (MCU_CORE_TYPE == MCU_CORE_825x)
	gpio_set_func(GPIO_AMIC_SN, AS_GPIO);
	gpio_set_input_en(GPIO_AMIC_SN, 0);
	gpio_set_output_en(GPIO_AMIC_SN, 1);
	gpio_write(GPIO_AMIC_SN, 0);
#endif

}

extern u8		buffer_mic_pkt_wptr;
extern u8		buffer_mic_pkt_rptr;
/**
 * @brief      for open the audio and mtu size exchange
 * @param[in]  en   0:close the micphone  1:open the micphone
 * @return     none
 */

void ui_enable_mic (int en)
{
	if(not_need)
		return;
	ui_mic_enable = en;
	audioProcTick = clock_time();
	printf("mic(%d)\r\n",en);
	//AMIC Bias output
	gpio_set_output_en (GPIO_AMIC_BIAS, en);
	#if (MCU_CORE_TYPE == MCU_CORE_827x)
		gpio_set_data_strength (GPIO_AMIC_BIAS, en);
	#endif
	gpio_write (GPIO_AMIC_BIAS, en);

	if(en){  //audio on
		audio_stick = clock_time()|1;
		///////////////////// AUDIO initialization///////////////////
		//buffer_mic set must before audio_init !!!
		audio_config_mic_buf (  (u16*)buffer_mic, TL_MIC_BUFFER_SIZE);
		buffer_mic_pkt_rptr = buffer_mic_pkt_wptr = 0;
		//audio_mic_param_init();
		#if (MCU_CORE_TYPE == MCU_CORE_827x)
			//Amic config
			audio_set_mute_pga(0);  ////enable audio need follow this step: 1 enable bias; 2 disable mute_pga;
			gpio_set_output_en(GPIO_AMIC_SP, 0);
			audio_amic_init(AUDIO_16K);							  //3 init; 4 delay about 17ms; 5 enable mute_pga.
		#elif (MCU_CORE_TYPE == MCU_CORE_825x)
			gpio_set_output_en(GPIO_AMIC_SP, 0);
			gpio_set_output_en(GPIO_AMIC_SN, 0);
			audio_amic_init(AUDIO_16K);
		#endif

	}
	else{  //audio off
		audio_stick = 0;
		#if (MCU_CORE_TYPE == MCU_CORE_827x)
			audio_codec_and_pga_disable();	//power off codec and pga
		#elif (MCU_CORE_TYPE == MCU_CORE_825x)
			adc_power_on_sar_adc(0);   //power off sar adc
		#endif
			amic_gpio_reset();

		buffer_mic_pkt_rptr = buffer_mic_pkt_wptr = 0;

	}
	#if ((!BLE_DMIC_ENABLE) && (BATT_CHECK_ENABLE))
		battery_set_detect_enable(!en);
	#endif

}


void user_requestMtuSizeExchange(void)
{
    if (ui_mtu_size_exchange_req && blc_ll_getCurrentState() == BLS_LINK_STATE_CONN)
    {
        ui_mtu_size_exchange_req = 0;
        blc_att_requestMtuSizeExchange(BLS_CONN_HANDLE, 0x009e);
    }
}

/**
 * @brief      audio task in loop for encode and transmit encode data
 * @param[in]  none
 * @return     none
 */
//ble audio
u8 mic_data_index=0;
//2.4G audio
u8 d24g_mic_data[128]={0};
u8 index_d24g_mic[34]={0};

extern rf_packet_t rf_txBuf;

_attribute_ram_code_ void task_audio (void)
{
	if(ota_start)
		return ;
	//printf("task audio\r\n)");

	if(clock_time_exceed(audioProcTick, 1*1000)){
		audioProcTick = clock_time();
	}
	else{
		return;
	}
	///////////////////////////////////////////////////////////////

	//ADPCM
	proc_mic_encoder ();

	//////////////////////////////////////////////////////////////////
	if(fun_mode == RF_1M_BLE_MODE || fun_mode == RF_1M_BLE2_MODE)
	{
		if (blc_ll_getTxFifoNumber() < 10)//8 + audio_send_idx
		{

			int *p = mic_encoder_data_buffer ();
			if (p)					//around 3.2 ms @16MHz clock
			{
				if(BLE_SUCCESS == blc_gatt_pushHandleValueNotify (BLS_CONN_HANDLE,AUDIO_MIC_INPUT_DP_H, (u8*)p, ADPCM_PACKET_LEN))
				{
					reset_idle_status();
					buffer_mic_pkt_rptr++;
				}
			}
		}
	}
#if(DEVICE_USB_MODE)
	else if(fun_mode == USB_MODE)
	{
		int* pmic= mic_encoder_data_buffer ();
		u8 success=0;
		u8 resend_num=1;
		if (pmic)	//around 3.2 ms @16MHz clock audio_mic_param_init
		{
				memcpy((u8*)&d24g_mic_data[0],(u8*)&pmic[0],128);
				success=1;
				for(int j =0;j<4;j++)
				{
					index_d24g_mic[0]= j;
					memcpy((u8*)&index_d24g_mic[1],(u8*)&d24g_mic_data[j*32],32);
					while(1)
					{

						success=usb_app_hid_report(0x0a, (u8*)&index_d24g_mic[0], 40);
						if(success || resend_num >= 3)
							break;
						WaitMs(1);
						resend_num++;
					}
					WaitMs(1);
				}
				buffer_mic_pkt_rptr++;
		}

	}
#endif
	else{

		if(my_fifo_number(&d24g_txfifo)<8)
		{
			int* pmic= mic_encoder_data_buffer ();;
			if (pmic)					//around 3.2 ms @16MHz clock audio_mic_param_init
			{
			    memcpy((u8*)&d24g_mic_data[0],(u8*)&pmic[0],128);
			    reset_idle_status();
				for(int j =0;j<4;j++)
				{
					index_d24g_mic[0]= j;
					memcpy((u8*)&index_d24g_mic[1],(u8*)&d24g_mic_data[j*32],32);
					my_fifo_push_app(&d24g_txfifo, (u8*)&index_d24g_mic[0], 33, APP_DATA_CMD);
				}
				buffer_mic_pkt_rptr++;
			}
		}
		else
		{
			printf("mic tx fifo over 10\r\n");
		}
	}

}


void proc_audio(void){
#if(BLE_AUDIO_ENABLE)
	if(ui_mic_enable)
	{
		task_audio();
	}

#endif
}

void ota_data_send(int cmd,int key_value)
{

	u8 tx_buff[11]={0};
    u8 resend_num=0;
    u8 success;

	if(fun_mode == RF_1M_BLE_MODE || fun_mode == RF_1M_BLE2_MODE)
	{
	    tx_buff[0] = 0x0A;
		tx_buff[1] = cmd;
		tx_buff[2] = cmd;//0x99+random
		if(cmd==0x05)
		{
			tx_buff[3] = 0x01;
			tx_buff[4] = key_value;
		}
		else
		{
			if(key_value ==0x01)
			{
				tx_buff[3] = 0x01;
				tx_buff[4] = key_value;
			}
			else if(key_value == 0)
			{
				u16 tem_v=DEVICE_VERSION;
				tx_buff[3] = 6;
				tx_buff[4] = sncode[1];//�ͻ���
				tx_buff[5] = sncode[0];
				tx_buff[6] = sncode[5];//����ͺ�
				tx_buff[7] = sncode[4];
				tx_buff[8] = tem_v & 0xff;
				tx_buff[9] = (tem_v & 0xff00)>>8;
				tx_buff[10] =(tx_buff[4]+tx_buff[5]+tx_buff[6]+tx_buff[7]+tx_buff[8]+tx_buff[9])%16;
			}
		}

		blc_gatt_pushHandleValueNotify(BLS_CONN_HANDLE, AUDIO_MIC_INPUT_DP_H, tx_buff,  sizeof(tx_buff));


	}
	else
	{
		tx_buff[0] = cmd;
		tx_buff[1] = cmd;//0x99+random

		if(cmd==0x05)
		{
			tx_buff[2] = 0x01;
			tx_buff[3] = key_value;
		}
		else
		{
			if(key_value == 1)
			{
				tx_buff[2] = 0x01;
				tx_buff[3] = key_value;
			}
			else if(key_value == 0)
			{
				tx_buff[2] = 6;

				u16 tem_v=DEVICE_VERSION;

				tx_buff[3] = sncode[1];//�ͻ���
				tx_buff[4] = sncode[0];
				tx_buff[5] = sncode[5];//����ͺ�
				tx_buff[6] = sncode[4];
				tx_buff[7] = tem_v & 0xff;
				tx_buff[8] = (tem_v & 0xff00)>>8;
				tx_buff[9] =(tx_buff[3]+tx_buff[4]+tx_buff[5]+tx_buff[6]+tx_buff[7]+tx_buff[8])%16;
			}
		}

		if(fun_mode == RF_2M_2P4G_MODE)
			my_fifo_push_app(&d24g_txfifo, &tx_buff[0], 16, APP_DATA_CMD);
#if(DEVICE_USB_MODE)
		else
		{
			while(1)
			{
				success=usb_app_hid_report(0x0a, (u8*)&tx_buff[0], 40);
				if(success || resend_num > 3)
					break;
				WaitMs(1);
				resend_num++;
			}
		}
#endif
	}
}

void cloud_key_send(u8 key_value,u8 value)
{
	u8 keyvalue_table[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
	u8 success=0;
	u8 resend_num=0;
	u8 handle=HID_NORMAL_KB_REPORT_INPUT_DP_H;
	//��������
	if (fun_mode == RF_1M_BLE_MODE || fun_mode == RF_1M_BLE2_MODE)
	{
		keyvalue_table[0]=value;
		keyvalue_table[2]=key_value;
		blc_gatt_pushHandleValueNotify(BLS_CONN_HANDLE, handle, keyvalue_table, 8);


	}
#if(DEVICE_USB_MODE)
	else if(fun_mode == USB_MODE)
	{
		keyvalue_table[0]=value;
		keyvalue_table[2]=key_value;
		while(1)
		{
			success=usb_keyboard_hid_report_aaa(keyvalue_table);
			if(success || resend_num >= 3)
				break;
			WaitMs(1);
			resend_num++;
		}
	}
#endif
	else
	{
		if(value)
		{
			keyvalue_table[0]=0xe0;
			keyvalue_table[1]=0xe1;
			keyvalue_table[2]=0xe2;
			keyvalue_table[3]=key_value;
		}
		my_fifo_push_app(&d24g_txfifo, (u8*)&(keyvalue_table[0]), 8, KB_CMD);
	}
}
extern u8 cloud_mode;
extern u8 not_need;

void device_key_send(int key_value)
{
	if((cloud_mode || not_need) && key_value!=0xf3)
		return ;
    u8 tx_buff[16];

	if(fun_mode == RF_1M_BLE_MODE || fun_mode == RF_1M_BLE2_MODE)
	{
	    tx_buff[0] = 0x0A;
		tx_buff[1] = 0xd0;
		tx_buff[2] = 0x99;//0x99+random
		tx_buff[3] = my_batVal[0];
		if(fun_mode == RF_1M_BLE_MODE)
			tx_buff[4] = flash_dpi_info.bt_dpi;
		else
			tx_buff[4] = flash_dpi_info.bt2_dpi;
		tx_buff[5] = key_value;
		tx_buff[6] = 0x00;
		tx_buff[7] = 0x01;
		tx_buff[8] = DEVICE_VERSION;
		tx_buff[9] = 0x01;

		blc_gatt_pushHandleValueNotify(BLS_CONN_HANDLE, AUDIO_MIC_INPUT_DP_H, tx_buff,  sizeof(tx_buff));

	}
	else
	{
	    //tx_buff[0] = 0x0A;
		tx_buff[0] = 0xd0;
		tx_buff[1] = 0x99;//0x99+random
		tx_buff[2] = my_batVal[0];
		if(fun_mode == RF_2M_2P4G_MODE)
			tx_buff[3] = flash_dpi_info.d24g_dpi;
		else
			tx_buff[3] = flash_dpi_info.usb_dpi;
		tx_buff[4] = key_value;
		tx_buff[5] = 0x00;
		tx_buff[6] = 0x01;
		tx_buff[7] = DEVICE_VERSION;
		tx_buff[8] = 0x01;
		if(fun_mode == RF_2M_2P4G_MODE)
		{
			my_fifo_push_app(&d24g_txfifo, &tx_buff[0], 16, APP_DATA_CMD);
		}
#if(DEVICE_USB_MODE)
		else
		{
			usb_app_hid_report(0x0a, (u8*)&tx_buff[0], 40);
		}
#endif
	}

}

#endif

/*****************************URL********************************************/
//��ȡ��Сд״̬
u8 caps_lock_flag=0;
int caps_lock_status_get()
{
	if(caps_lock_flag & 0x02 )
		return 1;
	else
		return 0;
}


//url�жϺ���
void url_send_timer_handle(void)
{
    if (keboard_send_delay_index == keboard_keyvalue_send_index && keboard_send_delay_count > 0)
    {
        keboard_send_delay_count--;
        //printf("[func]keboard_send_delay_index:%d, keboard_keyvalue_send_index:%d\r\n", keboard_send_delay_index, keboard_keyvalue_send_index);
        //printf("[func]keboard_send_delay_count:%d\r\n", keboard_send_delay_count);
    }
    else
    {
    	u8 handle=HID_NORMAL_KB_REPORT_INPUT_DP_H;
    	//��������
    	if (fun_mode == RF_1M_BLE_MODE || fun_mode == RF_1M_BLE2_MODE)
    	{
    		blc_gatt_pushHandleValueNotify(BLS_CONN_HANDLE, handle, keboard_keyvalue_table[keboard_keyvalue_send_index++], 8);
    	}
    	else if(fun_mode == RF_2M_2P4G_MODE)
    	{
    		my_fifo_push_app(&d24g_txfifo, (u8*)&(keboard_keyvalue_table[keboard_keyvalue_send_index++][0]), 8, KB_CMD);
    		//my_fifo_push_app(&d24g_txfifo, &ms_data.btn, sizeof(mouse_data_t),MOUSE_CMD);
    	}
#if(DEVICE_USB_MODE)
    	else {
    	    usb_keyboard_hid_report_aaa(keboard_keyvalue_table[keboard_keyvalue_send_index++]);
    	    }
#endif
		for(u8 i=0;i<8;i++)
		{
			//printf("0x%2x ",keboard_keyvalue_table[keboard_keyvalue_send_index-1][i]);
		}
		//printf("\r\n");
        if (keboard_keyvalue_send_index == keboard_keyvalue_table_index)
        {
        	printf("Keyboard send ok!\r\n");
            //�жϱ�־λ�ر�    the cmd is
            url_flag=0;
        }
    }
}

void char_keyvalue_convert(char chr, u8 * key_buff)
{
	memset(key_buff, 0x00, 8);

	if (chr >= 'a' && chr <= 'z')
	{
		//printf("&%c&\r\n",chr);
		if (fun_mode == RF_2M_2P4G_MODE)
		{
			key_buff[0] = 0xe1;
			key_buff[1] = chr - 'a' + 0x04;
		}
		else
		{
			key_buff[0] = 0x02;
			key_buff[2] = chr - 'a' + 0x04;
		}
	}
	else if (chr >= 'A' && chr <= 'Z')
	{
		//printf("*%c*\r\n",chr);
		if (fun_mode == RF_2M_2P4G_MODE)
		{
			key_buff[0] = 0xe1;
			key_buff[1] = chr - 'A' + 0x04;
		}
		else
		{
			key_buff[0] = 0x02;
			key_buff[2] = chr - 'A' + 0x04;
		}
	}
	else if (chr >='1' && chr <='9')
	{
		if (fun_mode == RF_2M_2P4G_MODE)
		{
			key_buff[0]= chr - '1' + 0x1E;
		}
		else
		{
			key_buff[2]= chr - '1' + 0x1E;
		}
	}
	else if(chr == '0')
	{
		if (fun_mode == RF_2M_2P4G_MODE)
		{
			key_buff[0]= 0x27;
		}
		else
		{
			key_buff[2]= 0x27;
		}
	}
	else if (chr == ':')
	{

		if (fun_mode == RF_2M_2P4G_MODE)
		{
			key_buff[0] = 0xE1;
			key_buff[1] = 0x33;
		}
		else
		{
			key_buff[0] = 0x02;
			key_buff[2] = 0x33;
		}
	}
	else if (chr == '/')
	{
		if (fun_mode == RF_2M_2P4G_MODE)
			key_buff[0] = 0x38;
		else
			key_buff[2] = 0x38;
	}
	else if (chr == '.')
	{
		if (fun_mode == RF_2M_2P4G_MODE)
			key_buff[0] = 0x37;
		else
			key_buff[2] = 0x37;
	}
	else if (chr == '#')
	{
		if (fun_mode == RF_2M_2P4G_MODE)
		{
			key_buff[0] = 0xe1;
			key_buff[1] = 0x20;
		}
		else
		{
			key_buff[0] = 0x02;
			key_buff[2] = 0x20;
		}
	}
	else if (chr == '-')
	{
		if (fun_mode == RF_2M_2P4G_MODE)
		{
			key_buff[0] = 0x2D;
		}
		else
		{
			key_buff[2] = 0x2D;
		}
	}
	else if (chr == '=')
	{
		if (fun_mode == RF_2M_2P4G_MODE)
		{
			key_buff[0] = 0x2E;
		}
		else
		{
			key_buff[2] = 0x2E;
		}
	}
	else if (chr == '?')
	{
		if (fun_mode == RF_2M_2P4G_MODE)
		{
			key_buff[0] = 0xe1;
			key_buff[1] = 0x38;
		}
		else
		{
			key_buff[0] = 0x02;
			key_buff[2] = 0x38;
		}
	}
	//printf("%c", chr);
}

void user_url_send(void)
{
	//printf("url:%d\r\n",user_data.url_on_off);
//	if(user_data.url_on_off == 0)
//		return;

        keboard_keyvalue_table_index = 0;
        keboard_keyvalue_send_index = 0;

        if (caps_lock_status_get() == false)
        {
        	caps_lf=1;

			if (fun_mode == RF_2M_2P4G_MODE)
				memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], caps_lock_keyvalue_table, 8);
			else
				memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], ble_caps_lock_keyvalue_table, 8);
            memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);
        }
        if (fun_mode == RF_2M_2P4G_MODE)
        {
        	memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], leftwin_keyvalue_table, 8);
        	memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], leftwin_r_keyvalue_table, 8);
        	memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], r_keyvalue_table, 8);
        }
        else
        {
        	memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], ble_leftwin_keyvalue_table, 8);
        	memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], ble_leftwin_r_keyvalue_table, 8);
        	memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], ble_r_keyvalue_table, 8);
        }
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);
        keboard_send_delay_index = keboard_keyvalue_table_index;
        keboard_send_delay_count = 16;
        printf("[func]keboard_send_delay_index:%d\r\n", keboard_send_delay_index);

        for (u8 i = 0; i < sizeof(USER_URL); i++)
        {
            u8 normal_key_buff[8];
            char_keyvalue_convert(USER_URL[i], normal_key_buff);
            memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], normal_key_buff, 8);
            memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);
        }
        if (fun_mode == RF_2M_2P4G_MODE)
        	memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], enter_keyvalue_table, 8);
        else
        	memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], ble_enter_keyvalue_table, 8);
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);

        if (caps_lf)//��ԭcaps_lock
        {
                    caps_lf=0;

                	if (fun_mode == RF_2M_2P4G_MODE)
                		memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], caps_lock_keyvalue_table, 8);
                	else
                		memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], ble_caps_lock_keyvalue_table, 8);
                    memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);
          }

        //url�жϿ�ʼִ�У��жϱ�־λ��
        url_tick=clock_time();
        url_flag=1;
}

/********************************************************/
u8 sn_temp[8];

void encryption(u8 *source,u8 *result)
{
	u8 temp[16];
	int i;
	for(i = 0; i < 8; i++){
		temp[2*i] = (source[i] & 0xf0)>>4;   // ȡ16��������λ
		temp[2*i+1] = source[i] & 0x0f;   // ȡ16��������λ
	}

	u8 num1,num2;
	num1=(15*6-(temp[10]+temp[11]+temp[12]+temp[13]+temp[14]+temp[15])+2)%16;
	num2=(15*6-(temp[10]+temp[11]+temp[12]+temp[13]+temp[14]+temp[15]))%16;
	result[0]=(num1 & 0x0f)<<4 | (num2 & 0x0f);
	num1=(15*6-(temp[10]+temp[11]+temp[12]+temp[13]+temp[14]+temp[15])+6)%16;
	num2=(15*6-(temp[10]+temp[11]+temp[12]+temp[13]+temp[14]+temp[15])+1)%16;
	result[1]=(num1 & 0x0f)<<4 | (num2 & 0x0f);


	for(i=4;i<10;i++)
		temp[i]^=temp[15];

	for(i=2;i<5;i++)
		result[i]=((temp[2*i]&0x0f)<<4) | (temp[2*i+1]&0x0f);

	result[5]=source[5];
	result[6]=source[6];
	result[7]=source[7];
}

u8 HexToAscii(u8 c)
{
	if(c > 9){
		return (c+55);     // 16���� 0A ��Ӧ��ascii 'A'���������55  -- ���Ա���ascii�����
	}else{
		return (c+48);     // 16���� 01 ��Ӧ��ascii '1'  �������48  -- ���Ա���ascii�����
	}
}
static u8 data[32] = {0}; //���Է���һ��ָ��̬�ֲ������ָ�룬��Ϊ��̬�洢���ǴӶ����嵽���������
void  HexToAsciiStr(u8 rcvData[], int len)
{
	u8 temp;
	for(int i = 0; i < len; i++){
		temp = rcvData[7-i] & 0xf0;   // ȡ16��������λ�ŵ� HexToAscii ������ת���ַ�
		data[i*2] = HexToAscii(temp >> 4);
		//printf("lowASCAII:%c,%x\r\n",HexToAscii(temp >> 4),HexToAscii(temp >> 4));
		temp = rcvData[7-i] & 0x0f;   // ȡ16��������λ�ŵ� HexToAscii ������ת���ַ�
		data[i*2 + 1] = HexToAscii(temp);
		//printf("highASCAII:%c,%x\r\n",HexToAscii(temp),HexToAscii(temp));
		//data[i*3 + 2] = ' ';  // ��ӿո��������
	}

	return ;
}

void cloud_sn_send(void)
{

        keboard_keyvalue_table_index = 0;
        keboard_keyvalue_send_index = 0;

        if (caps_lock_status_get() == false)
        {
        	caps_lf=1;

			if (fun_mode == RF_2M_2P4G_MODE)
				memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], caps_lock_keyvalue_table, 8);
			else
				memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], ble_caps_lock_keyvalue_table, 8);
            memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);
        }
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);
        keboard_send_delay_index = keboard_keyvalue_table_index;
        keboard_send_delay_count = 12;
        printf("[func]keboard_send_delay_index:%d\r\n", keboard_send_delay_index);

		//encryption(sncode,sn_temp);
		HexToAsciiStr(sncode,8);
		for(u8 j=0;j<16;j++)
		{
			u8 number_key_buff[8];
			//printf("%c \r\n",data[j]);
			char_keyvalue_convert(data[j], number_key_buff);
            memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], number_key_buff, 8);
            memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);
		}
        if (fun_mode == RF_2M_2P4G_MODE)
        	memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], enter_keyvalue_table, 8);
        else
        	memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], ble_enter_keyvalue_table, 8);
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);

        if (caps_lf)
        {
            caps_lf=0;

            if (fun_mode == RF_2M_2P4G_MODE)
                memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], caps_lock_keyvalue_table, 8);
            else
                memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], ble_caps_lock_keyvalue_table, 8);
            memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);
         }

        //url�жϿ�ʼִ�У��жϱ�־λ��
        url_tick=clock_time();
        url_flag=1;
}

void connect_params_proc()
{
    if (bls_ll_getConnectionInterval() <= DEFAULT_INTERVAL)
    {
        conn_params_cout = 0;
    }
    else if ((conn_params_cout < PARAMS_GROUP_LEN) && clock_time_exceed(conn_params_tick, 600000))
    {
    	my_printf_aaa("conn param update--1 \n");
        conn_params_tick = clock_time() | 1;
        bls_l2cap_requestConnParamUpdate(DEFAULT_INTERVAL, DEFAULT_INTERVAL, DEFAULT_LATENCY, DEFAULT_TIMEOUT);
        conn_params_cout++;
    }

}

void 	app_switch_to_indirect_adv(u8 e, u8 *p, int n)
{
    Switch_Adv_Type += 1;
	
    if (Switch_Adv_Type & 0x01)
    {

        bls_ll_setAdvParam(MY_ADV_INTERVAL_MIN, MY_ADV_INTERVAL_MAX,
                           ADV_TYPE_CONNECTABLE_UNDIRECTED, USER_OWN_ADDRESS_TYPE,
                           0,  NULL,
                           MY_APP_ADV_CHANNEL,
                           ADV_FP_ALLOW_SCAN_WL_ALLOW_CONN_WL);


    }
    else
    {

        bls_ll_setAdvParam(ADV_INTERVAL_3_75MS, ADV_INTERVAL_3_75MS,
                           ADV_TYPE_CONNECTABLE_DIRECTED_LOW_DUTY, USER_OWN_ADDRESS_TYPE,
                           BLE_ADDR_PUBLIC, smp_param_inf[flash_dev_info.mast_id].peer_addr,
                           BLT_ENABLE_ADV_ALL,
                           ADV_FP_ALLOW_SCAN_WL_ALLOW_CONN_WL);
    }

    bls_ll_setAdvDuration(1000000, 1);

    bls_ll_setAdvEnable(1);  //must: set adv enable
}


_attribute_ram_code_ void	user_set_rf_power(u8 e, u8 *p, int n)
{
    rf_set_power_level_index(user_cfg.tx_power);
    //exit_suspend_flag=1;
}

int cccWrite(void *p)
{
	clear_fifo();
   // conn_step = SMP_DONE_AAA;
    connect_begin_tick = clock_time() | 1;

    return 0;
}

u8 pc_no_sleep_status =1;

int PC_enter_sleep(void *p)
{
	rf_packet_att_write_t *pkt_cmd = (rf_packet_att_write_t *)p;

	pc_no_sleep_status = pkt_cmd->value;
	printf("pc wakeup_status is %d\n",pc_no_sleep_status);
    return 0;
}

void	task_connect(u8 e, u8 *p, int n)
{
	bls_l2cap_requestConnParamUpdate(6, 6, 0x2c, 300);


    connect_begin_tick = clock_time() | 1;
    clear_fifo();
    reset_idle_status();
    clear_pair_flag();
    connect_ok = 1;

    ui_ota_is_working = 0;
    //conn_params_pending=0;
    conn_params_cout = 0;
    conn_params_tick = 0;
    conn_step = BEGIN_CONNECT_AAA;
    bls_ll_setAdvDuration(0, 0);
    ble_status_aaa = BEGIN_CONNECTED_STATUS_AAA;

#if BLE_AUDIO_ENABLE
    ui_mtu_size_exchange_req = 1;

#endif

	my_printf_aaa("connect ok\n");

}

void 	task_terminate(u8 e, u8 *p, int n) //*p is terminate reason
{
#if 1
	bls_ll_setAdvEnable(0);
	my_printf_aaa("task_terminate %x\n", *p);
    if ((ble_status_aaa == DEEP_TERMINATE_STATUS_AAA))
    {
        ble_status_aaa = DEEP_SLEEPE_STATUS_AAA;
    }
	else if(ble_status_aaa == LOW_ADV_STATUS_AAA)
	{
		set_pair_flag();  //if paired fail,allow adv again
		bls_ll_setAdvEnable(1);
	}
	else if(active_disconnect_reason==BLE_PAIR_REBOOT_ANA_AAA)
	{
		user_reboot(BLE_PAIR_REBOOT_ANA_AAA);
	}
	else if(active_disconnect_reason==MODE_CHANGE_REBOOT_ANA_AAA)
    {
        bls_ll_setAdvEnable(0);
        flash_dev_info.mode = RF_2M_2P4G_MODE;
        save_dev_info_flash();
        user_reboot(MODE_CHANGE_REBOOT_ANA_AAA);
    }
	else if(active_disconnect_reason==MUTI_DEVICE_REBOOT_ANA_AAA)
	{
		bls_ll_setAdvEnable(0);
		save_dev_info_flash();
		user_reboot(MUTI_DEVICE_REBOOT_ANA_AAA);
	}

    else
    {
        ble_status_aaa = POWER_ON_STATUS_AAA;
    }
#else
    bls_ll_setAdvEnable(0);
#endif
    active_disconnect_reason=0;
    conn_step = 0;
    ui_ota_is_working = 0;

    connect_ok = 0;

#if (BLE_AUDIO_ENABLE)
    if (ui_mic_enable)
    {
        ui_enable_mic(0);
    }
#endif

#if BLT_SOFTWARE_TIMER_ENABLE
    delet_soft_time();
#endif
}

/**
 * @brief      callback function of LinkLayer Event "BLT_EV_FLAG_DATA_LENGTH_EXCHANGE"
 * @param[in]  e - LinkLayer Event type
 * @param[in]  p - data pointer of event
 * @param[in]  n - data length of event
 * @return     none
 */
void	task_dle_exchange (u8 e, u8 *p, int n)
{
	tlk_contr_evt_dataLenExg_t* pEvt = (tlk_contr_evt_dataLenExg_t*)p;
	//tlkapi_send_string_data(APP_CONTR_EVENT_LOG_EN, "[APP][EVT] DLE exchange", &pEvt->connEffectiveMaxRxOctets, 4);
}


void task_gpio_eary_wakeup(u8 e, u8 *p, int n)
{
    if (e == BLT_EV_FLAG_GPIO_EARLY_WAKEUP)
    {
        ui_loop();
    }
}

void  save_smp_inf()
{
    if (pair_success)
    {
		pair_success=0;
		u32 CurStartAddr=0;
		smp_param_save_t smp_param_new;
		extern int blc_smp_param_getCurStartAddr(); //gatt
		CurStartAddr = blc_smp_param_getCurStartAddr();

		flash_read_page(CurStartAddr+bond_device_flash_cfg_idx, 64, &smp_param_new.flag);
		memcpy(&smp_param_inf[flash_dev_info.mast_id].flag, &smp_param_new.flag, 64);
		binding_master_addr_idx+=LENGHT_USER_BOND_INF;
		if(fun_mode == RF_1M_BLE2_MODE)
			flash_write_page_user(CFG_MAST2_ADDR + binding_master_addr_idx, LENGHT_USER_BOND_INF, (u8*)&smp_param_inf[0].flag);
		else
		flash_write_page_user(CFG_MAST_ADDR + binding_master_addr_idx, LENGHT_USER_BOND_INF, (u8*)&smp_param_inf[0].flag);
#if 0
		printf("peer addr type:%01x--- 0x%01x%01x%01x%01x%01x%01x\n", smp_param_new.peer_addr_type,	smp_param_new.peer_addr[0], smp_param_new.peer_addr[1], smp_param_new.peer_addr[2], smp_param_new.peer_addr[3], smp_param_new.peer_addr[4],smp_param_new.peer_addr[5]);
		printf("peer id addr type:%01x--- 0x%01x%01x%01x%01%01x%01x\n", smp_param_new.peer_id_adrType, smp_param_new.peer_id_addr[0], smp_param_new.peer_id_addr[1], smp_param_new.peer_id_addr[2],smp_param_new.peer_id_addr[3], smp_param_new.peer_id_addr[4],smp_param_new.peer_id_addr[5]);
#endif
		if (deep_flag == BLE_PAIR_REBOOT_ANA_AAA)
	   {
		   write_deep_ana0(CLEAR_FLAG_ANA_AAA);
		   flash_dev_info.slave_mac_addr[flash_dev_info.mast_id]++;
		   printf("slave_daar:%02x\r\n",flash_dev_info.slave_mac_addr[flash_dev_info.mast_id]);
		   save_dev_info_flash();
	   }
	}
}



_attribute_ram_code_ void  ble_remote_set_sleep_wakeup(u8 e, u8 *p, int n)
{
#if 0
    if (suspend_wake_up_enable && (blc_ll_getCurrentState() == BLS_LINK_STATE_CONN) && (((u32)(bls_pm_getSystemWakeupTick() - clock_time())) > 20 * CLOCK_16M_SYS_TIMER_CLK_1MS)) //suspend time > 30ms.add gpio wakeup
    {
    	printf("bbb\r\n");
        bls_pm_setWakeupSource(PM_WAKEUP_PAD);  //gpio pad wakeup suspend/deepsleep
#if WHEEL_FUN_ENABLE_AAA
        wheel_set_wakeup_level_suspend(1);
#endif
#if BUTTON_FUN_ENABLE_AAA
        btn_set_wakeup_level_suspend(1);
#endif
#if SENSOR_FUN_ENABLE_AAA
        sensor_set_wakeup_level_suspend(1);
#endif
    }
#endif
}



void app_enter_ota_mode(void)
{
    ui_ota_is_working = 1;
#if (BLT_APP_LED_ENABLE && BLE_OTA_LED_DEBUG)
    gpio_write(PIN_BLE_LED, 1);
#endif
#if UART_PRINT_DEBUG_ENABLE

    my_printf_aaa("start ota\r\n");
#endif
    bls_ota_setTimeout(160 * 1000 * 1000); //set OTA timeout  15 seconds
}
void app_debug_ota_result(int result)
{
    irq_disable();
    //flash_erase_sector(CFG_DEVICE_MODE_ADDR);
    wd_stop();
#if(BLE_OTA_LED_DEBUG && BLT_APP_LED_ENABLE)
    gpio_set_output_en(PIN_BLE_LED, 1);
    if (result == OTA_SUCCESS)  //OTA success
    {
        gpio_write(PIN_BLE_LED, 1);
        sleep_us(2000000);  //led on for 2 second
        gpio_write(PIN_BLE_LED, 0);
#if UART_PRINT_DEBUG_ENABLE

        my_printf_aaa("ota success\r\n");
#endif
    }
    else   //OTA fail
    {
        for (int i = 0; i < 4; i++)
        {
            gpio_write(PIN_BLE_LED, 1);
            sleep_us(250000);
            gpio_write(PIN_BLE_LED, 0);
            sleep_us(250000);
        }
#if UART_PRINT_DEBUG_ENABLE
        my_printf_aaa("ota fail=%x\r\n",result);
#endif
    }
#endif
}

int app_host_event_callback(u32 h, u8 *para, int n)
{
    u8 event = h & 0xFF;

    switch (event)
    {
        case GAP_EVT_SMP_PARING_FAIL:
        {
            gap_smp_paringFailEvt_t *p = (gap_smp_paringFailEvt_t *)para;

            if (p->reason == PARING_FAIL_REASON_UNSPECIFIED_REASON)
            {
                bls_ll_terminateConnection(HCI_ERR_REMOTE_USER_TERM_CONN); //push terminate cmd into ble TX buffer
            }
        }
        break;
        case GAP_EVT_SMP_PARING_SUCCESS:
        {
            gap_smp_paringSuccessEvt_t *p = (gap_smp_paringSuccessEvt_t *)para;
            if (p->bonding_result)
            {
			 	pair_success=1;
				#if UART_PRINT_DEBUG_ENABLE
                my_printf_aaa("pair success\r\n");
                //blc_att_requestMtuSizeExchange(BLS_CONN_HANDLE, 0x009e);
                //blc_att_requestMtuSizeExchange(BLS_CONN_HANDLE, 0x00de);
                #endif
			 }
        }
        break;

        case GAP_EVT_SMP_CONN_ENCRYPTION_DONE:
        {

            gap_smp_connEncDoneEvt_t *p = (gap_smp_connEncDoneEvt_t *)para;
            if (p->re_connect == SMP_STANDARD_PAIR)  //first paring
            {
       			conn_step = SMP_FIRST_CONNECT_DONE_AAA;

                    //bls_smp_enableParing (SMP_PARING_CONN_TRRIGER);
#if UART_PRINT_DEBUG_ENABLE
                my_printf_aaa("first connected\r\n");
#endif
            }
            else if (p->re_connect == SMP_FAST_CONNECT)  //auto connect
            {
                my_fifo_reset(&d24g_txfifo);
                conn_step = SMP_RECONNECT_DONE_AAA;
#if UART_PRINT_DEBUG_ENABLE
                my_printf_aaa("reconnected\r\n");
#endif
            }
            connect_begin_tick = clock_time() | 1;
        }
        break;
        case GAP_EVT_ATT_EXCHANGE_MTU:
        {
#if 1
            gap_gatt_mtuSizeExchangeEvt_t *p = (gap_gatt_mtuSizeExchangeEvt_t *)para;
            my_printf_aaa("peer_MTU %d\r\n", p->peer_MTU);
            if (p->peer_MTU >= 0x87)
            {
                //apple_need_quick_send_sec_req=1;
            }
#endif
        }
        break;
        default:
            break;
    }

    return 0;
}

void change_ble_stack_smp_inf()
{
	smp_param_save_t tmp[4];
	u8* src=&smp_param_inf[0].flag;
	u8 *last=&tmp[0].flag;
	if(fun_mode == RF_1M_BLE2_MODE)
		binding_master_addr_idx = flash_info_load_aaa(CFG_MAST2_ADDR, src, LENGHT_USER_BOND_INF);
	else
		binding_master_addr_idx = flash_info_load_aaa(CFG_MAST_ADDR, src, LENGHT_USER_BOND_INF);
	
	if(binding_master_addr_idx<0)
	{
		set_pair_flag();
		return;
	}
	flash_read_page(SMP_PARAM_NV_ADDR_START, 256, last);
	for(u8 i=0;i<8;i++)
	{
		if(memcmp(last,src, 256))
		{
			flash_erase_sector(SMP_PARAM_NV_ADDR_START);
			flash_write_page(SMP_PARAM_NV_ADDR_START, 256, src);
			flash_read_page(SMP_PARAM_NV_ADDR_START, 256, last);
		}
		else
		{
			break;
		}
	}
}
void user_init_normal(void)
{
    blt_txfifo.wptr = 0;
    blt_txfifo.rptr = 0;
    blt_rxfifo.wptr = 0;
    blt_rxfifo.rptr = 0;
    //random_generator_init();  //this is must
    //ble_show_mode();

        ////////////////// BLE stack initialization ////////////////////////////////////
#if BLE_SNIFF_DEBUG
    u8  tbl_mac [6] = {0x11, 0x22, 0x33, 0x44, 0x55, 0xc7};
    extern 	u8	blc_adv_channel[];
    //_attribute_data_retention_	u8		blc_adv_channel[3] = {37, 38, 39};
    blc_adv_channel[0] = 37;
    blc_adv_channel[1] = 38;
    blc_adv_channel[2] = 39;
    memcpy(tbl_mac, (u8 *)&user_cfg.dev_mac, 6);
    tbl_mac[5] = 0XD0 | (flash_dev_info.mast_id + 1);
#else
    u8  tbl_mac [] = {0x12, 0x34, 0x56, 0x78, 0x11, 0x54};
    memcpy(tbl_mac, &user_cfg.dev_mac[0], 4);

    if (pair_flag)
    {
        tbl_mac[0]= flash_dev_info.slave_mac_addr[flash_dev_info.mast_id] + 1;
    }
    else
    {
    	 tbl_mac[0]= flash_dev_info.slave_mac_addr[flash_dev_info.mast_id];
    }


    //tbl_mac[1] = 0XD0 | (flash_dev_info.mast_id + 1);
    tbl_mac[4] = 0x88;
    if(fun_mode == RF_1M_BLE_MODE)
    	tbl_mac[5] = 0xc0;
    else
    	tbl_mac[5] = 0xD0;
    printf("ble:");
    for(u8 i=0;i<6;i++)
        {
        	printf(" *%02x ",tbl_mac[i]);
        }
        printf("\r\n");
#endif

        change_ble_stack_smp_inf();

        blc_ll_setRandomAddr(tbl_mac);
    
        ////// Controller Initialization  //////////
        blc_ll_initBasicMCU();                      //mandatory
        blc_ll_initStandby_module(tbl_mac);             //mandatory
        blc_ll_initAdvertising_module(tbl_mac);     //adv module:        mandatory for BLE slave,
        blc_ll_initConnection_module();             //connection module  mandatory for BLE slave/master
        blc_ll_initSlaveRole_module();              //slave module:      mandatory for BLE slave,
        blc_ll_initPowerManagement_module();        //pm module:         optional
    
        ////// Host Initialization  //////////
        blc_gap_peripheral_init();    //gap initialization
        extern void my_att_init();
        my_att_init();  //gatt initialization
        blc_att_setRxMtuSize(40);
        blc_l2cap_register_handler(blc_l2cap_packet_receive);   //l2cap initialization
    
        //// smp initialization ////
#if (BLE_REMOTE_SECURITY_ENABLE)
        blc_smp_peripheral_init();
    	blc_smp_setSecurityLevel(Unauthenticated_Paring_with_Encryption);
        //Hid device on android7.0/7.1 or later version
        // New paring: send security_request immediately after connection complete
        // reConnect:  send security_request 1000mS after connection complete. If master start paring or encryption before 1000mS timeout, slave do not send security_request.
        blc_smp_configSecurityRequestSending(SecReq_NOT_SEND, SecReq_NOT_SEND, 1000); //if not set, default is:  send "security request" immediately after link layer connection established(regardless of new connection or reconnection )
    
        blc_gap_registerHostEventHandler(app_host_event_callback);
        blc_gap_setEventMask(GAP_EVT_MASK_SMP_PARING_FAIL               |  \
                             GAP_EVT_MASK_SMP_PARING_SUCCESS            |  \
                             GAP_EVT_MASK_ATT_EXCHANGE_MTU    |  \
                             GAP_EVT_MASK_SMP_CONN_ENCRYPTION_DONE);
    
#else
    blc_smp_setSecurityLevel(No_Security);
#endif

    ///////////////////// USER application initialization ///////////////////
    set_adv_scanRsp_data();

    //set rf power index, user must set it after every suspend wakeup, cause relative setting will be reset in suspend
    user_set_rf_power(0, 0, 0);
    bls_app_registerEventCallback(BLT_EV_FLAG_SUSPEND_EXIT, &user_set_rf_power);



    //ble event call back
    bls_app_registerEventCallback(BLT_EV_FLAG_CONNECT, &task_connect);
    bls_app_registerEventCallback(BLT_EV_FLAG_TERMINATE, &task_terminate);
    bls_app_registerEventCallback(BLT_EV_FLAG_ADV_DURATION_TIMEOUT, &app_switch_to_indirect_adv);
    bls_app_registerEventCallback (BLT_EV_FLAG_DATA_LENGTH_EXCHANGE, &task_dle_exchange);

    //bls_app_registerEventCallback(BLT_EV_FLAG_CONN_PARA_REQ, &task_conn_update_req);
    //bls_app_registerEventCallback(BLT_EV_FLAG_CONN_PARA_UPDATE, &task_conn_update_done);

    //bls_app_registerEventCallback (BLT_EV_FLAG_ENCRYPTION_CONN_DONE, &task_encry_done);		//¼????ê³?
    //bls_app_registerEventCallback (BLT_EV_FLAG_PAIRING_END, &task_smp_pair_end);
    bls_app_registerEventCallback(BLT_EV_FLAG_GPIO_EARLY_WAKEUP, &task_gpio_eary_wakeup);
	if(pair_flag ==1)
		{
    		blc_att_setServerDataPendingTime_upon_ClientCmd(10);
		}
	else
		{
			blc_att_setServerDataPendingTime_upon_ClientCmd(1);
		}

    ///////////////////// Power Management initialization///////////////////
#if(BLE_APP_PM_ENABLE)
    blc_ll_initPowerManagement_module();

#if (PM_DEEPSLEEP_RETENTION_ENABLE)
    bls_pm_setSuspendMask(SUSPEND_ADV | DEEPSLEEP_RETENTION_ADV | SUSPEND_CONN | DEEPSLEEP_RETENTION_CONN);
    blc_pm_setDeepsleepRetentionThreshold(95, 95);
    blc_pm_setDeepsleepRetentionEarlyWakeupTiming(400);
    blc_pm_setDeepsleepRetentionType(DEEPSLEEP_MODE_RET_SRAM_LOW32K);
#else
    bls_pm_setSuspendMask(SUSPEND_ADV | SUSPEND_CONN);
#endif

    bls_app_registerEventCallback(BLT_EV_FLAG_SUSPEND_ENTER, &ble_remote_set_sleep_wakeup);
#else
    bls_pm_setSuspendMask(SUSPEND_DISABLE);
#endif


#if (OTA_ENABLE_AAA)
#if MODULE_WATCHDOG_ENABLE
	wd_stop();
#endif
    ////////////////// OTA relative ////////////////////////
    bls_ota_clearNewFwDataArea(); //must
    bls_ota_registerStartCmdCb(app_enter_ota_mode);
    bls_ota_registerResultIndicateCb(app_debug_ota_result);  //debug
#if	MODULE_WATCHDOG_ENABLE
	wd_start();
#endif
#endif

#if BLT_SOFTWARE_TIMER_ENABLE
    blt_soft_timer_init();
#endif

}




_attribute_ram_code_ void user_init_deepRetn(void)
{
#if (PM_DEEPSLEEP_RETENTION_ENABLE)

    blc_ll_initBasicMCU();   //mandatory
    rf_set_power_level_index(user_cfg.tx_power);

    blc_ll_recoverDeepRetention();

    DBG_CHN0_HIGH;    //debug
    irq_enable();

    //pm mask disable,in main_loop according to ui task will reset pm mask
    bls_pm_setSuspendMask(SUSPEND_DISABLE);

    //app_ui_init_deepRetn();
#endif
}

void enter_deep_aaa()
{
	printf("enter deep\n");
	if(IS_usb_MODE_AAA){
		reset_idle_status();
		return ;
	}
	if(user_data.alarm_bat == 1)
		sensor_powerdown();

	led_init();
#if (!TEST_LOST_RATE)
    write_deep_ana0(DEEP_SLEEP_ANA_AAA);
    analog_write(USED_DEEP_ANA_REG1, (fun_mode << 1));

    //���ѷ�ʽ
#if BUTTON_FUN_ENABLE_AAA
    btn_set_wakeup_level_deep();
#endif

#if WHEEL_FUN_ENABLE_AAA
    wheel_set_wakeup_level_deep();
#endif
#if SENSOR_FUN_ENABLE_AAA
#if (SENSOR_SHUT_DOWN_ENABLE==0)

    sensor_set_wakeup_level_deepsleep(1);
#endif
    OPTSensor_Shutdown();

#endif

    clear_pair_flag();
    //ble_status_aaa=0;

    cpu_sleep_wakeup(DEEPSLEEP_MODE, PM_WAKEUP_PAD, 0);

#endif
}

void set_adv_type()
{
	u32 *adr=(u32*)&smp_param_inf[flash_dev_info.mast_id].peer_addr;
    if ((binding_master_addr_idx >= 0) && (pair_flag == 0)) //at least 1 bonding device exist
    {
		if ((adr[0] == 0)||(adr[0]==U32_MAX)) 
		{ //check whether this mast_id has been bonded

			my_printf_aaa("channel %d not bonded\n", flash_dev_info.mast_id);//not bonded

			set_pair_flag();
			bls_ll_setAdvDuration(0, 0);
	        bls_ll_setAdvParam(MY_ADV_INTERVAL_MIN, MY_ADV_INTERVAL_MAX,
	                           ADV_TYPE_CONNECTABLE_UNDIRECTED, USER_OWN_ADDRESS_TYPE,
	                           0,  NULL,
	                           MY_APP_ADV_CHANNEL,
	                           ADV_FP_NONE);
			
		} 
		else if(smp_param_inf[flash_dev_info.mast_id].peer_addr_type == 0) 
		{ //public addr
			//memcpy(bonded_peer_addr, (u8 *)&user_bond_inf[flash_dev_info.mast_id].con_bt_addr[0], 6);
			my_printf_aaa("channel %d bonded a public addr, direct\n", flash_dev_info.mast_id);
			ll_whiteList_reset(); 	  //clear whitelist
			ll_resolvingList_reset(); //clear resolving list
			if( IS_RESOLVABLE_PRIVATE_ADDR(smp_param_inf[flash_dev_info.mast_id].peer_addr_type, smp_param_inf[flash_dev_info.mast_id].peer_addr) )
			{
				ll_resolvingList_add(0, smp_param_inf[flash_dev_info.mast_id].peer_id_addr, smp_param_inf[flash_dev_info.mast_id].peer_irk, NULL);  //no local IRK
				ll_resolvingList_setAddrResolutionEnable(1);
				my_printf_aaa("random addr wL is resolvable priver\n");
        	}
			else
			{
				//if not resolvable random address, add peer address to whitelist
				ll_whiteList_add(smp_param_inf[flash_dev_info.mast_id].peer_addr_type, smp_param_inf[flash_dev_info.mast_id].peer_addr);
				my_printf_aaa("random addr wL is not resolvable priver\n");
			}
			
            bls_ll_setAdvParam(ADV_INTERVAL_3_75MS, ADV_INTERVAL_3_75MS,
                               ADV_TYPE_CONNECTABLE_DIRECTED_LOW_DUTY, USER_OWN_ADDRESS_TYPE,
                               BLE_ADDR_PUBLIC, smp_param_inf[flash_dev_info.mast_id].peer_addr,
                               BLT_ENABLE_ADV_ALL,
                               ADV_FP_ALLOW_SCAN_WL_ALLOW_CONN_WL);
            bls_ll_setAdvDuration(2000000, DIRECT_ADV_TO_UNDIRECT_ENABLE);

		} 
		else if (smp_param_inf[flash_dev_info.mast_id].peer_addr_type == 1) 
		{//random addr
			my_printf_aaa("channel %d bonded a random addr, undirect\n", flash_dev_info.mast_id);
			ll_whiteList_reset(); 	  //clear whitelist
			ll_resolvingList_reset(); //clear resolving list
			if( IS_RESOLVABLE_PRIVATE_ADDR(smp_param_inf[flash_dev_info.mast_id].peer_addr_type, smp_param_inf[flash_dev_info.mast_id].peer_addr) )
			{
				ll_resolvingList_add(0, smp_param_inf[flash_dev_info.mast_id].peer_id_addr, smp_param_inf[flash_dev_info.mast_id].peer_irk, NULL);  //no local IRK
				ll_resolvingList_setAddrResolutionEnable(1);
				my_printf_aaa("random addr wL is resolvable priver\n");
        	}
			else
			{
				//if not resolvable random address, add peer address to whitelist
				ll_whiteList_add(smp_param_inf[flash_dev_info.mast_id].peer_addr_type, smp_param_inf[flash_dev_info.mast_id].peer_addr);
				my_printf_aaa("random addr wL is not resolvable priver\n");
			}
				
            tbl_advData_aaa[2] = 0x04;
            bls_ll_setAdvDuration(0, 0);
			bls_ll_setAdvParam(MY_ADV_INTERVAL_MIN, MY_ADV_INTERVAL_MAX, \
							ADV_TYPE_CONNECTABLE_UNDIRECTED, USER_OWN_ADDRESS_TYPE, \
							0,  NULL, MY_APP_ADV_CHANNEL, ADV_FP_ALLOW_SCAN_WL_ALLOW_CONN_WL);

        }

    }
    else
    {
		my_printf_aaa("normal pairing adv channel %d\n", flash_dev_info.mast_id);
        bls_ll_setAdvDuration(0, 0);
        bls_ll_setAdvParam(MY_ADV_INTERVAL_MIN, MY_ADV_INTERVAL_MAX,
                           ADV_TYPE_CONNECTABLE_UNDIRECTED, USER_OWN_ADDRESS_TYPE,
                           0,  NULL,
                           MY_APP_ADV_CHANNEL,
                           ADV_FP_NONE);
    }
}


void ble_status_proc_aaa(u8 is_new_key_event)
{
    if (ble_status_aaa == T5S_CONNECTED_STATUS_AAA)
    {
#if (BLE_CONNECT_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE_AAA && (!BLE_SNIFF_DEBUG))
        if ((idle_count >= BLE_CONNECT_TIME_OUT))
        {

            bls_ll_terminateConnection(HCI_ERR_REMOTE_USER_TERM_CONN);
            ble_status_aaa = DEEP_TERMINATE_STATUS_AAA;

        }
#endif

    }
    else if (ble_status_aaa == POWER_ON_STATUS_AAA)
    {
        //bls_smp_enableParing (SMP_PARING_DISABLE_TRRIGER);

        bls_ll_setAdvEnable(0);
#if (BLE_SNIFF_DEBUG)
        bls_ll_setAdvDuration(0, 0);
        bls_ll_setAdvParam(MY_ADV_INTERVAL_MIN, MY_ADV_INTERVAL_MAX,
                           ADV_TYPE_CONNECTABLE_UNDIRECTED, USER_OWN_ADDRESS_TYPE,
                           0,  NULL,
                           MY_APP_ADV_CHANNEL,
                           ADV_FP_NONE);
#else
        Switch_Adv_Type = 0;
        set_adv_type();
#endif

        set_adv_scanRsp_data();
        bls_ll_setAdvEnable(1);  //adv enable
        // reset_idle_status();
        adv_begin_tick = clock_time() | 1;
        adv_count = 0;
        ble_status_aaa = LOW_ADV_STATUS_AAA;

    }
    else if (ble_status_aaa == LOW_ADV_STATUS_AAA)
    {
#if (BLE_ADV_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE_AAA&&(!BLE_SNIFF_DEBUG))
        adv_count_poll();

        if (pair_flag)
        {
            if (adv_count >= BLE_ADV_TIMER_OUT)
            {
                ble_status_aaa = DEEP_SLEEPE_STATUS_AAA;
            }
        }
        else if (adv_count >= BLE_ADV_TIMER_OUT)
        {
            ble_status_aaa = DEEP_SLEEPE_STATUS_AAA;
        }
#endif
#if BLT_APP_LED_ENABLE
        //led_ble_Adv_poll();
#endif
    }
    else if (ble_status_aaa == BEGIN_CONNECTED_STATUS_AAA)
    {
        if (conn_step == BEGIN_CONNECT_AAA)
        {
            //clear_fifo();
            if (clock_time_exceed(connect_begin_tick, 40000000))
            {
                ble_status_aaa = OK_CONNECTED_STATUS_AAA;
            }
            }
		else if(conn_step == SMP_FIRST_CONNECT_DONE_AAA)
		{
			if(pair_success)
			{
				ble_status_aaa = OK_CONNECTED_STATUS_AAA;
				save_smp_inf();
        }
		}
        else if (conn_step == SMP_RECONNECT_DONE_AAA)
        {
            ble_status_aaa = OK_CONNECTED_STATUS_AAA;
        }
#if BLT_APP_LED_ENABLE
        //led_ble_Adv_poll();
#endif
    }
    else if (ble_status_aaa == OK_CONNECTED_STATUS_AAA)
    {
    // bls_l2cap_requestConnParamUpdate(6, 9, 0x2c, 300);
        conn_step = CONNECTED_DONE_AAA;
        conn_params_tick = clock_time() | 1;
        ble_status_aaa = T5S_CONNECTED_STATUS_AAA;
#if BLT_APP_LED_ENABLE
        //led_ble_ConnectedStatus();
#endif
    }
    else if (ble_status_aaa == DEEP_SLEEPE_STATUS_AAA)
    {
        if ((ui_ota_is_working == 0) && (!blc_ll_isControllerEventPending()))
        {

            enter_deep_aaa();
        }

    }
}

void reset_idle_status()
{
    if (pair_flag)
    {
        return;
    }
    idle_count = 0;
    loop_cnt = 0;
    idle_tick = clock_time();
    //adv_begin_tick = idle_tick | 1;
    //adv_count = 0;
}

void idle_status_poll()
{
    u32 n;
    n = ((u32)(clock_time() - idle_tick)) / CLOCK_16M_SYS_TIMER_CLK_1S;
    idle_tick += n * CLOCK_16M_SYS_TIMER_CLK_1S;
    idle_count += n;
}

void adv_count_poll()
{
    u8 n;
    n = ((u32)(clock_time() - adv_begin_tick)) / CLOCK_16M_SYS_TIMER_CLK_1S;
    adv_begin_tick += n * CLOCK_16M_SYS_TIMER_CLK_1S;
    adv_count += n;
}

void ui_loop()
{	//usb
#if(DEVICE_USB_MODE)
    if (IS_usb_MODE_AAA && BLE_usb_mode_flag == 0) {
    	usb_handle_irq();
    	if(usb_mouse_hid_report_aaa(1, &usb_ble_data, 1)) {
    		WaitMs(1);
    		if(usb_mouse_hid_report_aaa(1, &usb_ble_data, 1)){
    			BLE_usb_mode_flag = 1;
    	    	printf("usb_init yes\r\n");
    	    	user_reboot(MODE_CHANGE_REBOOT_ANA_AAA);
    	    }
    	}
    }
    else if(!IS_usb_MODE_AAA)
    	BLE_usb_mode_flag = 0;
#endif
    //if(exit_suspend_flag)
    {
        //exit_suspend_flag=0;  led_ble_ConnectedStatus
    		//��ȡ�������
    		get_ble_data_report_aaa();
    	//�����¼�����
        btn_event();
        loop_cnt++;
        if (has_new_key_event)
        {
            reset_idle_status();
            if(fast_mode)
               blc_gatt_pushHandleValueNotify (BLS_CONN_HANDLE,AUDIO_MIC_INPUT_DP_H, (u8*)&ms_data.btn, MOUSE_DATA_LEN_AAA);
        }
		idle_status_poll();
		ble_status_proc_aaa(has_new_key_event);

        if (connect_ok && (ble_status_aaa==T5S_CONNECTED_STATUS_AAA))
        {
        	ble_notify_data_proc_aaa();
        }
        else
        {
            ms_data.wheel = 0;
        }

    }
}
void ble_pm_aaa()
{
#if BLE_AUDIO_ENABLE
    if (ui_mic_enable)
    {
        bls_pm_setSuspendMask(SUSPEND_DISABLE);
        return;
    }
#endif

    if (!ui_ota_is_working && (loop_cnt > LONG_SUSPEND_TIMER_AAA))
    {

    	//printf("btn_value:%d,loop_cnt:%d\r\n",btn_value,loop_cnt);
    	bls_pm_setWakeupSource(PM_WAKEUP_PAD);
//    	bls_pm_setSuspendMask(SUSPEND_ADV | SUSPEND_CONN);
    }
    else
    {
#if(BLT_SOFTWARE_TIMER_ENABLE==0)
    if (soft_time_flag)
    {
        bls_pm_setSuspendMask(SUSPEND_DISABLE);
        return;
    }
#endif
    }
}

/////////////////////////////////////////////////////////////////////
// main loop flow
/////////////////////////////////////////////////////////////////////
void main_loop(void)
{
    ////////////////////////////////////// BLE entry /////////////////////////////////
    blt_sdk_main_loop();

    ////////////////////////////////////// UI entry /////////////////////////////////
#if (BLE_AUDIO_ENABLE)
    //blc_checkConnParamUpdate();
    proc_audio();
    user_requestMtuSizeExchange();

#endif

    u16 time_interval = 4500;
#if(BLT_SOFTWARE_TIMER_ENABLE)
    blt_soft_timer_process(MAINLOOP_ENTRY);

    check_softe_time();
#else
    u16 interval = bls_ll_getConnectionInterval();
    if ((interval > DEFAULT_INTERVAL) && (conn_params_cout < PARAMS_GROUP_LEN))
    {
        soft_time_flag = 1;
        time_interval = 8000;
    }
    else
    {
        soft_time_flag = 1;//0;
        time_interval = 7800;//4500;
    }
#endif

    if(ui_mic_enable)
    	time_interval = 12000;

    if (clock_time_exceed(start_tick, time_interval))
    {
        start_tick = clock_time();
        ui_loop();
    }

#if BLT_APP_LED_ENABLE
        if (connect_ok == 0)
        {
        	led_ble_Adv_poll();
        	//led_bat_lvd();
        	//led_2p4_Adv_poll();
        }
        else
        {
        	led_ConnectedStatus();
        }
#endif

   // idle_status_poll();
   // ble_status_proc_aaa(has_new_key_event);

    has_new_key_event = 0;
#if BLE_APP_PM_ENABLE

    ble_pm_aaa();
#else
    bls_pm_setSuspendMask(SUSPEND_DISABLE);
#endif


    ////////////////////////////////////// PM Process /////////////////////////////////
    //blt_pm_proc();
}

void save_user_data()
{
	user_data.idx += 8;
	flash_write_page(USER_DATA_ADDR + user_data.idx, 8, (u8 *)&user_data.url_on_off);
}


