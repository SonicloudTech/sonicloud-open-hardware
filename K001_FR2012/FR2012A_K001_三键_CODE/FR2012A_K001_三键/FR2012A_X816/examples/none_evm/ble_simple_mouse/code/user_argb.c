#include "include.h"


#define __SPI_CS_Release()    //gpio_write_pin(GPIO_A, GPIO_PIN_7, GPIO_PIN_SET)

#define __SPI_CS_Select()     //gpio_write_pin(GPIO_A, GPIO_PIN_7, GPIO_PIN_CLEAR)

#define __SPI_Read_Data(__BUFFER__, __SIZE__)    spi_master_receive_X1(&SPI0_Handle, (uint16_t *)__BUFFER__, __SIZE__)

#define __SPI_Write_Data(__BUFFER__, __SIZE__)   spi_master_transmit_X1(&SPI0_Handle, (uint16_t *)__BUFFER__, __SIZE__)


GPIO_InitTypeDef   GPIO_Handle;
SPI_HandleTypeDef  SPI0_Handle;

uint8_t buf0[1]={0xc0};
uint8_t buf1[1]={0xf0};
uint8_t buf2[125]={0x00};


os_timer_t argb_10ms_timer;
//¶¨Ê±¸üÐÂled×´Ì¬±êÖ¾
static uint8_t updata_flag = 0;
//ºôÎüµÆÊ¹ÄÜ
static uint8_t breath_enabled = 0;
//ºôÎüµÆµ±Ç°²½Êý(0 ~ BREATH_STEPS-1)
static uint16_t breath_step = 0;
//Á÷Ë®µÆÊ¹ÄÜ
static bool flow_enabled = 0;
//Á÷Ë®µÆÆðÊ¼Î»ÖÃ
static uint16_t flow_position = 0;        //(0 ~ LED_COUNT-1)
//Á÷Ë®µÆ·½Ïò
static int8_t flow_direct = 1;
//ÆðÊ¼ÑÕÉ«
static uint8_t color_idx = 0;
//×Ô¶¨ÒåËæ»úÊý
static uint8_t color_random = 0;
//ÐÇ¿Õ¶à²ÊÊ¹ÄÜ
static uint8_t star_enabled = 0;

// Á÷Ë®µÆ×´Ì¬
typedef enum {
    STATE_BUILD,    // ¹¹½¨½×¶Î ³¤¶ÈµÝÔö
    STATE_MOVE,     // ÒÆ¶¯½×¶Î ÕûÌåÒÆ¶¯
    STATE_SHRINK    // ÊÕËõ½×¶Î ³¤¶ÈµÝ¼õ
} state_t;

//Ñ­»·Á÷Ë®µÆÊ¹ÄÜ
static bool loop_flow_enabled = 0;
static state_t state;
static uint8_t head_pos;    // Í·²¿Ë÷Òý(0~7)
static uint8_t flow_len;         // (0~MAX_LEN)
static uint8_t flow_max_len = FLOW_WIDTH;   // ?????j????????? 1~8

static uint8_t led_index=0;


const uint8_t custom_table[8] = {255, 200, 150, 100, 80, 40, 15, 5};

lighting_state_t  g_light[LED_COUNT];

uint8_t light_buffer[LED_COUNT][3];

static void updata_speed_timer_handle(void *arg);
void breath_tick_handler(void);

void bit0()
{
	__SPI_Write_Data(buf0, 1);

}

void bit1()
{
	__SPI_Write_Data(buf1, 1);
}

void argb_reset(void)
{
	__SPI_CS_Select();
	__SPI_Write_Data(buf2, 125);
	__SPI_CS_Release();
}

void rgb_data(uint8_t dat)
{
	for (uint8_t count1 = 0; count1 < 8; count1++)
	{
	    if (dat & 0x80) {
	        bit1();
	    } else {
	        bit0();
	    }
	    dat <<= 1;   // ×óÒÆ£¬×¼±¸ÏÂÒ»¸öbit
	}
}

