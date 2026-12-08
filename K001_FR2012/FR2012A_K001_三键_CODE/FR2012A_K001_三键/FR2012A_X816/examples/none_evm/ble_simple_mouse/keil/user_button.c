#include "include.h"

#if(BUTTON_GND)
static const char *app_tag = "button";
static os_timer_t m_pair_timer;

uint8_t mouse_buff[4];
uint8_t tx_buff[16]={0x0a,0x00,0x99};

bool AI_mode_flag;
const Btn_init_attr attr1 =
{
	.GPIOx = A_BUTTON_PORT,
	.GPIO_PIN_x = LEFT_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP,LONG_PRESS_START},
	.event_num = THREE,
	.active_level = 0,
};

const Btn_init_attr attr2 =
{
	.GPIOx = B_BUTTON_PORT,
	.GPIO_PIN_x = MIDDLE_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_HOLD,LONG_PRESS_START},
	.event_num = FOUR,
	.active_level = 0,
};

const Btn_init_attr attr3 =
{
	.GPIOx = C_BUTTON_PORT,
	.GPIO_PIN_x = RIGHT_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP,LONG_PRESS_START},
	.event_num = THREE,
	.active_level = 0,
};

const Btn_init_attr attr4 =
{
	.GPIOx = C_BUTTON_PORT,
	.GPIO_PIN_x = SMART_BUTTON_BIT,
	.event =  {PRESS_DOWN, PRESS_UP, LONG_PRESS_START},
	.event_num = THREE,
	.active_level = 0,
};

const Btn_init_attr attr5 =
{
	.GPIOx = C_BUTTON_PORT,
	.GPIO_PIN_x = VOICE_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_START},
	.event_num = THREE,
	.active_level = 0,
};

const Btn_init_attr attr6 =
{
	.GPIOx = A_BUTTON_PORT,
	.GPIO_PIN_x = M_BUTTON_BIT,
	.event = {PRESS_DOWN, PRESS_UP, LONG_PRESS_START},
	.event_num = THREE,
	.active_level = 0,
};

const Btn_init_attr attr7 =
{
	.GPIOx = A_BUTTON_PORT,
	.GPIO_PIN_x = MODE_BUTTON_BIT,
	.event = {PRESS_UP, SINGLE_CLICK, LONG_PRESS_HOLD,DOUBLE_CLICK},
	.event_num = FOUR,
	.active_level = 0,
};

//const Btn_init_attr attr8 =
//{
//	.GPIOx = C_BUTTON_PORT,
//	.GPIO_PIN_x = DPI_BUTTON_BIT,
//	.event = {PRESS_UP},
//	.event_num = ONE,
//	.active_level = 0,
//};
Button_t left_button, middle_button, right_button, smart_button, voice_button, m_button, mode_button, dpi_button;


uint8_t smart_long_press_flag = 0;
uint8_t voice_long_press_flag = 0;
uint8_t m_long_press_flag = 0;
uint8_t meeting_single_flag=0;
uint8_t meeting_mode=0;

static uint8_t button_timer_status = 0;
static volatile uint32_t button_press_status = 0;
static uint8_t voice_single_start_flag = 0;

static os_timer_t m_button_timer;

static void button_timer_handle(void *arg);
uint8_t change_pair_flag = 0;


