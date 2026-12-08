#include "include.h"

#if (defined WHEEL_SIDE_A_IN_PIN_BIT) && (defined WHEEL_SIDE_B_IN_PIN_BIT)
#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_NONE)
const char *side_wheel_tag = "side_wheel";

#define ENA_INT_NULL    0
#define ENA_INT         1
#define ENB_INT         2

static uint8_t last_wheel_a = 0, last_wheel_b = 0;
static uint8_t tmp_wheel_a = 0, tmp_wheel_b = 0;

static uint8_t curr_wheel_int = ENA_INT_NULL;
static uint8_t wheel_wait_for = ENA_INT_NULL;

static os_timer_t os_timer_wheel_timeout;
static void os_timer_wheel_timeout_cb(void *arg);
static bool os_timer_wheel_timeout_status = false;
static uint32_t wheel_timeout_count = 0;

void user_side_wheel_init(void)
{
    os_timer_init(&os_timer_wheel_timeout, os_timer_wheel_timeout_cb, NULL);
    
    pmu_port_wakeup_func_set(WHEEL_SIDE_PIN_PORT, WHEEL_SIDE_A_IN_PIN | WHEEL_SIDE_B_IN_PIN);
    
    last_wheel_a = pmu_get_gpio_value(WHEEL_SIDE_PIN_PORT, WHEEL_SIDE_A_IN_PIN_BIT);
    last_wheel_b = pmu_get_gpio_value(WHEEL_SIDE_PIN_PORT, WHEEL_SIDE_B_IN_PIN_BIT);
    
    LOG_INFO(side_wheel_tag, "%s, last_wheel_a:%d, last_wheel_b:%d\r\n", __func__, last_wheel_a, last_wheel_b);
}

void user_side_wheel_deinit(void)
{
    pmu_port_wakeup_func_clear(WHEEL_SIDE_PIN_PORT, WHEEL_SIDE_A_IN_PIN | WHEEL_SIDE_B_IN_PIN);

    pmu_set_pin_to_PMU(WHEEL_SIDE_PIN_PORT, (WHEEL_SIDE_A_IN_PIN | WHEEL_SIDE_B_IN_PIN));
    pmu_set_pin_dir(WHEEL_SIDE_PIN_PORT, (WHEEL_SIDE_A_IN_PIN | WHEEL_SIDE_B_IN_PIN), GPIO_DIR_IN);
    pmu_set_pin_pull(WHEEL_SIDE_PIN_PORT, (WHEEL_SIDE_A_IN_PIN | WHEEL_SIDE_B_IN_PIN), GPIO_PULL_DOWN);
}

static void os_timer_wheel_timeout_cb(void *arg)
{
    wheel_timeout_count++;
    if (wheel_timeout_count == 2)
    {
        wheel_timeout_count = 0;
        os_timer_stop(&os_timer_wheel_timeout);
        system_nosleep_evt_set(SYSTEM_NOSLEEP_WHEEL, false);
    }
}

static void wheel_timer_start(void)
{
    SysTick_Config(system_get_clock()/1000000*150); // 150us消抖时间
    system_nosleep_evt_set(SYSTEM_NOSLEEP_SYSTICK, true);
    
    LOG_INFO(side_wheel_tag, "%s\r\n", __func__);
}

static void wheel_timer_stop(void)
{
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
    system_nosleep_evt_set(SYSTEM_NOSLEEP_SYSTICK, false);
    
    LOG_INFO(side_wheel_tag, "%s\r\n", __func__);
}

