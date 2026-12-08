/********************************************************************************************************
 * @file     usbmouse_i.h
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

#include "usbmouse.h"
#include "../usbstd/usb.h"
/*
#include "../../usbhw.h"
#include "../../usbhw_i.h"
*/
//#include "../../vendor/common/default_config.h"
/** HID class report descriptor. This is a special descriptor constructed with values from the
 *  USBIF HID class specification to describe the reports and capabilities of the HID device. This
 *  descriptor is parsed by the host and its contents used to determine what data (and in what encoding)
 *  the device will send, and what it may be sent back from the host. Refer to the HID specification for
 *  more details on HID report descriptors.
 */
/* debug note: */
/*
 0x85, 0x01, //Report ID (1) keyboard
 0x85, 0x02, //report ID 02 mouse
 娆犺 , 1,2娆犵‘
 */
 #if(0)
static const USB_Descriptor_HIDReport_Datatype_t mouse_report_desc[] = {
#if 0
	//姣忛攲濮嬬墶涓�绾镐负鐩墠缂�鍓嶇紑姣嶅紡涓�
	//D7~D4bTagD3~D2bTypeD1~D0bSize璺洿姣忕洰娉ㄦ眬

	//涓�鍏ㄩ儜bType涓�1鐩�夐�旈〉涓洪�欸eneric Desktop Page(0x01)
	//涓�绾歌崺bSize涓�1绾哥瓛娉ㄨ��
	//绾Size鍗哥█
	HID_RPT_USAGE_PAGE(8, 0x01), /* Generic Desktop */

	//涓�妞峛Type涓�2鐩搴旂湁閫�
    HID_RPT_USAGE(8, 0x02)		, /* Mouse */

	//涓�鐩産Type涓�0鐩笇0x01绀�
	//鐪変竴搴旂湁绋�鍓嶉�旈〉閫斾负
	//閫氱帿杈嶏拷
    HID_RPT_COLLECTION(8, 0x01)		, /* Application */

    HID_RPT_REPORT_ID(8, USB_HID_MOUSE)		, /*Report ID*/

    HID_RPT_USAGE_PAGE(8, 0x09)		, /* Button */

	//涓�妞嶇洰璇撮�斿皬鍊间负1瀹�
	// 1 is mouse left button,2 is mouse right button,3 is central buuton
    HID_RPT_USAGE_MINIMUM(8, 0x01)		,
	//涓�妞嶇洰璇撮�斿��
    HID_RPT_USAGE_MAXIMUM(8, 0x05),

	//涓�鍏ㄧ洰璇存皭鑾稿憭鍊兼瑺姘愬��
	//灏忎负0涓築it绀轰竴灏忎负0涓�1
    HID_RPT_LOGICAL_MINIMUM(8, 0x00)		,
	//涓�鍏ㄧ洰璇村憭鍊间负1
    HID_RPT_LOGICAL_MAXIMUM(8, 0x01),

	//涓�鍏ㄧ洰璇存瘡鏌愪负1bit
	HID_RPT_REPORT_SIZE(8, 0x01),
	//涓�鍏ㄧ洰璇磘otal button 涓�5
    HID_RPT_REPORT_COUNT(8, 0x05), /* debug note: 3->5*/

	//涓�鐩3涓�1bit缁�
	//鍓嶅叏鐩竟鈹亰锛�
	//涓篋ata,Var,AbsData绀轰簺鑿樺憳娑犵柡ar绀�
	//浜涘祵妯℃瘡绀轰竴鎬滱bs绀哄��
	//鎱曠壍涓�bit0绀�1娆犳嫝
	//璇檅it1绀�2澹规瑺鎷it2绀�
	//3灞戞瑺闅�
    HID_RPT_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_ABSOLUTE),
	//涓�鍏ㄧ洰璇存瘡鏌愪负
	HID_RPT_REPORT_SIZE(8, 0x03), /* debug note: 5->3*/
	//涓�鍏ㄧ洰璇翠负1
    HID_RPT_REPORT_COUNT(8, 0x01),

	//涓�鐩尗鍓嶅叏鐩煡涓�3bit
	//涓�1涓烘皭涓�鐩�0
	//鍙负鑸滀竴绾稿啟鍓�3bit涓�浜�
	//鐪╂病瀹為�旀懝
    HID_RPT_INPUT(8, HID_IOF_CONSTANT),

	//涓�妞嶇洰璇撮�斾负鎸囩埌锟�
    HID_RPT_USAGE(8, 0x01), /* Pointer */

	//涓�鐩笇0x00绀虹湁涓�
	//甯岄�斿墠鏈ㄦ鐩负鎸囩埌顖勶拷
    HID_RPT_COLLECTION(8, 0x00), /* Physical */

	//涓�鍏ㄧ洰閫夐�旈〉涓洪�欸eneric Desktop Page(0x01)
    HID_RPT_USAGE_PAGE(8, 0x01),  /* Generic Desktop */

	//涓�妞嶇洰璇撮�斾负X
    HID_RPT_USAGE(8, 0x30), /* Usage X */

	//涓�妞嶇洰璇撮�斾负Y
    HID_RPT_USAGE(8, 0x31), /* Usage Y */

	//涓哄叏鐩姘愬憭灏忓��
	//涓烘寚璐椂閫氬�肩ず妯�
	//鍊兼�濈壍鎸囪传鏃跺彧璐�
	//璐椂X鍊间负璐椂Y鍊间负
	//璇犻儜鐬庢椂鍊间负
    HID_RPT_LOGICAL_MINIMUM(8, 0x81), //     LOGICAL_MINIMUM (-127)
    HID_RPT_LOGICAL_MAXIMUM(8, 0x7f), //     LOGICAL_MAXIMUM (127)
	//涓�鍏ㄧ洰璇存煇鍙栦娇 16娑傚憳绀�
    HID_RPT_REPORT_SIZE(8, 0x08),
    HID_RPT_REPORT_COUNT(8, 0x02),
	//涓�鐩8bit鐜ā
	//涓篋ata,Var,RelData璇村己鍛樻āVar璇�
	//浜涘祵妯′竴8bit绀篨骞旑兊锟�8bit绀�
	//Y骞旓拷8bit绀哄抚Rel绀轰簺鍊煎��
    HID_RPT_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_RELATIVE),

    HID_RPT_USAGE(8, 0x38),  /* Usage Wheel */
    HID_RPT_LOGICAL_MINIMUM(8, 0x81),	 //LOGICAL_MINIMUM (-127)
    HID_RPT_LOGICAL_MAXIMUM(8, 0x7f),	 //LOGICAL_MAXIMUM (127)
    HID_RPT_REPORT_SIZE(8, 0x08),		 //REPORT_SIZE (8)
    HID_RPT_REPORT_COUNT(8, 0x01),		//REPORT_COUNT (1)
    HID_RPT_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_RELATIVE),

    HID_RPT_END_COLLECTION(0),
    HID_RPT_END_COLLECTION(0),
        
    HID_RPT_USAGE_PAGE(8, 0x0c),             //global, usage page (follow 1 bytes) consumer page
    HID_RPT_USAGE(8, 0x01),                  //local,  usage ID 01  Consumer Control
    HID_RPT_COLLECTION(8, 0x01),             //main, collection
    HID_RPT_REPORT_ID(8, USB_HID_KB_MEDIA),  //Report ID
    HID_RPT_REPORT_SIZE(8, 0x10),            //global, report size 16 bits
    HID_RPT_REPORT_COUNT(8, 0x02),           //global, report count 2
    HID_RPT_LOGICAL_MINIMUM(8, 0x01),        //global, min  0x01
    HID_RPT_LOGICAL_MAXIMUM(16, 0x02ff),     //global, max  0x028c
    HID_RPT_USAGE_MINIMUM(8, 0x01),          //local, min   0x01
    HID_RPT_USAGE_MAXIMUM(16, 0x02ff),       //local, max    0x28c
    HID_RPT_INPUT(8, HID_IOF_ABSOLUTE),      //main,  input data varible, absolute
    HID_RPT_END_COLLECTION(0),               //main, end collection

	HID_RPT_USAGE_PAGE(8, 0x01),             //gobal,  USAGE_PAGE 1 (Generic Desktop)
	HID_RPT_USAGE(8, 0x80),                  //local, usage ID 0x80 system control
	HID_RPT_COLLECTION(8, 0x01),             //main conllection
    HID_RPT_REPORT_ID(8, USB_HID_KB_SYS),    //Report ID
	HID_RPT_REPORT_SIZE(8, 0x01),            //global, report size 2
	HID_RPT_REPORT_COUNT(8, 0x03),           //report count  1
	HID_RPT_LOGICAL_MINIMUM(8, 0x00),        //global min 01
    HID_RPT_LOGICAL_MAXIMUM(8, 0x01),        //gobal, max 3
	HID_RPT_USAGE(8, 0x81),					//local usage ID 0x81 system power down
    HID_RPT_USAGE(8, 0x82),                  //local usage ID 0x82 system sleep
    HID_RPT_USAGE(8, 0x83),                  //local usage ID 0x83 system wakeup
    HID_RPT_INPUT(8, HID_IOF_ABSOLUTE|HID_IOF_NO_PREFERRED_STATE|HID_IOF_NULLSTATE),
    HID_RPT_REPORT_SIZE(8, 0x05),            //global report size 6
	HID_RPT_REPORT_COUNT(8, 0x01),			//report count	1
    HID_RPT_INPUT(8, HID_IOF_CONSTANT|HID_IOF_VARIABLE),
    HID_RPT_END_COLLECTION(0),               //end of collection

