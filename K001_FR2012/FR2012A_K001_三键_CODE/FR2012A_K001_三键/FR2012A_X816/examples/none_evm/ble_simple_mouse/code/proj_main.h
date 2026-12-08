#ifndef __PROJ_MAIN_H
#define __PROJ_MAIN_H

/*
 * INCLUDES (包含头文件)
*/

#include "gap_api.h"
#include "sys_utils.h"

/*
 * MACROS (宏定义)
*/
#define MSEC_TO_UNITS(TIME, RESOLUTION) (((TIME) * 1000) / (RESOLUTION))

#define sizeofarray(x)				sizeof(x)/sizeof(x[0])

#define BIT_MASK_SET(bit, mask)     (bit |= (mask))
#define BIT_MASK_GET(bit, mask)     (!!(bit & (mask)))
#define BIT_MASK_CLR(bit, mask)     (bit &=~ (mask))

/*
 * CONSTANTS (常量定义)
*/

/*
 * TYPEDEFS (类型定义)
*/
enum
{
	UNIT_0_625_MS = 625,        /**< Number of microseconds in 0.625 milliseconds. */
	UNIT_1_25_MS  = 1250,       /**< Number of microseconds in 1.25 milliseconds. */
	UNIT_10_MS    = 10000,      /**< Number of microseconds in 10 milliseconds. */
    UNIT_20_MS    = 20000,      /**< Number of microseconds in 20 milliseconds. */
    UNIT_30_MS    = 30000,      /**< Number of microseconds in 30 milliseconds. */
    UNIT_40_MS    = 40000,      /**< Number of microseconds in 30 milliseconds. */
    UNIT_50_MS    = 50000,      /**< Number of microseconds in 50 milliseconds. */
	UNIT_100_MS   = 100000      /**< Number of microseconds in 100 milliseconds. */
};

typedef enum
{
    SYSTEM_NOSLEEP_NULL    = 0,
    SYSTEM_NOSLEEP_ADC     = BIT(0),
    SYSTEM_NOSLEEP_BUTTON  = BIT(1),
    SYSTEM_NOSLEEP_PDM     = BIT(2),
	SYSTEM_NOSLEEP_TIMER0  = BIT(3),
    SYSTEM_NOSLEEP_TIMER1  = BIT(4),
    SYSTEM_NOSLEEP_SYSTICK = BIT(5),
    SYSTEM_NOSLEEP_USB     = BIT(6),
    SYSTEM_NOSLEEP_WHEEL   = BIT(7),
    SYSTEM_NOSLEEP_ALL     = 0xFF,
} system_nosleep_evt_t;

typedef enum
{
    BLE_IDLE = 0x00,
    BLE_ADV,
    BLE_CONNECTING,
    BLE_CONNECTED,
    BLE_DISCONNECTED,
    BLE_ERROR,
} ble_status_t;

typedef enum
{
    DEVICE_WORK = 0x00,
    DEVICE_IDLE,
    DEVICE_SLEEP,
} device_status_t;

typedef enum
{
    WORK_24G_MODE = 0x00,
	WORK_BT1_MODE = 0x01,
	WORK_BT2_MODE = 0x02,
    WORK_BT3_MODE = 0x03,
    WORK_BT_END_MODE = WORK_BT2_MODE,
    WORK_USB_MODE = 0x04,
	WORK_END_MODE = WORK_USB_MODE,
} work_mode_t;

enum
{
    HID_KEYBOARD_BYTE_DATA = 0x00,
    HID_KEYBOARD_BIT_DATA,
    HID_CONSUME_DATA,
    HID_SYSCTRL_DATA,
    HID_MOUSE_DATA,
    HID_VENDOR_DATA
};

typedef enum
{
  KEYBOARD_LED_NUMLOCK    = BIT(0), // Num Lock LED
  KEYBOARD_LED_CAPSLOCK   = BIT(1), // Caps Lock LED
  KEYBOARD_LED_SCROLLLOCK = BIT(2), // Scroll Lock LED
  KEYBOARD_LED_COMPOSE    = BIT(3), // Composition Mode
  KEYBOARD_LED_KANA       = BIT(4), // Kana mode
} keyboard_led_t;

typedef enum
{
	REPORT_1000 = 1,
	REPORT_500 = 2,
	REPORT_250 = 4,
  REPORT_125 = 8,
} report_rate_t;

typedef enum
{
    UNKNOWN_SYSTEM,
    IOS_SYSTEM,
    ANDROID_SYSTEM,
    WINDOWS_SYSTEM,
} central_system_t;

typedef struct
{
		uint16_t device_sleep_cnt;
	  report_rate_t curr_report_rate;
    uint8_t mouse_curr_button;
    int8_t mouse_curr_wheel;
    int8_t mouse_curr_side_wheel;
		device_status_t device_status;
		ble_status_t ble_status;
		bool is_bt_pairing;
    
    bool is_test_mode;
    
		uint8_t keyboard_led;
   
    uint8_t bt_temp_mac[MAC_ADDR_LEN]; // 设备配对临时MAC
    central_system_t central_system;   // 主机系统
    uint8_t mouse_type;
    uint8_t sensor_angle;
    uint8_t sensor_model;
    uint8_t mode;
    bool is_url_sending;               // URL是否正在发送
		uint8_t cloud_mode
} device_param_t;

/*
 * GLOBAL VARIABLES (全局变量)
 */
extern device_param_t device_param;

/*
 * EXTERN FUNCTIONS (外部函数)
*/
void system_nosleep_evt_set(system_nosleep_evt_t evt, bool en);
bool system_nosleep_evt_get(system_nosleep_evt_t evt);

#endif /* __PROJ_MAIN_H */
