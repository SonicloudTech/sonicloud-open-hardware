#ifndef __USER_WHEEL_SIDE_H
#define __USER_WHEEL_SIDE_H

#if 0
#define WHEEL_SIDE_PIN_PORT           GPIO_PORT_C

#define WHEEL_SIDE_A_IN_PIN           (1 << GPIO_BIT_3)
#define WHEEL_SIDE_A_IN_PIN_BIT       GPIO_BIT_3
#define WHEEL_SIDE_A_IN_GPIO          GPIO_PC3

#define WHEEL_SIDE_B_IN_PIN           (1 << GPIO_BIT_4)
#define WHEEL_SIDE_B_IN_PIN_BIT       GPIO_BIT_4
#define WHEEL_SIDE_B_IN_GPIO          GPIO_PC4

void user_side_wheel_init(void);
void user_side_wheel_deinit(void);
void side_wheel_pin_irq_cb(uint32_t pin_value);
#else
#define user_side_wheel_init()           ((void)0)
#define user_side_wheel_deinit()         ((void)0)
#define side_wheel_pin_irq_cb(pin_value) ((void)0)
#endif

#endif /* __USER_WHEEL_SIDE_H */