#else

	//涓�鍏ㄩ儜bType涓�1鐩�夐�旈〉涓洪�欸eneric Desktop Page(0x01)
	//涓�绾歌崺bSize涓�1绾哥瓛娉ㄨ��
	//绾Size鍗哥█
	    0x05, 0x01, // USAGE_PAGE (Generic Desktop)

	   //涓�妞峛Type涓�2鐩搴旂湁閫�
	    0x09, 0x02, // USAGE (Mouse)

	  //涓�鐩産Type涓�0鐩笇0x01绀�
	  //鐪変竴搴旂湁绋�鍓嶉�旈〉閫斾负
	  //閫氱帿杈嶏拷
0xa1, 0x01, // COLLECTION (Application)
       //鍏ㄧ洰 bType涓�1鐩甶d
	   0x85, USB_HID_MOUSE, ////global, report ID 0x01

	//涓�妞嶇洰璇撮�斾负鎸囩埌锟�
	   0x09, 0x01, //   USAGE (Pointer)

	//涓�鐩笇0x00绀虹湁涓�
	//甯岄�斿墠鏈ㄦ鐩负鎸囩埌顖勶拷
0xa1, 0x00, //   COLLECTION (Physical)


	 //涓�鍏ㄧ洰閫夐�旈〉涓築utton Page(0x09)
	 0x05, 0x09, //     USAGE_PAGE (Button)

	  //涓�妞嶇洰璇撮�斿皬鍊间负1瀹�
	  // 1 is mouse left button,2 is mouse right button,3 is central button
	   0x19, 0x01, //     USAGE_MINIMUM (Button 1)

	  //涓�妞嶇洰璇撮�斿�间负5
	    0x29, 0x05, //     USAGE_MAXIMUM (Button 5)

	//涓�鍏ㄧ洰璇存皭鑾稿憭鍊兼瑺姘愬��
	//灏忎负0涓築it绀轰竴灏忎负0涓�1
	0x15, 0x00, //     LOGICAL_MINIMUM (0)

	//涓�鍏ㄧ洰璇村憭鍊间负1
	0x25, 0x01, //     LOGICAL_MAXIMUM (1)

	//涓�鍏ㄧ洰璇磘otal button 涓�5
	0x95, 0x05, //     REPORT_COUNT (3)
	//涓�鍏ㄧ洰璇存瘡鏌愪负1bit
	0x75, 0x01, //     REPORT_SIZE (1)

	//涓�鐩5涓�1bit缁�
	//鍓嶅叏鐩竟鈹亰锛�
	//涓篋ata,Var,AbsData绀轰簺鑿樺憳娑犵柡ar绀�
	//浜涘祵妯℃瘡绀轰竴鎬滱bs绀哄��
	//鎱曠壍涓�bit0绀�1娆犳嫝
	//璇檅it1绀�2澹规瑺鎷it2绀�
	//3灞戞瑺闅�
