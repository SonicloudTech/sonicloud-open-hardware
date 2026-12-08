#include "include.h"



#define GPIO_T1_T3              GPIO_C
#define GPIO_PIN_T1             GPIO_PIN_2     
#define GPIO_PIN_T2             GPIO_PIN_1 
#define GPIO_PIN_T3             GPIO_PIN_0 

#define GPIO_T4_T5              GPIO_D
#define GPIO_PIN_T4             GPIO_PIN_3    
#define GPIO_PIN_T5             GPIO_PIN_2 
             




/* 写引脚 */



typedef struct {
    enum_GPIOx_t port;
    uint16_t      pin;
} smg_pin_t;

/* index 从 1 开始，对应图纸上的 1~5 */
static const smg_pin_t smg_pins[6] = {
    {0, 0},                           // [0] 占位不用
    {GPIO_T1_T3, GPIO_PIN_T1},        // [1] T1
    {GPIO_T1_T3, GPIO_PIN_T2},        // [2] T2
    {GPIO_T1_T3, GPIO_PIN_T3},        // [3] T3
    {GPIO_T4_T5, GPIO_PIN_T4},        // [4] T4
    {GPIO_T4_T5, GPIO_PIN_T5},        // [5] T5
};

typedef struct {
    uint8_t hi;    // 高电平脚编号 1~5
    uint8_t lo;    // 低电平脚编号 1~5
} smg_seg_t;

/* 只列出我们要用的段：K1/K2/B1/C1 + 第二位(A2~G2) + 第三位(A3~G3) */
enum {
    SEG_K1 = 0,
    SEG_K2,
    SEG_B1,
    SEG_C1,

    SEG_A2, SEG_B2, SEG_C2, SEG_D2, SEG_E2, SEG_F2, SEG_G2,
    SEG_A3, SEG_B3, SEG_C3, SEG_D3, SEG_E3, SEG_F3, SEG_G3,

    SEG_MAX
};

static const smg_seg_t smg_seg_map[SEG_MAX] = {
    /* K1/K2/B1/C1（左边小灯），来自图纸左侧 */
    [SEG_K1] = {3, 5},  // K1: 3->5
    [SEG_K2] = {2, 5},  // K2: 2->5
    [SEG_B1] = {3, 4},  // B1: 3->4
    [SEG_C1] = {2, 4},  // C1: 2->4

    /* 第二位数码管：A2~G2，对应图纸中间一排 */
    [SEG_A2] = {2, 3},  // A2: 2->3
    [SEG_B2] = {3, 2},  // B2: 3->2
    [SEG_C2] = {4, 3},  // C2: 4->3
    [SEG_D2] = {4, 2},  // D2: 4->2
    [SEG_E2] = {5, 2},  // E2: 5->2
    [SEG_F2] = {5, 3},  // F2: 5->3
    [SEG_G2] = {5, 4},  // G2: 5->4

    /* 第三位数码管：A3~G3，对应图纸最右一排 */
    [SEG_A3] = {1, 2},  // A3: 1->2
    [SEG_B3] = {2, 1},  // B3: 2->1
    [SEG_C3] = {1, 3},  // C3: 1->3
    [SEG_D3] = {3, 1},  // D3: 3->1
    [SEG_E3] = {1, 4},  // E3: 1->4
    [SEG_F3] = {4, 1},  // F3: 4->1
    [SEG_G3] = {5, 1},  // G3: 5->1
};

/* 段位 bit 定义：0:A, 1:B, 2:C, 3:D, 4:E, 5:F, 6:G */
#define SEG_BIT_A   (1u << 0)
#define SEG_BIT_B   (1u << 1)
#define SEG_BIT_C   (1u << 2)
#define SEG_BIT_D   (1u << 3)
#define SEG_BIT_E   (1u << 4)
#define SEG_BIT_F   (1u << 5)
#define SEG_BIT_G   (1u << 6)

/* 数字 0~9 的段码（共阳/共阴无关，这里只是“哪些段要亮”） */
static const uint8_t smg_digit_font[10] = {
    /*0*/ SEG_BIT_A|SEG_BIT_B|SEG_BIT_C|SEG_BIT_D|SEG_BIT_E|SEG_BIT_F,
    /*1*/ SEG_BIT_B|SEG_BIT_C,
    /*2*/ SEG_BIT_A|SEG_BIT_B|SEG_BIT_D|SEG_BIT_E|SEG_BIT_G,
    /*3*/ SEG_BIT_A|SEG_BIT_B|SEG_BIT_C|SEG_BIT_D|SEG_BIT_G,
    /*4*/ SEG_BIT_B|SEG_BIT_C|SEG_BIT_F|SEG_BIT_G,
    /*5*/ SEG_BIT_A|SEG_BIT_C|SEG_BIT_D|SEG_BIT_F|SEG_BIT_G,
    /*6*/ SEG_BIT_A|SEG_BIT_C|SEG_BIT_D|SEG_BIT_E|SEG_BIT_F|SEG_BIT_G,
    /*7*/ SEG_BIT_A|SEG_BIT_B|SEG_BIT_C,
    /*8*/ SEG_BIT_A|SEG_BIT_B|SEG_BIT_C|SEG_BIT_D|SEG_BIT_E|SEG_BIT_F|SEG_BIT_G,
    /*9*/ SEG_BIT_A|SEG_BIT_B|SEG_BIT_C|SEG_BIT_D|SEG_BIT_F|SEG_BIT_G,
};

