#ifndef __USER_SENSOR_H
#define __USER_SENSOR_H

/*
 * INCLUDES (包含头文件)
*/

/*
 * MACROS (宏定义)
*/
#define SENSOR_MOTSWK_PORT      GPIO_PORT_C
#define SENSOR_MOTSWK_BITS      (1 << GPIO_BIT_7)
#define SENSOR_MOTSWK_GPIO      GPIO_PC7

#define SENSOR_SCLK_PORT        GPIO_PORT_C
#define SENSOR_SCLK_BITS        (1 << GPIO_BIT_6)
#define SENSOR_SCLK_DIR         GPIO->PortC_OutputEN
#define SENSOR_SCLK_DATA        GPIO->PortC_DATA

#define SENSOR_SDIO_PORT        GPIO_PORT_B
#define SENSOR_SDIO_BITS        (1 << GPIO_BIT_1)
#define SENSOR_SDIO_DIR         GPIO->PortB_OutputEN
#define SENSOR_SDIO_DATA        GPIO->PortB_DATA


//#define SENSOR_MOTSWK_PORT      GPIO_PORT_A
//#define SENSOR_MOTSWK_BITS      (1 << GPIO_BIT_7)
//#define SENSOR_MOTSWK_GPIO      GPIO_PA7

//#define SENSOR_SCLK_PORT        GPIO_PORT_A
//#define SENSOR_SCLK_BITS        (1 << GPIO_BIT_6)
//#define SENSOR_SCLK_DIR         GPIO->PortA_OutputEN
//#define SENSOR_SCLK_DATA        GPIO->PortA_DATA

//#define SENSOR_SDIO_PORT        GPIO_PORT_A
//#define SENSOR_SDIO_BITS        (1 << GPIO_BIT_3)
//#define SENSOR_SDIO_DIR         GPIO->PortA_OutputEN
//#define SENSOR_SDIO_DATA        GPIO->PortA_DATA


//#define SENSOR_MOTSWK_PORT      GPIO_PORT_B
//#define SENSOR_MOTSWK_BITS      (1 << GPIO_BIT_1)
//#define SENSOR_MOTSWK_GPIO      GPIO_PB1

//#define SENSOR_SCLK_PORT        GPIO_PORT_C
//#define SENSOR_SCLK_BITS        (1 << GPIO_BIT_6)
//#define SENSOR_SCLK_DIR         GPIO->PortC_OutputEN
//#define SENSOR_SCLK_DATA        GPIO->PortC_DATA

//#define SENSOR_SDIO_PORT        GPIO_PORT_C
//#define SENSOR_SDIO_BITS        (1 << GPIO_BIT_7)
//#define SENSOR_SDIO_DIR         GPIO->PortC_OutputEN
//#define SENSOR_SDIO_DATA        GPIO->PortC_DATA


//#define SENSOR_MOTSWK_PORT      GPIO_PORT_C
//#define SENSOR_MOTSWK_BITS      (1 << GPIO_BIT_7)
//#define SENSOR_MOTSWK_GPIO      GPIO_PC7

//#define SENSOR_SCLK_PORT        GPIO_PORT_C
//#define SENSOR_SCLK_BITS        (1 << GPIO_BIT_6)
//#define SENSOR_SCLK_DIR         GPIO->PortC_OutputEN
//#define SENSOR_SCLK_DATA        GPIO->PortC_DATA

//#define SENSOR_SDIO_PORT        GPIO_PORT_C
//#define SENSOR_SDIO_BITS        (1 << GPIO_BIT_7)
//#define SENSOR_SDIO_DIR         GPIO->PortC_OutputEN
//#define SENSOR_SDIO_DATA        GPIO->PortC_DATA

/*
 * CONSTANTS (常量定义)
*/
// User Definition
#define UNKNOWN     0x00
#define PAW3205     0x01
#define PAW3212     0x02
#define PAW3065     0x03
#define PAW3065XY   0x04
#define KA8         0x05
#define KA8G2       0x06
#define KA5857      0x07
#define PAW3395     0x08
#define SG8670      0x09
#define SG8925      0x0A
#define SENSOR_MAX  0x0B
    
/*
 * GLOBAL VARIABLES (全局变量)
*/

/*
 * PUBLIC FUNCTIONS (全局函数)
*/

void sensor_gpio_cpu_init(void);
void sensor_gpio_pmu_init(void);

void sensor_sync_clk(void);
void sensor_dpi_init(uint16_t dpi);
void btn_dpi_set(void);
uint8_t user_sensor_init(void);

void sensor_poweron(void);
void sensor_powerdown(void);

void sensor_motion_pin_irq_cb(uint32_t pin_value);
uint8_t sensor_get_motion(int8_t * p_x_delta, int8_t * p_y_delta);

extern const uint8_t SENSOR_DPI_TABLE[SENSOR_MAX][3];
extern const uint8_t SENSOR_DPI_LEVEL_TABLE[SENSOR_MAX][4];

#endif /* __USER_SENSOR_H */
