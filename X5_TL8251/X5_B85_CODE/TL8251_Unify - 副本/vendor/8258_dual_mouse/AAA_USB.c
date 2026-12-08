/********************************************************************************************************
 * @file    mouse_app.c
 *
 * @brief   This is the source file for Telink MCU
 *
 * @author  Driver Group
 * @date    2018
 *
 * @par     Copyright (c) 2018, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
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
 *  app_data_set_report_handle  usbhw_read_ctrl_ep_data   usbdesc_get_keyboard   usbdesc_get_mouse
 *******************************************************************************************************/

#include "application/usbstd/usb.h"
#include "application/app/usbmouse.h"
#include "drivers/8258/gpio_8258.h"
#include "AAA_project_config.h"
#include "drivers/8258/register.h"

#include "AAA_public_Config.h"

#if(DEVICE_USB_MODE)
#define LED1 GPIO_PD2
#define USB_USER_KEY1 GPIO_PD0
#define USB_USER_KEY2 GPIO_PD1

mouse_data_t umouse;
u8 m_buf[33];
u8 app_out_data_buf[40] = {1};
USB_RX_FIFO_DATA_S  usb_rx_fifo_aaa;
u8 key_value1[8]={0};

extern void mouse_task_when_rf();
 /**
  * @brief       This function push pc data to usb rx fifo
  * @param[in]   buf	-
  * @param[in]   len	-
  * @param[in]   type	-
  * @return
  * @note
  */
 u8 push_rx_usb_fifo_aaa(u8 *buf,u8 len)
 {
 	u8 *p=(u8*)usb_rx_fifo_aaa.fifo[usb_rx_fifo_aaa.wptr&(USB_RX_FIFO_NUM-1)];//pointer to usb fifo
 	memcpy(p,buf,len);//copy data
 	usb_rx_fifo_aaa.wptr++;//wptr ++
 	int fifo_use=(usb_rx_fifo_aaa.wptr-usb_rx_fifo_aaa.rptr)&(USB_RX_FIFO_NUM*2-1);//use fifo
 	if(fifo_use>USB_FIFO_NUM1)//>fifo num
 	{
 		usb_rx_fifo_aaa.rptr++;//overlap older data
 	}
 	return 1;
 }

 /**
  * @brief   TIME1 IRQ
  * @param	none
  * @return	none
  */
 /*_attribute_ram_code_sec_ void irq_host_timer1 (void)
 {

 }*/

 void app_data_set_report_handle(u8 data_request,u8 report_id,u16 length)
 {
 	static 	u16 ep0_out_data_len=0;
 	static 	u16 ep0_out_index=0;
 	if (data_request)//has req
 	{
         //printf("app_hid_set_report_handle data_request %d\r\n", data_request);
 		if (ep0_out_data_len>8) //>8
 		{
 			ep0_out_data_len-=8;//-8

 			for(u8 i=0;i<8;i++)
 			{
 					app_out_data_buf[ep0_out_index+i]=usbhw_read_ctrl_ep_data();//read data
 			}
 			ep0_out_index+=8;//index ++
 		}
 		else
 		{
 			for(u8 i=0;i<ep0_out_data_len;i++)//last data
 			{
 					app_out_data_buf[ep0_out_index+i]=usbhw_read_ctrl_ep_data();//read data
 			}
 			//push_rx_usb_fifo_aaa((u8*)&app_out_data_buf[0],20);
 			ble_rx_data_cope((u8*)&app_out_data_buf[0],40);
 		}
 	}
 	else
 	{
 		ep0_out_data_len=length; //datalen length
 		ep0_out_index=0;//index 0
 		//printf("set_reprot_cmd=%x,%x\r\n",report_id,length);
 	}

 }

#define TOTAL_READINGS     1000
#define HIGH_LEVEL         1
#define REQUIRED_STREAK    50


