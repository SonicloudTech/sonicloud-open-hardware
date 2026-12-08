#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *func_tag = "func";

os_timer_t m_url_send_timer;

static const uint8_t caps_lock_keyvalue_table[8] = {0x00, 0x00, 0x39, 0x00, 0x00, 0x00, 0x00, 0x00};
static const uint8_t leftwin_keyvalue_table[8] = {0x08, 0x00, 0X00, 0x00, 0x00, 0x00, 0x00, 0x00};
static const uint8_t r_keyvalue_table[8] = {0x08, 0x00, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00};
static const uint8_t leftwin_r_keyvalue_table[8] = {0x08, 0x00, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00};
static const uint8_t enter_keyvalue_table[8] = {0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x00, 0x00};
static const uint8_t release_all_keyvalue_table[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};


static uint8_t keboard_keyvalue_table[USER_URL_MAX_LEN][8];
static uint8_t keboard_keyvalue_table_index = 0;
static uint8_t keboard_keyvalue_send_index = 0;

static uint8_t keboard_send_delay_index = 0;
static uint8_t keboard_send_delay_count = 0;


void char_keyvalue_convert(char chr, uint8_t * key_buff)
{
	memset(key_buff, 0x00, 8);

	if (chr >= 'a' && chr <= 'z')
	{
		key_buff[0] = 0x02;
		key_buff[2] = chr - 'a' + 0x04;
	}
	else if (chr >= 'A' && chr <= 'Z')
	{
		key_buff[2] = chr - 'A' + 0x04;
	}
	else if (chr >='1' && chr <='9')
	{
		key_buff[2]= chr - '1' + 0x1E;	
	}
	else if(chr == '0')
	{
		key_buff[2]= 0x27;
	}
	else if (chr == ':')
	{
		key_buff[0] = 0x02;
		key_buff[2] = 0x33;
	}
	else if (chr == '/')
	{
		key_buff[2] = 0x38;
	}
	else if (chr == '.')
	{
		key_buff[2] = 0x37;
	}
	else if (chr == '#')
	{
		key_buff[0] = 0x02;
		key_buff[2] = 0x20;
	}
	else if(chr == '?')
	{
		key_buff[0] = 0x02;
		key_buff[2] = 0x38;
	}
	else if(chr == '=')
	{
		key_buff[0] = 0x00;
		key_buff[2] = 0x2E;
	}
	//LOG_INFO("%c", chr);
}

void encrypt(char *buf,int len)
{
	int i;
	for(i=0;i<len;i++)
	{
		buf[i]+=3;
	}
	char temp;
	for(i=0;i<len;i+=2)
	{
		temp=buf[i];
		buf[i]=buf[i+1];
		buf[i+1]=temp;
	}
}

uint8_t HexToAscii(uint8_t c)
{
	if(c > 9){
		return (c+55);     // 16进制 0A 对应的ascii 'A'，两者相差55  -- 可以比照ascii表理解
	}else{
		return (c+48);     // 16进制 01 对应的ascii '1'  两者相差48  -- 可以比照ascii表理解
	}		
}
static uint8_t data[32] = {0}; //可以返回一个指向静态局部数组的指针，因为静态存储期是从对象定义到程序结束的
void  HexToAsciiStr(uint8_t rcvData[], int len)
{
	uint8_t temp;
	for(int i = 0; i < len; i++){
		temp = rcvData[i] & 0xf0;   // 取16进制数高位放到 HexToAscii 函数中转成字符
		data[i*2] = HexToAscii(temp >> 4);
		printf("lowASCAII:%c,%x\r\n",HexToAscii(temp >> 4),HexToAscii(temp >> 4));
		temp = rcvData[i] & 0x0f;   // 取16进制数低位放到 HexToAscii 函数中转成字符
		data[i*2 + 1] = HexToAscii(temp);
		printf("highASCAII:%c,%x\r\n",HexToAscii(temp),HexToAscii(temp));
		//data[i*3 + 2] = ' ';  // 添加空格进行区分
	}

	return ;
}