0x81, 0x02, //     INPUT (Data,Var,Abs)









	//涓�鍏ㄧ洰璇翠负1
	0x95, 0x01, //     REPORT_COUNT (1)
	//涓�鍏ㄧ洰璇存瘡鏌愪负3bit
	0x75, 0x03, //     REPORT_SIZE (3)


	//涓�鐩尗鍓嶅叏鐩煡涓�3bit
	//涓�1涓烘皭涓�鐩�0
	//鍙负鑸滀竴绾稿啟鍓�5bit涓�浜�
	//鐪╂病瀹為�旀懝
0x81, 0x01, //     INPUT (Cnst,Var,Abs)


	//涓�鍏ㄧ洰閫夐�旈〉涓洪�欸eneric Desktop Page(0x01)
	0x05, 0x01, //     USAGE_PAGE (Generic Desktop)

	//涓�妞嶇洰璇撮�斾负X
	  0x09, 0x30, //     USAGE (X)

	//涓�妞嶇洰璇撮�斾负Y
	  0x09, 0x31, //     USAGE (Y)
	//涓哄叏鐩姘愬憭灏忓��
	//涓烘寚璐椂閫氬�肩ず妯�
	//鍊兼�濈壍鎸囪传鏃跺彧璐�
	//璐椂X鍊间负璐椂Y鍊间负
	//璇犻儜鐬庢椂鍊间负
	0x15, 0x81, //     LOGICAL_MINIMUM (-127)
	0x25, 0x7f, //     LOGICAL_MAXIMUM (127)

	//涓�鍏ㄧ洰璇存煇涓�8bit
	 0x75, 0x08, //     REPORT_SIZE (16)

	//涓�鍏ㄧ洰璇存瘝涓�2
	 0x95, 0x02, //     REPORT_COUNT (2)

	//涓�鐩8bit鐜ā
	//涓篋ata,Var,RelData璇村己鍛樻āVar璇�
	//浜涘祵妯′竴8bit绀篨骞旑兊锟�8bit绀�
	//Y骞旓拷8bit绀哄抚Rel绀轰簺鍊煎��
