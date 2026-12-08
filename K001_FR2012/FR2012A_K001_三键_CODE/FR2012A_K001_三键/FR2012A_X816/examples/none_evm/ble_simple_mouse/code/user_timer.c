#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *timer_tag = "timer";

uint8_t time0_cnt=0;

extern uint8_t link_success_flag;

static os_timer_t os_timer_1s_task;
static void os_timer_1s_task_cb(void *arg);

static os_timer_t os_timer_10s_task;
static void os_timer_10s_task_cb(void *arg);

extern os_timer_t m_url_send_timer;
extern void url_send_timer_handle(void *arg);

static os_timer_t os_timer_cail;
static void os_timer_cail_cb(void *arg);

static bool mouse_timer_status = false; // true:定时器已打开 false:定时器已关闭

void user_timer_init(void)
{
    os_timer_init(&os_timer_1s_task, os_timer_1s_task_cb, NULL);
    os_timer_init(&os_timer_10s_task, os_timer_10s_task_cb, NULL);
    os_timer_init(&m_url_send_timer, url_send_timer_handle, NULL);
    os_timer_init(&os_timer_cail, os_timer_cail_cb, NULL);
    macro_timer_init();
    os_timer_start(&os_timer_1s_task, 1000, true);
    /* 周期电量采样(221同款): 充电时上位机可见电量上升, 会话中电量实时刷新 */
    os_timer_start(&os_timer_10s_task, 10000, true);
}

void user_timer_deinit(void)
{
    os_timer_stop(&os_timer_1s_task);
    os_timer_stop(&os_timer_10s_task);
}

static void os_timer_10s_task_cb(void *arg)
{
    bat_adc_get();
}

static void os_timer_1s_task_cb(void *arg)
{
    if (device_param.mouse_type == TWO_CHANNEL)
    {
        /* USB插拔兜底: usb_ready为高时每秒直接调用老代码的USB检测(usb_in_pin_irq_cb, PA6电平),
           拔出边沿中断丢失时也能恢复, 防止模式卡在USB模式导致蓝牙和配对不可用 */
        if (usb_ready_status_get() == true)
        {
            usb_in_pin_irq_cb();
        }

        if (usb_ready_status_get() == false)
        {
            mode_select_pin_read();
        }
    }
    user_sleep_monitor();
    user_wdt_feed();
    btn_cfg_guard_tick(); /* 按键配置保护窗秒减 */
}

static void os_timer_cail_cb(void *arg)
{
    /* RC calibration start. Ensure the accuracy of sleep wake time */
    pmu_calibration_start(PMU_CALI_SEL_RCLFOSC, LP_RC_CALIB_CNT);
}

void mouse_timer_start(void)
{
    /* 开启定时器前工作前，先初始化SensorIO并同步时钟 */
    sensor_gpio_cpu_init();
    sensor_sync_clk();

    {
        __SYSTEM_TIMER_CLK_ENABLE();
        
        timer_init(Timer0, system_get_clock_config()*1000, TIMER_DIV_NONE);
        timer_start(Timer0);
        
        timer_int_clear(Timer0);
        NVIC_EnableIRQ(TIMER0_IRQn);
        NVIC_SetPriority(TIMER0_IRQn, 4);
        
        os_timer_start(&os_timer_cail, 100, true);
        
        system_nosleep_evt_set(SYSTEM_NOSLEEP_TIMER0, true);
    }
    if (device_param.mode <= WORK_BT_END_MODE)
    {
        
        /* RTC会进入睡眠，在进入睡眠前先将Sensor管脚配置成PMU模式稳定电平 */
        sensor_gpio_pmu_init();

        rtc_init();
        rtc_AlarmStart_ms(AlARM_A, 8);
        
        LOG_INFO(timer_tag, "mouse rtc start\r\n");
    }
    
    mouse_timer_status = true;
    rf_nb_report = BLE_STACK_TX_BUFFER_CNT;
}

void mouse_timer_stop(void)
{
    rtc_AlarmDisable(AlARM_A);
    timer_stop(Timer0);
    os_timer_stop(&os_timer_cail);
    system_nosleep_evt_set(SYSTEM_NOSLEEP_TIMER0, false);
    
    mouse_timer_status = false;
    rf_nb_report = BLE_STACK_TX_BUFFER_CNT;
    
    LOG_INFO(timer_tag, "%s\r\n", __func__);
}

bool mouse_timer_status_get(void)
{
    return mouse_timer_status;
}

__attribute__((section("ram_code"))) void timer0_isr(void)
{
		if(link_success_flag) {
			time0_cnt++;
			
			if(time0_cnt == device_param.curr_report_rate){
				time0_cnt = 0;
				user_event_send(USER_EVT_SENSOR_TX, NULL, NULL);
				//user_sensor_timer_sampling();
			}
		}
		timer_int_clear(Timer0);
}

__attribute__((section("ram_code"))) void pmu_rtc_isr(void)
{
    if (pmu_get_isr_state() & PMU_RTC_ALMA_INT_STATUS)
    {
        user_sensor_rtc_sampling();
        pmu_clear_isr_state(PMU_RTC_ALMA_INT_CLR);
        rtc_AlarmUpdate_ms(AlARM_A, 8);
    }
}