//static void pair_func(void *arg)
//{
//   if(g_device_param.mouse_mode != WORK_USB_MODE) {
//	printf("[button]pair_button LONG_PRESS_START\r\n");
//	work_mode_led_start_fast_repeat();
//	os_timer_stop(&m_task_10s_timer);
//	if(g_device_param.mouse_mode == WORK_2_4G_MODE)
//	{
//		printf("[button]Pairing 2.4G Mode\r\n");
//		//gap_address_set(&user_data.peer_addr);
//		g_device_param.is_2_4g_pairing = true;
//		
//		if (curr_conn_index_get() == BLE_CONN_INDEX_INVALID)
//			gap_stop_advertising();
//		else
//			gap_disconnect_req(curr_conn_index_get());
//	}
//	else if(g_device_param.mouse_mode == WORK_BT1_MODE)
//	{
//		printf("[button]Pairing BLE Mode\r\n");
////		mac_addr_t addr;	
//		gap_bond_manager_delete_all();
//		user_data.peer_addr2.addr[0] += 1;
//		gap_address_set(&user_data.peer_addr2, BLE_ADDR_TYPE_PUBLIC);
////		memcpy(&addr, &user_data.peer_addr2, sizeof(mac_addr_t));
////		printf("[PAIR]MAC: %02X:%02X:%02X:%02X:%02X:%02X\r\n", addr.addr[5], addr.addr[4], addr.addr[3], addr.addr[2], addr.addr[1], addr.addr[0]);
//			
//		if (curr_conn_index_get() == BLE_CONN_INDEX_INVALID)
//			gap_stop_advertising();		
//		else
//			gap_disconnect_req(curr_conn_index_get());
//			
//		user_data_storage_do(true);
//	}
//	else 
//	{
//	  	printf("[button]Pairing BLE Mode\r\n");
////		mac_addr_t addr;	
//		gap_bond_manager_delete_all();
//		user_data.peer_addr3.addr[0] += 1;
//		gap_address_set(&user_data.peer_addr3, BLE_ADDR_TYPE_PUBLIC);
////		memcpy(&addr, &user_data.peer_addr2, sizeof(mac_addr_t));
////		printf("[PAIR]MAC: %02X:%02X:%02X:%02X:%02X:%02X\r\n", addr.addr[5], addr.addr[4], addr.addr[3], addr.addr[2], addr.addr[1], addr.addr[0]);
//			
//		if (curr_conn_index_get() == BLE_CONN_INDEX_INVALID)
//			gap_stop_advertising();		
//		else
//			gap_disconnect_req(curr_conn_index_get());
//			
//		user_data_storage_do(true);
//	}
//}
//}

void change_mode(void)
{
	work_mode_led_close_repeat();
//	change_pair_flag = 1;

	if(g_device_param.mouse_mode == WORK_BT1_MODE)
	{
		g_device_param.mouse_mode = WORK_2_4G_MODE;
		user_data.bt_mode=0;
		printf("[button]Pairing BLE2 Mode\r\n");
		mac_addr_t addr;
		gap_address_set(&user_data.peer_addr2, BLE_ADDR_TYPE_PUBLIC);
		memcpy(&addr, &user_data.peer_addr2, sizeof(mac_addr_t));
		printf("[PAIR]MAC: %02X:%02X:%02X:%02X:%02X:%02X\r\n", addr.addr[5], addr.addr[4], addr.addr[3], addr.addr[2], addr.addr[1], addr.addr[0]);
	}
//	else if(g_device_param.mouse_mode == WORK_BT2_MODE)
//	{
//		g_device_param.mouse_mode = WORK_2_4G_MODE;
//		user_data.bt_mode=0;
//		printf("[button]Pairing 24G Mode\r\n");
//		mac_addr_t addr;
//		gap_address_set(&user_data.peer_addr, BLE_ADDR_TYPE_PUBLIC);
//		memcpy(&addr, &user_data.peer_addr, sizeof(mac_addr_t));
//		printf("[PAIR]MAC: %02X:%02X:%02X:%02X:%02X:%02X\r\n", addr.addr[5], addr.addr[4], addr.addr[3], addr.addr[2], addr.addr[1], addr.addr[0]);
//	}
	else
	{
		g_device_param.mouse_mode = WORK_BT1_MODE;
		user_data.bt_mode=1;
		printf("[button]Pairing BLE1 Mode\r\n");
		mac_addr_t addr;
		gap_address_set(&user_data.peer_addr2, BLE_ADDR_TYPE_PUBLIC);
		memcpy(&addr, &user_data.peer_addr2, sizeof(mac_addr_t));
		printf("[PAIR]MAC: %02X:%02X:%02X:%02X:%02X:%02X\r\n", addr.addr[5], addr.addr[4], addr.addr[3], addr.addr[2], addr.addr[1], addr.addr[0]);
	}

	user_data_storage_do(true);
	if (curr_conn_index_get() == BLE_CONN_INDEX_INVALID)
		gap_stop_advertising();		
	else
		gap_disconnect_req(curr_conn_index_get());
}

void right_AI_key(void) {
  pmu_set_pin_to_PMU(A_BUTTON_PORT, MODE_BUTTON_PIN | M_BUTTON_PIN);
	pmu_set_pin_dir(A_BUTTON_PORT, MODE_BUTTON_PIN | M_BUTTON_PIN, GPIO_DIR_IN);
	pmu_set_pin_pull(A_BUTTON_PORT, MODE_BUTTON_PIN | M_BUTTON_PIN, GPIO_PULL_UP);
  pmu_port_wakeup_func_set(A_BUTTON_PORT, MODE_BUTTON_PIN | M_BUTTON_PIN);
}