0x81, 0x06, //     INPUT (Data,Var,Rel)

	//涓�妞嶇洰璇撮�斾负
	0x09, 0x38, //     USAGE (Wheel)
	0x15, 0x81, //LOGICAL_MINIMUM (-127)
	0x25, 0x7f, //LOGICAL_MAXIMUM (127)

   ////涓�鍏ㄧ洰璇存煇涓�8bit
	0x75, 0x08, //REPORT_SIZE (16)

	//涓�鍏ㄧ洰璇存瘝涓�1
	0x95, 0x01, //REPORT_COUNT (1)

0x81, 0x06, //INPUT (Data,Var,Rel)


	//鐩箛鍓嶅嫙璋�
	//寮哄笇瑕佸穽bSize涓�0闄㈡病鑽�
	0xc0, //   END_COLLECTION
	0xc0, // END_COLLECTION

#if (ONEKEY_WEB==0)
	// begin of media key
	0x05,0x0c,     //global, usage page 閫旈〉(follow 1 bytes) consumer page
	0x09,0x01,     //local, 搴旂湁娌＄柌 usage ID 01  Consumer Control

0xa1,0x01,     //main, collection

   0x85,USB_HID_KB_MEDIA,     //global, report ID 0x03
	0x75,0x10,     //global, report size 16 bits
	0x95,0x02,     //global, report count 2
	0x15,0x01,     //global, min  0x01
	0x26,0x9c,0x02,  //global, max  0x29c
#if CHIP_EOP_ERROR
	0x19,0x01,     //local, min   0x01
	0x2a,0xff,0x02,  //local, max    0x2ff
#else
	0x19,0x01,     //local, min   0x01
	0x2a,0x8c,0x02,  //local, max    0x28c
#endif
	0x81,0x00,     //main,  input data varible, absolute
	0xc0,        //main, end collection

	0x05,0x01,     //gobal,  USAGE_PAGE 1 (Generic Desktop)
	0x09,0x80,     //local, usage ID 0x80 system control
