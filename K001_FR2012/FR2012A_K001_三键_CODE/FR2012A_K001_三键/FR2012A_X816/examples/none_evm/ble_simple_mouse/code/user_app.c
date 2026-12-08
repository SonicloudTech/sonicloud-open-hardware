#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *app_tag = "app";

uint8_t app_onoff = 0;
uint8_t fast_mode = 0;


static uint8_t cur_num=0;

extern uint8_t link_success_flag;
extern uint8_t sncode[8];

void task_macro_timer_handle(void *arg);

void hid_mouse_value_send(uint8_t click, int8_t x, int8_t y, int8_t wheel)
{
		uint8_t mouse_buff[4];
		mouse_buff[0] = click;
		mouse_buff[1] = (uint8_t)x;
		mouse_buff[2] = (uint8_t)y;
		mouse_buff[3] = (uint8_t)wheel;
		if (device_param.mode == WORK_24G_MODE)
				simple_gatt_mouse_report_notify((uint8_t *)&mouse_buff[0], sizeof(mouse_buff));
		else if (device_param.mode <= WORK_BT_END_MODE){
				if(fast_mode)
					simple_gatt_mouse_report_notify((uint8_t *)&mouse_buff[0], sizeof(mouse_buff));
				hid_mouse_old_report((uint8_t *)&mouse_buff[0]);
		}
		else
				usb_hid_endpoint1_report_set(2, (uint8_t *)&mouse_buff[0]);
}

void hid_keyboard_value_send(uint8_t *keyvalue)
{
		if (device_param.mode == WORK_24G_MODE){
				if(m_conn_index != BLE_CONN_INDEX_INVALID)
					simple_gatt_keyboard_byte_report_notify(keyvalue);
		}
		else if (device_param.mode <= WORK_BT_END_MODE){
				if(m_conn_index != BLE_CONN_INDEX_INVALID)
					hid_keyboard_byte_report(keyvalue);
		}
		else{
				if(link_success_flag)
					usb_hid_endpoint1_report_set(1, keyvalue);
		}
}

void hid_consumer_value_send(uint16_t key_code)
{
	if (device_param.mode == WORK_24G_MODE)
		simple_gatt_consumer_report_notify(key_code);
	else if(device_param.mode <= WORK_BT_END_MODE)
		hid_consumer_report(key_code);
	else
		usb_hid_endpoint1_report_set(3, (uint8_t *)&key_code);
}

void ble_app_data_tx(uint8_t *tx_buff,uint8_t len)
{
	if(app_onoff == 1){
		if (device_param.mode == WORK_USB_MODE)
    {
        //co_printf("link_success_flag:%d\r\n", link_success_flag);
				if(link_success_flag)
					usb_hid_endpoint3_report_set(0, tx_buff);
    }
    else
    {
				/* 阻塞打印移除: 每次心跳都打, 拖慢发送路径(与按键报文争时间) */
				if(m_conn_index != BLE_CONN_INDEX_INVALID)
					simple_gatt_vendor_report_notify(tx_buff, len);
    }
	}
}

void mic_data_tx(uint8_t *tx_buff,uint8_t len)
{
	if(app_onoff == 1){
		if (device_param.mode == WORK_USB_MODE)
    {
        //co_printf("link_success_flag:%d\r\n", link_success_flag);
				if(link_success_flag)
					usb_hid_endpoint3_report_set(0x0a, tx_buff);
    }
    else
    {
				co_printf("mic len%d\r\n", len);
				if(m_conn_index != BLE_CONN_INDEX_INVALID)
					simple_gatt_vendor_report_notify(tx_buff, len);
    }
	}
}

void device_key_send(uint8_t key_value)
{

    uint8_t tx_buff[16];
    
    //LOG_INFO("[app]%s:0x%02x\r\n", __func__, key_value);
    
  tx_buff[0] = 0x0A;
	tx_buff[1] = 0x07;
	tx_buff[2] = 0x99;//user_data.random;
	tx_buff[3] = 0x00;  /* 电量已移至SN应答包(0x0A 0x0A)byte[11], 此字节固定0 */
	tx_buff[4] = user_data.dpi;
	tx_buff[5] = key_value;
	tx_buff[6] = 1;
	tx_buff[7] = 0;
	tx_buff[8] = 0;
	tx_buff[9] = 0xff;
    
	ble_app_data_tx(tx_buff, sizeof(tx_buff));
}

void device_dis_send(uint8_t *key_value)
{

  uint8_t tx_buff[16] = {0};

  tx_buff[0] = 0x0A;
	tx_buff[1] = 0x0A;               /* 协议: 应答帧头0x0A 0x0B */
	tx_buff[2] = key_value[0];
	tx_buff[3] = key_value[1];
	tx_buff[4] = key_value[2];
	tx_buff[5] = key_value[3];
	tx_buff[6] = key_value[4];
	tx_buff[7] = key_value[5];
	tx_buff[8] = key_value[6];
	tx_buff[9] = key_value[7];
	tx_buff[10] = 5;               /* 协议要求BYTE10固定填5 */
	tx_buff[11] = bat_info.precent;  /* 电量百分比(0~100), 随SN应答上报 */

	ble_app_data_tx(tx_buff, sizeof(tx_buff));
}

