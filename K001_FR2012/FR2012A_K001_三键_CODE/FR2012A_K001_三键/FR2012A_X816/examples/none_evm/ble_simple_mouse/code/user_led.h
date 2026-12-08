#ifndef __USER_LED_H
#define __USER_LED_H

void user_led_io_init(void);
void user_led_init(void);
void user_led_timer_init(void);
void user_led_all_off(void);

void lowbat_led_timer_start(void);
void lowbat_led_timer_stop(void);

void work_mode_led_off(void);
void work_mode_led_on(void);
void work_mode_led_start_repeat(void);
void work_mode_led_close_repeat(void);
void work_mode_led_prestart(uint8_t mode);
void work_mode_led_start_fast_repeat(void);
void work_mode_led_activity(void);   /* 活动触点: 连接态亮灯并重新计时静止60s灭 */
void usb_led_open(void);
void usb_led_off(void);


#endif /* __USER_LED_H */