void url_send_timer_handle(void *arg)
{
    if (keboard_send_delay_index == keboard_keyvalue_send_index && keboard_send_delay_count > 0)
    {
        keboard_send_delay_count--;
        //printf("[func]keboard_send_delay_index:%d, keboard_keyvalue_send_index:%d\r\n", keboard_send_delay_index, keboard_keyvalue_send_index);
        //printf("[func]keboard_send_delay_count:%d\r\n", keboard_send_delay_count);
    }
    else
    {
				hid_keyboard_value_send(keboard_keyvalue_table[keboard_keyvalue_send_index++]);
        if (keboard_keyvalue_send_index == keboard_keyvalue_table_index)
        {
            printf("Keyboard send ok!\r\n");
            os_timer_stop(&m_url_send_timer);
//					mouse_timer_start();
        }
    }
}


void user_url_send(void)
{
	//if (user_data.url_onoff == true)
    {
        keboard_keyvalue_table_index = 0;
        keboard_keyvalue_send_index = 0;
        
        if ((device_param.keyboard_led & KEYBOARD_LED_CAPSLOCK) != KEYBOARD_LED_CAPSLOCK)
        {
            memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], caps_lock_keyvalue_table, 8);
            memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);
						printf("caps lock yes\r\n");
        }
        
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], leftwin_keyvalue_table, 8);
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], leftwin_r_keyvalue_table, 8);
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], r_keyvalue_table, 8);
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);
        keboard_send_delay_index = keboard_keyvalue_table_index;
        keboard_send_delay_count = 20;
//        //LOG_INFO("[func]keboard_send_delay_index:%d\r\n", keboard_send_delay_index);
        for (uint8_t i = 0; i < user_data.url_len; i++)
        {
            uint8_t normal_key_buff[8];
            
            char_keyvalue_convert(USER_URL[i], normal_key_buff);
            memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], normal_key_buff, 8);
            memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);
        }
		
		
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], enter_keyvalue_table, 8);
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], release_all_keyvalue_table, 8);  
		os_timer_start(&m_url_send_timer, 20, true);
//				mouse_timer_stop();
    }
	
}

void user_keyvalue_send(uint8_t keyvalue1, uint8_t keyvalue2)
{
    uint8_t keyvalue_buff[8];
    
    keboard_keyvalue_table_index = 0;
    keboard_keyvalue_send_index = 0;
    
    memset(keyvalue_buff, 0x00, sizeof(keyvalue_buff));
    memset(keboard_keyvalue_table, 0x00, sizeof(keboard_keyvalue_table));
    
    if (keyvalue1 & 0x01)
    {
        keyvalue_buff[0] |= 0x01;
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], keyvalue_buff, 8);
    }
    if (keyvalue1 & 0x02)
    {
        keyvalue_buff[0] |= 0x02;
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], keyvalue_buff, 8);
    }
    if (keyvalue1 & 0x04)
    {
        keyvalue_buff[0] |= 0x04;
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], keyvalue_buff, 8);
    }
    if (keyvalue1 & 0x08)
    {
        keyvalue_buff[0] |= 0x08;
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], keyvalue_buff, 8);
    }
    
    keyvalue_buff[2] = keyvalue2;
    memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], keyvalue_buff, 8);
    
    if (keyvalue1 & 0x0f)
    {
        keyvalue_buff[0] = 0x00;
        memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], keyvalue_buff, 8);
    }
    
    keyvalue_buff[2] = 0x00;
    memcpy(keboard_keyvalue_table[keboard_keyvalue_table_index++], keyvalue_buff, 8);
    
    LOG_INFO(func_tag, "keboard_keyvalue_table_index:%d\r\n", keboard_keyvalue_table_index);
    for (uint8_t i = 0 ; i < keboard_keyvalue_table_index; i++)
    {
        show_reg(keboard_keyvalue_table[i], 8, true);
    }
    
}


    



