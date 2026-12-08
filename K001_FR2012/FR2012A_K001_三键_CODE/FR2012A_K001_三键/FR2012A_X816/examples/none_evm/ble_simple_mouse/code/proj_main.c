/*
 * INCLUDE FILES
 ****************************************************************************************
 */
#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *project_tag = "project";

#define SYSTEM_STACK_SIZE           0x800

/*
 * LOCAL VARIABLES
 */

__attribute__((section("stack_section"))) static uint32_t system_stack[SYSTEM_STACK_SIZE/sizeof(uint32_t)];

const struct jump_table_version_t _jump_table_version __attribute__((section("jump_table_3"))) = 
{
    .stack_top_address = &system_stack[SYSTEM_STACK_SIZE/sizeof(uint32_t)],
    .firmware_version = 0x00000000,
};

const struct jump_table_image_t _jump_table_image __attribute__((section("jump_table_1"))) =
{
    .image_type = IMAGE_TYPE_APP,
/* 256KBFlash不支持OTA，因此image_size可以改小一点，防止无法flash_write */
#if (FLASH_CAPACITY == 0x40000)
    .image_size = 0x1C000,
#else
    .image_size = 0x25000,
#endif
};

extern void patch_init(void);
extern int8_t modem_param_table_set(uint8_t table);

static uint8_t system_nosleep_evt = SYSTEM_NOSLEEP_NULL;

static os_timer_t os_timer_usb_confirm;

device_param_t device_param = 
{
    .ble_status = BLE_IDLE,
		.cloud_mode = 0,
};

void system_nosleep_evt_set(system_nosleep_evt_t evt, bool en)
{
	if (en)
	{
		BIT_MASK_SET(system_nosleep_evt, evt);
		//system_sleep_disable();
	}
	else
	{
		BIT_MASK_CLR(system_nosleep_evt, evt);
	}
}

bool system_nosleep_evt_get(system_nosleep_evt_t evt)
{
	return BIT_MASK_GET(system_nosleep_evt, evt);
}
    
/*********************************************************************
 * @fn      user_entry_before_sleep_imp
 *
 * @brief   Before system goes to sleep mode, user_entry_before_sleep_imp()
 *          will be called, MCU peripherals can be configured properly before 
 *          system goes to sleep, for example, some MCU peripherals need to be
 *          used during the system is in sleep mode. 
 *
 * @param   None. 
 *       
 *
 * @return  None.
 */
__attribute__((section("ram_code"))) void user_entry_before_sleep_imp(void)
{
    pmu_calibration_stop();

//    pmu_set_pin_to_PMU(GPIO_PORT_A, (1 << GPIO_BIT_0));
//    pmu_set_pin_dir(GPIO_PORT_A, (1 << GPIO_BIT_0), GPIO_DIR_IN);
//    pmu_set_pin_pull(GPIO_PORT_A, (1 << GPIO_BIT_0), GPIO_PULL_NONE);
    
    // 采用USB专用管脚睡眠时不需要配置USB管脚
    #ifdef USB_DP_BIT
    pmu_set_pin_to_PMU(USB_PORT, (1 << USB_DP_BIT));
    pmu_set_pin_dir(USB_PORT, (1 << USB_DP_BIT), GPIO_DIR_IN);
    pmu_set_pin_pull(USB_PORT, (1 << USB_DP_BIT), GPIO_PULL_NONE);
    #endif
    
    #if (BUTTON_TYPE == BUTTON_PMU_KEYSCAN)
    // 睡眠时配置KEYSCAN COL管脚为浮空
    pmu_set_pin_pull(GPIO_PORT_C, BUTTON_KEYSCAN_COL_GROUPA_PORT_C0_C3_BITS, GPIO_PULL_NONE);

    #endif

		uart_putc_noint_no_wait(UART0, 's');
    co_delay_100us(1);
}

/*********************************************************************
 * @fn      user_entry_after_sleep_imp
 *
 * @brief   After system wakes up from sleep mode, user_entry_after_sleep_imp()
 *          will be called, MCU peripherals need to be initialized again, 
 *          this can be done in user_entry_after_sleep_imp(). MCU peripherals
 *          status will not be kept during the sleep. 
 *
 * @param   None. 
 *       
 *
 * @return  None.
 */
