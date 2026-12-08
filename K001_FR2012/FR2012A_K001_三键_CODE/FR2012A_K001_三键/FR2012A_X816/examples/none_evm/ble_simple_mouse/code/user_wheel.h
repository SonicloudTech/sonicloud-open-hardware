#ifndef __USER_WHEEL_H
#define __USER_WHEEL_H

#define WHEEL_PIN_PORT            GPIO_PORT_D

#define WHEEL_A_IN_PIN            (1 << GPIO_BIT_0)
#define WHEEL_A_IN_PIN_BIT        GPIO_BIT_0
#define WHEEL_A_IN_GPIO           GPIO_PD0

#define WHEEL_B_IN_PIN            (1 << GPIO_BIT_3)
#define WHEEL_B_IN_PIN_BIT        GPIO_BIT_3
#define WHEEL_B_IN_GPIO           GPIO_PD3

void user_wheel_init(void);
void user_wheel_deinit(void);
void wheel_pin_irq_cb(uint32_t pin_value);

#endif /* __USER_WHEEL_H */