__attribute__((section("ram_code"))) void user_sensor_timer_sampling(void)
{
    static uint8_t data_status = 0; // 2.4G下1ms采样一次，2ms再发送两包数据
	static uint8_t mouse_buff[20];
	static uint8_t buff_index = 0;
	int16_t delta_x = 0, delta_y = 0;
    
    if (device_param.mode == WORK_24G_MODE)
    {
        if ((rf_nb_report > 0) && (device_param.is_url_sending == false))
        {
            //if (sensor_get_motion(&delta_x, &delta_y) == 1)
						if(1)
            {
                if (device_param.curr_report_rate == REPORT_1000) // 1K回报率需要合包
                {
                    if (data_status == 0)
                    {
                        buff_index = 0;
                        mouse_buff[buff_index++] = device_param.mouse_curr_button;
                        mouse_buff[buff_index++] = 0x00;
                        mouse_buff[buff_index++] = (((uint16_t)(delta_x) & 0x00ff) >> 0) & 0xff;
                        mouse_buff[buff_index++] = (((uint16_t)(delta_x) & 0xff00) >> 8) & 0xff;
                        mouse_buff[buff_index++] = (((uint16_t)(delta_y) & 0x00ff) >> 0) & 0xff;
                        mouse_buff[buff_index++] = (((uint16_t)(delta_y) & 0xff00) >> 8) & 0xff;
                        mouse_buff[buff_index++] = device_param.mouse_curr_wheel;
                        mouse_buff[buff_index++] = device_param.mouse_curr_side_wheel;
                        data_status = 1;
                    }
                    else if (data_status == 1)
                    {
                        mouse_buff[buff_index++] = device_param.mouse_curr_button;
                        mouse_buff[buff_index++] = 0x00;
                        mouse_buff[buff_index++] = (((uint16_t)(delta_x) & 0x00ff) >> 0) & 0xff;
                        mouse_buff[buff_index++] = (((uint16_t)(delta_x) & 0xff00) >> 8) & 0xff;
                        mouse_buff[buff_index++] = (((uint16_t)(delta_y) & 0x00ff) >> 0) & 0xff;
                        mouse_buff[buff_index++] = (((uint16_t)(delta_y) & 0xff00) >> 8) & 0xff;
                        mouse_buff[buff_index++] = device_param.mouse_curr_wheel;
                        mouse_buff[buff_index++] = device_param.mouse_curr_side_wheel;
                        
                        if (mouse_buff[0] != device_param.mouse_curr_button)
                            mouse_buff[0] = device_param.mouse_curr_button;
                        
                        test_pin_set(1);
                        simple_gatt_mouse_report_notify(mouse_buff, buff_index);
                        test_pin_set(0);
                        
                        data_status = 0;
                        buff_index = 0;
                    }
                }
                else
                {
                    buff_index = 0;
                    mouse_buff[buff_index++] = device_param.mouse_curr_button;
                    mouse_buff[buff_index++] = 0x00;
                    mouse_buff[buff_index++] = (((uint16_t)(delta_x) & 0x00ff) >> 0) & 0xff;
                    mouse_buff[buff_index++] = (((uint16_t)(delta_x) & 0xff00) >> 8) & 0xff;
                    mouse_buff[buff_index++] = (((uint16_t)(delta_y) & 0x00ff) >> 0) & 0xff;
                    mouse_buff[buff_index++] = (((uint16_t)(delta_y) & 0xff00) >> 8) & 0xff;
                    mouse_buff[buff_index++] = device_param.mouse_curr_wheel;
                    mouse_buff[buff_index++] = device_param.mouse_curr_side_wheel;
                    
                    test_pin_set(1);
                    simple_gatt_mouse_report_notify(mouse_buff, buff_index);
                    test_pin_set(0);
                }
                
                device_param.mouse_curr_wheel = 0;
                device_param.mouse_curr_side_wheel = 0;
            }
            else
            {
                if (device_param.curr_report_rate == REPORT_1000)
                {
                    /* 上个时间周期产生了有效数据，但是下个时间周期没有，直接把上一次的剩余数据发完 */
                    if (data_status == 1)
                    {
                        if (mouse_buff[0] != device_param.mouse_curr_button)
                            mouse_buff[0] = device_param.mouse_curr_button;
                        
                        test_pin_set(1);
                        simple_gatt_mouse_report_notify(mouse_buff, buff_index);
                        test_pin_set(0);
                        
                        data_status = 0;
                        buff_index = 0;
                    }
                }
            }
        }
    }
    
    if (device_param.mode == WORK_USB_MODE)
    {
        if ((is_usb_enpoint_busy(ENDPOINT_1) == false) && (device_param.is_url_sending == false))
        {
            //if (sensor_get_motion(&delta_x, &delta_y) == 1)
            {
                buff_index = 0;
                mouse_buff[buff_index++] = device_param.mouse_curr_button;
                mouse_buff[buff_index++] = 0x00;
                mouse_buff[buff_index++] = (((uint16_t)(delta_x) & 0x00ff) >> 0) & 0xff;
                mouse_buff[buff_index++] = (((uint16_t)(delta_x) & 0xff00) >> 8) & 0xff;
                mouse_buff[buff_index++] = (((uint16_t)(delta_y) & 0x00ff) >> 0) & 0xff;
                mouse_buff[buff_index++] = (((uint16_t)(delta_y) & 0xff00) >> 8) & 0xff;
                mouse_buff[buff_index++] = device_param.mouse_curr_wheel;
                mouse_buff[buff_index++] = device_param.mouse_curr_side_wheel;

                test_pin_set(1);
                usb_hid_endpoint1_report_set(1, mouse_buff);
                test_pin_set(0);
                
                device_param.mouse_curr_wheel = 0;
                device_param.mouse_curr_side_wheel = 0;
            }
        }
    }
    
}