void rgb_write(uint8_t r,uint8_t g,uint8_t b)
{
	rgb_data(g);
	rgb_data(r);
	rgb_data(b);
}


/* sleep-wakeup compensation: SPI0 clock gate is cleared during sleep, without
   re-enable rgb_write outputs nothing (LED frozen at last frame = LED off);
   also keep LED_EN power on */
void argb_spi_resume(void)
{
	/* deep-sleep wakeup drops SPI clock AND pin-mux config: restore all
	   (PA2=SPI0 IO0 data line mux, PA3=LED_EN power, SPI controller itself) */
	__SYSTEM_GPIO_CLK_ENABLE();
	__SYSTEM_SPI0_MASTER_CLK_ENABLE();
	__SYSTEM_SPI0_MASTER_CLK_SELECT_96M();

	/* PA3/LED_EN: keep ARGB powered (PMU domain output) */
	pmu_set_pin_to_PMU(GPIO_PORT_A, BIT(3));
	pmu_set_pin_dir(GPIO_PORT_A, BIT(3), GPIO_DIR_OUT);
	pmu_set_pin_pull(GPIO_PORT_A, BIT(3), GPIO_PULL_UP);
	pmu_set_gpio_value(GPIO_PORT_A, BIT(3), 1);

	/* PA2: re-mux to SPI0 IO0 (ARGB data) */
	{
		GPIO_InitTypeDef io;
		io.Pin       = GPIO_PIN_2;
		io.Mode      = GPIO_MODE_AF_PP;
		io.Pull      = GPIO_PULLUP;
		io.Alternate = GPIO_FUNCTION_2;
		gpio_init(GPIO_A, &io);
	}

	spi_master_init(&SPI0_Handle);
}


void argb_init(void)
{
	
/* PA3/LED_EN: Ê¹ÄÜQ1¸ø»Ã²ÊµÆ¹©µç, Ö»Ð´Öµ²»Åä·½ÏòÊ±Êä³ö³Ê¸ß×èµÆÎÞµç */
	pmu_set_pin_to_PMU(GPIO_PORT_A, BIT(3) ); 
	pmu_set_pin_dir(GPIO_PORT_A, BIT(3), GPIO_DIR_OUT);
	pmu_set_pin_pull(GPIO_PORT_A, BIT(3), GPIO_PULL_UP);
	pmu_set_gpio_value(GPIO_PORT_A, BIT(3), 1); 
	
	__SYSTEM_GPIO_CLK_ENABLE();
	__SYSTEM_SPI0_MASTER_CLK_ENABLE();
	__SYSTEM_SPI0_MASTER_CLK_SELECT_96M();

	/* SPI IO Init */
	/* PA6 --- CLK */
	/* PA7 --- CS  */
	/* PA2 --- IO0 */
	/* PA3 --- IO1 */
	/* PA4 --- IO2 */
	/* PA5 --- IO3 */
    GPIO_Handle.Pin       = GPIO_PIN_2;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_2;
    gpio_init(GPIO_A, &GPIO_Handle);

    SPI0_Handle.SPIx                       = SPIM0;
    SPI0_Handle.Init.Work_Mode             = SPI_WORK_MODE_0;
    SPI0_Handle.Init.Frame_Size            = SPI_FRAME_SIZE_8BIT;
    SPI0_Handle.Init.BaudRate_Prescaler    = 18;/*5.33MHz T0H=0.375/T1H=0.75us, 16.40°æÑÕÉ«ÑéÖ¤Í¨¹ýµÄÅäÖÃ*/
    SPI0_Handle.Init.TxFIFOEmpty_Threshold = 20;
    SPI0_Handle.Init.RxFIFOFull_Threshold  = 0;
    spi_master_init(&SPI0_Handle);
		pmu_set_gpio_value(GPIO_PORT_A, BIT(3), 1); 
		os_timer_init(&argb_10ms_timer, updata_speed_timer_handle, NULL);
}

