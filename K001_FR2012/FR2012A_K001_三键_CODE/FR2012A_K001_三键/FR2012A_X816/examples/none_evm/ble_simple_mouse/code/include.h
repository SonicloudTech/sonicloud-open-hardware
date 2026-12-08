#ifndef __INCLUDE_H
#define __INCLUDE_H

#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#include "config.h"
#include "proj_main.h"
#include "user_config.h"

#include "user_adc.h"
#include "user_app.h"
#include "user_bat.h"
#include "user_led.h"
#include "user_pdm.h"
#include "user_usb.h"
#include "user_wdt.h"
#include "user_bond.h"
#include "user_func.h"
#include "user_gpio.h"
#include "user_task.h"
#include "user_sleep.h"
#include "user_timer.h"
#include "user_wheel.h"
#include "user_side_wheel.h"
#include "user_button.h"
#include "user_sensor.h"
#include "user_inflash.h"
#include "user_usb_hid.h"
#include "user_argb.h"
#include "user_customize_button.h"

#include "co_log.h"
#include "binary.h"
#include "ringbuffer.h"
#include "audio_encoder.h"

#include "os_mem.h"
#include "os_task.h"
#include "os_msg_q.h"
#include "os_timer.h"

#include "ota.h"
#include "hid_service.h"
#include "ota_service.h"
#include "batt_service.h"
#include "dev_info_service.h"
#include "simple_gatt_service.h"
#include "ble_simple_peripheral.h"

#include "driver_adc.h"
#include "driver_pdm.h"
#include "driver_pmu.h"
#include "driver_rtc.h"
#include "driver_wdt.h"

#include "driver_gpio.h"
#include "driver_uart.h"
#include "driver_timer.h"
#include "driver_button.h"
#include "driver_keyscan.h"
#include "driver_spi.h"


#endif /* __INCLUDE_H */
