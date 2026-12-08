#ifndef __USER_GPIO_H
#define __USER_GPIO_H

/* 三模拨动开关档位检测 (K001_3K_3M_ARGB V1.0原理图):
   开关公共极接地, BT档经D3将PA7拉低, 2.4G档经D5将PB1拉低, 关机档两脚均靠内部上拉为高 */
#define BT_SELECT_DETECT_PORT         GPIO_PORT_A
#define BT_SELECT_DETECT_BIT          GPIO_BIT_7
#define BT_SELECT_DETECT_BITS         (1 << GPIO_BIT_7)

#define RF_SELECT_DETECT_PORT         GPIO_PORT_B
#define RF_SELECT_DETECT_BIT          GPIO_BIT_1
#define RF_SELECT_DETECT_BITS         (1 << GPIO_BIT_1)

#define USB_IN_DETECT_PORT              GPIO_PORT_A
#define USB_IN_DETECT_BIT               GPIO_BIT_6
#define USB_IN_DETECT_BITS              (1 << GPIO_BIT_6)

/* 充电状态检测: PC0/CHARG_LED, 接TP4065 Status(开漏输出), 低电平=充电中, 输入上拉 */
#define CHARG_DETECT_PORT               GPIO_PORT_C
#define CHARG_DETECT_BIT                GPIO_BIT_0
#define CHARG_DETECT_BITS               (1 << GPIO_BIT_0)

//#define USB_BAT_DETECT_PORT         GPIO_PORT_C
//#define USB_BAT_DETECT_BIT          GPIO_BIT_0
//#define USB_BAT_DETECT_BITS         (1 << GPIO_BIT_0)

void user_gpio_init(void);
void usb_in_pin_irq_cb(void);
void mode_select_pin_read(void);
void usb_check_pin_init(void);

#endif /* __USER_GPIO_H */
