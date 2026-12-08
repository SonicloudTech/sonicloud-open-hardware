/********************************************************************************************************
 * @file     AAA_usb_default.h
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

#ifndef _AAA_USB_DEFAULT_H_
#define _AAA_USB_DEFAULT_H_
#include "vendor/8258_dual_mouse/AAA_app_config_Telink_QFN32.h"

#if(DEVICE_USB_MODE)

//////////// product  Information  //////////////////////////////
typedef enum
{ 	
	IDLE = 0,
	USB_DEVICE_CONNECT_PC,
	USB_DEVICE_CHECK_PC_SLEEP,
	USB_DEVICE_DISCONECT_PC,//may be pc power off
	USB_DEVICE_UNPLUG,
}USB_DEVICE_STATUS;


#define	FLOW_NO_OS					1

#define APPLICATION_DONGLE			1



//////////////////// Audio /////////////////////////////////////
#define MIC_RESOLUTION_BIT		16
#define MIC_SAMPLE_RATE			16000//set sample for mic and spk

#define	MIC_ENOCDER_ENABLE		0

#define SPK_RESOLUTION_BIT		16


#if(USB_MIC_ENABLE||USB_SPEAKER_ENABLE)
	#define USB_MODE_AUDIO_EN				1
#endif


#define ID_VENDOR				0XABC9//0x248a		// for report

#if(USB_CDC_ENABLE)
#define ID_PRODUCT			    0x8002
#else
#define ID_PRODUCT			    0XCA89//0xca10
#endif

#define  ID_VERDION             0x0100

#ifndef STRING_VENDOR
#define STRING_VENDOR			L"Telink"
#endif

#ifndef STRING_PRODUCT
#define STRING_PRODUCT			L"usb_Mouse"//L"Telink No Product"
#endif

#ifndef STRING_SERIAL
#define STRING_SERIAL			L"USB demo"
#endif


///////////////////  USB   /////////////////////////////////
#ifndef IRQ_USB_PWDN_ENABLE
#define	IRQ_USB_PWDN_ENABLE  		1  //
#endif

#ifndef USB_PRINTER_ENABLE
#define	USB_PRINTER_ENABLE 			0  //
#endif
#ifndef USB_SPEAKER_ENABLE
#define	USB_SPEAKER_ENABLE 			0  //
#endif

#endif

#ifndef USB_SOMATIC_ENABLE
#define	USB_SOMATIC_ENABLE 			0  //
#endif
#ifndef USB_CUSTOM_HID_REPORT
#define	USB_CUSTOM_HID_REPORT 		0  //
#endif
#ifndef USB_AUDIO_441K_ENABLE
#define USB_AUDIO_441K_ENABLE  		0  //
#endif
#ifndef USB_MASS_STORAGE_ENABLE
#define USB_MASS_STORAGE_ENABLE 	0  //
#endif

#ifndef MIC_CHANNLE_COUNT
#define MIC_CHANNLE_COUNT  			1  //
#endif

#ifndef USB_DESCRIPTER_CONFIGURATION_FOR_KM_DONGLE
#define USB_DESCRIPTER_CONFIGURATION_FOR_KM_DONGLE		0  //
#endif

#ifndef USB_ID_AND_STRING_CUSTOM
#define USB_ID_AND_STRING_CUSTOM  						0  //
#endif

#define KEYBOARD_RESENT_MAX_CNT			3
#define KEYBOARD_REPEAT_CHECK_TIME		300000	// in us
#define KEYBOARD_REPEAT_INTERVAL		100000	// in us
#define KEYBOARD_SCAN_INTERVAL			16000	// in us
#define MOUSE_SCAN_INTERVAL				8000	// in us
#define SOMATIC_SCAN_INTERVAL     		8000

#define USB_SOMATIC_POLL_INTERVAL     	8		// in ms

#define USB_KEYBOARD_RELEASE_TIMEOUT    (450000) // in us
#define USB_MOUSE_RELEASE_TIMEOUT       (200000) // in us
#define USB_SOMATIC_RELEASE_TIMEOUT     (200000) // in us

extern u8 bin_crc[];

#define  SPP_REORT_ID 7
#define  OTA_REPORT_ID 5
#define  USB_OTA_REPORT_ID 			06
#define  D24G_OTA_REPORT_ID 		08
#define  CUSTOM_INPUT_REPORT_ID     08

#define  SPP_REORT_LEN 22

#endif