__attribute__((section("ram_code"))) void user_entry_after_sleep_imp(void)
{
    patch_init();
    modem_param_table_set(3);
    system_set_tx_power(RF_TX_POWER_POS_8dBm);
    *(volatile uint8_t *)(MODEM_BASE + 0x10F) = 0x1f; // 减小CRC ERR
    
    /* set system clock */
    system_set_clock(SYSTEM_CLOCK_SEL);
    system_regs->mdm_qspi_cfg.qspi_ref_128m_en = 1; // configure qspi reference clock to 128MHz
	system_regs->mdm_qspi_cfg.qspi_ref_clk_sel = 1; // qspi is used for internal flash, set its reference clock to 96MHz
    #ifndef FR2012B
	system_enable_internal_flash_q_read(0x01);
    #endif
    if (app_get_ota_state() == 0)
    {
        system_set_internal_flash_clock_div(0);
    }
    
    /* initialize log module */
    log_init();

    /* RC calibration start. Ensure the accuracy of sleep wake time */
    pmu_calibration_start(PMU_CALI_SEL_RCLFOSC, LP_RC_CALIB_CNT);

    #if (BUTTON_TYPE == BUTTON_PMU_KEYSCAN)
    // 唤醒时配置KEYSCAN COL管脚为上拉
    pmu_set_pin_pull(GPIO_PORT_C, BUTTON_KEYSCAN_COL_GROUPA_PORT_C0_C3_BITS, GPIO_PULL_UP);
    #endif

    uart_putc_noint_no_wait(UART0, 'w');
    co_delay_100us(1);

    NVIC_EnableIRQ(PMU_IRQn);
}

__attribute__((section("ram_code"))) void main_loop(void)
{
    while(1)
    {
        if(ble_stack_schedule_allow())
        {
            /*user code should be add here*/
            user_sensor_usb_1k_sampling();
            
            /* schedule internal stack event */
            ble_stack_schedule();
        }
        
        GLOBAL_INT_DISABLE();
        if (system_nosleep_evt_get(SYSTEM_NOSLEEP_ALL) == false)
        {
            //system_sleep_enable();
        }
		
        switch(ble_stack_sleep_check())
        {
            case 2:
            {
                ble_stack_enter_sleep();
            }
            break;
            default:
                break;
        }
        GLOBAL_INT_RESTORE();
        ble_stack_schedule_backward();
				
    }
}

//void gap_rssi_ind(int8_t rssi_reg, uint8_t conidx)
//{
//    static uint16_t timecout = 0;
//    timecout++;
//    if (timecout == 1000)
//    {
//        timecout = 0;
//        LOG_INFO(project_tag, "rssi_reg:%d\r\n", rssi_reg);
//    }
//}

__attribute__((weak)) void button_irq_cb(uint32_t pin_value)
{
    
}

__attribute__((section("ram_code"))) void pmu_gpio_isr(uint32_t pin_value)
{
    usb_in_pin_irq_cb();
    button_irq_cb(pin_value);
    wheel_pin_irq_cb(pin_value);         /* 旋钮PD0/PD3边沿解码 */
    side_wheel_pin_irq_cb(pin_value);
    sensor_motion_pin_irq_cb(pin_value);
    device_param.device_sleep_cnt = 0;
	
	if(device_param.device_status == DEVICE_SLEEP) {
			user_event_send(USER_EVT_EXIT_SLEEP, NULL, NULL);
		  printf("exit sleep");
	}
	
}

void os_timer_usb_confirm_cb(void *arg)
{
    /* 异步启动电量ADC采样: 有线/无线模式都要采, USB充电时上位机需看到真实电量;
       首次换算完成前 bat_info.precent 保持安全初值100% */
    bat_adc_get();

    /* 延时判断不是USB模式，则打开广播 */
    if (device_param.mode != WORK_USB_MODE)
    {
        #if MOUSE_TEST_ENABLE
        if (device_param.test_mode_button_status & (BIT(0) | BIT(1)))
        {
            device_param.is_test_mode = true;
            LOG_INFO(project_tag, "Enter test mode!!\r\n");
        }
        #endif

        sp_start_adv();
    }

    os_timer_destroy(&os_timer_usb_confirm);
}

/*********************************************************************
 * @fn      proj_init
 *
 * @brief   Main entrancy of user application. This function is called after BLE stack
 *          is initialized, and all the application code will be executed from here.
 *          In that case, application layer initializtion can be startd here. 
 *
 * @param   None. 
 *       
 *
 * @return  None.
 */
#define SCLK_PORT        GPIO_PORT_C
#define SCLK_BITS        (1 << GPIO_BIT_6)

