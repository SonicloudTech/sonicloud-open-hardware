#include "include.h"

#if (BUTTON_TYPE == BUTTON_PMU_KEYSCAN)

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *button_tag = "button_keyscan";

#define LEFT_BUTTON_BIT             (0x08000000) // 左键 				R0 C0
#define MIDDLE_BUTTON_BIT           (0x00100000) // 右键 				R0 C1
#define RIGHT_BUTTON_BIT            (0x00080000) // 中键				R1 C1
#define VOICE_BUTTON_BIT           	(0x10000000) // 语音打字键 	R1 C0
#define M_BUTTON_BIT                (0x00001000) // M键 				R1 C2
#define TRANSLATE_BUTTON_BIT        (0x00000800) // 翻译键 			R0 C2
#define SMART_BUTTON_BIT            (0x20000000) // AI键 				R2 C0
#define MODE_BUTTON_BIT             (0x00200000) // 模式键 			R2 C1

#define DPI_BUTTON_BIT              (0x00002000) // DPI键				R2 C2

const Btn_init_attr attr1 =
{
	.GPIO_PIN_x = LEFT_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_HOLD},
	.event_num = THREE,
	.active_level = 1
};

const Btn_init_attr attr2 =
{
	.GPIO_PIN_x = RIGHT_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_HOLD},
	.event_num = THREE,
	.active_level = 1
};

const Btn_init_attr attr3 =
{
	.GPIO_PIN_x = MIDDLE_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_HOLD},
	.event_num = THREE,
	.active_level = 1
};

const Btn_init_attr attr4 =
{
	.GPIO_PIN_x = VOICE_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_START},
	.event_num = THREE,
	.active_level = 1
};

const Btn_init_attr attr5 =
{
	.GPIO_PIN_x = SMART_BUTTON_BIT,
	.event = {SINGLE_CLICK, PRESS_UP, LONG_PRESS_START},
	.event_num = THREE,
	.active_level = 1
};

const Btn_init_attr attr6 =
{
	.GPIO_PIN_x = M_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_START, LONG_PRESS_HOLD},
	.event_num = FOUR,
	.active_level = 1
};

const Btn_init_attr attr7 =
{
	.GPIO_PIN_x = TRANSLATE_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_START},
	.event_num = THREE,
	.active_level = 1
};

const Btn_init_attr attr8 =
{
	.GPIO_PIN_x = MODE_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_START, LONG_PRESS_HOLD},
	.event_num = FOUR,
	.active_level = 1
};

const Btn_init_attr attr9 =
{
	.GPIO_PIN_x = DPI_BUTTON_BIT,
	.event = {PRESS_UP},
	.event_num = ONE,
	.active_level = 1
};


static Button_t left_button, right_button, middle_button,  \
                smart_button, m_button, voice_button, translate_button, mode_button;

static volatile uint32_t button_press_status = 0;
static os_timer_t m_pair_timer;
static os_timer_t os_timer_button_tick;
static bool button_timer_status = false;

uint8_t smart_long_press_flag = 0;
uint8_t voice_long_press_flag = 0;
uint8_t m_long_press_flag = 0;

extern uint8_t app_onoff;

static void os_timer_button_tick_cb(void *arg);
static void os_timer_pair_cb(void *arg);

void user_button_init(void)
{
    left_button      	= button_init(&attr1);
		right_button     	= button_init(&attr2);
    middle_button    	= button_init(&attr3);
    voice_button     	= button_init(&attr4);
    smart_button      = button_init(&attr5);
    m_button 					= button_init(&attr6);
    translate_button  = button_init(&attr7);
    mode_button      	= button_init(&attr8);
    
    os_timer_init(&os_timer_button_tick, os_timer_button_tick_cb, NULL);
		os_timer_init(&m_pair_timer, os_timer_pair_cb, NULL);
    
    str_KeyScanParam_t  KeyScanParam;
    
    KeyScanParam.RowSelect_Port = BUTTON_KEYSCAN_ROW_PORT;
    KeyScanParam.RowSelect_Pin  = BUTTON_KEYSCAN_ROW_BITS;
    KeyScanParam.ColSelect_Pin_GroupA = ((BUTTON_KEYSCAN_COL_GROUPA_PORT_A0_A7_BITS << 0) |
                                         (BUTTON_KEYSCAN_COL_GROUPA_PORT_B0_B7_BITS << 8) |
                                         (BUTTON_KEYSCAN_COL_GROUPA_PORT_C0_C3_BITS << 16))  & 0xFFFFF;
    KeyScanParam.ColSelect_Pin_GroupB = ((BUTTON_KEYSCAN_COL_GROUPB_PORT_C4_C7_BITS >> 4) |
                                         (BUTTON_KEYSCAN_COL_GROUPB_PORT_D0_D7_BITS << 4))  & 0xFFF;
    KeyScanParam.ScanInterval = 0xF;
    KeyScanParam.FilterValue  = 0x05;
    keyscan_init(KeyScanParam);
    
    NVIC_EnableIRQ(PMU_IRQn);
    
    LOG_INFO(button_tag, "%s\r\n", __func__);
}