void right_AI_kespeel(void) {

	  pmu_port_wakeup_func_clear(A_BUTTON_PORT, MODE_BUTTON_PIN | M_BUTTON_PIN);
    pmu_set_pin_to_PMU(A_BUTTON_PORT, MODE_BUTTON_PIN | M_BUTTON_PIN);
    pmu_set_pin_dir(A_BUTTON_PORT, MODE_BUTTON_PIN | M_BUTTON_PIN, GPIO_DIR_IN);
    pmu_set_pin_pull(A_BUTTON_PORT, MODE_BUTTON_PIN | M_BUTTON_PIN, GPIO_PULL_DOWN);
}

void user_button_init(void)
{ 
  pmu_set_pin_to_PMU(A_BUTTON_PORT, LEFT_BUTTON_PIN  | M_BUTTON_PIN | MODE_BUTTON_PIN);
	pmu_set_pin_dir(A_BUTTON_PORT,  LEFT_BUTTON_PIN   | M_BUTTON_PIN | MODE_BUTTON_PIN , GPIO_DIR_IN);
	pmu_set_pin_pull(A_BUTTON_PORT, LEFT_BUTTON_PIN   | M_BUTTON_PIN | MODE_BUTTON_PIN, GPIO_PULL_UP);
  pmu_port_wakeup_func_set(A_BUTTON_PORT, LEFT_BUTTON_PIN  | M_BUTTON_PIN | MODE_BUTTON_PIN );
	
	pmu_set_pin_to_PMU(C_BUTTON_PORT, SMART_BUTTON_PIN | RIGHT_BUTTON_PIN | VOICE_BUTTON_PIN  );
	pmu_set_pin_dir(C_BUTTON_PORT, SMART_BUTTON_PIN | RIGHT_BUTTON_PIN | VOICE_BUTTON_PIN , GPIO_DIR_IN);
	pmu_set_pin_pull(C_BUTTON_PORT,  SMART_BUTTON_PIN | RIGHT_BUTTON_PIN | VOICE_BUTTON_PIN , GPIO_PULL_UP);
  pmu_port_wakeup_func_set(C_BUTTON_PORT,  SMART_BUTTON_PIN | RIGHT_BUTTON_PIN | VOICE_BUTTON_PIN);
	
	
	
	pmu_set_pin_to_PMU(B_BUTTON_PORT, MIDDLE_BUTTON_PIN );
	pmu_set_pin_dir(B_BUTTON_PORT, MIDDLE_BUTTON_PIN, GPIO_DIR_IN);
	pmu_set_pin_pull(B_BUTTON_PORT, MIDDLE_BUTTON_PIN, GPIO_PULL_UP);
  pmu_port_wakeup_func_set(B_BUTTON_PORT, MIDDLE_BUTTON_PIN);
    
	left_button = button_init(&attr1);
	middle_button = button_init(&attr2);
	right_button = button_init(&attr3);
	smart_button = button_init(&attr4);
	voice_button = button_init(&attr5);
	m_button = button_init(&attr6);
	mode_button = button_init(&attr7);
//dpi_button = button_init(&attr8);
	
  os_timer_init(&m_button_timer, button_timer_handle, NULL);
//	os_timer_init(&m_pair_timer,pair_func,NULL);
	printf("user_button_init\r\n");
}

static void button_timer_handle(void *arg)
{
	button_ticks();
}

uint8_t button_press_status_get(uint32_t port, uint8_t bit)
{
    return pmu_get_gpio_value((enum system_port_t)port, bit);
}

void button_timer_start(void)
{

	if (button_timer_status == 0)
	{
		os_timer_start(&m_button_timer, TICKS_INTERVAL, true);
		button_timer_status = 1;
	}
}

void button_timer_stop(void)
{
	if (button_timer_status == 1)
	{
		os_timer_stop(&m_button_timer);
		button_timer_status = 0;
	}
}

