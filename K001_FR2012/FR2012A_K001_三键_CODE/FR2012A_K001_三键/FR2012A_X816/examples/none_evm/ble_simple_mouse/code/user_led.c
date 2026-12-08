#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *led_tag = "led";

#define LED_PORT                    GPIO_PORT_D																							

#define RF_LED_PIN_BIT              GPIO_BIT_3
#define RF_LED_PIN_BITS             BIT(3)
#define rf_led_set(status)          if(status) \
                                        pmu_set_gpio_value(LED_PORT, RF_LED_PIN_BITS, 1);\
                                    else \
                                        pmu_set_gpio_value(LED_PORT, RF_LED_PIN_BITS, 0);
																		
#define BLE2_LED_PIN_BIT            GPIO_BIT_2
#define BLE2_LED_PIN_BITS           BIT(2)
#define bt2_led_set(status)        if(status) \
                                         pmu_set_gpio_value(LED_PORT, BLE2_LED_PIN_BITS, 1); \
                                    else \
                                         pmu_set_gpio_value(LED_PORT, BLE2_LED_PIN_BITS, 0);
																		
#define BT_LED_PORT                GPIO_PORT_A																		
#define BLE_LED_PIN_BIT            GPIO_BIT_2
#define BLE_LED_PIN_BITS           BIT(2)
#define bt_led_set(status)        if(status) \
                                         pmu_set_gpio_value(BT_LED_PORT, BLE_LED_PIN_BITS, 1); \
                                    else \
                                         pmu_set_gpio_value(BT_LED_PORT, BLE_LED_PIN_BITS, 0);																		

#define BAT_LED_PORT                GPIO_PORT_A
#define BAT_LED_PIN_BIT             GPIO_BIT_1
#define BAT_LED_PIN_BITS            BIT(1)
#define bat_led_set(status)         if(status) \
                                       gpio_write_pin(GPIO_A, BAT_LED_PIN_BITS, GPIO_PIN_SET);\
                                    else \
                                       gpio_write_pin(GPIO_A, BAT_LED_PIN_BITS, GPIO_PIN_CLEAR);
                                   

static os_timer_t m_work_mode_led_timer;
static os_timer_t m_lowbat_led_timer;
static os_timer_t m_logo_led_timer;
static os_timer_t m_led_solid_timer;   /* 连接常亮超时自动熄灭(功耗: 3颗ARGB常亮约30mA+) */
static bool led_solid_lit = false;     /* 常亮态标志: 已亮只续期定时器不重刷SPI(中断路径轻量) */

static uint8_t bat_led_status = false;
static uint8_t work_led_status = 0;
uint8_t work_led_onoff_fast= 0;

#define LED_SOLID_TIMEOUT_MS  60000   /* 连接态灯亮保持时长: 静止60s无操作自动灭 */


/*************************************************************************************
								   bat_led
*************************************************************************************/
void bat_led_turn(void)
{
	if (bat_led_status == false)
    {
				bat_led_set(true);
        bat_led_status = true;
    }
	else
    {
				bat_led_set(false);
        bat_led_status = false;
    }
}

void lowbat_led_timer_handle(void *arg)
{
	bat_led_turn();
}

void lowbat_led_timer_start(void)
{
	os_timer_start(&m_lowbat_led_timer, 800, true);
}

void lowbat_led_timer_stop(void)
{
	bat_led_set(false);
  bat_led_status = false;
	os_timer_stop(&m_lowbat_led_timer);
}

/*************************************************************************************
									  work_mode_led
	 K001: 传统模式灯引脚(PD2/PD3=三模开关第二刀, PA2=幻彩数据线)不可用,
	 指示灯统一走3颗ARGB幻彩, 三灯同显: 蓝牙=蓝, 2.4G=绿, USB=白;
	 配对广播=快闪(200ms), 回连广播=慢闪(500ms), 连接成功=三灯常亮(静止60s灭)
*************************************************************************************/
static rgb888_t work_mode_led_color(void)
{
	if (device_param.mode == WORK_24G_MODE)
		return (rgb888_t){0x00, 0xFF, 0x00};      /* 2.4G: 绿 */
	if (device_param.mode == WORK_USB_MODE)
		return (rgb888_t){0xFF, 0xFF, 0xFF};      /* USB: 白 */
	return (rgb888_t){0x00, 0x00, 0xFF};          /* BT1/BT2: 蓝 */
}

