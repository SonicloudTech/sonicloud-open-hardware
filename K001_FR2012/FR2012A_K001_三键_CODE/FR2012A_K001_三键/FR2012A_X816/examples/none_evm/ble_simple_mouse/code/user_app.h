#ifndef __USER_APP_H
#define __USER_APP_H

#include <stdint.h>


typedef struct {
    uint8_t click;
    int8_t delta_x;
    int8_t delta_y;
    int8_t wheel;
} hid_mouse_param_t;

extern hid_mouse_param_t hid_mouse_param;



void device_key_send(uint8_t key_value);
void ble_rx_data_cope(uint8_t *p_data, uint8_t len);
void device_key_send(uint8_t key_value);
void hid_keyboard_value_send(uint8_t *keyvalue);
void hid_consumer_value_send(uint16_t key_code);

void hid_mouse_value_send(uint8_t click, int8_t x, int8_t y, int8_t wheel);
void ble_app_data_tx(uint8_t *tx_buff,uint8_t len);
void mic_data_tx(uint8_t *tx_buff,uint8_t len);
void cloud_key_send(uint8_t key_value, uint8_t func_value);


#endif /* __USER_APP_H */