#define SDIO_PORT        GPIO_PORT_C
#define SDIO_BITS        (1 << GPIO_BIT_7)
void proj_init(void)
{
    LOG_INFO(project_tag, "Simple Mouse FW:%x %s %s\r\n", FIREWARE_VERSION, __DATE__, __TIME__);
    
		patch_init();
    modem_param_table_set(3);
    system_set_tx_power(RF_TX_POWER_POS_8dBm);
    *(volatile uint8_t *)(MODEM_BASE + 0x10F) = 0x1f; // 减小CRC ERR	
		//spi_demo();
		user_data_init();
		button_cfg_boot_dump();   /* 开机打印4个按键配置页状态(宏重启丢失定位: 写失败 vs 重启后被抹) */
    user_gpio_init();
    //user_led_init();          /* IO初始化与本板冲突(PA2/PD2/PD3已另作他用), 不调用 */
    user_led_timer_init();     /* 只初始化LED定时器: 2.4G配对/低电路径会启动它们, 未初始化会断言复位 */
		user_task_init();
		user_button_init();
    user_wheel_init();        /* 旋钮(编码器): A=PD0/Z2, B=PD3/Z1, 老代码定义与本板一致 */
    user_side_wheel_init();
		argb_init();
		colorful_change_mode();
		//user_sensor_init();
    user_timer_init();
		//mouse_timer_start();
    user_wdt_init();
    
    /* 功耗: 不再全局禁睡(221祖传调试配置)。连接态由BLE栈睡眠(ble_stack_sleep_check)
       按连接事件唤醒收发, 拨档/按键中断唤醒, 1s定时器(喂狗/切档检测/睡眠监视)由RTC保持。
       若调试需禁睡, 手动恢复此行 */
    //system_sleep_disable();
    // Application layer initialization, can included bond manager init,
    // advertising parameters init, scanning parameter init, GATT service adding, etc.
    /* BLE应用层初始化(安全参数/GATT服务/GAP事件回调), 必须在任何sp_start_adv路径之前执行:
       缺了它配对用栈库默认参数(默认不允许配对,手机报"PIN码或链接密码不对"),
       且断连后无回调恢复广播, 设备会从搜索列表消失 */
    simple_peripheral_init();

    /* 上电时判断USB是否有接入，这个过程广播不打开，等待一段时间确认USB是否有枚举 */
    usb_in_pin_irq_cb();
    os_timer_init(&os_timer_usb_confirm, os_timer_usb_confirm_cb, NULL);
    os_timer_start(&os_timer_usb_confirm, 400, false);
}

/*********************************************************************
 * @fn      user_main
 *
 * @brief   Code to be executed for BLE stack initialization, Power mode 
 *          configurations, etc. 
 *
 * @param   None. 
 *       
 *
 * @return  None.
 */
void user_main(void)
{
    /* initialize PMU module at the beginning of this program */
    pmu_sub_init();
	pmu_ioldo_bypass(true);

    /* set system clock */
    system_set_clock(SYSTEM_CLOCK_SEL);
    system_regs->mdm_qspi_cfg.qspi_ref_128m_en = 1; // configure qspi reference clock to 128MHz
	system_regs->mdm_qspi_cfg.qspi_ref_clk_sel = 1; // qspi is used for internal flash, set its reference clock to 96MHz
    #ifndef FR2012B
		system_enable_internal_flash_q_read(0x01);
    #endif
    system_set_internal_flash_clock_div(0);
	
	/* initialize log module */
   log_init();
																  
    /* initialize SMP */
    gap_bond_manager_init(BLE_BONDING_INFO_SAVE_ADDR, BLE_REMOTE_SERVICE_SAVE_ADDR, 3, true);
    
    /* configure ble stack capabilities */
    ble_stack_configure(BLE_STACK_ENABLE_MESH,
                        BLE_STACK_ENABLE_CONNECTIONS,
                        BLE_STACK_RX_BUFFER_CNT,
                        BLE_STACK_RX_BUFFER_SIZE, 
                        BLE_STACK_TX_BUFFER_CNT, 
                        BLE_STACK_TX_BUFFER_SIZE, 
                        BLE_STACK_ADV_BUFFER_SIZE,
                        BLE_STACK_RETENTION_RAM_SIZE,
                        BLE_STACK_KEY_STORAGE_OFFSET);
    /* initialize ble stack */
    ble_stack_init();

    proj_init();

    /* enter main loop */
    main_loop();
}

