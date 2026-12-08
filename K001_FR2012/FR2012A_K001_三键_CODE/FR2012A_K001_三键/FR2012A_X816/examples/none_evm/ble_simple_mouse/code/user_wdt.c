#include "include.h"

void user_wdt_init(void)
{
    #if WDT_ENABLE
    wdt_Init_t wdt_handle;
    
    wdt_handle.IRQ_Enable = WDT_IRQ_DISABLE;
    wdt_handle.Timeout    = 0xFF;
    wdt_handle.WdtCount   = 5 * pmu_get_rc_clk(false); // 5S WDT
    wdt_init(wdt_handle);
    #endif
}

void user_wdt_enable(void)
{
    #if WDT_ENABLE
    wdt_Enable();
    #endif

}

void user_wdt_disable(void)
{
    #if WDT_ENABLE
    wdt_Disable();
    #endif
}

void user_wdt_feed(void)
{
    #if WDT_ENABLE
    wdt_Refresh();
    #endif
}

void wdt_rst_now(void)
{
    wdt_Init_t wdt_handle;
    
    wdt_handle.IRQ_Enable = WDT_IRQ_DISABLE;
    wdt_handle.Timeout    = 1;
    wdt_handle.WdtCount   = 1;
    wdt_init(wdt_handle);
    
    co_printf("wdt reset...\r\n\r\n\r\n\r\n");
    co_delay_100us(10*3000);
    co_printf("wdt reset fail!!\r\n\r\n\r\n");
}