void argb_deinit(void)
{
	pmu_set_pin_to_PMU(GPIO_PORT_A, BIT(3) ); 
	pmu_set_pin_dir(GPIO_PORT_A, BIT(3), GPIO_DIR_OUT);
	pmu_set_pin_pull(GPIO_PORT_A, BIT(3), GPIO_PULL_NONE);
	pmu_set_gpio_value(GPIO_PORT_A, BIT(3), 0); 
}


//9²ÊÑÕÉ«
static const rgb888_t kColorCycle[9] = {
    {0xFF, 0x00, 0x00},   // red ºìÉ«
    {0x00, 0xFF, 0x00},   // green ÂÌÉ«
    {0x00, 0x00, 0xFF},   // blue À¶É«
    {0xFF, 0xFF, 0x00},   // yellow »ÆÉ«
    {0x00, 0xFF, 0xFF},   // cyan ÇàÉ«
    {0xFF, 0x00, 0xFF},   // magenta Æ·ºì
    {0xFF, 0xFF, 0xFF},   // white °×É«
		{0xFF, 0x70, 0x00},   // orange ³ÈÉ«
		{0xA0, 0x20, 0xF0},   // purple ×ÏÉ«
};

static void set_led_color(uint8_t idx, rgb888_t c)
{
	if(idx < LED_COUNT){
		g_light[idx].r = c.r;
		g_light[idx].g = c.g;
		g_light[idx].b = c.b;
		updata_flag = 1;
	}
}

static void set_led_brightness(uint8_t idx, uint8_t brightness)
{
	if(idx < LED_COUNT){
		g_light[idx].brightness = brightness;
		updata_flag = 1;
	}
}

static void set_led_speed(uint8_t idx, uint8_t speed)
{// 10 < speed < 1000
	if(idx < LED_COUNT){
		g_light[idx].speed = speed;
	}
}

static void set_all_led_color(rgb888_t c)
{
	for(uint8_t idx=0; idx < LED_COUNT;idx++){
		set_led_color(idx, c);
	}
}

static void set_all_led_brightness(uint8_t brightness)
{
	for(uint8_t idx = 0; idx < LED_COUNT; idx++){
		set_led_brightness(idx, brightness);
	}
	//printf("r%d g%d b%d\r\n",g_light[0].r, g_light[0].g, g_light[0].b);
}

static void set_all_led_speed(uint8_t idx, uint8_t speed)
{
	for(uint8_t idx = 0; idx < LED_COUNT; idx++){
		set_led_speed(idx, speed);
	}
}
//ºôÎüµÆÖÜÆÚ¸üÐÂ¶¨Ê±Æ÷
static void updata_speed_timer_handle(void *arg)
{
//	os_timer_stop(&argb_10ms_timer);
//	os_timer_start(&argb_10ms_timer, 800, true);
	breath_tick_handler();
	
}

// ---------- Brightness scaling (with optional Gamma correction)----------
static uint8_t scale_with_brightness(uint8_t color_component, uint8_t brightness) {
    // Linear scaling: new = (color * brightness) / 255
    // Use uint16ut to prevent overflow
    uint16_t scaled = (uint16_t)color_component * brightness / 255;
    
    // [Optional] Simple Gamma Correction (making low brightness smoother and more comfortable for the human eye)
    // Here we use the square root approximation: scaled = (uint16_t)(scaled * scaled) / 255;
    // But for the sake of code clarity and linearity, you can feel the difference when the brightness is less than 50 before making a decision
    
    return (uint8_t)scaled;
}

// ----------Core: Refresh the entire frame buffer and send it to the hardware----------
static void rebuild_frame_buffer(void) {
    //Traverse all the LED beads and apply brightness scaling
    for (int i = 0; i < LED_COUNT; i++) {
        light_buffer[i][0] = scale_with_brightness(g_light[i].r, g_light[i].brightness);
        light_buffer[i][1] = scale_with_brightness(g_light[i].g, g_light[i].brightness);
        light_buffer[i][2] = scale_with_brightness(g_light[i].b, g_light[i].brightness);
//					g_light[i].r = scale_with_brightness(g_light[i].r, g_light[i].brightness);
//					g_light[i].g = scale_with_brightness(g_light[i].g, g_light[i].brightness);
//					g_light[i].b = scale_with_brightness(g_light[i].b, g_light[i].brightness);
    }
}