static void smg_pin_mode_input(uint8_t idx)
{
		__SYSTEM_GPIO_CLK_ENABLE();
    GPIO_InitTypeDef GPIO_Handle;
    GPIO_Handle.Pin  = smg_pins[idx].pin;
    GPIO_Handle.Mode = GPIO_MODE_INPUT;      // 高阻
	  GPIO_Handle.Pull = GPIO_PULLDOWN;
    gpio_init(smg_pins[idx].port, &GPIO_Handle);
}
static void smg_pin_mode_output(uint8_t idx)
{
		__SYSTEM_GPIO_CLK_ENABLE();
    GPIO_InitTypeDef GPIO_Handle;
    GPIO_Handle.Pin  = smg_pins[idx].pin;
    GPIO_Handle.Mode = GPIO_MODE_OUTPUT_PP;  // 推挽输出
	  GPIO_Handle.Pull = GPIO_PULLDOWN;
    gpio_init(smg_pins[idx].port, &GPIO_Handle);
}

/* 所有脚关灯（高阻输入） */
void smg_all_off(void)
{
    for (uint8_t i = 1; i <= 5; ++i) {
        smg_pin_mode_input(i);
    }
}

static void smg_pin_set(uint8_t idx, uint8_t level)
{
    gpio_write_pin(smg_pins[idx].port, smg_pins[idx].pin,
                   level ? GPIO_PIN_SET : GPIO_PIN_CLEAR);
}
/* 点亮一颗 LED（hi->lo），其余高阻 */
static void smg_led_on(uint8_t hi, uint8_t lo)
{

    smg_all_off();

    smg_pin_mode_output(hi);
    smg_pin_set(hi, 1);

    smg_pin_mode_output(lo);
    smg_pin_set(lo, 0);
}

void smg_init() {

	__SYSTEM_GPIO_CLK_ENABLE();
	GPIO_InitTypeDef  GPIO_Handle_T1_T3;
	GPIO_Handle_T1_T3.Pin = GPIO_PIN_T1 | GPIO_PIN_T2 | GPIO_PIN_T3; 
  GPIO_Handle_T1_T3.Mode = GPIO_MODE_OUTPUT_PP; 
	gpio_init(GPIO_T1_T3, &GPIO_Handle_T1_T3); 
	
  GPIO_InitTypeDef  GPIO_Handle_T4_T5;
	GPIO_Handle_T4_T5.Pin = GPIO_PIN_T4 | GPIO_PIN_T5; 
  GPIO_Handle_T4_T5.Mode = GPIO_MODE_OUTPUT_PP; 
	gpio_init(GPIO_T4_T5, &GPIO_Handle_T4_T5);
  smg_all_off();	

}

/* 当前要显示的两位数字的段码缓存：index 0 -> 第2位, 1 -> 第3位 */
static volatile uint8_t smg_buf[2] = {0, 0};


/* num: 0~99，十位显示在第2位，个位显示在第3位 */
uint8_t b1_on = 0;
uint8_t c1_on = 0;
void smg_set_number(uint8_t num)
{
    if (num >= 100) {
     
			   smg_buf[0] = smg_digit_font[0];  // 第2位
        smg_buf[1] = smg_digit_font[0];  // 第3位
               // B1/C1 常亮
        b1_on = 1;
        c1_on = 1;
		}
		else {
			
			uint8_t tens = num / 10;
      uint8_t ones = num % 10;
    smg_buf[0] = smg_digit_font[tens];  // 第2位
    smg_buf[1] = smg_digit_font[ones];  // 第3位
			  b1_on = 0;
        c1_on = 0;
		}
}

link_led_t g_links[LINK_MAX] = {
    { LED_MODE_OFF, 0, SEG_K1 },  // LINK_BT -> K1
    { LED_MODE_OFF, 0, SEG_K2 },  // LINK_24G -> K2
};

