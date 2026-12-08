#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>

#include "app_config.h"
#include "os_timer.h"
#include "gatt_api.h"
#include "gap_api.h"

#include "driver_pmu.h"
#include "driver_gpio.h"
#include "driver_uart_ex.h"
#include "co_log.h"

#if LOG_OUTPUT_SEL == LOG_OUTPUT_RTT
    #include "SEGGER_RTT.h"
    #define printf(...)         SEGGER_RTT_printf(0, __VA_ARGS__)
    #define vprintf(fmt, args)  SEGGER_RTT_vprintf(0, fmt, &args)
#elif ((LOG_OUTPUT_SEL == LOG_OUTPUT_UART0)||(LOG_OUTPUT_SEL == LOG_OUTPUT_UART1))
    #ifdef LOG_USE_SIMPLIFIED_PRINTF
        #include "co_printf.h"
        #define printf(...)         co_printf(__VA_ARGS__)
        #define vprintf(fmt, args)  print(0, fmt, args);
    #endif  // LOG_USE_SIMPLIFIED_PRINTF
#else
    #error "LOG output selection error!"
#endif

void log_printf_level(const char *level)
{
    printf(level);
#ifdef LOG_ENABLE_TIME
    printf("[%08d] ", system_get_curr_time());
#endif  // LOG_ENABLE_TIME
}

void log_printf(const char* tag,
                            const char* file_name,
                            uint32_t line,
                            const char *format, ...)
{
    va_list args;

    if(tag)
        printf("[%s] ",tag);
    
#ifdef LOG_ENABLE_FILE_LINE
    printf("%s %d: ", file_name, line);
#endif  // LOG_ENABLE_FILE_LINE
    
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
}

void log_printf_hexdump(char *title, uint8_t *data, uint32_t len)
{
    if (title)
        co_printf("%s", title);
    for(uint32_t i = 0; i < len; i++)
    {
        co_printf("%02X ", data[i]);
        if ((i + 1) % 16 == 0)
            co_printf("\r\n");
    }
    if ((len % 16) != 0)
        co_printf("\r\n");
}

void log_printf_string(char *title, uint8_t *data, uint32_t len)
{
    if (title)
        co_printf("%s", title);
    for(uint32_t i = 0; i < len; i++)
        co_printf("%c", data[i]);
    co_printf("\r\n");
}

void log_init(void)
{
    static bool init_flag = false;
    
    if (init_flag == false)
    {
        // reset PA0 PA1
        pmu_set_pin_to_CPU(GPIO_PORT_A, (1 << GPIO_BIT_0));
        pmu_set_pin_to_CPU(GPIO_PORT_A, (1 << GPIO_BIT_1));
        system_set_port_mux(GPIO_PORT_A, GPIO_BIT_0, PORTA0_FUNC_A0);
        system_set_port_mux(GPIO_PORT_A, GPIO_BIT_1, PORTA1_FUNC_A1);
        
        init_flag = true;
    }
    
#ifdef LOG_ENABLE
	// reset Tx Pin
    pmu_set_pin_to_CPU((enum system_port_t)LOG_UART_TX_GPIO_SEL, LOG_UART_TX_PIN_SEL);
    
    __SYSTEM_GPIO_CLK_ENABLE();
#if LOG_OUTPUT_SEL == LOG_OUTPUT_UART0
    __SYSTEM_UART0_CLK_ENABLE();
#elif LOG_OUTPUT_SEL == LOG_OUTPUT_UART1
    __SYSTEM_UART1_CLK_ENABLE();
#endif
    GPIO_InitTypeDef    GPIO_Handle;
    
    /* init TX GPIO Alternate Function */
    GPIO_Handle.Pin       = LOG_UART_TX_PIN_SEL;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_NOPULL;
#if LOG_OUTPUT_SEL == LOG_OUTPUT_UART0
    GPIO_Handle.Alternate = GPIO_FUNCTION_4;
#elif LOG_OUTPUT_SEL == LOG_OUTPUT_UART1
    GPIO_Handle.Alternate = GPIO_FUNCTION_5;
#endif
    gpio_init((enum_GPIOx_t)LOG_UART_TX_GPIO_SEL, &GPIO_Handle);
#endif
    
    UART_HandleTypeDef  Uart_handle;
    
    /* init uart */
#if LOG_OUTPUT_SEL == LOG_OUTPUT_UART0
    Uart_handle.UARTx = Uart0;
#elif LOG_OUTPUT_SEL == LOG_OUTPUT_UART1
    Uart_handle.UARTx = Uart1;
#endif
    Uart_handle.Init.BaudRate   = LOG_UART_BAUDRATE_CFG;
    Uart_handle.Init.DataLength = UART_DATA_LENGTH_8BIT;
    Uart_handle.Init.StopBits   = UART_STOPBITS_1;
    Uart_handle.Init.Parity     = UART_PARITY_NONE;
    Uart_handle.Init.FIFO_Mode  = UART_FIFO_ENABLE;
    uart_init_ex(&Uart_handle);

#if LOG_OUTPUT_SEL == LOG_OUTPUT_UART0
    fputc_imp = fputc_uart0;
    _write_imp = _write_uart0;
#elif LOG_OUTPUT_SEL == LOG_OUTPUT_UART1
    fputc_imp = fputc_uart1;
    _write_imp = _write_uart1;
#endif
    
    /* set log output levels used in host library */
    tim_local_log_level = LOG_LEVEL_NONE;
    gap_local_log_level = LOG_LEVEL_NONE;
    sm_local_log_level = LOG_LEVEL_NONE;
    bond_m_local_log_level = LOG_LEVEL_NONE;
    gatt_local_log_level= LOG_LEVEL_NONE;
}
