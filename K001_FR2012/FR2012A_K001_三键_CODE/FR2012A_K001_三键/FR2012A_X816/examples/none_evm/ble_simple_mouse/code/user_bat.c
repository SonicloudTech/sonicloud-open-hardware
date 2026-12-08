#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_NONE)
const char *bat_tag = "bat";

/* 首次ADC换算完成前 precent 必须保持安全初值(100%): 全局零值会让
   bat_status_monitor 在加密后第一拍就误判0%电量, 发关机事件断链(手机卡"配对中") */
bat_info_t bat_info = {.status = BATTERY_NORMAL, .precent = 100};

uint8_t bat_precent_cal(uint16_t bat_voltage)
{
    static bool init_flag = false;
    static uint8_t last_percent = 0;
    static uint8_t zero_pending = 0;

    /* 电量计算移植自TL8251(AAA_battery_check.c): 单曲线线性映射, 充电时电压先做固定补偿 */
    #define BATTERY_FULL_VOLTAGE		4100
    #define BATTERY_EMPTY_VOLTAGE		3300

    /* TL8251同款充电电压补偿: TP4065充电中端电压虚高, <4150mV减80/4150~4200mV减50,
       补偿后再进线性映射(取代原双表方案) */
    if ((bat_info.status == BATTERY_CHARGE_NOW) || (bat_info.status == BATTERY_CHARGE_DONE))
    {
        if (bat_voltage < 4150)
            bat_voltage -= 80;
        else if (bat_voltage < 4200)
            bat_voltage -= 50;
    }

	uint8_t curr_precent = 0;

	if (bat_voltage >= BATTERY_FULL_VOLTAGE)
	{
		curr_precent = 100;
	}
	else if (bat_voltage <= BATTERY_EMPTY_VOLTAGE)
	{
		curr_precent = 0;
	}
	else
	{
		curr_precent = (uint8_t)((100UL * (uint32_t)(bat_voltage - BATTERY_EMPTY_VOLTAGE)) / (BATTERY_FULL_VOLTAGE - BATTERY_EMPTY_VOLTAGE));
	}

    printf("bat voltage:%dmV last:%d%% curr:%d%%\r\n", bat_voltage, last_percent, curr_precent);

    /* 电量防毛刺+解锁: 单拍异常低压(USB插拔/充电切换瞬间vbat<3250mV)会把last_percent
       拉到0, 而"放电只降不升"的保护使0%永久锁死, 上位机SN应答byte[11]恒0。
       1) 骤降到0%需连续两拍确认, 首拍视为毛刺压回原值;
       2) last已为0但电压恢复正常(>3400mV)时解除锁死, 允许跟随真实电压回升 */
    if ((last_percent == 0) && (bat_voltage > 3400))
    {
        last_percent = curr_precent;
    }
    if ((curr_precent == 0) && (last_percent > 20) && (zero_pending == 0))
    {
        zero_pending = 1;
        curr_precent = last_percent;
    }
    else if (curr_precent != 0)
    {
        zero_pending = 0;
    }

    if (init_flag == false)
    {
        last_percent = curr_precent;
        init_flag = true;
    }
    else
    {
        /* TL8251同款限速:
           充电中: 每拍最多+1%, 允许下降(涓流/小电流时电压回落跟随);
           放电中: 电量只降不升, 且每拍最多-1%(放电电压反弹与充电残留虚高都不会顶起读数) */
        if ((bat_info.status == BATTERY_CHARGE_NOW) || (bat_info.status == BATTERY_CHARGE_DONE))
        {
            if (curr_precent > last_percent + 1)
                curr_precent = last_percent + 1;
        }
        else
        {
            if (curr_precent > last_percent)
                curr_precent = last_percent;
            else if (last_percent - curr_precent > 1)
                curr_precent = last_percent - 1;
        }
    }
    
    last_percent = curr_precent;

    LOG_INFO(bat_tag, "bat curr:%d%%\r\n", curr_precent);

	return curr_precent;
}

void bat_status_monitor(void)
{
    if ((device_param.mode >= WORK_BT1_MODE) && (device_param.mode <= WORK_BT_END_MODE))
    {
        batt_gatt_notify(m_conn_index, bat_info.precent);
    }
    if (bat_info.precent <= 10)
    {
        lowbat_led_timer_start();
				if (bat_info.precent <= 5)
				{
						if (bat_info.status == BATTERY_NORMAL)
								bat_info.status = BATTERY_LOW;
						
						if (bat_info.precent == 0)
						{
								if (bat_info.status == BATTERY_LOW)
								{
										bat_info.status = BATTERY_SHUTDOWN;
										user_event_send(USER_EVT_ENTER_SLEEP, NULL, 0);
								}
						}
				}
    }
    
    if (bat_info.precent >= 15)
    {
				lowbat_led_timer_stop();
        if (bat_info.status == BATTERY_LOW)
            bat_info.status = BATTERY_NORMAL;
    }
      
    #ifdef LOG_ENABLE
    const char * bat_status_str[] = {"BATTERY_NORMAL", "BATTERY_LOW", "BATTERY_SHUTDOWN", "BATTERY_CHARGE_NOW", "BATTERY_CHARGE_DONE"};
    LOG_INFO(bat_tag, "bat status:%s\r\n",  bat_status_str[bat_info.status]);
    #endif
}
