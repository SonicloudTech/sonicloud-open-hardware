#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *gpio_tag = "gpio";

#define IS_RF_MODE		(pmu_get_gpio_value(RF_SELECT_DETECT_PORT, RF_SELECT_DETECT_BIT) == 0)
#define IS_BT_MODE		(pmu_get_gpio_value(BT_SELECT_DETECT_PORT, BT_SELECT_DETECT_BIT) == 0)

static void mode_detect_pin_init(void)
{
    /* PA7/PB1: 三模开关检测输入, 内部上拉, 兼作睡眠唤醒源(拨动开关即唤醒) */
    pmu_set_pin_to_PMU(BT_SELECT_DETECT_PORT, BT_SELECT_DETECT_BITS);
    pmu_set_pin_dir(BT_SELECT_DETECT_PORT, BT_SELECT_DETECT_BITS, GPIO_DIR_IN);
    pmu_set_pin_pull(BT_SELECT_DETECT_PORT, BT_SELECT_DETECT_BITS, GPIO_PULL_UP);
    pmu_port_wakeup_func_set(BT_SELECT_DETECT_PORT, BT_SELECT_DETECT_BITS);

    pmu_set_pin_to_PMU(RF_SELECT_DETECT_PORT, RF_SELECT_DETECT_BITS);
    pmu_set_pin_dir(RF_SELECT_DETECT_PORT, RF_SELECT_DETECT_BITS, GPIO_DIR_IN);
    pmu_set_pin_pull(RF_SELECT_DETECT_PORT, RF_SELECT_DETECT_BITS, GPIO_PULL_UP);
    pmu_port_wakeup_func_set(RF_SELECT_DETECT_PORT, RF_SELECT_DETECT_BITS);
}

void user_gpio_init(void)
{
		device_param.mouse_type = TWO_CHANNEL;
		device_param.mode = user_data.bt_mode = WORK_USB_MODE;

		mode_detect_pin_init();

		/* 上电按三模开关档位确定初始模式: PB1低=2.4G档, PA7低=BT档,
		   两脚均高(关机档由硬件电源路径断电/检测异常)时默认进BT模式, 保证设备可被搜索 */
		if (IS_RF_MODE)
		{
				device_param.mode = user_data.bt_mode = WORK_24G_MODE;
		}
		else
		{
				device_param.mode = user_data.bt_mode = WORK_BT1_MODE;
		}
		printf("switch detect PA7(BT)=%d PB1(RF)=%d mode=%d\r\n",
					 pmu_get_gpio_value(BT_SELECT_DETECT_PORT, BT_SELECT_DETECT_BIT),
					 pmu_get_gpio_value(RF_SELECT_DETECT_PORT, RF_SELECT_DETECT_BIT),
					 device_param.mode);

		/* PC0/CHARG_LED: TP4065充电状态输入(开漏,低=充电中), 上拉输入, 防悬空 */
		pmu_set_pin_to_PMU(CHARG_DETECT_PORT, CHARG_DETECT_BITS);
		pmu_set_pin_dir(CHARG_DETECT_PORT, CHARG_DETECT_BITS, GPIO_DIR_IN);
		pmu_set_pin_pull(CHARG_DETECT_PORT, CHARG_DETECT_BITS, GPIO_PULL_UP);
		printf("charg(PC0)=%d\r\n", pmu_get_gpio_value(CHARG_DETECT_PORT, CHARG_DETECT_BIT));

		pmu_port_wakeup_func_set(USB_IN_DETECT_PORT, USB_IN_DETECT_BITS);
    pmu_set_pin_pull(USB_IN_DETECT_PORT, USB_IN_DETECT_BITS, GPIO_PULL_NONE);
}

