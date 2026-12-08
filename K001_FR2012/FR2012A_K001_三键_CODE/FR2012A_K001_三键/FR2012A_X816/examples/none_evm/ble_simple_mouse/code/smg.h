#ifndef __SMG_H
#define __SMG_H

#include <stdint.h>
#include <stdbool.h>
#include "sys_utils.h"


typedef enum {
    LINK_STATE_DISCONNECTED = 0,   // 未连接
    LINK_STATE_CONNECTED,          // 已连接
    LINK_STATE_RECONNECTING,       // 回连中/搜索中
} link_state_t;


typedef enum {
    LED_MODE_OFF = 0,
    LED_MODE_SOLID,        // 常亮
    LED_MODE_BLINK_FAST,   // 快闪
    LED_MODE_BLINK_SLOW,   // 慢闪
} led_mode_t;

typedef enum {
    LINK_BT = 0,     // 蓝牙 -> K1
    LINK_24G = 1,   // 2.4G -> K2
    LINK_MAX
} link_id_t;

typedef struct {
    led_mode_t mode;
//    uint16_t   cnt;       // 闪烁计数
    uint8_t    visible;   // 当前这一时刻是否应该点亮
    uint8_t    seg_idx;   // 在 smg_seg_map 里的索引，比如 SEG_K1 / SEG_K2
} link_led_t;



void smg_init(void);
void smg_scan_step(void);
void smg_all_off(void);
void smg_set_number(uint8_t num);
void smg_set_link_state(link_id_t id, link_state_t st);
void update_link_led_time(void);
#endif
