#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)

uint8_t usb_resum_sw=1;
static os_timer_t os_timer_6s_task;
const char *usb_tag = "usb";

static bool is_usb_ready = false;
static bool is_usb_suspend = false;

static void os_timer_6s_task_cb(void *arg)
{
    usb_resum_sw = 1;
}

void user_usb_init(void)
{
    /* 定时器先于USB硬件/中断初始化: D+上拉使能后主机立刻总线复位枚举, USB中断可能早于此行 */
    os_timer_init(&os_timer_6s_task, os_timer_6s_task_cb, NULL);
    __SYSTEM_USB_CLK_ENABLE();
    
    #if USB_GPIO_PHY
    pmu_usb_pad_ctrl(true);
    #else
    GPIO_InitTypeDef GPIO_Handle;
    
    __SYSTEM_GPIO_CLK_ENABLE();
    
    GPIO_Handle.Pin = USB_DP_PIN|USB_DM_PIN;
    GPIO_Handle.Mode = GPIO_MODE_OUTPUT_PP;
    gpio_init(USB_GPIO, &GPIO_Handle);
    gpio_write_pin(USB_GPIO, USB_DP_PIN|USB_DM_PIN, GPIO_PIN_CLEAR);
    
    pmu_set_pin_to_CPU(USB_PORT, (1 << USB_DP_BIT));
    #endif
    
    usb_device_init(USB_GPIO_PHY);
    usb_hid_init();
    
    NVIC_ClearPendingIRQ(USBMCU_IRQn);
    NVIC_SetPriority(USBMCU_IRQn, 4);
    NVIC_EnableIRQ(USBMCU_IRQn);
    
    co_delay_100us(10 * 200);
    
    #if USB_GPIO_PHY
    usb_DP_Pullup_Enable();
    #else
    system_set_port_mux(USB_PORT, USB_DP_BIT, PORTA4_FUNC_USB_DP);
    system_set_port_mux(USB_PORT, USB_DM_BIT, PORTA5_FUNC_USB_DM);
    #endif
    usb_resum_sw = 1;
    LOG_INFO(usb_tag, "%s\r\n", __func__);
}

void user_usb_deinit(void)
{
    #if USB_GPIO_PHY
    usb_DP_Pullup_Disable();
    #else
    pmu_set_pin_dir(USB_PORT, (1 << USB_DP_BIT), GPIO_DIR_OUT);
    pmu_set_pin_pull(USB_PORT, (1 << USB_DP_BIT), GPIO_PULL_NONE);
    pmu_set_gpio_value(USB_PORT, (1 << USB_DP_BIT), 0);
    pmu_set_pin_to_PMU(USB_PORT, (1 << USB_DP_BIT));
    #endif
    
    LOG_INFO(usb_tag, "%s\r\n", __func__);
}

void usb_ready_status_set(bool en)
{
	if (is_usb_ready != en)
	{
		is_usb_ready = en;
	}
}

bool usb_ready_status_get(void)
{
    return is_usb_ready;
}

void usb_Resume_Handler(void)
{
    is_usb_suspend = false;
    LOG_INFO(usb_tag, "%s\r\n", __func__);
}

void usb_Suspend_Handler(void)
{
    is_usb_suspend = true;
    LOG_INFO(usb_tag, "%s\r\n", __func__);
}

void usb_suspend_status_set(bool en)
{
    is_usb_suspend = en;
}

bool usb_suspend_status_get(void)
{
    return is_usb_suspend;
}

bool usb_resume_signal_send(void)
{
    if ((usbdev_get_device_status() & (0x01 << 1)) && (is_usb_suspend == true) && (usb_resum_sw)) // Wakeup Enable
    {
				usb_resum_sw = 0;
				os_timer_start(&os_timer_6s_task, 6000, false);
			
        usb_ResumeSignalStart();
        co_delay_100us(10*19);
        usb_ResumeSignalStop();
        is_usb_suspend = false;
        LOG_INFO(usb_tag, "Send Resume\r\n");
        return true;
    }
    
    return false;
}

bool is_usb_enpoint_busy(enum_Endpoint_t endpoint)
{
    bool ret = true;
    
    GLOBAL_INT_DISABLE();
    usb_selecet_endpoint(endpoint);
    if (usb_Endpoints_GET_TxPkrRdy() == false)
    {
        ret = false;
    }
    GLOBAL_INT_RESTORE();
    
    return ret;
}