0xa1,0x01,     //main conllection
	0x85,USB_HID_KB_SYS,     //global report ID 0x4
	0x75,0x02,     //global, report size 2
	0x95,0x01,     //report count  1
	0x15,0x01,     //global min 01
	0x25,0x03,     //gobal, max 3
	0x09,0x82,     //local usage ID 0x82 system sleep
	0x09,0x81,     //local usage ID 0x81 system power down
	0x09,0x83,     //local usage ID 0x83 system wakeup
	0x81,0x60,     //main, input data, var, abs, No Prefer, NULL state
	0x75,0x06,     //global report size 6
	0x81,0x03,     //main input, constant, array
	0xc0,        //end of collection
	// end of media key
#endif
#endif
    //need Jensen's help: report ID 5
    HID_RPT_USAGE_PAGE(8, 0x01),     //global,  USAGE_PAGE 1 (Generic Desktop)0x05 0x01
	0x09,0x00,     //usage undefined
0xa1,0x01,     //main collection
	0x85,0x05,     //global report ID 0x5
	0x06,0x00,0xff,  //global usage page
	0x09,0x01,     //local,  usage ID 01  Consumer Control
	0x15,0x81,     //global min 81
	0x25,0x7f,     //global, max 7f
	0x75,0x08,     //global, report size 8
	0x95,0x07,     //report count  7
	0xb1,0x02,     //feature (data, var, abs)
	HID_RPT_END_COLLECTION(0),         //main, end collection
};
#endif
static const u8 mouse_report_desc[] = 
{
/*******************mouse report=66************************/
	0x05, 0x01,  // Usage Page (Generic Desktop)
	0x09, 0x02,  // Usage (Mouse)
	0xA1, 0x01,  // Collection (Application)
	0x85, 0X01,  // Report Id
	0x09, 0x01,  //   Usage (Pointer)
	0xA1, 0x00,  //   Collection (Physical)
	0x05, 0x09,  //  Usage Page (Buttons)
	0x19, 0x01,  //  Usage Minimum (01) - Button 1
	0x29, 0x05,  //  Usage Maximum (05) - Button 5
	0x15, 0x00,  //  Logical Minimum (0)
	0x25, 0x01,  //  Logical Maximum (1)
	0x75, 0x01,  //  Report Size (1)
	0x95, 0x05,  //  Report Count (3)
	0x81, 0x02,  //  Input (Data, Variable, Absolute) - Button states
	0x75, 0x03,  //  Report Size (5)
	0x95, 0x01,  //  Report Count (1)
	0x81, 0x01,  //  Input (Constant) - Padding or Reserved bits

	0x05, 0x01, 	 //  Usage Page (Generic Desktop Control)
	0x09, 0x30,  // Usage (X)
	0x09, 0x31,  // Usage (Y)

#if (1)//(MOUSE_DATA_LEN_AAA==6)

	0x16, 0x01, 0x80, //  LOGICAL_MINIMUM(0)
	0x26, 0xff, 0x7f,
	0x75, 0x10, //	Report Size (16)
	0x95, 0x02, //	Report Count (2)
#else
    0x15, 0x81, //  LOGICAL_MINIMUM(0)
    0x25, 0x7f,
    0x75, 0x08, //  Report Size (8)
    0x95, 0x02, //  Report Count (2)
#endif


	0x81, 0x06, //	Input (Data, Variable, Relative)

	//0x05,0x01,			 //  Usage Page (Generic Desktop Control)
	0x09, 0x38, 		 //  Usage (Wheel)
	0x15, 0x81, 		 //  Logical Minimum (-4)
	0x25, 0x7F, 		 //  Logical Maximum (3)
	0x75, 0x08, 		 //  Report Size (3)
	0x95, 0x01, 		 //  Report Count (1)
	0x81, 0x06, 		 //  Input (Data, Variable, Relative)

	0xC0,		  //   End Collection
	0xC0,		  // End Collection

/*******************consume report=25************************/
	0x05, 0x0C,   // Usage Page (Consumer)
	0x09, 0x01,   // Usage (Consumer Control)
	0xA1, 0x01,   // Collection (Application)
	0x85, 0x02,   //	 Report Id
	0x75, 0x10, 	//global, report size 16 bits
	0x95, 0x01, 	//global, report count 1
	0x15, 0x01, 	//global, min  0x01
	0x26, 0x8c, 0x02, //global, max  0x28c
	0x19, 0x01, 	//local, min   0x01
	0x2a, 0x8c, 0x02, //local, max	  0x28c
	0x81, 0x00, 	//main,  input data varible, absolute
	0xc0,		  //main, end collection

/*******************system power report=33************************/
	0x05, 0x01, 	//gobal,  USAGE_PAGE 1 (Generic Desktop)
	0x09, 0x80, 	//local, usage ID 0x80 system control
	0xa1, 0x01, 	//main conllection
	0x85, 0x03, 	//global report ID 0x4
	
	0x09, 0x82, 	//local usage ID 0x82 system sleep
	0x09, 0x81, 	//local usage ID 0x81 system power down
	0x09, 0x83, 	//local usage ID 0x83 system wakeup

	0x15, 0x00, 	//global min 01
	0x25, 0x01, 	//gobal, max 3
	0x19, 0x01,  //  Usage Minimum (01) - Button 1
	0x29, 0x03,  //  Usage Maximum (03) - Button 3
	
	0x75,0x01,	   //global, report size 2
	0x95,0x03,	   //report count  1	
	0x81,0x02,	   //main, input data, var, abs, No Prefer, NULL state
	//0x75,0x03,  //	 Report Size (5)
	0x95,0x05,	//	 Report Count (1)
	0x81,0x01,	//	 Input (Constant) - Padding or Reserved bits

	0xc0,		 //end of collection
#if 1//_BOOTLAODER_START_
/*******************user define  report=24************************/
	0x05,0x01,	   //global,  USAGE_PAGE 1 (Generic Desktop)
	0x09,0x00,	   //usage undefined
	0xa1,0x01,	   //main collection
	0x85,0x05,	   //global report ID 0x5
	0x06,0x00,0xff,  //global usage page
	0x09,0x01,	   //local,  usage ID 01  Consumer Control
	0x15,0x81,	   //global min 81
	0x25,0x7f,	   //global, max 7f
	0x75,0x08,	   //global, report size 8
	0x95,0x07,	   //report count  7
	0xb1,0x02,	   //feature (data, var, abs)
	0xc0,		  //main, end collection
#endif

/*******************ota_cmd************************/
#if 1
	0x05,0x01,	   //global,  USAGE_PAGE 1 (Generic Desktop)
	0x09,0x00,	   //usage undefined
	0xa1,0x01,	   //main collection
	0x85,0x07,	   //global report ID 0x5
	0x06,0x00,0xff,  //global usage page
	0x09,0x01,	   //local,  usage ID 01  Consumer Control
	0x15,0x81,	   //global min 81
	0x25,0x7f,	   //global, max 7f
	0x75,0x08,	   //global, report size 8
	0x95,0x07,	   //report count  7
	0xb1,0x02,	   //feature (data, var, abs)
	0xc0,		  //main, end collection
#endif
};

