
/********************************************************************************************************
 * @file     AAA_usb_desc.c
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
 *          need_enter_suspend_flag  usb_device_status  puts
 *******************************************************************************************************/

#include "AAA_project_config.h"
#include "drivers/usbhw.h"
#include "AAA_public_config.h"
#include "vendor/common/blt_common.h"

#if(DEVICE_USB_MODE)
/**
 * @brief	usb_keyboard_hid_report_aaa
 * @param	data
 * @return	result
 */
void usb_set_hid_report_handle(u8 data_request,u16 ctr_value,u16 length)
{
	static 	u16 ep0_out_data_len=0;
	static 	u8 ep0_out_data_buf[64]={0};
	static 	u16 ep0_out_index=0;
	u8 report_id=ctr_value&0xff;
	if (data_request)
	{
		if (ep0_out_data_len>8)
		{
			ep0_out_data_len-=8;
			
			for(u8 i=0;i<8;i++)
			{
					ep0_out_data_buf[ep0_out_index+i]=usbhw_read_ctrl_ep_data();
			}
			ep0_out_index+=8;
		}
		else
		{
			for(u8 i=0;i<ep0_out_data_len;i++)
			{
				ep0_out_data_buf[ep0_out_index+i]=usbhw_read_ctrl_ep_data();
			}

			
			if((ctr_value==0x0200)&&(length==1))
			{
				host_keyboard_status = ep0_out_data_buf[0];
			}
			else if((report_id==0x61))
			{
				
				//push_fifo_app(&tx_rf_fifo, SPP_DATA, &ep0_out_data_buf[1], length-1);
			}
			else if(report_id==0x60)
			{
				
			}			
		}
	}
	else
	{
		ep0_out_data_len=length;
		ep0_out_index=0;
		//my_printf_aaa("set_reprot_cmd=%x,%x\r\n",report_id,length);
	}
}

int usb_keyboard_hid_report_aaa(unsigned char *data)
{
	//printf("usb_keyboard_hid_report_aaa\r\n");
//    if (usb_device_status == USB_DEVICE_CHECK_PC_SLEEP)
//    { //wake up host
//		usb_resume_host();
//		return 0;
//    }
//	else if((usb_device_status != USB_DEVICE_CONNECT_PC))
//    { //host status wrong, return directly
//    	return 1;
//    }

	//if(user_config.support_type!=SUPPORT_KEYBOARD_DEVICE)
	//{
		//return 1;
	//}
	 
	if (usbhw_is_ep_busy(USB_EDP_KEYBOARD_IN))
	{ //mouse endpoint busy, return directly
		return 0;
	}

    printf("KeyBoard HID report:");

	reg_usb_ep_ptr(USB_EDP_KEYBOARD_IN) = 0; //point to keyboard endpoint

	for(int i = 0; i < 8; ++i) {
    	reg_usb_ep_dat(USB_EDP_KEYBOARD_IN) = data[i]; //notify data
    }
	//	reg_usb_ep_ctrl(USB_EDP_KEYBOARD_IN) = FLD_EP_DAT_ACK;		// ACK

	usbhw_data_ep_ack(USB_EDP_KEYBOARD_IN); //set keyboard endpoint busy

	return 1;
}

/**
 * @brief	usb_mouse_hid_report_aaa
 * @param	report_id
 * @param	p
 * @param	len
 * @return	result
 */
int usb_mouse_hid_report_aaa(u8 report_id, unsigned char * p, u8 len)
{
	//printf("usb_mouse_hid_report_aaa\r\n");
//	if ((usb_device_status == USB_DEVICE_CHECK_PC_SLEEP)||(usb_device_status ==USB_DEVICE_UNPLUG))
//    { //wake up host
//        usb_resume_host();
//        return 0;
//    }
//	else if ((usb_device_status != USB_DEVICE_CONNECT_PC))
//    { //host status wrong, return directly
//        return 1;
//    }
   
	if (usbhw_is_ep_busy(USB_EDP_MOUSE))
	{ //mouse endpoint busy, return directly
		//printf("!\r\n");
        return 0;
    }

	reg_usb_ep_ptr(USB_EDP_MOUSE) = 0; //point to mouse endpoint
	if (usb_mouse_report_proto == 0)
	{ //host in bios mode, notify special data

		//reg_usb_ep_dat(USB_EDP_MOUSE) = x & 0xff;
		//reg_usb_ep_dat(USB_EDP_MOUSE) = y & 0xff;

		reg_usb_ep_dat(USB_EDP_MOUSE) = p[0]; //btn
		reg_usb_ep_dat(USB_EDP_MOUSE) = p[1]; //xl8
	#if 0  //8bit sensor  ykq change
		reg_usb_ep_dat(USB_EDP_MOUSE) = data[2];
	#else //16bit sensor
		reg_usb_ep_dat(USB_EDP_MOUSE) = p[3]; //yl8
	#endif
	}
	else
	{ //host in normal mode, notify normal data
		reg_usb_ep_dat(USB_EDP_MOUSE) = report_id;

		for(u8 i=0;i<len;i++)
		{
			reg_usb_ep_dat(USB_EDP_MOUSE) = p[i]; //notify data
		}
	}

	//reg_usb_ep_ctrl(USB_EDP_MOUSE) = FLD_EP_DAT_ACK; // ACK

	usbhw_data_ep_ack(USB_EDP_MOUSE); //set mouse endpoint busy

	return 1;
}

int usb_app_hid_report(u8 report_id,u8 *data, u16 length)
{
	//printf("usb_app_hid_report\r\n");
#if(USB_OTA_AND_APP_ENABLE)
	if (usbhw_is_ep_busy(USB_EDP_SPP_IN))
	{
		printf("!");
		return 0;
	}
	reg_usb_ep_ptr(USB_EDP_SPP_IN) = 0;
	if(report_id!=0)
	{
		reg_usb_ep_dat(USB_EDP_SPP_IN) = report_id;
	}
	//printf("tx=0x");
	for (u8 i=0; i<length; i++)
	{
		//printf("%01x",data[i]);
		reg_usb_ep_dat(USB_EDP_SPP_IN) = data[i];
	}
	//printf("\r\n");	
	
	usbhw_data_ep_ack(USB_EDP_SPP_IN);
	return 1;

#endif
}

/**
 * @brief	wake up host
 * @param	data
 * @return	result
 */
void usb_resume_host(void)
{
	//if (need_enter_suspend_flag)
	{
		//if ((reg_usb_mdev & BIT(2)) && (reg_irq_src & FLD_IRQ_USB_PWDN_EN))
		{  
			//need_enter_suspend_flag = 0;
			reg_wakeup_en = FLD_WAKEUP_SRC_USB_RESM;
			reg_wakeup_en = FLD_WAKEUP_SRC_USB;
			//printf("resume usb host\r\n");
		}
	}
}
#endif