uint8_t button_gpio_level_get(uint8_t port, uint32_t bit)
{
    uint8_t level = (!!(button_press_status & bit));
//		if(level)
//			co_printf("level:%d, bit:0x%08x\r\n", level, bit);
    return level;
}

uint32_t buttons_level_status_get(uint8_t port, uint32_t bit)
{
    uint32_t levels = bit;
    //co_printf("levels:%d, bit:0x%08x\r\n", levels, bit);
    return levels;
}

static void button_timer_start(void)
{
	if (button_timer_status == false)
	{
		os_timer_start(&os_timer_button_tick, TICKS_INTERVAL, true);
        system_nosleep_evt_set(SYSTEM_NOSLEEP_BUTTON, true);
        button_timer_status = true;
        //LOG_INFO(button_tag, "%s\r\n", __func__);
	}
}

void button_timer_stop(void)
{
	if (button_timer_status == true)
	{
		os_timer_stop(&os_timer_button_tick);
        system_nosleep_evt_set(SYSTEM_NOSLEEP_BUTTON, false);
        button_timer_status = false;
        //LOG_INFO(button_tag, "%s\r\n", __func__);
	}
}

static void os_timer_button_tick_cb(void *arg)
{
	button_ticks();
}

static void os_timer_pair_cb(void *arg)
{
	if (device_param.mode != WORK_USB_MODE)
	{
		device_pairing_start(device_param.mode);
	}
}

__attribute__((section("ram_code"))) void pmu_keyscan_isr(void)
{
    uint32_t KeyValue[5];
    
    keyscan_ReadKeyValue(KeyValue);
    button_press_status = KeyValue[0];
    
    device_param.device_sleep_cnt = 0;
    if ((device_param.device_status == DEVICE_WORK) || (device_param.device_status == DEVICE_IDLE))
    {
        button_timer_start();
        if (device_param.device_status == DEVICE_IDLE)
        {
            user_event_send(USER_EVT_EXIT_IDLE, NULL, 0);
        }
        
        #if 0
        LOG_INFO(button_tag, ">>>>>>\r\n");
        LOG_INFO(button_tag, "0x%08X\r\n", KeyValue[0]);
        LOG_INFO(button_tag, "0x%08X\r\n", KeyValue[1]);
        LOG_INFO(button_tag, "0x%08X\r\n", KeyValue[2]);
        LOG_INFO(button_tag, "0x%08X\r\n", KeyValue[3]);
        LOG_INFO(button_tag, "0x%08X\r\n", KeyValue[4]);
        #endif
    }
    else if (device_param.device_status == DEVICE_SLEEP)
    {
        user_event_send(USER_EVT_EXIT_SLEEP, NULL, 0);
    }
    keyscan_IRQHandler();
}