void button_change_event(uint32_t pin_value)
{
    static uint32_t curr_button_status = 0;  

   // ÖÐ¼ü
    if ((pin_value & MIDDLE_BUTTON_GPIO) == 0 && (curr_button_status & MIDDLE_BUTTON_GPIO ) == 0)
    {
        curr_button_status |= MIDDLE_BUTTON_GPIO;
        button_timer_start();
        //printf("middle press down\r\n");
    }
    else if ((pin_value & MIDDLE_BUTTON_GPIO) == MIDDLE_BUTTON_GPIO && (curr_button_status & MIDDLE_BUTTON_GPIO ) == MIDDLE_BUTTON_GPIO)
    {
        curr_button_status &= ~MIDDLE_BUTTON_GPIO;
        //printf("middle press up\r\n");
    } 
   
 // ×ó¼ü
    if ((pin_value & LEFT_BUTTON_GPIO) == 0 && (curr_button_status & LEFT_BUTTON_GPIO ) == 0)
    {
        curr_button_status |= LEFT_BUTTON_GPIO;
        button_timer_start();
        //printf("left press down\r\n");
    }
    else if ((pin_value & LEFT_BUTTON_GPIO) == LEFT_BUTTON_GPIO && (curr_button_status & LEFT_BUTTON_GPIO ) == LEFT_BUTTON_GPIO)
    {
        curr_button_status &= ~LEFT_BUTTON_GPIO;
        //printf("left press up\r\n");
    }  

 // ÓÒ¼ü
    if ((pin_value & RIGHT_BUTTON_GPIO) == 0 && (curr_button_status & RIGHT_BUTTON_GPIO ) == 0)
    {
        curr_button_status |= RIGHT_BUTTON_GPIO;
        button_timer_start();
        //printf("right press down\r\n");
    }
    else if ((pin_value & RIGHT_BUTTON_GPIO) == RIGHT_BUTTON_GPIO && (curr_button_status & RIGHT_BUTTON_GPIO ) == RIGHT_BUTTON_GPIO)
    {
        curr_button_status &= ~RIGHT_BUTTON_GPIO;
        //printf("right press up\r\n");
    }  

 //AI 
    if ((pin_value & SMART_BUTTON_GPIO) == 0 && (curr_button_status & SMART_BUTTON_GPIO ) == 0)
    {
        curr_button_status |= SMART_BUTTON_GPIO;
        button_timer_start();
      //  printf(app_tag, "MODE_BUTTON_GPIO press down\r\n");
    }
    else if ((pin_value & SMART_BUTTON_GPIO) == SMART_BUTTON_GPIO && (curr_button_status & SMART_BUTTON_GPIO ) == SMART_BUTTON_GPIO)
    {
        curr_button_status &= ~SMART_BUTTON_GPIO;
        //printf(app_tag, "MODE_BUTTON_GPIO press up\r\n");
    }  

 // Åä¶Ô
    if ((pin_value & MODE_BUTTON_GPIO) == 0 && (curr_button_status & MODE_BUTTON_GPIO ) == 0)
    {
        curr_button_status |= MODE_BUTTON_GPIO;
        button_timer_start();
      //  printf(app_tag, "MODE_BUTTON_GPIO press down\r\n");
    }
    else if ((pin_value & MODE_BUTTON_GPIO) == MODE_BUTTON_GPIO && (curr_button_status & MODE_BUTTON_GPIO ) == MODE_BUTTON_GPIO)
    {
        curr_button_status &= ~MODE_BUTTON_GPIO;
        //printf(app_tag, "MODE_BUTTON_GPIO press up\r\n");
    }  


//    if ((pin_value & DPI_BUTTON_GPIO) == 0 && (curr_button_status & DPI_BUTTON_GPIO ) == 0)
//    {
//        curr_button_status |= DPI_BUTTON_GPIO;
//        button_timer_start();
//      //  printf(app_tag, "MODE_BUTTON_GPIO press down\r\n");
//    }
//    else if ((pin_value & DPI_BUTTON_GPIO) == DPI_BUTTON_GPIO && (curr_button_status & DPI_BUTTON_GPIO ) == DPI_BUTTON_GPIO)
//    {
//        curr_button_status &= ~DPI_BUTTON_GPIO;
//        //printf(app_tag, "MODE_BUTTON_GPIO press up\r\n");
//    }  

 // ÓïÒô
    if ((pin_value & VOICE_BUTTON_GPIO) == 0 && (curr_button_status & VOICE_BUTTON_GPIO ) == 0)
    {
        curr_button_status |= VOICE_BUTTON_GPIO;
        button_timer_start();
      //  printf(app_tag, "MODE_BUTTON_GPIO press down\r\n");
    }
    else if ((pin_value & VOICE_BUTTON_GPIO) == VOICE_BUTTON_GPIO && (curr_button_status & VOICE_BUTTON_GPIO ) == VOICE_BUTTON_GPIO)
    {
        curr_button_status &= ~VOICE_BUTTON_GPIO;
        //printf(app_tag, "MODE_BUTTON_GPIO press up\r\n");
    }  

 // M¼ü
    if ((pin_value & M_BUTTON_GPIO) == 0 && (curr_button_status & M_BUTTON_GPIO ) == 0)
    {
        curr_button_status |= M_BUTTON_GPIO;
        button_timer_start();
      //  printf(app_tag, "MODE_BUTTON_GPIO press down\r\n");
    }
    else if ((pin_value & M_BUTTON_GPIO) == M_BUTTON_GPIO && (curr_button_status & M_BUTTON_GPIO ) == M_BUTTON_GPIO)
    {
        curr_button_status &= ~M_BUTTON_GPIO;
        //printf(app_tag, "MODE_BUTTON_GPIO press up\r\n");
    }  
}
void button_callback(Button_t btn, PressEvent event, uint8_t repeat)
{
	if (btn == left_button) 
	{
		switch ((uint8_t)event)
		{
			case PRESS_DOWN:

					hid_mouse_param.click |= 0x01;
					user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);		
				break;

			case PRESS_UP:
			
					hid_mouse_param.click &= (~0x01);
					user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				break;
		}
	}
    
  if (btn == right_button)
	{
		switch ((uint8_t)event)
		{
			case PRESS_DOWN:
				//printf("fun:%d key:%d\r\n",macro_btn[1].button_fun, macro_btn[1].key_value);
				if(macro_btn[1].button_fun == 0){
					if(macro_btn[1].key_value == 0x20){
						btn_dpi_set();
					}
					
					hid_mouse_param.click |= macro_btn[1].key_value;
					user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}else if(macro_btn[1].button_fun == 1){
					macro_function(macro_btn[1].action_max, 1);
				}
				break;

			case PRESS_UP:
				if(macro_btn[1].button_fun == 0){
					hid_mouse_param.click &= (~macro_btn[1].key_value);
					user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}
				break;
		}
	}

	if (btn == middle_button)
	{
		switch ((uint8_t)event)
		{
			case PRESS_DOWN:
				//printf("fun:%d key:%d\r\n",macro_btn[2].button_fun, macro_btn[2].key_value);
				if(macro_btn[2].button_fun == 0){
					if(macro_btn[2].key_value == 0x20){
						btn_dpi_set();
					}
					
					hid_mouse_param.click |= macro_btn[2].key_value;
					user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}else if(macro_btn[2].button_fun == 1){
					macro_function(macro_btn[2].action_max, 2);
				}
				break;

			 case PRESS_UP:
				 if(macro_btn[2].button_fun == 0){
					hid_mouse_param.click &= (~macro_btn[2].key_value);
					user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				 }
				break;
		}
	}
    
	if (btn == smart_button)  //dpi
	{
		static uint8_t dpi_cnt = 0;
 		switch ((uint8_t)event)
		{
			case PRESS_DOWN:
				//device_key_send(0x01);
				//printf("fun:%d, key:%d\r\n",macro_btn[3].button_fun, macro_btn[3].key_value);
				if(macro_btn[3].button_fun == 0){
					if(macro_btn[3].key_value == 0x20){
						btn_dpi_set();
					}
					hid_mouse_param.click |= macro_btn[3].key_value;
					user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}else if(macro_btn[3].button_fun == 1){
					macro_function(macro_btn[3].action_max, 3);
				}
				break;
			
			case PRESS_UP:
				if(macro_btn[3].button_fun == 0){
					hid_mouse_param.click &= (~macro_btn[3].key_value);
					user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}
				
//			  dpi_cnt++;
//			if(dpi_cnt > 5)
//				dpi_cnt = 0;
//				sensor_dpi_init(dpi_cnt);
				printf("[button]smart_button PRESS_UP\r\n");
				break;

		}
	}

	if (btn == voice_button)//Ç°½ø¼ü
		{
	switch ((uint8_t)event)
		{
		case PRESS_DOWN:
			if(macro_btn[4].button_fun == 0){
				if(macro_btn[4].key_value == 0x20){
						btn_dpi_set();
					}
				hid_mouse_param.click |= macro_btn[4].key_value;
				user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
			}else if(macro_btn[4].button_fun == 1){
				macro_function(macro_btn[4].action_max, 4);	
			}
				break;

			case PRESS_UP:
				if(macro_btn[4].button_fun == 0){
				hid_mouse_param.click &= (~macro_btn[4].key_value);
				user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}
				break;
		}
        
   	}

	if (btn == m_button)  //ºóÍË¼ü
	{
		switch ((uint8_t)event)
		{
		case PRESS_DOWN:
			if(macro_btn[0].button_fun == 0){
				if(macro_btn[0].key_value == 0x20){
						btn_dpi_set();
				}
				hid_mouse_param.click |= macro_btn[0].key_value;
				user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
			}else if(macro_btn[0].button_fun == 1){
				macro_function(macro_btn[0].action_max, 0);	
			}
			break;

			case PRESS_UP:
				if(macro_btn[0].button_fun == 0){
					hid_mouse_param.click &= (~macro_btn[0].key_value);
					user_event_send(USER_EVT_BUTTON_TX, NULL, NULL);
				}
				break;

			
		}
	}

	if (btn == mode_button)
	{
	 static uint16_t pair_long_press_cnt = 0;
		switch ((uint8_t)event)
		{
			case PRESS_UP:
				printf("[button]pair_button PRESS_DOWN\r\n");
                pair_long_press_cnt = 0;
				break;
			
			case SINGLE_CLICK:
				printf("[btn]PAIR SINGLE\r\n");
				change_mode();
				break;

			case LONG_PRESS_HOLD:
				printf("[button]pair_button LONG_PRESS_HOLD\r\n");
        if (pair_long_press_cnt < 80)
				{
					pair_long_press_cnt++;
					if (pair_long_press_cnt == 80)
					{
						if(g_device_param.mouse_mode != WORK_USB_MODE) {
							printf("[button]pair_button LONG_PRESS_START\r\n");
							work_mode_led_start_fast_repeat();
							os_timer_stop(&m_task_10s_timer);
							if(g_device_param.mouse_mode == WORK_2_4G_MODE)
							{
								printf("[button]Pairing 2.4G Mode\r\n");
								//gap_address_set(&user_data.peer_addr);
								g_device_param.is_2_4g_pairing = true;
								
								if (curr_conn_index_get() == BLE_CONN_INDEX_INVALID)
									gap_stop_advertising();
								else
									gap_disconnect_req(curr_conn_index_get());
							}
							else if(g_device_param.mouse_mode == WORK_BT1_MODE)
							{
								printf("[button]Pairing BLE Mode\r\n");
						//		mac_addr_t addr;	
						//		gap_bond_manager_delete_all();
							//  delete_bond_info_by_local_addr(user_flash_data.peer_addr[user_flash_data.curr_mode].addr);
								delete_bond_info_by_local_addr(user_data.peer_addr2);
								user_data.peer_addr2.addr[0] += 1;
								gap_address_set(&user_data.peer_addr2, BLE_ADDR_TYPE_PUBLIC);
						//		memcpy(&addr, &user_data.peer_addr2, sizeof(mac_addr_t));
						//		printf("[PAIR]MAC: %02X:%02X:%02X:%02X:%02X:%02X\r\n", addr.addr[5], addr.addr[4], addr.addr[3], addr.addr[2], addr.addr[1], addr.addr[0]);
								user_data_storage_do(true);
								if (curr_conn_index_get() == BLE_CONN_INDEX_INVALID)
									gap_stop_advertising();		
								else
									gap_disconnect_req(curr_conn_index_get());
									

							}
							else 
							{
									printf("[button]Pairing BLE Mode\r\n");
						//		mac_addr_t addr;	
						//		gap_bond_manager_delete_all();
								delete_bond_info_by_local_addr(user_data.peer_addr3);
								user_data.peer_addr3.addr[2] += 1;
								gap_address_set(&user_data.peer_addr3, BLE_ADDR_TYPE_PUBLIC);
						//		memcpy(&addr, &user_data.peer_addr2, sizeof(mac_addr_t));
						//		printf("[PAIR]MAC: %02X:%02X:%02X:%02X:%02X:%02X\r\n", addr.addr[5], addr.addr[4], addr.addr[3], addr.addr[2], addr.addr[1], addr.addr[0]);
									user_data_storage_do(true);
								if (curr_conn_index_get() == BLE_CONN_INDEX_INVALID)
									gap_stop_advertising();		
								else
									gap_disconnect_req(curr_conn_index_get());
									
								
							}
						}
					}
				}
				break;
		}
	}
}
#endif