// turn off led
void all_led_off(void) {
		updata_flag = 1;
    // send 0
    for (int i = 0; i < LED_COUNT; i++) {
        rgb_write(0, 0, 0);
    }
		//memset(g_light, 0, sizeof(g_light));
}


/*************************mode***********************
		single color mode
*/
void signle_color_mode(rgb888_t c, uint8_t brightness)
{
	set_all_led_color(c);
	set_all_led_brightness(brightness);
}

void signle_led_color_mode(rgb888_t c, uint8_t brightness, uint8_t idx)
{
		set_led_color(idx, c);
		set_led_brightness(idx, brightness);
}

void colorful_change_mode(void)
{
	if(led_index >=9)
	{
		set_all_led_brightness(0);
		led_index=0;
	}else{
		signle_color_mode(kColorCycle[led_index], 150);
		led_index++;
	}
	
	updata_argb_status();
}

/*************************mode***********************
		colorful mode
*/

void colorful_mode(uint8_t brightness)
{
		for(uint8_t idx = 0; idx < LED_COUNT; idx++){
			set_led_color(idx, kColorCycle[idx%9]);
			set_led_brightness(idx, brightness);
		}
}

/*************************mode***********************
		star colorful mode
*/
// random 0 ~ 9
static uint8_t random_0_9(void) {
    color_idx+=3;
		if(color_idx>250)
			color_idx = 0;
    color_random += (color_idx) % 10;
		if(color_random>245)
			color_random = 0;
		return (color_random) % 10;
}

void star_tick(void) 
{
    if (!star_enabled) 
			return;

    for (int i = 0; i < LED_COUNT; i++) {
        uint8_t idx = random_0_9();
        set_led_color(i, kColorCycle[idx]);
    }
}

void star_start(void) 
{
		star_enabled = 1;
    for (int i = 0; i < LED_COUNT; i++) {
        uint8_t idx = random_0_9();
        set_led_color(i, kColorCycle[idx]);
        set_led_brightness(i, 255);
    }
}

void star_stop(void) 
{
    star_enabled = 0;
}


/*************************mode***********************
		single color breath mode
*/
// The function needs to be called periodically by a timer interrupt
void breath_tick_handler(void) 
{
	//printf("!");
    if (!breath_enabled) return;
    
    
    breath_step++;
    if (breath_step >= BREATH_STEPS) {
        breath_step = 0;
				color_idx++;
				if(color_idx>=9)
					color_idx=0;
				set_all_led_color(kColorCycle[color_idx]);
    }
    
		//¼ÆËãÁÁ¶È
		uint8_t brightness;
		if (breath_step < BREATH_STEPS / 2) {
				brightness = (uint16_t)breath_step * 255 / (BREATH_STEPS / 2);
		} else {
				brightness = 255 - (uint16_t)(breath_step - BREATH_STEPS/2) * 255 / (BREATH_STEPS/2);
		}
    
    // Apply brightness and refresh hardware
		printf("bn:%d\r\n",brightness);
    set_all_led_brightness(brightness);
}

void breath_start(void)
{
		//os_timer_stop(&argb_10ms_timer);
	printf("timer\r\n");
		os_timer_start(&argb_10ms_timer, 100, true);
}

void breath_stop(void)
{
		os_timer_stop(&argb_10ms_timer);
}

void breath_mode(rgb888_t c)
{
		breath_enabled = 1;

		set_all_led_color(c);
		breath_start();
		printf("init r%d g%d b%d\r\n",g_light[0].r, g_light[0].g, g_light[0].b);
}

/*************************mode***********************
		colorful breath mode
*/

void colorful_breath_mode(void)
{
		breath_enabled = 1;
		colorful_mode(0);
		breath_start();
	printf("init r%d g%d b%d\r\n",g_light[0].r, g_light[0].g, g_light[0].b);
}