void smg_set_link_state(link_id_t id, link_state_t st)
{
    if (id >= LINK_MAX) return;
    link_led_t *p = &g_links[id];

    switch (st) {
    case LINK_STATE_DISCONNECTED:
        p->mode = LED_MODE_BLINK_FAST;
        break;
    case LINK_STATE_CONNECTED:
        p->mode = LED_MODE_SOLID;
        break;
    case LINK_STATE_RECONNECTING:
        p->mode = LED_MODE_BLINK_SLOW;
        break;
    default:
        p->mode = LED_MODE_OFF;
        break;
    }
}

static void update_link_led(link_led_t *p)
{
    switch (p->mode) {
    case LED_MODE_OFF:
        p->visible = 0;
        break;

    case LED_MODE_SOLID:
        p->visible = 1;
        break;

    case LED_MODE_BLINK_FAST:
            p->visible ^= 1;
        break;

    case LED_MODE_BLINK_SLOW:
            p->visible ^= 1;
        break;
    }
}

void  update_link_led_time() {
  if(device_param.mode == WORK_BT1_MODE) {
	 update_link_led(&g_links[LINK_BT]);
	printf("mode %d\r\n",g_links[LINK_BT].mode);
	printf("seg_idx %d\r\n",g_links[LINK_BT].seg_idx);
	printf("seg_idx %d\r\n",g_links[LINK_BT].visible);
}
	else {
	    update_link_led(&g_links[LINK_24G]);
		printf("mode %d\r\n",g_links[LINK_24G].mode);
		printf("seg_idx %d\r\n",g_links[LINK_24G].seg_idx);
		printf("seg_idx %d\r\n",g_links[LINK_24G].visible);
	}
}



/* 扫描一次，只点亮一个段；需要周期性调用，比如 1~2ms 调用一次 */
void smg_scan_step(void)
{
    static uint8_t scan_idx = 0;   // 0..17
    smg_all_off();

//    // 先更新两个链路灯的闪烁状态
//    for (uint8_t i = 0; i < LINK_MAX; ++i) {
//        update_link_led(&g_links[i]);
//    }

    // 在 0..17 中寻找下一个要亮的 LED
    for (uint8_t i = 0; i < 18; ++i) {
        scan_idx++;
        if (scan_idx >= 18) scan_idx = 0;

        const smg_seg_t *seg = NULL;

        if (scan_idx < 14) {
            // 数码管两位
            uint8_t digit_idx = (scan_idx < 7) ? 0 : 1;
            uint8_t seg_bit   = (scan_idx < 7) ? scan_idx : (scan_idx - 7);

            if (!(smg_buf[digit_idx] & (1u << seg_bit))) {
                continue;
            }

            if (digit_idx == 0) {
                switch (seg_bit) {
                case 0: seg = &smg_seg_map[SEG_A2]; break;
                case 1: seg = &smg_seg_map[SEG_B2]; break;
                case 2: seg = &smg_seg_map[SEG_C2]; break;
                case 3: seg = &smg_seg_map[SEG_D2]; break;
                case 4: seg = &smg_seg_map[SEG_E2]; break;
                case 5: seg = &smg_seg_map[SEG_F2]; break;
                case 6: seg = &smg_seg_map[SEG_G2]; break;
                }
            } else {
                switch (seg_bit) {
                case 0: seg = &smg_seg_map[SEG_A3]; break;
                case 1: seg = &smg_seg_map[SEG_B3]; break;
                case 2: seg = &smg_seg_map[SEG_C3]; break;
                case 3: seg = &smg_seg_map[SEG_D3]; break;
                case 4: seg = &smg_seg_map[SEG_E3]; break;
                case 5: seg = &smg_seg_map[SEG_F3]; break;
                case 6: seg = &smg_seg_map[SEG_G3]; break;
                }
            }
        } else if (scan_idx == 14) {
            // B1
            if (!b1_on) continue;
            seg = &smg_seg_map[SEG_B1];
        } else if (scan_idx == 15) {
            // C1
            if (!c1_on) continue;
            seg = &smg_seg_map[SEG_C1];
        } else if (scan_idx == 16) {
            // K1: 蓝牙
					 if(device_param.mode != WORK_BT1_MODE) continue;
            link_led_t *lk = &g_links[LINK_BT];
            if (!lk->visible) continue;
            seg = &smg_seg_map[lk->seg_idx];
        } else { // scan_idx == 17
            // K2: 2.4G
					if(device_param.mode != WORK_24G_MODE) continue;
            link_led_t *lk = &g_links[LINK_24G];
            if (!lk->visible) continue;
            seg = &smg_seg_map[lk->seg_idx];
        }

        if (seg) {
            smg_led_on(seg->hi, seg->lo);
            return;
        }
    }

    // 没有任何灯需要亮，就保持全灭
}



