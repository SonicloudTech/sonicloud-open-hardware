#ifndef __CUSTOM_BTN_H
#define __CUSTOM_BTN_H

/*
 * INCLUDES (包含头文件)
*/
#include <stdint.h>

/*
 * MACROS (宏定义)
*/


/*
 * CONSTANTS (常量定义)
*/


/*
 * GLOBAL VARIABLES (全局变量)
*/
//----------------macro button--------------------
typedef struct{
	uint16_t state;//0x10 keyboard, 0x20 mute, 0x30 mouse_button, 0x04 delay, 0x05 xy
	uint16_t delay;//delay_time
	int16_t action;//bution_index \ xy_value
}customize_button;

typedef struct{
	uint8_t key_value;//mouse button(left right middle.....)
	uint8_t button_fun;//normal/macro
	uint16_t action_max;//0-2
	customize_button action[50];//macro action
}macro_button;

extern macro_button macro_btn;

void button_func_set(uint8_t *p_data, uint8_t len);
void btn_cfg_guard_start(void);
void btn_cfg_guard_tick(void);
void macro_function(uint8_t action_max);
void macro_timer_init(void);
bool macro_is_busy(void);   /* 宏回放进行中(可弃报文让路判断) */

#endif


;