static void work_mode_argb_show_color(rgb888_t c)
{
	argb_spi_resume();   /* 睡眠唤醒后SPI0时钟被门控, 刷灯前重新使能(否则灯停在旧帧=不亮) */
	signle_color_mode(c, 150);
	updata_argb_status();
}

static void work_mode_argb_show(bool on)
{
	if (on)
		work_mode_argb_show_color(work_mode_led_color());
	else
		work_mode_argb_show_color((rgb888_t){0, 0, 0});
}

void work_mode_led_off(void)
{
	os_timer_stop(&m_led_solid_timer);
	led_solid_lit = false;
	work_mode_argb_show(false);
}

/* 连接常亮(三灯模式色): 连接成功/活动时调用; 静止LED_SOLID_TIMEOUT_MS后自动熄灭;
   已亮时只续期不重刷SPI(旋钮中断里调用保持轻量), 同时停掉广播闪烁避免闪烁脉冲打断常亮 */
void work_mode_led_on(void)
{
	os_timer_stop(&m_work_mode_led_timer);
	work_led_onoff_fast = 0;
	if (led_solid_lit == false)
	{
		work_mode_argb_show(true);
		led_solid_lit = true;
	}
	os_timer_start(&m_led_solid_timer, LED_SOLID_TIMEOUT_MS, false);
}

static void led_solid_timeout_handle(void *arg)
{
	work_mode_argb_show(false);
	led_solid_lit = false;
}

/* 活动感知灯效: 按键/旋钮等活动时调用 —— 仅连接态生效, 灯亮并重新计时静止60s灭;
   广播闪烁态(配对/回连指示)和USB常亮不受打扰 */
void work_mode_led_activity(void)
{
	if ((device_param.ble_status == BLE_CONNECTING) || (device_param.ble_status == BLE_CONNECTED))
		work_mode_led_on();
}

//工作模式led开始慢闪烁
void work_mode_led_start_repeat(void)
{
	/* 连接态守卫: 连接建立后仍可能被旁路调用sp_start_adv(实测2.4G连接中宏配置下发期间),
	   其回连分支会打开闪烁且不再有connect事件来关闭 —— 已连接时广播闪烁无意义, 直接忽略 */
	if ((device_param.ble_status == BLE_CONNECTING) || (device_param.ble_status == BLE_CONNECTED))
		return;
	//printf("work_led_onoff_fast:%d\r\n",work_led_onoff_fast);
	if(work_led_onoff_fast==0){
		os_timer_stop(&m_led_solid_timer);   /* 退出常亮灭灯计时 */
		led_solid_lit = false;
		os_timer_start(&m_work_mode_led_timer,500,true);
		work_led_onoff_fast=0;
	}

}

//工作模式led结束闪烁(连接参数更新完成的回调里也会调到: 连接态只停闪烁不打断常亮)
void work_mode_led_close_repeat(void)
{
	os_timer_stop(&m_work_mode_led_timer);
	work_led_onoff_fast = 0;
	if ((device_param.ble_status != BLE_CONNECTING) && (device_param.ble_status != BLE_CONNECTED))
		work_mode_led_off();
}

//工作模式led开始快闪烁
void work_mode_led_start_fast_repeat(void)
{
	/* 连接态守卫: 同work_mode_led_start_repeat, 已连接时忽略广播闪烁请求 */
	if ((device_param.ble_status == BLE_CONNECTING) || (device_param.ble_status == BLE_CONNECTED))
		return;
	//printf("work_led_onoff_fast:%d\r\n",work_led_onoff_fast);
	if(work_led_onoff_fast == 0){
		work_mode_led_close_repeat();
		led_solid_lit = false;
		os_timer_start(&m_work_mode_led_timer,200,true);
		work_led_onoff_fast=1;
	}
}

