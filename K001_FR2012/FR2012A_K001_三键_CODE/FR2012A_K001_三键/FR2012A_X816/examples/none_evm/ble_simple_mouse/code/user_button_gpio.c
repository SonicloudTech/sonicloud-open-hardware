#include "include.h"

#if (BUTTON_TYPE == BUTTON_PMU_GPIO)

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *button_tag = "button_gpio";

const Btn_init_attr attr2 =
{
  .GPIOx = K2_BUTTON_PORT,
	.GPIO_PIN_x = K2_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_HOLD},
	.event_num = THREE,
	.active_level = 0
};

const Btn_init_attr attr3 =
{
  .GPIOx = K3_BUTTON_PORT,
	.GPIO_PIN_x = K3_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_HOLD},
	.event_num = THREE,
	.active_level = 0
};

const Btn_init_attr attr4 =
{
  .GPIOx = K4_BUTTON_PORT,
	.GPIO_PIN_x = K4_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_START, SINGLE_CLICK, DOUBLE_CLICK},
	.event_num = FIVE,
	.active_level = 0
};

const Btn_init_attr attr6 =
{
  .GPIOx = K6_BUTTON_PORT,
	.GPIO_PIN_x = K6_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_START},
	.event_num = THREE,
	.active_level = 0
};

static Button_t k2_button, k3_button, k4_button, k6_button;

static volatile uint32_t button_press_status = 0;

static os_timer_t m_pair_timer;
static os_timer_t os_timer_button_tick;
static void os_timer_button_tick_cb(void *arg);
static void os_timer_pair_cb(void *arg);
static bool button_timer_status = false;

uint8_t smart_long_press_flag = 0;
uint8_t voice_long_press_flag = 0;
uint8_t m_long_press_flag = 0;
uint8_t speech_button_single_click_mic_start_flag = 0;

extern uint8_t app_onoff;

void user_button_init(void)
{
		k2_button    = button_init(&attr2);
    k3_button    = button_init(&attr3);
    k4_button    = button_init(&attr4);
		k6_button    = button_init(&attr6);

    os_timer_init(&os_timer_button_tick, os_timer_button_tick_cb, NULL);
		os_timer_init(&m_pair_timer, os_timer_pair_cb, NULL);


    pmu_port_wakeup_func_set(K2_BUTTON_PORT, K2_BUTTON_BITS);
    pmu_port_wakeup_func_set(K3_BUTTON_PORT, K3_BUTTON_BITS);
    pmu_port_wakeup_func_set(K4_BUTTON_PORT, K4_BUTTON_BITS);
    pmu_port_wakeup_func_set(K6_BUTTON_PORT, K6_BUTTON_BITS);

    LOG_INFO(button_tag, "%s\r\n", __func__);
}


uint8_t button_gpio_level_get(uint8_t port, uint32_t bit)
{
    uint8_t level = pmu_get_gpio_value((enum system_port_t)port, bit);
    //co_printf("level:%d, bit:0x%08x\r\n", level, bit);
    return level;
}