/*************************mode***********************
		flow mode
*/


//set single led color+brightness
void led_apply_single(uint8_t index, uint8_t r, uint8_t g, uint8_t b, uint8_t brightness) {
    // 
    set_led_brightness(index, brightness);
}

// This function needs to be called periodically (once every FLOW_INTERVAL_MS)
void flow_tick_handler(void) 
{
	if (!flow_enabled) 
		return;

    for (int i = 0; i < LED_COUNT; i++) {
        int distance = (i - flow_position + LED_COUNT) % LED_COUNT;  // 0~LED_COUNT-1
        
        if (distance < FLOW_WIDTH) {
					
					uint8_t brightness = custom_table[distance];   // ²é±í·¨µ÷ÕûÁÁ¶È
					//printf("btns:%d ",brightness);
          set_led_brightness(i, brightness);
					
        }else{
					 set_led_brightness(i, 0);
				}
    }
	//printf("\r\n");
    // ????
    //flow_position = (flow_position + 1) % LED_COUNT;
		
		// ????
    flow_position++;
    if (flow_position >= LED_COUNT) {
        flow_position = 0;
				color_idx++;
				if(color_idx>=9)
					color_idx=0;
				set_all_led_color(kColorCycle[color_idx]);
    }
		//set_led_color(flow_position,kColorCycle[color_idx]);
		//printf("pos:%d\r\n",flow_position);
}

// start flow mode
void flow_start(void) {
    flow_enabled = true;
    flow_position = 0;
		os_timer_start(&argb_10ms_timer, 100, true);
}

void flow_stop(void) {
    flow_enabled = false;
		os_timer_stop(&argb_10ms_timer);
}

void flow_mode(rgb888_t c)
{
	  flow_enabled = 1;
		set_all_led_color(c);
		breath_start();
}


/*************************mode***********************
		loop flow mode 
*/

// 1 ~ LED_COUNT  FLOW_WIDTH
void flow_set_length(uint8_t len)
{
	if (len < 1) len = 1;
	if (len > LED_COUNT) len = LED_COUNT;
	flow_max_len = len;
}

//  LED updata status 
void flow_led_status(void)
{
	if (flow_len == 0) {
		set_all_led_brightness(0);
		return;
	}

	for (int i = 0; i < LED_COUNT; i++) {
		int rel_pos;  //(0 ~ flow_len-1)

		if (flow_direct == 1) {
			//µÆ´øÁÁ¶È
			if (i <= head_pos && i > head_pos - flow_len) {
				rel_pos = head_pos - i;
			} else {//ÆäÓàµØ·½Ï¨Ãð
				set_led_brightness(i, 0);
				continue;
			}
		} else {
			// ·´ÏòÊ±£¬µÆ´øÁÁ¶È
			if (i >= head_pos && i < head_pos + flow_len) {
				rel_pos = i - head_pos;
			} else {//ÆäÓàÏ¨Ãð
				set_led_brightness(i, 0);
				continue;
			}
		}

		// ¸øµÆ´øÁÁ¶È¸³Öµ
		set_led_brightness(i, custom_table[rel_pos]);
	}
}

