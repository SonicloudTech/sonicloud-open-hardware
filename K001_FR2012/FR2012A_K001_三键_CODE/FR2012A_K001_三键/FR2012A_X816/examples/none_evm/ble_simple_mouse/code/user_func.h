#ifndef __USER_FUNC_H
#define __USER_FUNC_H

typedef struct 
{
    bool is_keep_click;
    uint8_t click_num;
    uint8_t click_interval;
} fire_key_config_t;

void user_url_send(void);
void user_keyvalue_send(uint8_t keyvalue1, uint8_t keyvalue2);

void user_sensor_timer_sampling(void);
void user_sensor_rtc_sampling(void);
void user_sensor_usb_1k_sampling(void);

#endif /* __USER_FUNC_H */