static inline u8* usbmouse_get_report_desc(void) {
	return (u8*) (mouse_report_desc);
}//todo

static inline u16 usbmouse_get_report_desc_size(void) {
	return sizeof(mouse_report_desc);
}//todo
#if (D24G_OTA_ENABLE_AAA||USB_OTA_AND_APP_ENABLE)
static const u8 spp_report_desc[] = 
{
	/******************* usb ota ************************/
	0x06,  0x03,  0xff, 	// Usage Page (Vendor-defined),
	0x09,  0x00,	// USAGE ()
	0xa1,  0x01,	// Collection (Application),
	0x85,  0x0a,	// Report ID (0a)
	0x09,  0x00,	// Usage,
	0x15,  0x00,	// Logical Minimum (0),
	0x26,  0xff,  0x00, 	// Logical Maximum (255),
	0x75,  0x08,	// Report Size (8),
	0x95,  0x28,	// Report Count (7),
	0x81,  0x02,	// Input
	0x09, 0x02,
	0x91, 0x02,  //Output (Data, Variable, Absolute)
	0x09, 0x03,
	0xB1, 0x02,  //feature (Data, Variable, Absolute)
	0xc0,	// END_COLLECTION

};

static inline u8* usbspp_get_report_desc(void) {
	return (u8*) (spp_report_desc);
}

static inline u16 usbspp_get_report_desc_size(void) {
	return sizeof(spp_report_desc);
}

#endif




