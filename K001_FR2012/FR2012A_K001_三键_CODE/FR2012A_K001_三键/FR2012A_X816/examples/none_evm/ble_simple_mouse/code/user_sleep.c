#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_NONE)
const char *sleep_tag = "sleep";

void user_sleep_monitor(void)
{
	/* 心跳协调(修"宏撞心跳→抬起被丢→电脑卡键", 兼顾长宏期间上位机保活):
	   1) 宏回放期间降频而非禁发: 每3s一帧"保命心跳", 且仅当TX额度充裕(≥5)才发——
	      高门槛确保不挤占宏下一步的按下/抬起报文, 长宏(数秒~数十秒)期间上位机不会断流误判离线;
	   2) 非宏但额度紧张(<3)时让路一帧, 下一秒自动重试, 不会连续断流;
	   3) 宏结束/额度恢复即恢复正常每秒心跳。
	   另: 宏结束时全零报文已补发一次兜底(user_customize_button.c) */
	static uint8_t hb_macro_skip = 0;

	if (macro_is_busy())
	{
		hb_macro_skip++;
		if ((hb_macro_skip >= 3) && (simple_gatt_tx_credit_get() >= 5))
		{
			device_key_send(0x55);
			hb_macro_skip = 0;
		}
	}
	else
	{
		hb_macro_skip = 0;
		if (simple_gatt_tx_credit_get() >= 3)
			device_key_send(0x55);
	}

	/* 广播超时休眠: BT/2.4G广播态下40s内无连接/无按键/无动作即进入休眠(用户需求)。
	   计数清零点: 按键pin变化(buttons_pin_change)/连接建立与断开(GAP_EVT_SLAVE_CONNECT,
	   GAP_EVT_DISCONNECT)/旋轮与侧轮中断。休眠后K2/K3/K4/旋轮/USB插拔均为PMU唤醒源,
	   按键唤醒->EXIT_SLEEP->自动恢复广播重新计数 */
	if ((device_param.ble_status == BLE_ADV)
		&& (device_param.mode != WORK_USB_MODE))
	{
		device_param.device_sleep_cnt++;
		if (device_param.device_sleep_cnt >= 40)
		{
			device_param.device_sleep_cnt = 0;
			user_event_send(USER_EVT_ENTER_SLEEP, NULL, 0);
		}
	}
	else
	{
		device_param.device_sleep_cnt = 0;
	}
	//printf("device_sleep_cnt:%d status:%d ble:%d\r\n", device_param.device_sleep_cnt, device_param.device_status, device_param.ble_status );
//    if (device_param.is_test_mode == false)
//    {
//        if (device_param.device_status == DEVICE_WORK)
//        {
//            if (device_param.ble_status == BLE_ADV)
//            {
//                //printf("BLE_ADV device_sleep_cnt:%d\r\n", device_param.device_sleep_cnt);
//                device_param.device_sleep_cnt++;
//                if (device_param.device_sleep_cnt == DEVICE_ADV_TIME_PER_SEC)
//                    user_event_send(USER_EVT_ENTER_SLEEP, NULL, 0);
//            }
//            else if (device_param.ble_status == BLE_CONNECTED)
//            {
//                //printf("BLE_CONNECTED device_idle_cnt:%d\r\n", device_param.device_sleep_cnt);
//                device_param.device_sleep_cnt++;
//                if (device_param.device_sleep_cnt == user_data.idle_time)
//                    user_event_send(USER_EVT_ENTER_IDLE, NULL, 0);
//            }
//            
//            if (device_param.mode == WORK_USB_MODE)
//            {
//                //printf("USB device_idle_cnt:%d\r\n", device_param.device_sleep_cnt);
//                device_param.device_sleep_cnt++;
//                if (device_param.device_sleep_cnt == user_data.idle_time)
//                    user_event_send(USER_EVT_ENTER_IDLE, NULL, 0);
//            }
//        }
//        else if (device_param.device_status == DEVICE_IDLE)
//        {
//            if (device_param.mode != WORK_USB_MODE)
//            {
//                //printf("BLE_CONNECTED device_sleep_cnt：%d\r\n", device_param.device_sleep_cnt);
//                device_param.device_sleep_cnt++;
//                if (device_param.device_sleep_cnt == user_data.sleep_time*60)
//                    user_event_send(USER_EVT_ENTER_SLEEP, NULL, 0);
//            }
//        }
//    }
}