//ÖÜÆÚµ÷ÓÃ£¬updata status 
void flow_advanced_tick(void)
{
	if (!loop_flow_enabled)
		return;

	switch (state) {
		case STATE_BUILD:
			// add length 
			flow_len++;
			if (flow_direct == 1) {
				head_pos = flow_len - 1;               // head position
			} else {
				head_pos = (LED_COUNT - 1) - (flow_len - 1); 
			}
			if (flow_len >= flow_max_len) {
				flow_len = flow_max_len;
				state = STATE_MOVE;                    // add length finish, next status
			}
			break;

		case STATE_MOVE:
			// move status
			if (flow_direct == 1) {
				if (head_pos < (LED_COUNT - 1)) {
					head_pos++;
					break;
				}
			} else {
				if (head_pos > 0) {
					head_pos--;
					break;
				}
			}
			// 
			state = STATE_SHRINK;
			/* fall through */

		case STATE_SHRINK:
			// ??????????????ß?????????????????
			if (flow_len > 0) {
				flow_len--;
			}
			// head_pos ??????????????[head-len+1,head] / [head,head+len-1] ?????????
			if (flow_len == 0) {
				// ????????????????h????'
				flow_direct = -flow_direct;
				
				color_idx++;
				if(color_idx>=9)
					color_idx=0;
				set_all_led_color(kColorCycle[color_idx]);
				
				if (flow_direct == 1) {
					head_pos = 0;                      // ???1??????????
				} else {
					head_pos = LED_COUNT - 1;          // ???8??????????
				}
				state = STATE_BUILD;
			}
			break;
	}

	flow_led_status();
}

void flow_advanced_start(void)
{
	flow_direct = 1;
	head_pos    = 0;
	flow_len    = 0;
	state       = STATE_BUILD;
	loop_flow_enabled = true;

	flow_led_status();          // ??'??????
	os_timer_start(&argb_10ms_timer, FLOW_INTERVAL_MS, true);
}

void flow_advanced_stop(void)
{
	loop_flow_enabled = false;
	os_timer_stop(&argb_10ms_timer);
}


/*
			Periodically update the ARGB light strip status
			ÖÜÆÚ¸üÐÂargbµÆ´ø×´Ì¬
*/
/* send whole frame (3 LED x 24bit + latch) in ONE SPI transaction:
   per-bit calls leave CPU gaps that exceed the 50us WS2812 latch threshold
   when CPU runs at low clock after deep-sleep wakeup, shattering the frame */
/* Ö±½ÓÎ¹FIFO·¢ËÍ, ²»¾­spi_master_transmit_X1: ËüÃ¿´ÎÊÕ·¢¶¼×öSSI_EN 0->1·­×ª, ½ûÓÃ´°¿ÚÄÚ
	MOSIµçÆ½²»ÊÜ¿Ø, ÔÚÖ¡Í·´òÆðÊ¼Ã«´Ì(Êµ²âÁ´Í·µÆG×Ö½Ú±»Ì§¸ß, ¿ç°åÒ»ÖÂËæÊ±ÖÓ²»±ä).
	SPI±£³Ö³£Ê¹ÄÜ, ·¢ËÍÆÚ¼äÎÞÈÎºÎÊ¹ÄÜ±ßÑØ */