void usb_mode_init(void) {
	printf("usb_init\r\n");
		//1.enable global interrupt  usb_handle_irq  usbmouse_hid_report
		//irq_enable();
		printf("usb_irq_enable %d\r\n",irq_enable());
		//2.enable USB manual interrupt(in auto interrupt mode,USB device would be USB printer device)
	    usb_init();
	#if (MCU_CORE_B87 || MCU_CORE_B80 || MCU_CORE_B80B || MCU_CORE_TC1211)
	    usbhw_set_eps_en(BIT(USB_EDP_MOUSE)); /* enable endpoint. */
	#endif

		//3.enable USB DP pull up 1.5k
		 usb_set_pin_en();
}
u8 user_init(void)
{
    u8 usb_data = 0;
    u8 data_test1 = 0;
    u16 data_test2 = 0;
	//1.enable global interrupt  usb_handle_irq  usbmouse_hid_report
	//irq_enable();
	printf("usb_irq_enable %d\r\n",irq_enable());
	//2.enable USB manual interrupt(in auto interrupt mode,USB device would be USB printer device)
    usb_init();
#if (MCU_CORE_B87 || MCU_CORE_B80 || MCU_CORE_B80B || MCU_CORE_TC1211)
    usbhw_set_eps_en(BIT(USB_EDP_MOUSE)); /* enable endpoint. */
#endif
	//3.enable USB DP pull up 1.5k
	 usb_set_pin_en();
	 usb_handle_irq();
	 WaitMs(10);
	 //printf("IS_usb_MODE_AAA %d\r\n",usb_mouse_hid_report_aaa(1, &usb_data, 1));
		 //printf("IS_usb_MODE_AAA %d\r\n",usb_mouse_hid_report_aaa(1, &usb_data, 1));
	 while(1) {
		    usb_handle_irq();
		    data_test2++;
		    if(usb_mouse_hid_report_aaa(1, &usb_data, 1))
		    	data_test1++;

		    //printf("test %d\r\n",data_test);
		    if(data_test1 > 10)
		    	return 1;
		    if(data_test2>500 && data_test1<4)
		    	return 0;
		    WaitMs(2);
	}
		// printf("data_test %d\r\n",data_test);
		 //    return 0;
}

//		        	else return 0;


u8 usb_mode_flag = 0;
void usb_mode_test() {
	u8 low_cnt = 0, hight_cnt = 0;
   if(IS_usb_MODE_AAA && usb_mode_flag) {
	  if(gpio_read(GPIO_PA5)) {
		  WaitUs(100);
		   for(u8 i = 0; i < 10; i++) {
			  if(gpio_read(GPIO_PA5) == 0)
				  low_cnt++;
			  else
				  hight_cnt++;
		   }
		   if(low_cnt >= 5)
   user_reboot(MODE_CHANGE_REBOOT_ANA_AAA);
		   else if(hight_cnt >= 9){
			   usb_mode_flag = 1;
			   return;
		   }
	  }

   }
}

/* enum to USB input device and simulate the left click and right click of mouse */

/* enum to USB input device and simulate the left click and right click of mouse */
u32 usb_data_stick = 0;
extern u8		ui_mic_enable;

void usb_main_loop (void)
{
	usb_handle_irq();
	u32 temp = 0;

	temp=2000;
#if (BLE_AUDIO_ENABLE)
	proc_audio();
#endif

	if(ui_mic_enable)
		temp = 8000;
	else
		temp =2000;

	if(clock_time_exceed(start_tick,temp))
	{
		start_tick = clock_time();
		if(!IS_usb_MODE_AAA){
			clear_pair_flag();
			user_reboot(MODE_CHANGE_REBOOT_ANA_AAA);
		}

		//�����¼�����
		btn_event();
		ms_data.wheel=0;

		#if BUTTON_FUN_ENABLE_AAA //button fun en
		has_new_key_event |= btn_get_value();//btn scan
		#endif

		#if WHEEL_FUN_ENABLE_AAA//wheel fun en
		u32 wheel_prepare_tick;
		wheel_prepare_tick = mouse_wheel_prepare_tick();//prepare wheel tick
		#endif

        mouse_task_when_rf();//get sensor data
		#if WHEEL_FUN_ENABLE_AAA
        has_new_key_event |= wheel_get_value(wheel_prepare_tick);
		#endif


	}
	if(has_new_key_event)
	{
		has_new_key_event = 0;//reset has new mouse action flag 0
		usb_mouse_hid_report_aaa(1, (u8*)&ms_data, sizeof(mouse_data_t));//push data in mouse ep in
	}
}

#endif