void mode_select_pin_read(void)
{
    /* 三模开关(每1s轮询), 仅响应明确的低电平检测: PB1低=切2.4G档, PA7低=切BT档,
       双高(拨动过渡/关机档)不动作, 保持当前模式;
       模式已正确但广播未开(ble_status==BLE_IDLE)时补开广播, 自愈USB拔出等场景 */
    if (IS_RF_MODE)
    {
        if (device_param.mode != WORK_24G_MODE)
        {
            printf("mode switch -> 2.4G\r\n");
            device_param.mode = WORK_24G_MODE;
            device_mode_select(WORK_24G_MODE);
        }
        else if (device_param.ble_status == BLE_IDLE)
        {
            printf("adv recover -> 2.4G\r\n");
            sp_start_adv();
        }
    }
    else if (IS_BT_MODE)
    {
        if (device_param.mode != WORK_BT1_MODE)
        {
            printf("mode switch -> BT\r\n");
            device_param.mode = WORK_BT1_MODE;
            device_mode_select(WORK_BT1_MODE);
        }
        else if (device_param.ble_status == BLE_IDLE)
        {
            printf("adv recover -> BT\r\n");
            sp_start_adv();
        }
    }
}

/* 
USB插入为充电，但不能确认是否需要切换USB模式，USB模式需要在枚举中判断;
但如果已经在USB模式,拔出必须退出USB模式
*/
__attribute__((section("ram_code"))) void usb_in_pin_irq_cb(void)
{
		//printf("usb:%d\r\n",pmu_get_gpio_value(USB_IN_DETECT_PORT, USB_IN_DETECT_BIT));
    if (pmu_get_gpio_value(USB_IN_DETECT_PORT, USB_IN_DETECT_BIT) == 1)
    {
				
        if ((bat_info.status != BATTERY_CHARGE_NOW) && (bat_info.status != BATTERY_CHARGE_DONE))
        {
            // 清除低电提醒
            if (bat_info.status == BATTERY_LOW)
                lowbat_led_timer_start();
            if (bat_info.status == BATTERY_SHUTDOWN)
                user_event_send(USER_EVT_EXIT_SLEEP, NULL, 0);
            bat_info.status = BATTERY_CHARGE_NOW;
            LOG_INFO(gpio_tag, "charge in!!\r\n");
            
            // 初始化USB，监测USB是否插入，还是只是充电
            if (system_nosleep_evt_get(SYSTEM_NOSLEEP_USB) == false)
            {
                user_usb_init();
                system_nosleep_evt_set(SYSTEM_NOSLEEP_USB, true);
            }
        }
    }
    else
    {
        if ((bat_info.status == BATTERY_CHARGE_NOW) || (bat_info.status == BATTERY_CHARGE_DONE))
        {
            bat_info.status = BATTERY_NORMAL;
            LOG_INFO(gpio_tag, "charge out!!\r\n");
        }
        
        if (usb_ready_status_get() == true)
        {
            usb_ready_status_set(false);
            user_event_send(USER_EVT_USB_OUT, NULL, 0);
            LOG_INFO(gpio_tag, "USB OUT\r\n");
        }
        system_nosleep_evt_set(SYSTEM_NOSLEEP_USB, false);
    }
}

void usb_check_pin_init(void)
{
//	__SYSTEM_GPIO_CLK_ENABLE();
//	
//	GPIO_InitTypeDef GPIO_Handle;
//	
//	GPIO_Handle.Pin = GPIO_PIN_0;
//	GPIO_Handle.Mode = GPIO_MODE_INPUT;
//	GPIO_Handle.Pull = GPIO_NOPULL;
//	gpio_init(GPIO_A, &GPIO_Handle);
//	//gpio_write_pin(GPIO_A, GPIO_PIN_0, GPIO_PIN_CLEAR);
	
	pmu_set_pin_to_PMU(GPIO_PORT_A, (1 << GPIO_BIT_0) ); 
	pmu_set_pin_to_PMU(GPIO_PORT_A, (1 << GPIO_BIT_0) ); 
	pmu_set_pin_dir(GPIO_PORT_A, (1 << GPIO_BIT_0), GPIO_DIR_IN);
	pmu_set_pin_pull(GPIO_PORT_A, (1 << GPIO_BIT_0), GPIO_PULL_UP);
	//pmu_port_wakeup_func_set(GPIO_PORT_A, (1 << GPIO_BIT_0));
}