uint32_t buttons_level_status_get(uint8_t port, uint32_t bit)
{
    uint32_t levels = (1 << (port * 8 + bit));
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

__attribute__((section("ram_code"))) void button_irq_cb(uint32_t pin_value)
{
    static uint8_t last_pin_value = 0;
    
    uint32_t curr_pin_value = (pin_value & K2_BUTTON_PIN_VAL) | (pin_value & K3_BUTTON_PIN_VAL)  |
                              (pin_value & K4_BUTTON_PIN_VAL)  | (pin_value & K6_BUTTON_PIN_VAL);
    
    if (curr_pin_value ^ last_pin_value)
    {
        device_param.device_sleep_cnt = 0;
        if ((device_param.device_status == DEVICE_WORK) || (device_param.device_status == DEVICE_IDLE))
        {
            button_timer_start();
            
            if (device_param.device_status == DEVICE_IDLE)
            {
                user_event_send(USER_EVT_EXIT_IDLE, NULL, 0);
            }
        }
        else if (device_param.device_status == DEVICE_SLEEP)
        {
            user_event_send(USER_EVT_EXIT_SLEEP, NULL, 0);
        }
        
        last_pin_value = curr_pin_value;
    }
}

void button_callback(Button_t btn, PressEvent event, uint8_t repeat)
{
    /*
	* bit7,bit6:    0x80 最后是左键按下，0x40 最后是右键按下
	* bit1:  1 右键按下，0 右键释放
	* bit0:  1 左键按下，0 左键释放
	byte=0x43 最后是左键按下且同时长按，byte=0x83 最后是右键按下且同时长按
	*/
    static uint16_t right_long_press_cnt = 0;
		static uint16_t middle_long_press_cnt = 0;
		static uint16_t k4_cfg_reset_cnt = 0;
		static uint8_t pair_flag=0;
		static uint8_t hold_flag=0;

	work_mode_led_activity();   /* 活动感知灯效: 任意按键事件亮灯并重新计时静止60s灭 */
  if (btn == k2_button)//num2
	{
		switch ((uint8_t)event)
		{
			case PRESS_DOWN:
				printf("k2 down\r\n");
				read_fl(1);
				if(macro_btn.button_fun == 0xff){
						cloud_key_send(0x1e, 0);   /* 按键1: 输出'1' */
				}
				else if(macro_btn.button_fun == 0){				
						hid_mouse_param.click |= macro_btn.key_value;
						user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}else if(macro_btn.button_fun == 1){
						macro_function(macro_btn.action_max);
				}
							
				break;

			case PRESS_UP:
				printf("k2 up\r\n");
				if(macro_btn.button_fun == 0xff){
						cloud_key_send(0, 0);
				}
				else if(macro_btn.button_fun == 0){
					hid_mouse_param.click &= (~macro_btn.key_value);
					user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}
				if(pair_flag == 0x03)
				{
					os_timer_start(&m_pair_timer, 500, false);
				}
				if(pair_flag & 0x01)
					pair_flag &= (~0x01);
				right_long_press_cnt = 0;
				break;


			//K2+K3一起长按约1.5秒后松开进入配对模式(换新MAC广播)
			case LONG_PRESS_HOLD:
				right_long_press_cnt++;
				if(right_long_press_cnt == 150){
					pair_flag |= 0x01;
					printf("k2 pair hold\r\n");
				}
				if(pair_flag == 0x03){
					if (device_param.mode != WORK_USB_MODE)
					{
						work_mode_led_start_fast_repeat();
					}
				}
				break;
		}
	}

	if (btn == k3_button)//num3
	{
        
		switch ((uint8_t)event)
		{
			case PRESS_DOWN:
				printf("k3 down\r\n");
				read_fl(2);
				if(macro_btn.button_fun == 0xff){
						cloud_key_send(0x1f, 0);   /* 按键2: 输出'2' */
				}
				else if(macro_btn.button_fun == 0){
					
						hid_mouse_param.click |= macro_btn.key_value;
						user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}else if(macro_btn.button_fun == 1){
						macro_function(macro_btn.action_max);
				}

				break;

			case PRESS_UP:
				printf("k3 up\r\n");
				if(macro_btn.button_fun == 0xff){
						cloud_key_send(0, 0);
				}
				else if(macro_btn.button_fun == 0){
					hid_mouse_param.click &= (~macro_btn.key_value);
					user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}
				if(pair_flag == 0x03)
				{
					os_timer_start(&m_pair_timer, 500, false);
				}
				if(pair_flag & 0x02)
					pair_flag &= (~0x02);
				middle_long_press_cnt = 0;
				break;

			case LONG_PRESS_HOLD:
				middle_long_press_cnt++;
				if(middle_long_press_cnt == 150){
					pair_flag |= 0x02;
					printf("k3 pair hold\r\n");
				}
				if(pair_flag == 0x03){
					if (device_param.mode != WORK_USB_MODE)
					{
						work_mode_led_start_fast_repeat();
					}
				}
				break;
		}
	}
    
	if (btn == k4_button)//enter
	{
  	switch ((uint8_t)event)
		{
			case PRESS_DOWN:
				printf("k4 down\r\n");
				read_fl(3);
				if(macro_btn.button_fun == 0xff){
						cloud_key_send(0x28, 0);
				}
				else if(macro_btn.button_fun == 0){
					
						hid_mouse_param.click |= macro_btn.key_value;
						user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}else if(macro_btn.button_fun == 1){
						macro_function(macro_btn.action_max);
				}

				break;

			case PRESS_UP:
				printf("k4 up\r\n");
				k4_cfg_reset_cnt = 0;
				if(macro_btn.button_fun == 0xff){
					cloud_key_send(0, 0);
				}
				else if(macro_btn.button_fun == 0){
					hid_mouse_param.click &= (~macro_btn.key_value);
					user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}
				break;

			/* 长按K4约3秒: 清除全部按键配置, 恢复K2/K3/K4=1/2/Enter(处理改键残留) */
			case LONG_PRESS_HOLD:
				k4_cfg_reset_cnt++;
				if(k4_cfg_reset_cnt == 300){
					printf("k4 cfg reset\r\n");
					button_cfg_factory_reset();
				}
				break;

			case SINGLE_CLICK:
				printf("k4 single\r\n");
				//device_key_send(0x31);
				//device_key_send(0x32);
				break;
			
			case DOUBLE_CLICK:
				printf("k4 double\r\n");
				//device_key_send(0x33);
				//device_key_send(0x34);
				break;
		}
	}

	if (btn == k6_button)   /* 旋钮按压键: 长按语音/弹网址, 老代码逻辑 */
	{
		switch ((uint8_t)event)
		{
			case PRESS_DOWN:
				printf("k6 down\r\n");
				break;

			case PRESS_UP:
				printf("k6 up\r\n");
				if (smart_long_press_flag == 1)
				{
          dmic_stop();
					device_key_send(0x22);
					smart_long_press_flag = 0;
				}
				break;

			case LONG_PRESS_START:

				printf("k6 start\r\n");
				printf("app_onoff:%d\r\n",app_onoff);
				if(app_onoff == 1){
					if ((m_conn_index != BLE_CONN_INDEX_INVALID)  && (smart_long_press_flag == 0))
					{
						device_key_send(0x21);
						smart_long_press_flag = 1;
						dmic_start();
					}
				}else{
					user_url_send();
				}
				break;

		}
	}

}

#endif
