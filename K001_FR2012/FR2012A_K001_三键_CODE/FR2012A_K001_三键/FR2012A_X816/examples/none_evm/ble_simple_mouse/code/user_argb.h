#ifndef RGB_H_
#define RGB_H_
#include <stdint.h>

// led number = 6
#define LED_COUNT 6    /* 发4帧: 链上若无第4颗, 多出的一帧被latch吸收无副作用;
                           若有(实测链尾键位灯收不到第3帧会常亮旧颜色), 4帧才能全部刷新 */

// Breath param
#define BREATH_PERIOD_MS  2000  // Duration of a complete respiratory cycle (dark ? light ? dark) in milliseconds
#define BREATH_STEPS       100  // The number of finer steps per cycle, the larger the smoother the process

#define FLOW_INTERVAL_MS   50    // 50ms
#define FLOW_WIDTH         2     // flow LED number(1)

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t brightness;   // ?????g????????? 0~255
    uint8_t speed;        // ??????? 0~255????????
    uint8_t rgb_mode;
    int16_t idx;
} lighting_state_t;


// Color enumeration
typedef enum {
    COLOR_OFF = 0,
    COLOR_RED,
    COLOR_GREEN,
    COLOR_BLUE,
    COLOR_WHITE,
    COLOR_CYAN,
    COLOR_MAGENTA,
    COLOR_YELLOW,
    COLOR_ORANGE,
    COLOR_PURPLE,
} led_color_t;

typedef enum {
    EFFECT_STATIC = 0,   // ???????
    EFFECT_BREATH = 1,   // ???????
    EFFECT_RAINBOW_BREATH,   // ???????
    EFFECT_RAINBOW_FLOW_BREATH,   // ???????
    EFFECT_COLOR_GRADIENT_aaa ,   //???
    EFFECT_FLOW_RAINBOW ,    // ?"?????
    EFFECT_FLOW_SINGLE ,     // ????????
    EFFECT_FLOW_BREATH ,     // ????????
    EFFECT_TIDE_SINGLE,   // ??????
    EFFECT_TIDE_CYCLE,    // ?????????


} lighting_mode_t;


typedef enum {
    ZONE_1 = 0,
    ZONE_2,
    ZONE_3,
    ZONE_4,
    ZONE_5,
    ZONE_6,
    ZONE_NUM,
} led_zone_e;

typedef struct {
    uint8_t r, g, b;
} rgb888_t;

void led_test(); ///RGB????
void lighting_tick_10ms(void);
void argb_init(void);
void argb_spi_resume(void); /* sleep-wakeup: re-enable SPI0 clk or rgb frozen */
void led_all_off(uint8_t r, uint8_t g, uint8_t b);  //???????
void led_set_color(const lighting_state_t *st); //?????????????

void lighting_update(uint32_t now_ms);

void signle_color_mode(rgb888_t c, uint8_t brightness);
void signle_led_color_mode(rgb888_t c, uint8_t brightness, uint8_t idx);
void updata_argb_status(void);
void colorful_change_mode(void);
#endif