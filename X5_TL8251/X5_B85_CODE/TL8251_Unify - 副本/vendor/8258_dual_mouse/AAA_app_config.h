/********************************************************************************************************
 * @file     AAA_app_config.h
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

#pragma once
/* Enable C linkage for C++ Compilers: */
#if defined(__cplusplus)
extern "C" {
#endif
//---------------------clock References-------------------------------------------------

#define CLOCK_SYS_CLOCK_HZ  	48000000
enum
{
    CLOCK_SYS_CLOCK_1S = CLOCK_SYS_CLOCK_HZ,
    CLOCK_SYS_CLOCK_1MS = (CLOCK_SYS_CLOCK_1S / 1000),
    CLOCK_SYS_CLOCK_1US = (CLOCK_SYS_CLOCK_1S / 1000000),
};

//---------------------------watchdog References-------------------------------------

#define MODULE_WATCHDOG_ENABLE		0
#define WATCHDOG_INIT_TIMEOUT		500  //ms

//-----------------------------cfg address in flash--------------------------------
#if(1)
#define		USER_DATA_ADDR				0x75000
#define		CFG_ADR_MAC						0x76000//4 BYTES
#define 	CFG_ADDR_ACCESS_CODE0			0x76006//2 BYTES

#define		CUST_CAP_INFO_ADDR				0x77000
#define		CUST_TP_INFO_ADDR				0x77040
#define		CUST_32KPAD_CAP_INFO_ADDR		0x77080
#define		CUST_CAP_INFO_ADDR_2M			0x77020		//2M MODE
#define 	CUST_TP_INFO_ADDR_2M			0x77060

#define 	MOUSE_DPI_ADDR  			0x78000
#define 	CFG_DEVICE_MODE_ADDR   		0x79000
#define 	CFG_MAST_ADDR   		    0x7A000

#define		MY_SN_ADDR					0x7b000
#define 	CFG_DEVICE2_MODE_ADDR   	0x7c000
#define 	CFG_MAST2_ADDR   		    0x7d000
#define 	MODE_ADDR   		        0x7e000
#else

#define		USER_DATA_ADDR				0xF5000
#define		CFG_ADR_MAC						0xF6000//4 BYTES
#define 	CFG_ADDR_ACCESS_CODE0			0xF6006//2 BYTES

#define		CUST_CAP_INFO_ADDR				0xF7000
#define		CUST_TP_INFO_ADDR				0xF7040
#define		CUST_32KPAD_CAP_INFO_ADDR		0xF7080
#define		CUST_CAP_INFO_ADDR_2M			0xF7020		//2M MODE
#define 	CUST_TP_INFO_ADDR_2M			0xF7060


#define 	MOUSE_DPI_ADDR  			0xF8000
#define 	CFG_DEVICE_MODE_ADDR   		0xF9000
#define 	CFG_MAST_ADDR   		    0xFA000

#define		MY_SN_ADDR					0xFb000
#define 	CFG_DEVICE2_MODE_ADDR   	0xFc000
#define 	CFG_MAST2_ADDR   		    0xFd000
#define 	MODE_ADDR   		        0xFe000
#endif

//-----------------------------DEEP SAVE FLG -----------------------------
#define USED_DEEP_ANA_REG1                   DEEP_ANA_REG1 //u8,can save 8 bit info when deep
#define	PAIR_ANA_FLG					    0X01// BIT 0
#define CLEAR_PAIR_ANA_FLAG                 0XFE

#define FUN_MODE_ANA_FLG	                0X06 //BIT 1,BIT2
#define CLEAR_FUN_MODE_ANA_FLAG             0xF9

//---------------------------security References----------------------------------------

#define BLE_REMOTE_SECURITY_ENABLE      	1
#define RF_TX_FIFO_ALLOW_NUM     12//14-5 audio -1 mouse =8
//-------------------------------24g-----------------------

enum
{
	RF_1M_BLE_MODE = 0,
    RF_1M_BLE2_MODE = 1,
    RF_2M_2P4G_MODE = 2,
    USB_MODE = 3,
    Recharge_MODE = 4,
};

//---------------------project---------------------------

#define Telink_QFN32_PRJ            0

#define PRJ_NAME   Telink_QFN32_PRJ


//----------------------for debug--------------

#define UART_PRINT_DEBUG_ENABLE 	1//not support

#if UART_PRINT_DEBUG_ENABLE
#define PRINT_BAUD_RATE     115200
#define DEBUG_INFO_TX_PIN   GPIO_PA7 //GPIO_SWS PD1  PA6
#define PA7_INPUT_ENABLE    0
#define PA7_OUTPUT_ENABLE   1
#define PA7_FUNC    AS_GPIO

#define my_printf_aaa	 		u_printf
#else
static inline void no_printf(const char *format, ...){    return;}

#define my_printf_aaa     no_printf 


#endif
//-----------------------device information-----------------------
#if (PRJ_NAME==Telink_QFN32_PRJ)
//#include "AAA_app_config_Telink_QFN32.h"
#include "vendor/8258_dual_mouse/AAA_app_config_Telink_QFN32.h"
#endif


//--------------Debug gpio-------------------

	#define PIN_DEBUG_RF_TX_LEVEL(x)
	#define PIN_DEBUG_RF_RX_LEVEL(x)
	#define PIN_DEBUG_RF_RX_CRC_OK_LEVEL(x)
	#define PIN_DEBUG_RF_RX_DATA_OK_LEVEL(x)
	#define PIN_DEBUG_RF_RX_TIMEOUT_LEVEL(x)
	#define PIN_DEBUG_RF_CHN_NEXT_TOGGLE

	#define PIN_DEBUG_UI_TIME_LEVEL(x)

//-------------------------------------
///////////////////////////////////// ATT  HANDLER define ///////////////////////////////////////
#define HID_KEYBOARD_ATT_ENABLE   1
#define HID_MOUSE_ATT_ENABLE	  1



#define REPORT_ID_KEYBOARD_INPUT_AAA        1   //!< Keyboard input report ID
#define REPORT_ID_CONSUME_CONTROL_INPUT_AAA	2   //!< Consumer Control input report ID
#define REPORT_ID_MOUSE_INPUT_AAA           3   //!< Mouse input report ID
#define REPORT_ID_GAMEPAD_INPUT_AAA			4   //!< Gamepad  input report ID
#define REPORT_ID_LED_OUT_AAA               0   //!< LED output report ID
#define REPORT_ID_FEATURE_AAA               0   //!< Feature report ID
#define REPORT_ID_USER_FEATURE_AAA			5
#define REPORT_ID_SYSTEM_INPUT_AAA			6   //!< Gamepad  input report ID
#define REPORT_ID_SPP_INPUT_AAA				7   //!< Gamepad  input report ID

typedef enum

{
    ATT_H_START = 0,

    /*********Gap*************************************************************************************/
    GenericAccess_PS_H, 					//UUID: 2800, 	VALUE: uuid 1800
    GenericAccess_DeviceName_CD_H,			//UUID: 2803, 	VALUE:  			Prop: Read | Notify
    GenericAccess_DeviceName_DP_H,			//UUID: 2A00,   VALUE: device name
    GenericAccess_Appearance_CD_H,			//UUID: 2803, 	VALUE:  			Prop: Read
    GenericAccess_Appearance_DP_H,			//UUID: 2A01,	VALUE: appearance
    CONN_PARAM_CD_H,						//UUID: 2803, 	VALUE:  			Prop: Read
    CONN_PARAM_DP_H,						//UUID: 2A04,   VALUE: connParameter

    /*****gatt *****************************************************************************************/
    GenericAttribute_PS_H,					//UUID: 2800,	VALUE: uuid 1801
    //GenericAttribute_ServiceChanged_CD_H,	//UUID: 2803,	VALUE:				Prop: Indicate
    //GenericAttribute_ServiceChanged_DP_H,	//UUID: 2A05,	VALUE: service change
    //GenericAttribute_ServiceChanged_CCB_H,	//UUID: 2902,	VALUE: serviceChangeCCC



    /****device information******************************************************************************************/
    DeviceInformation_PS_H,					//UUID: 2800, 	VALUE: uuid 180A
    DeviceInformation_pnpID_CD_H,			//UUID: 2803, 	VALUE:  			Prop: Read
    DeviceInformation_pnpID_DP_H,			//UUID: 2A50,	VALUE: PnPtrs


    /*********battery service *************************************************************************************/
    BATT_PS_H,								//UUID: 2800,	VALUE: uuid 180f
    BATT_LEVEL_INPUT_CD_H,					//UUID: 2803,	VALUE:				Prop: Read | Notify
    BATT_LEVEL_INPUT_DP_H,					//UUID: 2A19	VALUE: batVal
    BATT_LEVEL_INPUT_CCB_H, 				//UUID: 2902,	VALUE: batValCCC
    /************Ota**********************************************************************************/
#if	OTA_ENABLE_AAA

    OTA_PS_H,								//UUID: 2800,	VALUE: telink ota service uuid
    OTA_CMD_OUT_CD_H,						//UUID: 2803,	VALUE:				Prop: read | write_without_rsp
    OTA_CMD_OUT_DP_H,						//UUID: telink ota uuid,  VALUE: otaData
    OTA_CMD_INF_CD_H,						//UUID: 2901,	VALUE: otaName
    OTA_CMD_INF_DP_H,

	OTA_IC_INF_CD_H,						//UUID: 2901,	VALUE: otaName
    OTA_IC_INF_DP_H,
    OTA_IC_INF_CCC_H,
#endif

    /**************Audio********************************************************************************/
#if (BLE_AUDIO_ENABLE)

    AUDIO_PS_H, 							//UUID: 2800,	VALUE: telink audio service uuid

    //mic
    AUDIO_MIC_INPUT_CD_H,					//UUID: 2803,	VALUE:				Prop: Read | Notify
    AUDIO_MIC_INPUT_DP_H,					//UUID: telink mic uuid,  VALUE: micData
    AUDIO_MIC_INPUT_CCB_H,					//UUID: 2A19	VALUE: micDataCCC
    //AUDIO_MIC_INPUT_DESC_H,					//UUID: 2901,	VALUE: micName

    //speaker
    AUDIO_SPEAKER_OUT_CD_H, 				//UUID: 2803,	VALUE:				Prop: write_without_rsp
    AUDIO_SPEAKER_OUT_DP_H, 				//UUID: telink speaker uuid,  VALUE: speakerData
    //AUDIO_SPEAKEROUT_DESC_H,				//UUID: 2901,	VALUE: speakerName
#endif


    /**********HID************************************************************************************/
    HID_PS_H, 								//UUID: 2800, 	VALUE: uuid 1812


    //HID_INCLUDE_H,							//UUID: 2802,	VALUE: include

    //protocol
    HID_PROTOCOL_MODE_CD_H,					//UUID: 2803, 	VALUE:  			Prop: read | write_without_rsp
    HID_PROTOCOL_MODE_DP_H,					//UUID: 2A4E,	VALUE: protocolMode

#if HID_KEYBOARD_ATT_ENABLE
    HID_BOOT_KB_REPORT_INPUT_CD_H,			//UUID: 2803, 	VALUE:  			Prop: Read | Notify
    HID_BOOT_KB_REPORT_INPUT_DP_H,			//UUID: 2A22, 	VALUE: bootKeyInReport
    HID_BOOT_KB_REPORT_INPUT_CCB_H,			//UUID: 2902, 	VALUE: bootKeyInReportCCC


    HID_BOOT_KB_REPORT_OUTPUT_CD_H,			//UUID: 2803, 	VALUE:  			Prop: Read | write| write_without_rsp
    HID_BOOT_KB_REPORT_OUTPUT_DP_H,		//UUID: 2A32, 	VALUE: bootKeyOutReport


    HID_CONSUME_REPORT_INPUT_CD_H,			//UUID: 2803, 	VALUE:  			Prop: Read | Notify
    HID_CONSUME_REPORT_INPUT_DP_H,			//UUID: 2A4D, 	VALUE: reportConsumerIn
    HID_CONSUME_REPORT_INPUT_CCB_H,			//UUID: 2902, 	VALUE: reportConsumerInCCC
    HID_CONSUME_REPORT_INPUT_REF_H, 		//UUID: 2908    VALUE: REPORT_ID_CONSUMER, TYPE_INPUT


    HID_NORMAL_KB_REPORT_INPUT_CD_H,		//UUID: 2803, 	VALUE:  			Prop: Read | Notify
    HID_NORMAL_KB_REPORT_INPUT_DP_H,		//UUID: 2A4D, 	VALUE: reportKeyIn
    HID_NORMAL_KB_REPORT_INPUT_CCB_H,		//UUID: 2902, 	VALUE: reportKeyInInCCC
    HID_NORMAL_KB_REPORT_INPUT_REF_H, 		//UUID: 2908    VALUE: REPORT_ID_KEYBOARD, TYPE_INPUT

    HID_NORMAL_KB_REPORT_OUTPUT_CD_H,		//UUID: 2803, 	VALUE:  			Prop: Read | write| write_without_rsp
    HID_NORMAL_KB_REPORT_OUTPUT_DP_H,  		//UUID: 2A4D, 	VALUE: reportKeyOut
    HID_NORMAL_KB_REPORT_OUTPUT_REF_H, 		//UUID: 2908    VALUE: REPORT_ID_KEYBOARD, TYPE_OUTPUT
#endif

#if HID_MOUSE_ATT_ENABLE
    HID_BOOT_MOUSE_REPORT_INPUT_CD_H,			//UUID: 2803,	VALUE:				Prop: Read | Notify
    HID_BOOT_MOUSE_REPORT_INPUT_DP_H,			//UUID: 2A22,	VALUE: bootKeyInReport
    HID_BOOT_MOUSE_REPORT_INPUT_CCB_H, 		//UUID: 2902,	VALUE: bootKeyInReportCCC


    HID_MOUSE_REPORT_INPUT_CD_H,			//UUID: 2803, 	VALUE:  			Prop: Read | Notify
    HID_MOUSE_REPORT_INPUT_DP_H,			//UUID: 2A4D, 	VALUE: reportConsumerIn
    HID_MOUSE_REPORT_INPUT_CCB_H,			//UUID: 2902, 	VALUE: reportConsumerInCCC
    HID_MOUSE_REPORT_INPUT_REF_H, 		//UUID: 2908    VALUE: REPORT_ID_CONSUMER, TYPE_INPUT
#endif

    HID_USER_REPORT_INPUT_CD_H,			//UUID: 2803, 	VALUE:  			Prop: Read | Notify
    HID_USER_REPORT_INPUT_DP_H,			//UUID: 2A4D, 	VALUE: reportConsumerIn
    HID_USER_REPORT_INPUT_CCB_H,			//UUID: 2902, 	VALUE: reportConsumerInCCC
    HID_USER_REPORT_INPUT_REF_H, 		//UUID: 2908    VALUE: REPORT_ID_CONSUMER, TYPE_INPUT

    HID_REPORT_MAP_CD_H,					//UUID: 2803, 	VALUE:  			Prop: Read
    HID_REPORT_MAP_DP_H,					//UUID: 2A4B, 	VALUE: reportKeyIn
    //HID_REPORT_MAP_EXT_REF_H,				//UUID: 2907 	VALUE: extService


    HID_INFORMATION_CD_H,					//UUID: 2803, 	VALUE:  			Prop: read
    HID_INFORMATION_DP_H,					//UUID: 2A4A 	VALUE: hidInformation

    //control point
    HID_CONTROL_POINT_CD_H,					//UUID: 2803, 	VALUE:  			Prop: write_without_rsp
    HID_CONTROL_POINT_DP_H,					//UUID: 2A4C 	VALUE: controlPoint



    //**********end********************************************************/


    ATT_END_H,

} ATT_HANDLE;


#include "vendor/common/default_config.h"
void ui_enable_mic (int en);
void device_key_send(int key_value);
void url_send_timer_handle(void);
void user_url_send(void);
void cloud_sn_send(void);
void task_audio (void);
void proc_audio(void);
void cloud_key_send(unsigned char key_value,unsigned char value);

/* Disable C linkage for C++ Compilers: */
#if defined(__cplusplus)
}
#endif
