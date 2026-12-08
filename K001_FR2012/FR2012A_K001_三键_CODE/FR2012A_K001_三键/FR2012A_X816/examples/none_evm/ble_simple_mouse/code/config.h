#ifndef __CONFIG_H
#define __CONFIG_H

/* ---------------------------------- 研发配置 ---------------------------------- */
/* 内部软件版本 */
#define FIREWARE_VERSION                (0x0001)
#define FIREWARE_VERSION_STR            "0001"


/* 看门狗使能 */
#define WDT_ENABLE                      1

/* 测试管脚定义，使能后可使用test_pin_set(0/1)函数反转该IO */
#define TEST_PIN_ENABLE                 0
#define TEST_PIN_PORT                   GPIO_PORT_A
#define TEST_PIN_BIT                    GPIO_BIT_0

#if (TEST_PIN_ENABLE == 0)
#define test_pin_set(status)
#endif

#endif /* __CONFIG_H */
