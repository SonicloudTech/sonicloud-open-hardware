#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *task_tag = "task";

hid_mouse_param_t hid_mouse_param;

static uint16_t user_task_id;

extern uint8_t link_success_flag;

static int user_task_func(os_event_t *param)
{
    switch(param->event_id)
    {
			
				case USER_EVT_QDEC_TX:
				case USER_EVT_BUTTON_TX:
        {
							hid_mouse_value_send(hid_mouse_param.click,
									hid_mouse_param.delta_x,
									hid_mouse_param.delta_y,
									device_param.mouse_curr_wheel);
							hid_mouse_param.delta_x = 0;
							hid_mouse_param.delta_y = 0;
							device_param.mouse_curr_wheel = 0;
							device_param.device_sleep_cnt = 0;
							device_param.device_status = DEVICE_WORK;
				}break;
				
				case USER_EVT_SENSOR_TX:
					//printf("!");
					if (sensor_get_motion(&hid_mouse_param.delta_x, &hid_mouse_param.delta_y) == 1)
            {
               //co_printf("delta_x:%d, delta_y:%d\r\n", hid_mouse_param.delta_x, hid_mouse_param.delta_y);
                hid_mouse_value_send(hid_mouse_param.click,
                                     hid_mouse_param.delta_x,
                                     hid_mouse_param.delta_y,
                                    device_param.mouse_curr_wheel);
                hid_mouse_param.delta_x = 0;
                hid_mouse_param.delta_y = 0;
								device_param.mouse_curr_wheel = 0;
								device_param.device_sleep_cnt = 0;
								device_param.device_status = DEVICE_WORK;
            }
					break;
				
        case USER_EVT_MOUSE_SEND:
        {
            if ((device_param.mode == WORK_USB_MODE) && (usb_suspend_status_get() == true))
            {
                if (device_param.mouse_curr_button == 0x00) // PRESS_UP
                {
                    usb_resume_signal_send();
                }
            }
            else
            {
                uint8_t mouse_buff[20];
                uint8_t buff_index = 0;
                
                mouse_buff[buff_index++] = device_param.mouse_curr_button;
                mouse_buff[buff_index++] = 0x00;
                mouse_buff[buff_index++] = 0x00;
                mouse_buff[buff_index++] = 0x00;
                mouse_buff[buff_index++] = 0x00;
                mouse_buff[buff_index++] = 0x00;
                mouse_buff[buff_index++] = device_param.mouse_curr_wheel;
                mouse_buff[buff_index++] = device_param.mouse_curr_side_wheel;
                device_param.mouse_curr_wheel = 0;
                device_param.mouse_curr_side_wheel = 0;
                
									if (device_param.mode == WORK_24G_MODE)
											simple_gatt_mouse_report_notify((uint8_t *)&mouse_buff[0], sizeof(mouse_buff));
									else if (device_param.mode <= WORK_BT_END_MODE)
											hid_mouse_old_report((uint8_t *)&mouse_buff[0]);
									else
											usb_hid_endpoint1_report_set(2, (uint8_t *)&mouse_buff[0]);
							
							
                if (device_param.mode == WORK_24G_MODE)
                    simple_gatt_mouse_report_notify(mouse_buff, buff_index);
                else if (device_param.mode <= WORK_BT_END_MODE)
                    hid_mouse_report(mouse_buff);
                else
                    usb_hid_endpoint1_report_set(1, mouse_buff);
            }
        } break;
                
        case USER_EVT_USB_IN:
        {
						LOG_INFO(task_tag, "USER_EVT_USB_IN\r\n");
            if (device_param.device_status == DEVICE_IDLE)
                user_event_send(USER_EVT_EXIT_IDLE, NULL, 0);
            if (device_param.device_status == DEVICE_SLEEP)
                user_event_send(USER_EVT_EXIT_SLEEP, NULL, 0);
						device_param.mode = WORK_USB_MODE;
            device_mode_select(WORK_USB_MODE);
						link_success_flag = 1;
						m_conn_index = 1;
						btn_cfg_guard_start(); /* USB插入同样进保护窗: 上位机经USB自动同步也会抹配置 */
						device_param.curr_report_rate=2;
        } break;
        
        case USER_EVT_USB_OUT:
        {
						LOG_INFO(task_tag, "USER_EVT_USB_OUT\r\n");
            if (device_param.device_status == DEVICE_IDLE)
                user_event_send(USER_EVT_EXIT_IDLE, NULL, 0);
						device_param.mode = user_data.bt_mode;
						printf("mode:%d\r\n",device_param.mode);
            /* 恢复老代码调用: USB拔出后重启无线模式广播(否则蓝牙/2.4G无广播不可连) */
            device_mode_select(device_param.mode);
            device_param.keyboard_led = 0x00;
            device_param.central_system = UNKNOWN_SYSTEM;
						link_success_flag = 0;
						m_conn_index = BLE_CONN_INDEX_INVALID;
						if(device_param.mode == WORK_24G_MODE)
							device_param.curr_report_rate=4;
						else
							device_param.curr_report_rate = 8;
        } break;
        
        case USER_EVT_APP_RX:
            ble_rx_data_cope(param->param, param->param_len);
            break;
        
        case USER_EVT_BLE_DISCONNECT:
            // USB模式下可能会触发蓝牙断连事件，这里不能关掉定时器
            if (device_param.mode != WORK_USB_MODE)
            {
                //mouse_timer_stop();
            }
            dmic_stop();
            break;
            
        case USER_EVT_ENTER_IDLE:
        {
            LOG_INFO(task_tag, "USER_EVT_ENTER_IDLE\r\n");
            device_param.device_sleep_cnt = 0;
            device_param.device_status = DEVICE_IDLE;
            
        } break;
        
        case USER_EVT_EXIT_IDLE:
        {
            LOG_INFO(task_tag, "USER_EVT_EXIT_IDLE\r\n");
            device_param.device_sleep_cnt = 0;
            device_param.device_status = DEVICE_WORK;
            
            /* 这里先读取一个点抛弃掉，防止唤醒后突然来一个比较大的XY数据 */
            int8_t delta_x = 0, delta_y = 0;
            sensor_get_motion(&delta_x, &delta_y);
        } break;
        
        case USER_EVT_ENTER_SLEEP:
        {
            LOG_INFO(task_tag, "USER_EVT_ENTER_SLEEP\r\n");
            device_param.device_sleep_cnt = 0;
            device_param.device_status = DEVICE_SLEEP;
						//right_button_deint();
            //sensor_powerdown();
            user_timer_deinit();
            user_wheel_deinit();
            user_side_wheel_deinit();
            user_wdt_disable();
            user_led_all_off();
						mouse_timer_stop();
						adc_deinit();
            // 关闭蓝牙
            device_param.ble_status = BLE_IDLE;
            if (gap_get_connect_status(0) == true)
							gap_disconnect_req(0);
						else
							gap_stop_advertising();
						system_sleep_enable();
				} break;
        
        case USER_EVT_EXIT_SLEEP:
        {
            if (bat_info.status != BATTERY_SHUTDOWN)
            {
                LOG_INFO(task_tag, "USER_EVT_EXIT_SLEEP\r\n");
                device_param.device_sleep_cnt = 0;
                device_param.device_status = DEVICE_WORK;
                //right_button_int();
								/* K001三键键盘引脚冲突修正: PC6/PC7/PB1为按键和三模开关(Sensor占用),
								   PA2为幻彩灯数据(LED模块占用), 均不再初始化; 旋钮PD0/PD3恢复正常初始化 */
								//user_sensor_init();
								//user_led_init();
                //mouse_timer_start();
                user_timer_init();
                user_wheel_init();
                user_side_wheel_init();
                user_wdt_enable();
                //first_get_adc_data();

								system_sleep_disable();
                if (user_data.bt_mode != WORK_USB_MODE)
                {
                    sp_start_adv();;
                }
            }
        } break;
    }

    return EVT_CONSUMED;
}

void user_task_init(void)
{
    user_task_id = os_task_create(user_task_func);
}

void user_event_send(uint8_t event, uint8_t * param, uint8_t len)
{
    os_event_t user_event;

    user_event.event_id = event;
    user_event.src_task_id = user_task_id;
    user_event.param = param;
    user_event.param_len = len;

    os_msg_post(user_task_id, &user_event);
}
