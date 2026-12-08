#ifndef __USER_USB_H
#define __USER_USB_H

#include "usb_core.h"

#if 0
#define USB_GPIO_PHY		1 // 0:GPIO  1:Phy
#else
#define USB_GPIO_PHY		0 // 0:GPIO  1:Phy

#define USB_GPIO		GPIO_A
#define USB_DP_PIN		GPIO_PIN_4
#define USB_DM_PIN		GPIO_PIN_5

#define USB_PORT		GPIO_PORT_A
#define USB_DP_BIT		GPIO_BIT_4
#define USB_DM_BIT		GPIO_BIT_5
#endif

void user_usb_init(void);
void user_usb_deinit(void);

void usb_ready_status_set(bool en);
bool usb_ready_status_get(void);

void usb_Resume_Handler(void);
void usb_Suspend_Handler(void);

void usb_suspend_status_set(bool en);
bool usb_suspend_status_get(void);
bool usb_resume_signal_send(void);

bool is_usb_enpoint_busy(enum_Endpoint_t endpoint);

#endif /* __USER_USB_H */