__attribute__((section("ram_code"))) void user_sensor_rtc_sampling(void)
{
    static uint8_t mouse_buff[20];
	static uint8_t buff_index = 0;
    int16_t delta_x = 0, delta_y = 0;
    
    if ((rf_nb_report > 0) && (device_param.is_url_sending == false))
    {
//        if (sensor_get_motion(&delta_x, &delta_y) == 1)
//        {
//            buff_index = 0;
//            mouse_buff[buff_index++] = device_param.mouse_curr_button;
//            mouse_buff[buff_index++] = 0x00;
//            mouse_buff[buff_index++] = (((uint16_t)(delta_x) & 0x00ff) >> 0) & 0xff;
//            mouse_buff[buff_index++] = (((uint16_t)(delta_x) & 0xff00) >> 8) & 0xff;
//            mouse_buff[buff_index++] = (((uint16_t)(delta_y) & 0x00ff) >> 0) & 0xff;
//            mouse_buff[buff_index++] = (((uint16_t)(delta_y) & 0xff00) >> 8) & 0xff;
//            mouse_buff[buff_index++] = device_param.mouse_curr_wheel;
//            mouse_buff[buff_index++] = device_param.mouse_curr_side_wheel;
//            
//            test_pin_set(1);
//            hid_mouse_report(mouse_buff);
//            test_pin_set(0);
//            
//            device_param.mouse_curr_wheel = 0;
//            device_param.mouse_curr_side_wheel = 0;
//        }
    }
}

__attribute__((section("ram_code"))) void user_sensor_usb_1k_sampling(void)
{
    static uint8_t mouse_buff[20];
	static uint8_t buff_index = 0;
    int16_t delta_x = 0, delta_y = 0;
    
    if ((device_param.mode == WORK_USB_MODE) && (device_param.curr_report_rate == REPORT_1000)) // USB 1K模式
    {
        if ((is_usb_enpoint_busy(ENDPOINT_1) == false) && (device_param.is_url_sending == false))
        {
//            if (sensor_get_motion(&delta_x, &delta_y) == 1)
//            {
//                buff_index = 0;
//                mouse_buff[buff_index++] = device_param.mouse_curr_button;
//                mouse_buff[buff_index++] = 0x00;
//                mouse_buff[buff_index++] = (((uint16_t)(delta_x) & 0x00ff) >> 0) & 0xff;
//                mouse_buff[buff_index++] = (((uint16_t)(delta_x) & 0xff00) >> 8) & 0xff;
//                mouse_buff[buff_index++] = (((uint16_t)(delta_y) & 0x00ff) >> 0) & 0xff;
//                mouse_buff[buff_index++] = (((uint16_t)(delta_y) & 0xff00) >> 8) & 0xff;
//                mouse_buff[buff_index++] = device_param.mouse_curr_wheel;
//                mouse_buff[buff_index++] = device_param.mouse_curr_side_wheel;

//                test_pin_set(1);
//                usb_hid_endpoint1_report_set(1, mouse_buff);
//                test_pin_set(0);
//                
//                device_param.mouse_curr_wheel = 0;
//                device_param.mouse_curr_side_wheel = 0;
//            }
        }
    }
}