void cloud_key_send(uint8_t key_value, uint8_t func_value)
{
	uint8_t keyvalue_table[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
	keyvalue_table[0]=func_value;
	keyvalue_table[2]=key_value;
	hid_keyboard_value_send(&keyvalue_table[0]);
}
				

void app_dpi_set(uint8_t *pbuff)
{
    static uint16_t prev_dpi = 0;
    
	printf("[app]set dpi:%d\r\n", pbuff[3]);
			if(pbuff[3] == 21)
		   pbuff[3] = 35;
	else if(pbuff[3] == 32)
		pbuff[3]=52; 
	else if(pbuff[3] == 42)
		pbuff[3]=70;
	else if(pbuff[3] == 63)
		pbuff[3]=104;
    
    if (user_data.sensor_model == KA8G2)
    {
        if (pbuff[3] >= 14 && pbuff[3] <= 67)
        {
            user_data.dpi = pbuff[3] * 60;
        }
    }
    else if(user_data.sensor_model ==PAW3212)
	{
		if (pbuff[3] >= 16 && pbuff[3] <= 63)
        {
					printf("dpi_aaaa\r\n");
			user_data.dpi = pbuff[3]*38;
		}
	}
	else if(user_data.sensor_model == SG8670) {
				if (pbuff[3] >= 16 && pbuff[3] <= 104)
        {
					printf("dpi_aaaa\r\n");
			user_data.dpi = pbuff[3]*23;
		}
	}
    if (prev_dpi != user_data.dpi)
    {
			printf("dpi_bbbb\r\n");
        sensor_dpi_init(user_data.dpi);
        prev_dpi = user_data.dpi;
    }

}


static void app_keboard_led(uint8_t data)
{
    device_param.keyboard_led &= ~0x7f;
    device_param.keyboard_led |= data;
    LOG_INFO(app_tag, "write report id 1: 0x%02x\r\n", data);
    /* 某些IOS笔记本会下发大小写，但是NUMLOCK无法锁定，因此NUMLOCK为0的时候需要判断是否可以设置为1 */
    if ((device_param.keyboard_led & KEYBOARD_LED_NUMLOCK) == 0x00)
    {
        if (device_param.central_system == UNKNOWN_SYSTEM)
        {
            if ((device_param.keyboard_led & 0x80) == 0x00) // 多发一次NUMLOCK判断是否为IOS
            {
                user_keyvalue_send(0x00, 0x53);
                device_param.keyboard_led |= 0x80;
            }
            else // IOS SYSTEM
            {
                device_param.central_system = IOS_SYSTEM;
                device_param.keyboard_led &= ~0x80;
                LOG_INFO(app_tag, "Central system IOS_SYSTEM\r\n");
            }
        }
    }
    else // WINDOWS SYSTEM
    {
        if (device_param.central_system == UNKNOWN_SYSTEM)
        {
            device_param.central_system = WINDOWS_SYSTEM;
            device_param.keyboard_led &= ~0x80;
            LOG_INFO(app_tag, "Central system WINDOWS_SYSTEM\r\n");
        }
    }
}

void ble_rx_data_cope(uint8_t *p_data, uint8_t len)
{

	if (p_data[0] != 0x0A)
		return;
	/* 厂商协议包hex转储: 定位重连后自动下发的0xFF抹配置包来自上位机还是dongle */
	{
		uint8_t n = (len < 8) ? len : 8;
		printf("[rx]len:%u", len);
		for (uint8_t i = 0; i < n; i++)
			printf(" %02x", p_data[i]);
		printf("\r\n");
	}
	
	if (p_data[0] == 0x0A && p_data[1]==0xA0 && p_data[2] == 0x0A && p_data[3]==0xA0)
	{
		if(p_data[4] == 1 && p_data[5] == 0xf5){
			fast_mode=1;
			fast_mode_start_timer();
			return;
		}
	}
	button_func_set(p_data,len);
	uint8_t buf[16];
	switch (p_data[2])
	{		
		case 0xA0:
			app_onoff = 1;
			device_key_send(0x00);
			break;

		case 0xA1:
			//app_m_key_set(p_data, len);
			break;

		case 0x21:
			//app_logo_led_set(p_data, len);
			break;

		case 0x22:
			 app_dpi_set(p_data);
       user_data_storage_do(true);
			break;

		case 0x23:
			//app_url_set(p_data, len);
            //user_data_storage_do(true);
			break;

		case 0x30:
			//app_random_key(p_data, len);
            //user_data_storage_do(true);
			break;

		case 0x25:
			//app_multi_channel(p_data, len);
			break;
		
		case 0x26://获取SN码
			app_onoff = 1;
			buf[0]= sncode[0];
			buf[1]= sncode[1];
			buf[2]= sncode[2];
			buf[3]= sncode[3];
			buf[4]= sncode[4];
			buf[5]= sncode[5];
			buf[6]= sncode[6];
			buf[7]= sncode[7];
			
			buf[13]=98;
			device_dis_send(buf);
		
		break;
		
		case 0xff:
			if(p_data[3] == 1)
				device_param.keyboard_led |= KEYBOARD_LED_CAPSLOCK;
			else
				device_param.keyboard_led &= ~KEYBOARD_LED_CAPSLOCK;
			if(p_data[4] == 1)
				device_param.keyboard_led |= KEYBOARD_LED_NUMLOCK;
			else
				device_param.keyboard_led &= ~KEYBOARD_LED_NUMLOCK;
			if(p_data[5] == 1)
				device_param.keyboard_led |= KEYBOARD_LED_SCROLLLOCK;
			else
				device_param.keyboard_led &= ~KEYBOARD_LED_SCROLLLOCK;
			printf("lock:%01x\r\n",device_param.keyboard_led);
			break;
		



	}
}