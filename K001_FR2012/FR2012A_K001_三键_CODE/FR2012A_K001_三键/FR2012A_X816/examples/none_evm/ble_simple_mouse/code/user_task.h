#ifndef __USER_TASK_H
#define __USER_TASK_H

#include <stdint.h>

typedef enum
{
    USER_EVT_MOUSE_SEND,
    USER_EVT_USB_IN,
    USER_EVT_USB_OUT,
    USER_EVT_APP_RX,
    USER_EVT_BLE_DISCONNECT,
    USER_EVT_ENTER_IDLE,
    USER_EVT_EXIT_IDLE,
    USER_EVT_ENTER_SLEEP,
    USER_EVT_EXIT_SLEEP,
		USER_EVT_BUTTON_TX,
		USER_EVT_SENSOR_TX,
		USER_EVT_QDEC_TX,
} user_event_t;

void user_task_init(void);
void user_event_send(uint8_t event, uint8_t * param, uint8_t len);

#endif /* __USER_TASK_H */