static void argb_send_frame(void)
{
	static uint8_t spi_buf[LED_COUNT * 24 + 300];   /* ¸Ästatic: Ô­Õ»»º³åÔÚos_timer»Øµ÷ÉÏÏÂÎÄÓÐ±¬Õ»·çÏÕ(ËÀ»ú¶à°éËæARGB´òÓ¡ÖÐ¶Ï) */
	uint16_t n = 0;

	for (uint8_t k = 0; k < 8; k++)  /* Ç°µ¼¸´Î»Âë: ÎüÊÕSPIÊ¹ÄÜÆðÊ¼Ã«´Ì, Ö¡¿ªÊ¼Ç°ÏÈ¸É¾»¸´Î» */
		spi_buf[n++] = 0x00;
		for (uint8_t k = 0; k < 24; k++)  /* ÑÆÖ¡: 24¸öÕæÊµ0ÂëÂö³å. Á´Í·µÆ¸´Î»ºóµÚÒ»ÅÄ±Ø±»Îó¶ÁÎª1(G¸ßÎ»±»Ç¿ÖÆÖÃ1=ºÚ±ä°µÂÌ/À¶±äÇà/ºì±ä»Æ),
	ÈÃÑÆÖ¡Ê×Âö³åÈ¥ÎüÊÕÕâ¸öÎó²î(Ê¹ÄÜÃ«´Ì»ò½âÂëÆ÷ÀäÆô¶¯Æ¯ÒÆ) */
		spi_buf[n++] = 0xC0;
	for (uint16_t k = 0; k < 125; k++)  /* ÖÐ¶Î¸´Î»Âë: ¶ªÆúÑÆÖ¡(Í·µÆÑÆÖ¡G=128½öÏÔÊ¾²»µ½0.5ms, ÈËÑÛ²»¿É¼û),
	ÕæÖ¡Ê×Âö³å²»ÔÙÊÇ"¸´Î»ºóµÚÒ»ÅÄ", ½âÂëÆ÷ÒÑÈÈÉí */
		spi_buf[n++] = 0x00;
	for (uint8_t i = 0; i < LED_COUNT; i++)
	{
		/* wire order G,R,B  (same as rgb_write) */
		uint8_t v[3] = { light_buffer[i][1], light_buffer[i][0], light_buffer[i][2] };
		for (uint8_t ch = 0; ch < 3; ch++)
			for (uint8_t b = 0; b < 8; b++)
			{
				spi_buf[n++] = (v[ch] & 0x80) ? 0xF0 : 0xC0;
				v[ch] <<= 1;
			}
	}
	for (uint16_t k = 0; k < 125; k++)  /* >50us low = latch */
		spi_buf[n++] = 0x00;

	/* Á¬·¢Á½´Î: Á´Î²µÆÅ¼·¢ÊÕ²»µ½×Ô¼ºµÄÖ¡(Êµ²â: Á´Î²µÆÊÕ²»µ½µÚ3Ö¡»á³£ÁÁ¾ÉÑÕÉ«),
	¶à¸øÒ»´ÎËø´æ»ú»á, ´ú¼ÛÃ¿´ÎË¢µÆ¶àÔ¼0.5ms */
	/* »ØÍËÖ±Î¹FIFO(Êµ²â°×µÆ»Ø¹é): »Ö¸´SDKÇý¶¯spi_master_transmit_X1, Ëüper-transactionµÄSSI_EN·­×ªÊÇÀúÊ·ÒÑÑéÖ¤¿ÉÓÃµÄÂ·¾¶ */
	__SPI_Write_Data(spi_buf, n);
	__SPI_Write_Data(spi_buf, n);
}


void updata_argb_status(void)
{
		if(updata_flag)
		{
		  // brightness+color=value ÉèÖÃÁÁ¶ÈÑÕÉ«±ÈÀý
			rebuild_frame_buffer();
			argb_send_frame();   /* single continuous transaction, no per-bit gaps */
			/* Êý¾Ý·¢Íêºó²¹¸´Î»Âë(latch): Á´Î²µÆÒª¿¿Õâ >50us µÍµçÆ½²ÅÄÜËø´æ×îºóÒ»Ö¡, ·ñÔò¾²Ì¬µ¥É«ÏÂÁ´Î²ÓÀÔ¶²»ÁÁ */
			
			//printf("init r%d g%d b%d\r\n",g_light[0].r, g_light[0].g, g_light[0].b);
			//printf("r%d g%d b%d\r\n",light_buffer[0][0], light_buffer[0][1], light_buffer[0][2]);
			updata_flag = 0;
		}
		
		
}


/************************************************************************************
 * @fn      spi_demo
 *
 * @brief   spi demo
 */
void spi_demo(void)
{
	
	argb_init();
	
	rgb888_t red = {255, 0, 0};
	rgb888_t green = {0, 255, 0};
	rgb888_t blue = {0, 0, 255};
	
	uint8_t brightness =100;
	
	//signle_color_mode(red, brightness);
	
	//colorful_mode(brightness);
	
	//breath_mode(kColorCycle[0]);
	
	//colorful_breath_mode();
	
	//flow_mode(kColorCycle[0]);
	
	//star_start();
	set_all_led_color(red);
	flow_advanced_start();
	
	uint16_t num=0;
	while(1)
	{
		
		updata_argb_status();
		
		
		num++;
		if(num>=3000){
			breath_tick_handler();
			//flow_tick_handler();
			flow_advanced_tick();
			star_tick();
			num=0;
		}
		co_delay_10us(5);
		
	}

}




