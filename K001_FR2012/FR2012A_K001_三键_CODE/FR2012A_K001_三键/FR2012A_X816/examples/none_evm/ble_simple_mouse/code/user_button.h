#ifndef __USER_BUTTON_H
#define __USER_BUTTON_H

#define BUTTON_PMU_KEYSCAN  0
#define BUTTON_PMU_GPIO     1

#define BUTTON_TYPE         BUTTON_PMU_GPIO

#if (BUTTON_TYPE == BUTTON_PMU_KEYSCAN)
    /* Keyscan GPIO Setting ROW: PC3~PC5 COL: PC0~PC2 */
    #define BUTTON_KEYSCAN_ROW_PORT                     ROW_PORT_C
    #define BUTTON_KEYSCAN_ROW_BITS                     (BIT(GPIO_BIT_3)|BIT(GPIO_BIT_4)|BIT(GPIO_BIT_5))

    #define BUTTON_KEYSCAN_COL_GROUPA_PORT_A0_A7_BITS   (0)
    #define BUTTON_KEYSCAN_COL_GROUPA_PORT_B0_B7_BITS   (0)
    #define BUTTON_KEYSCAN_COL_GROUPA_PORT_C0_C3_BITS   (BIT(GPIO_BIT_0)|BIT(GPIO_BIT_1)|BIT(GPIO_BIT_2))

    #define BUTTON_KEYSCAN_COL_GROUPB_PORT_C4_C7_BITS   (0)
    #define BUTTON_KEYSCAN_COL_GROUPB_PORT_D0_D7_BITS   (0)
#else
    /* 三键键盘(K001_3K_3M_ARGB V1.0): K2/K3/K4 分别对应 PC7/PC6/PC5, 低电平有效, PC4不接按键
       K6(PC3)为旋钮编码器按压键; PB1/PA7 用作三模开关档位检测(见user_gpio.h) */
    #define K2_BUTTON_PORT       		GPIO_PORT_C
    #define K2_BUTTON_BIT        		GPIO_BIT_7
    #define K2_BUTTON_BITS       		(1 << GPIO_BIT_7)
    #define K2_BUTTON_PIN_VAL    		GPIO_PC7
    
    #define K3_BUTTON_PORT      		GPIO_PORT_C
    #define K3_BUTTON_BIT       		GPIO_BIT_6
    #define K3_BUTTON_BITS      		(1 << GPIO_BIT_6)
    #define K3_BUTTON_PIN_VAL   		GPIO_PC6
		
		#define K4_BUTTON_PORT      		GPIO_PORT_C
    #define K4_BUTTON_BIT       		GPIO_BIT_5
    #define K4_BUTTON_BITS      		(1 << GPIO_BIT_5)
    #define K4_BUTTON_PIN_VAL   		GPIO_PC5

    #define K6_BUTTON_PORT      		GPIO_PORT_C
    #define K6_BUTTON_BIT       		GPIO_BIT_3
    #define K6_BUTTON_BITS      		(1 << GPIO_BIT_3)
    #define K6_BUTTON_PIN_VAL   		GPIO_PC3
#endif

void user_button_init(void);
void right_button_int(void);

void right_button_deint(void);

#endif /* __USER_BUTTON_H */