static void work_mode_timer_handle(void *arg)
{
	/* 翻转直接走ARGB输出, 不经work_mode_led_on(避免反复重置常亮灭灯定时器) */
	if(work_led_status==0)
	{
		work_led_status=1;
		work_mode_argb_show(true);
	}
	else
	{
		work_led_status=0;
		work_mode_argb_show(false);
	}
}


/*************************************************************************************
								 gpio_init
*************************************************************************************/
void user_led_io_init(void)
{
  pmu_set_pin_to_PMU(LED_PORT, BLE2_LED_PIN_BITS | RF_LED_PIN_BITS); 
	pmu_set_pin_dir(LED_PORT, BLE2_LED_PIN_BITS | RF_LED_PIN_BITS  , GPIO_DIR_OUT);
	pmu_set_pin_pull(LED_PORT, BLE2_LED_PIN_BITS | RF_LED_PIN_BITS, GPIO_PULL_DOWN);
	
	 pmu_set_pin_to_PMU(BT_LED_PORT, BLE_LED_PIN_BITS ); 
	pmu_set_pin_dir(BT_LED_PORT, BLE_LED_PIN_BITS, GPIO_DIR_OUT);
	pmu_set_pin_pull(BT_LED_PORT, BLE_LED_PIN_BITS, GPIO_PULL_DOWN);
	
	
	 __SYSTEM_GPIO_CLK_ENABLE();
	
	
	GPIO_InitTypeDef GPIO_Handle;
	
	GPIO_Handle.Pin = GPIO_PIN_1;
	GPIO_Handle.Mode = GPIO_MODE_OUTPUT_PP;
	gpio_init(GPIO_A, &GPIO_Handle);
	gpio_write_pin(GPIO_A, GPIO_PIN_1, GPIO_PIN_CLEAR);
	pmu_set_pin_to_CPU(GPIO_PORT_A, (1 << GPIO_BIT_1));
	
	bat_led_set(false);
	rf_led_set(false);
	bt_led_set(false);
	bt2_led_set(false);
	if(device_param.mode == WORK_24G_MODE){
		rf_led_set(true);
	}else if(device_param.mode == WORK_BT1_MODE){
		bt_led_set(true);
	}else if(device_param.mode == WORK_BT2_MODE){
		bt2_led_set(true);
	}
}


void user_led_init(void)
{
	user_led_io_init();
	os_timer_init(&m_work_mode_led_timer, work_mode_timer_handle, NULL);
	os_timer_init(&m_lowbat_led_timer, lowbat_led_timer_handle, NULL);
	os_timer_init(&m_led_solid_timer, led_solid_timeout_handle, NULL);
	co_printf("%s\r\n", __func__);
}

/* K001三键键盘: 只初始化LED定时器, 不做IO初始化(PD2/PD3为三模开关第二刀, PA2为幻彩灯数据线,
   IO不能配成输出). 2.4G配对(work_mode_led_start_fast_repeat)和电池低电(lowbat_led_timer_start)
   等老代码路径会启动这些定时器, 未初始化时os_timer_start触发断言导致反复复位 */
void user_led_timer_init(void)
{
	os_timer_init(&m_work_mode_led_timer, work_mode_timer_handle, NULL);
	os_timer_init(&m_lowbat_led_timer, lowbat_led_timer_handle, NULL);
	os_timer_init(&m_led_solid_timer, led_solid_timeout_handle, NULL);
}

void user_led_all_off(void)
{
	work_mode_argb_show(false);
	led_solid_lit = false;
	bat_led_set(false);
	os_timer_stop(&m_work_mode_led_timer);
	os_timer_stop(&m_lowbat_led_timer);
	os_timer_stop(&m_led_solid_timer);
	work_led_onoff_fast= 0;

}

/* USB模式常亮: 白色 */
void usb_led_open(void)
{
	os_timer_stop(&m_work_mode_led_timer);
	work_led_onoff_fast = 0;
	work_mode_argb_show(true);
}