void button_callback(Button_t btn, PressEvent event, uint8_t repeat)
{
    /*
	* bit7,bit6:    0x80 最后是左键按下，0x40 最后是右键按下
	* bit1:  1 右键按下，0 右键释放
	* bit0:  1 左键按下，0 左键释放
	byte=0x43 最后是左键按下且同时长按，byte=0x83 最后是右键按下且同时长按
	*/
    static uint16_t left_long_press_cnt = 0;
		static uint16_t right_long_press_cnt = 0;
		static uint16_t middle_long_press_cnt = 0;
		static uint8_t pair_flag=0;
		static uint8_t hold_flag=0;
        
	if (btn == left_button)
	{
		switch ((uint8_t)event)
		{
			case PRESS_DOWN:
//				printf("left_button PRESS_DOWN\r\n");
				hid_mouse_param.click |= 0x01;
				user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				
				break;

			case PRESS_UP:
//				printf("[button]left_button PRESS_UP\r\n");
				hid_mouse_param.click &= (~0x01);
				user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				if(pair_flag == 0x03)
				{
						os_timer_start(&m_pair_timer, 500, false);
				}
				if(pair_flag & 0x01)
					pair_flag &=(~0x01);
				left_long_press_cnt=0;
				break;
			
			//左中右一起按下时进入配对模式配对
			case LONG_PRESS_HOLD:
//				printf("[button]left_button LONG_PRESS_START\r\n");			

				left_long_press_cnt++;
				if (left_long_press_cnt == 150)
				{
					pair_flag|=0x01;
				}
				
				if(pair_flag == 0x03)
				{ 
					if (device_param.mode != WORK_USB_MODE)
					{
							work_mode_led_start_fast_repeat();
					}
				}
				break;
		}
	}
    
  if (btn == right_button)
	{
		switch ((uint8_t)event)
		{
			case PRESS_DOWN:
				//printf("[button]right_button PRESS_DOWN\r\n");
				hid_mouse_param.click |= 0x02;
				user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				
				break;

			case PRESS_UP:
				//printf("[button]right_button PRESS_UP\r\n");
				hid_mouse_param.click &= (~0x02);
				user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				
				right_long_press_cnt=0;
				if(pair_flag == 0x03)
				{
						os_timer_start(&m_pair_timer, 500, false);
				}
				if(pair_flag & 0x02)
					pair_flag &=(~0x02);
				break;
			
			//左中右一起按下时进入配对模式配对
			case LONG_PRESS_HOLD:
				//user_url_send();
//				printf("[button]right_button LONG_PRESS_START\r\n");				
				right_long_press_cnt++;
				if (right_long_press_cnt == 150)
				{
					pair_flag|=0x02;
				}
					
				if(pair_flag == 0x03)
				{ 
					if (device_param.mode != WORK_USB_MODE)
					{
							work_mode_led_start_fast_repeat();
					}
				}
				
				break;
		}
	}

	if (btn == middle_button)
	{
		
        
		switch ((uint8_t)event)
		{
			case PRESS_DOWN:
//				printf("[button]middle_button PRESS_DOWN\r\n");
				hid_mouse_param.click |= 0x04;
				user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				break;

			case PRESS_UP:
//				printf("[button]middle_button PRESS_UP\r\n");
				hid_mouse_param.click &= (~0x04);
				user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				middle_long_press_cnt = 0;
				break;

			case LONG_PRESS_HOLD:
//				printf("[button]middle_button LONG_PRESS_HOLD\r\n");
				if (middle_long_press_cnt < 500)
				{
					middle_long_press_cnt++;
//					printf("middle_long_press_cnt %d\r\n",middle_long_press_cnt);
					if ((middle_long_press_cnt == 500) && (m_conn_index != BLE_CONN_INDEX_INVALID))
					{
						user_url_send();
						printf("[button]Send url\r\n");
					}
				}
				break;
				
				//左中右一起按下时进入配对模式配对	
			case LONG_PRESS_START:
			
				printf("[button]middle_button LONG_PRESS_START\r\n");
			break;
		}
	}
	
	if (btn == voice_button)
	{
  	switch ((uint8_t)event)
		{
			case PRESS_UP:
				printf("[button]voice UP\r\n");
				if(device_param.cloud_mode){
					cloud_key_send(0x08, 0x07);
					co_delay_100us(20);
					cloud_key_send(0x00, 0x00);
				}else{
					if (voice_long_press_flag == 1)
					{
						dmic_stop();
						device_key_send(0x22);
						voice_long_press_flag = 0;
					}
				}
				
				break;

			case PRESS_DOWN:
				printf("[btn]voice down\r\n");
				break;

			case LONG_PRESS_START:
				
				printf("[button]voice LONG START\r\n");
				//printf("app_onoff:%d\r\n",app_onoff);
				if(device_param.cloud_mode){
					cloud_key_send(0x07, 0x07);
					co_delay_100us(20);
					cloud_key_send(0x00, 0x00);
				}else{
					if(app_onoff == 1){
						if ((m_conn_index != BLE_CONN_INDEX_INVALID)  && (voice_long_press_flag == 0))
						{
							device_key_send(0x21);
							voice_long_press_flag = 1;
							dmic_start();
						}
					}else{
						//user_url_send();
					}
				}
				break;
		}
	}
    
	if (btn == smart_button)
	{
  	switch ((uint8_t)event)
		{
			case PRESS_UP:
				printf("[button]smart_button PRESS_UP\r\n");
				if(device_param.cloud_mode){
					cloud_key_send(0x05, 0x07);
					co_delay_100us(20);
					cloud_key_send(0x00, 0x00);
				}else{
					if (smart_long_press_flag == 1)
					{
						dmic_stop();
						device_key_send(0x24);
						smart_long_press_flag = 0;
					}
				}
				break;

			case SINGLE_CLICK:
				printf("[btn]smart SINGLE\r\n");
				if(device_param.cloud_mode){
					cloud_key_send(0x06, 0x07);
					co_delay_100us(20);
					cloud_key_send(0x00, 0x00);
				}else{
					device_key_send(0x31);
					device_key_send(0x32);
				}
				break;

			case LONG_PRESS_START:
				
				printf("[button]smart_button LONG_PRESS_START\r\n");
				//printf("app_onoff:%d\r\n",app_onoff);
				if(device_param.cloud_mode){
					cloud_key_send(0x04, 0x07);
					co_delay_100us(20);
					cloud_key_send(0x00, 0x00);
				}else{
					if(app_onoff == 1){
						if ((m_conn_index != BLE_CONN_INDEX_INVALID)  && (smart_long_press_flag == 0))
						{
							device_key_send(0x23);
							smart_long_press_flag = 1;
							dmic_start();
						}
					}else{
						//user_url_send();
					}
				}
				break;
		}
	}
	
	if (btn == m_button)
	{
		switch ((uint8_t)event)
		{
			case PRESS_DOWN:
				printf("M DOWN\r\n");
				if(device_param.cloud_mode){
					cloud_key_send(0x09, 0x07);
					co_delay_100us(20);
					cloud_key_send(0x00, 0x00);
				}else{
					if ((m_conn_index != BLE_CONN_INDEX_INVALID) && (m_long_press_flag == 0))
					{
						device_key_send(0X27);
						dmic_start();
						m_long_press_flag=1;
					}
				}
				break;
			case PRESS_UP:
				printf("M UP\r\n");
				if(device_param.cloud_mode){
					cloud_key_send(0x0a, 0x07);
					co_delay_100us(20);
					cloud_key_send(0x00, 0x00);
				}else{
					if(m_long_press_flag==1)
					{
						dmic_stop();
						device_key_send(0X28);
						m_long_press_flag=0;
					}
				}
				break;
			case LONG_PRESS_HOLD:
				printf("M HOLD\r\n");
				if(device_param.cloud_mode){
				
				}else{
					if(hold_flag>2)
					{
						device_key_send(0X29);
						hold_flag=0;
					}else
						hold_flag++;
				}
				break;
		}

	}
	
	if (btn == translate_button)
	{
  	switch ((uint8_t)event)
		{
			case PRESS_UP:
				printf("[button]translate UP\r\n");
				if(device_param.cloud_mode){
					cloud_key_send(0x0c, 0x07);
					co_delay_100us(20);
					cloud_key_send(0x00, 0x00);
				}else{
					if (m_conn_index != BLE_CONN_INDEX_INVALID)
						device_key_send(0x25);
				}
				break;

			case PRESS_DOWN:
				printf("translate DOWN\r\n");

				break;

			case LONG_PRESS_START:
				printf("translate LONG START\r\n");
				
				break;
		}
	}
    
  if (btn == mode_button)
	{
      static uint8_t mode_button_long_press_flag = 0;
			static uint16_t mode_button_long_press_cnt = 0;
        
      switch ((uint8_t)event)
			{
            case PRESS_UP:
            {
                LOG_INFO(button_tag, "mode_button PRESS_UP\r\n");
                if (mode_button_long_press_flag == 0)
								{
                    if (device_param.mode != WORK_USB_MODE)
                    {
                        device_param.mode++;
                        if (device_param.mode > WORK_BT_END_MODE)
                            device_param.mode = WORK_24G_MODE;
                        device_mode_select(device_param.mode);
                    }
								}
								mode_button_long_press_flag = 0;
								mode_button_long_press_cnt = 0;
            } break;
            
            case LONG_PRESS_HOLD:
            {
                LOG_INFO(button_tag, "mode_button LONG_PRESS_HOLD\r\n");
                if (mode_button_long_press_cnt < 150)
								{
									mode_button_long_press_cnt++;
									if (mode_button_long_press_cnt == 150)
									{
										mode_button_long_press_flag = 1;
										device_pairing_start(device_param.mode);
									}
								}
            } break;
        }
    }
}

#endif
