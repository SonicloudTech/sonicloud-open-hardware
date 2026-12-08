/********************************************************************************************************
 * @file     AAA_project_config.h
 *
 * @brief    This is the header file for KMD SDK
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

#pragma once
/* Enable C linkage for C++ Compilers: */
#if defined(__cplusplus)
extern "C" {
#endif
#include "drivers/8258/driver_8258.h"

#include "application/usbstd/usbdesc.h"

#include "application/usbstd/usb.h"
#include "application/app/usbaud_i.h"
#include "application/usbstd/AudioClassCommon.h"
#include "application/usbstd/CDCClassCommon.h"
#include "application/usbstd/HIDClassCommon.h"
#include "application/usbstd/PrinterClassCommon.h"
#include "application/usbstd/USBController.h"

#include "common/string.h"

#include "AAA_24G_rf_frame.h"
#include "AAA_usb_default.h"
#include "AAA_app_config.h"

#include "AAA_project_config.h"
#include "common/types.h"


/**************************************/
#if _CHIP_IS_OTP_  // ECLIPS SET
	#define HW_IS_FLASH     			0 //OTP
	#define ID_SAVE_STORAGE_ADDR  		0x3E00 //address storage paired device_id
	#define CFG_MAC_ADDR				0x3F00 //address storage MAC(need burn)
	#define	PARING_MAX_NUM				(256/ID_LEN) //the max num of paired device_id
	#define EMI_TEST_FUN_ENABLE_AAA		0 //Disable
	#define USB_OTA_ENABLE_AAA			0 //Disable
	#define D24G_OTA_ENABLE_AAA			0 //2.4G-OTA Enable
#else
    #define HW_IS_FLASH     			1 //Flash
	#define ID_SAVE_STORAGE_ADDR  		0x1A000 //address storage paired device_id
	#define CFG_MAC_ADDR				0x1F000 //address storage MAC(need burn)
	#define	PARING_MAX_NUM				(4096/ID_LEN) //the max num of paired device_id

    #define USB_OTA_ENABLE_AAA			(USB_OTA_AND_APP_ENABLE) //Enable

#endif

#define CHECK_DEVICE_ID_ENABLE			1 //Check whether the ID of the packet is the same as that bound locally
#define KM_DATA_HANDLE_CALL_BACK_ENABLE	0 //0:Processing in interrupt, 1:Processing in main loop
#define GOLD_TEST_DONGLE				0 //0:normal_dongle, 1:gold_dongle(can connect keyboard/mouse without pair)


#define DATA_3_CHOOSE_1_ENABLE			0 //1:Enable select a valid data from three data, advised to disable this function


#if (AES_METHOD == 1 && DATA_3_CHOOSE_1_ENABLE == 1)
    #error Not support AES and DATA_3_CHOOSE_1 work at the same time
#endif



/**************************************/
#define abs(a)   	(((a)>0)?((a)):(-(a))) //Calculated absolute value
#define abs_aaa(a)	(((a)>0)?((a)):(-(a))) //Calculated absolute value

#define U32_MAX	((u32)0xffffffff)
#define U16_MAX	((u16)0xffff)
#define U8_MAX	((u8)0xff)
#define U31_MAX ((u32)0x7fffffff)
#define U15_MAX ((u16)0x7fff)
#define U7_MAX	((u8)0x7f)


//#define   SAVE_MULIT_MOUSE_KB_ID_COUNT	1  //max 8

#define  PAIR_CHECK_RSSI_ENABLE_AAA			1 //RSSI filter switch in pairing mode
#define  GLOD_DONGLE_RSSI_ENABLE_AAA		1 //RSSI filter switch in gold_dongle mode
#define  GET_RX_RSSI(P)  (P[P[0]+2])
/***************rf ll************/
#define	 CHANNEL_HOPPING_ALWAYS				1

#define	 PKT_BUFF_SIZE		80

#define	 FH_CHANNEL_PKT_RCVD_MAX			8
#define	 LL_CHANNEL_SYNC_TH					2
#define	 LL_CHANNEL_SEARCH_TH				60
#define	 LL_CHANNEL_SEARCH_FLAG				BIT(16)

#define	 LL_NEXT_CHANNEL(c)					((c + 6) & 14)

#define  FRQ_HOPPING_MODE_SWITCH_ENABLE 	1
#define  FRQ_HOPPING_MODE_NORMAL   			0  //normal hopping
#define  FRQ_HOPPING_MODE_SLOW     			1  //slow hopping for kb only

#define  PKT_RCVD_FLG_MOUSE_LOCAL     	0x01
#define  PKT_RCVD_FLG_MOUSE_GLOBAL    	0x10
#define  PKT_RCVD_FLG_MOUSE				(PKT_RCVD_FLG_MOUSE_LOCAL | PKT_RCVD_FLG_MOUSE_GLOBAL)
#define  PKT_RCVD_FLG_KB_LOCAL       	0x02
#define  PKT_RCVD_FLG_KB_GLOBAL      	0x20
#define  PKT_RCVD_FLG_KB                (PKT_RCVD_FLG_KB_LOCAL | PKT_RCVD_FLG_KB_GLOBAL)
#define  PKT_RCVD_FLG_MOUSE_KB_LOCAL	(PKT_RCVD_FLG_MOUSE_LOCAL | PKT_RCVD_FLG_KB_LOCAL)

#define  MOUSE_PKT_NEVER_COME	(!(frq_hopping_data.device_pktRcv_flg & PKT_RCVD_FLG_MOUSE_GLOBAL))
#define  MOUSE_PKT_COME			(frq_hopping_data.device_pktRcv_flg & PKT_RCVD_FLG_MOUSE_LOCAL)
#define  KB_PKT_COME			(frq_hopping_data.device_pktRcv_flg & PKT_RCVD_FLG_KB_LOCAL)
#define  MOUSE_PKT_5S_NO_COME	(clock_time_exceed(frq_hopping_data.mouse_pktRcv_sysTick, 5000000))



typedef enum
{
	SUCCESS_OTA = 0,
	BIN_CRC_ERROR_OTA = 1,
	DATA_CRC_ERROR_OTA = 2,
	FW_SIZE_ERROR_OTA = 3,
	LOST_DATA_OTA = 4,
}OTA_ERROR;

#define USB_OTA_LENGTH		64


typedef struct{
	u8	report_id;
	u8 	opcode;
	u16	length;					
	u8	dat[60];
}usb_data_t;


typedef struct{
	u8 frq_hp_mode;
	u8 frq_hp_chn_pkt_rcvd_max;
	u8 frq_hp_hit_diff_num;
	u8 device_pktRcv_flg;

	u32 fre_hp_always_time_us;
	u32 mouse_pktRcv_sysTick;
}frqHopping_data_t;
extern frqHopping_data_t  frq_hopping_data;
/***********************************/
#define CONFIG_GOLDEN_DONGLE_TEST	0	//1 is used for golden dongle

#define UI_AUDIO_ENABLE  USB_MIC_ENABLE//1// (0&&USB_MIC_ENABLE)

typedef enum
{
   MANUAL_PARING_TYPE=0Xfb,
   AUTO_LIMIT_TIME_PARING_TYPE=0xa7,
   GOLDEN_DONGLE_PARING_TYPE=0x6f,
}PAIRING_TYPE_AAA;



typedef enum
{
   NORMAL_KB_DATA_TYPE = 1,
   MOUSE_DATA_TYPE = 2,
   CONSUME_DATA_TYPE = 3,
   SYSTEM_DATA_TYPE = 4,
   MIC_DATA_TYPE =5,
   PC_DATA_TYPE =6,
}USB_DATA_TYPE_ENUM;

typedef enum
{
	SUPPORT_KEYBOARD_DEVICE=0,
}SUPPORT_DEVIE_TYPE;

#define USB_FIFO_NUM1      16
#define USB_FIFO_MAX_LEN  64
#if(0)
typedef struct
{
	u8 fifo[USB_FIFO_NUM1][USB_FIFO_MAX_LEN];// usb fifo
	u8 wptr;//wrp
	u8 rptr;//rp
}USB_FIFO_DATA_S;
extern USB_FIFO_DATA_S  usb_fifo_aaa;
#else


//extern my_fifo_t  usb_fifo_aaa;
#endif


#define USB_RX_FIFO_NUM   12
#define USB_RX_FIFO_MAX_LEN  24//16
typedef struct
{
	u8 fifo[USB_RX_FIFO_NUM][USB_RX_FIFO_MAX_LEN];// usb fifo
	u8 wptr;//wrp
	u8 rptr;//rp
}USB_RX_FIFO_DATA_S;
extern USB_RX_FIFO_DATA_S  usb_rx_fifo_aaa;


typedef struct
{
	u8 type;//type
	u8 buf[USB_FIFO_MAX_LEN-1];//buff
	
}USB_DATA_S;



#define MAX_STRING_LEN  22
typedef struct
{
	u8 Size;
	u8 Type;
	wchar_t str[MAX_STRING_LEN];
}KM_USB_Descriptor_String_t;

typedef struct{
	u8 sensor_inf; //bit0~4=sensor_type|bit5~it7=sensor_dpi
	u8 report_rate;
	u8 bat;
}t_mouse_inf;

extern t_mouse_inf mouse_inf;
extern t_mouse_inf last_mouse_inf;

extern u8 deep_flag;

extern u32 tick_pc_breath;
extern u32 rx_tick;

extern u8 usb_mouse_report_proto;
extern u8 host_keyboard_status;
extern u8 allow_send_to_usb_flag;

extern u8 need_wake_up_host_flag;
extern u8 emi_flg;

extern u32 tick_resume_host;
extern u32 resume_host_tick;
extern u32 ota_program_offset;


/**
 * @brief       This function run app
 * @return      
 * @note        
 */
extern u8 run_app_code();
void rf_channel_poll();

extern void irq_host_timer1();

/**
 * @brief       This function handle rf_rx irq
 * @return      
 * @note        
 */
extern void rf_rx_irq_handle();

/**
 * @brief       This function handle rf tx handle
 * @return      
 * @note        
 */
extern void rf_tx_irq_handle();

/**
 * @brief       This function custom init
 * @return      
 * @note        
 */
extern void custom_init();
int usb_keyboard_hid_report_aaa(unsigned char *data);
int usb_mouse_hid_report_aaa(u8 report_id, unsigned char * p, u8 len);
int usb_app_hid_report(u8 report_id,u8 *data, u16 length);
void usb_power_down_handle();
void usb_check_allow_send_to_usb();
void usb_resume_host(void);

void user_resume_host();
void usb_host_cmd_proc(void);
void generateRandomNum(int len, unsigned char *data);
extern void app_data_set_report_handle(u8 data_request,u8 report_id,u16 length);

void my_rf_data_send(u8* buf);
void user_rf_ack_send(int rf_length);

u8 push_rx_usb_fifo_aaa(u8 *buf,u8 len);


extern _attribute_ram_code_ void pull_mouse_data();

extern _attribute_ram_code_ void  usb_endpoints_irq_handler (void);

/**
 * @brief       This function update kb data to usb
 * @param[in]   buf	- 
 * @return      
 * @note        
 */
u8 kb_data_handle(u8 *buf);


/**
 * @brief       This function update mouse data to usb
 * @return      
 * @note        
 */
void usb_set_hid_report_handle(u8 data_request,u16 ctr_value,u16 length);
u8  special_btn_process(u8 btn);
/* Disable C linkage for C++ Compilers: */
#if defined(__cplusplus)
}
#endif