__attribute__((section("ram_code"))) void SysTick_Handler(void)
{
    uint8_t curr_wheel_a = last_wheel_a;
    uint8_t curr_wheel_b = last_wheel_b;
    bool wheel_valid = false;
    
    if (curr_wheel_int == ENA_INT) // A产生的中断，消抖后只更新A的值
    {
        curr_wheel_a = pmu_get_gpio_value(WHEEL_SIDE_PIN_PORT, WHEEL_SIDE_A_IN_PIN_BIT);
        // 消抖判断
        if (curr_wheel_a == tmp_wheel_a)
        {
            last_wheel_a = curr_wheel_a;
            wheel_valid = true;
        }
    }
    else if (curr_wheel_int == ENB_INT) // B产生的中断，消抖后只更新B的值
    {
        curr_wheel_b = pmu_get_gpio_value(WHEEL_SIDE_PIN_PORT, WHEEL_SIDE_B_IN_PIN_BIT);
        // 消抖判断
        if (curr_wheel_b == tmp_wheel_b)
        {
            last_wheel_b = curr_wheel_b;
            wheel_valid = true;
        }
    }
    
    if (wheel_valid)
    {
        static uint32_t last_wheel = 0;
        
        //uart_putc_noint_no_wait(UART0, '0'+curr_wheel_a);
        //uart_putc_noint_no_wait(UART0, '0'+curr_wheel_b);
        //uart_putc_noint_no_wait(UART0, ' ');
        
        uint8_t wheel = (curr_wheel_a << 1) | curr_wheel_b;
        
        if (wheel_wait_for == ENA_INT_NULL)
        {
            if (curr_wheel_int == ENA_INT)
                wheel_wait_for = ENB_INT;
            if (curr_wheel_int == ENB_INT)
                wheel_wait_for = ENA_INT;
            last_wheel = wheel;
        }
        else
        {
            if (curr_wheel_int == wheel_wait_for)
            {
                // 根据编码器信号的变化确定位置
                uint8_t sum = (last_wheel << 2) | wheel;
                if ((sum == B1000) || (sum == B0001) || (sum == B0111) || (sum == B1110))
                {
                    device_param.device_sleep_cnt = 0;   /* 动作清零广播休眠计数(见user_sleep_monitor) */
                    if (device_param.device_status == DEVICE_WORK)
                    {
                        device_param.mouse_curr_side_wheel = -1;
                        user_event_send(USER_EVT_MOUSE_SEND, NULL, 0);
                    }
                    if (device_param.device_status == DEVICE_IDLE)
                    {
                        user_event_send(USER_EVT_EXIT_IDLE, NULL, 0);
                    }
                    if (device_param.device_status == DEVICE_SLEEP)
                    {
                        user_event_send(USER_EVT_EXIT_SLEEP, NULL, 0);
                    }
                    
                    //uart_putc_noint_no_wait(UART0, '-');
                    //uart_putc_noint_no_wait(UART0, '0'+abs(device_param.mouse_curr_side_wheel));
                }
                if ((sum == B0100) || (sum == B0010) || (sum == B1011) || (sum == B1101))
                {
                    device_param.device_sleep_cnt = 0;   /* 动作清零广播休眠计数(见user_sleep_monitor) */
                    if (device_param.device_status == DEVICE_WORK)
                    {
                        device_param.mouse_curr_side_wheel = 1;
                        user_event_send(USER_EVT_MOUSE_SEND, NULL, 0);
                    }
                    if (device_param.device_status == DEVICE_IDLE)
                    {
                        user_event_send(USER_EVT_EXIT_IDLE, NULL, 0);
                    }
                    if (device_param.device_status == DEVICE_SLEEP)
                    {
                        user_event_send(USER_EVT_EXIT_SLEEP, NULL, 0);
                    }
                    
                    //uart_putc_noint_no_wait(UART0, '+');
                    //uart_putc_noint_no_wait(UART0, '0'+abs(device_param.mouse_curr_side_wheel));
                }
                //co_printf("\r\n");
            }
            
            wheel_wait_for = ENA_INT_NULL;
        }
    }
    
    curr_wheel_int = ENA_INT_NULL;
    wheel_timer_stop();
}

__attribute__((section("ram_code"))) void side_wheel_pin_irq_cb(uint32_t pin_value)
{
    static uint32_t last_pin_value = 0;
    
    uint32_t curr_pin_value = (pin_value & WHEEL_SIDE_A_IN_GPIO) | (pin_value & WHEEL_SIDE_B_IN_GPIO);

    if ((curr_pin_value ^ last_pin_value) == WHEEL_SIDE_A_IN_GPIO)
    {
        /* 没有其他中断处理或同一个管脚连续中断的情况下需要消抖 */
        if ((curr_wheel_int == ENA_INT_NULL) || (curr_wheel_int == ENA_INT))
        {
            curr_wheel_int = ENA_INT;
            tmp_wheel_a = !!(curr_pin_value & WHEEL_SIDE_A_IN_GPIO);
            wheel_timer_stop();
            wheel_timer_start();
            
            /* 为了保证编码器的唤醒速度，连续滚动时不睡眠 */
            wheel_timeout_count = 0;
            if (os_timer_wheel_timeout_status == false)
            {
                os_timer_start(&os_timer_wheel_timeout, 10, true);
                system_nosleep_evt_set(SYSTEM_NOSLEEP_WHEEL, true);
            }
        }
    }
    else if ((curr_pin_value ^ last_pin_value) == WHEEL_SIDE_B_IN_GPIO)
    {
        /* 没有其他中断处理或同一个管脚连续中断的情况下需要消抖 */
        if ((curr_wheel_int == ENA_INT_NULL) || (curr_wheel_int == ENB_INT))
        {
            curr_wheel_int = ENB_INT;
            tmp_wheel_b = !!(curr_pin_value & WHEEL_SIDE_B_IN_GPIO);
            wheel_timer_stop();
            wheel_timer_start();
            
            /* 为了保证编码器的唤醒速度，连续滚动时不睡眠 */
            wheel_timeout_count = 0;
            if (os_timer_wheel_timeout_status == false)
            {
                os_timer_start(&os_timer_wheel_timeout, 10, true);
                system_nosleep_evt_set(SYSTEM_NOSLEEP_WHEEL, true);
            }
        }
    }
    
    last_pin_value = curr_pin_value;
}
#endif
