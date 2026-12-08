/********************************************************************************************************
 * @file     aaa_public_config.h
 *
 * @brief    for TLSR chips
 *
 * @author	 telink
 * @date     Sep. 30, 2010
 *
 * @par      Copyright (c) 2010, Telink Semiconductor (Shanghai) Co., Ltd.
 *           All rights reserved.
 *
 *			 The information contained herein is confidential and proprietary property of Telink
 * 		     Semiconductor (Shanghai) Co., Ltd. and is available under the terms
 *			 of Commercial License Agreement between Telink Semiconductor (Shanghai)
 *			 Co., Ltd. and the licensee in separate contract or the terms described here-in.
 *           This heading MUST NOT be removed from this file.
 *
 * 			 Licensees are granted free, non-transferable use of the information in this
 *			 file under Mutual Non-Disclosure Agreement. NO WARRENTY of ANY KIND is provided.
 *				led_init  led_startTick
 *******************************************************************************************************/

#ifndef _AAA_CONFIG_H_
#define _AAA_CONFIG_H_

#include "tl_common.h"
#include "drivers.h"
#include "AAA_USB.h"
#include "stack/ble/ble.h"
#include "aaa_sensor_pix.h"
#include "aaa_sensor.h"
#include "../common/blt_led.h"
#include "../../vendor/common/user_config.h"
#include "aaa_24g_rf_frame.h"
#include "aaa_24g_rf.h"
#include "aaa_battery_check.h"
#include "aaa_emi.h"
#include "../common/blt_soft_timer.h"
#include "vendor/common/blt_common.h"
#include "drivers/usbhw.h"
#include "../../application/usbstd/stdDescriptors.h"

extern my_fifo_t	d24g_txfifo;
extern u8 meeting_mode_cnt;

typedef struct
{
    /** Minimum value for the connection event (interval. 0x0006 - 0x0C80 * 1.25 ms) */
    u16 Min;
    /** Maximum value for the connection event (interval. 0x0006 - 0x0C80 * 1.25 ms) */
    u16 Max;
    /** Number of LL latency connection events (0x0000 - 0x03e8) */
    u16 latency;
    /** Connection Timeout (0x000A - 0x0C80 * 10 ms) */
    u16 timeout;
} gap_periConnectParams_t;

//����״̬
typedef enum {
	PRESS_DOWN = 0u,
	PRESS_UP,
	//PRESS_REPEAT,
	SINGLE_CLICK,
	DOUBLE_CLICK,
	LONG_PRESS_START,
	LONG_PRESS_HOLD
} PressEvent;

typedef struct my_button_flag {
	u32 long_press_t;//������ʱ��
	u32 double_press_t;//˫����ʱ��
	u8 long_start_tf;//������ʼ��ʱ����־
	u8 long_hold_tf;//���������ж�ʱ��־
	u8 double_press_tf;//˫����ʱ��־
	u8 double_press_f;//˫����־
} my_button_flag;

typedef struct my_button_msg_t {
	my_button_flag button_flag;
	PressEvent button_type;
} my_button_msg;

typedef struct button_event_flag {
	u8 press_down_f;
	u8 press_up_f;
	u8 single_click_f;
	u8 double_click_f;
	u8 long_press_start_f;
	u8 long_press_hold_f;
} button_event_flag;

typedef struct my_button_event {
	button_event_flag event_flag;
	PressEvent event_type;
} my_button_event;


/*******************************************************
 * 	������ʼ��
 * ****************************************************/
//��������ϵ��Զ��尴��,
_attribute_data_retention_user my_button_msg 	refer_voice_btn,
												refer_smart_btn,
												refer_m_btn,
												refer_pair_btn,
												refer_translate_btn,

												voice_btn,
												smart_btn,
												m_btn,
												pair_btn,
												translate_btn;
typedef struct button_t{
	my_button_event voice_ev,smart_ev,m_ev,pair_ev,translate_ev;
}Button_t;

_attribute_data_retention_user Button_t my_btn;


//�Զ��尴���Ķ�ʱ��
u32 long_voice_t, long_smart_t, long_m_t, long_pair_t, long_mode_t,
	double_voice_t, double_smart_t, doublem_t, double_pair_t, double_mode_t;

//��ʱ����־
u8 long_start_voice_f, long_start_smart_f, long_start_m_f, long_start_pair_f, long_start_mode_f,
	long_hold_voice_f, long_hold_smart_f, long_hold_m_f, long_hold_pair_f, long_hold_mode_f,
	double_voice_f, double_smart_f, doublem_f, double_pair_f, double_mode_f,
	double_press_voice, double_press_smart, double_press_m, double_press_pair, double_press_mode;



//--------------------function defein----------------------------------------

#define MOUSE_MEETING_ACTIVITY_SEC		(60*2+1)	//��������ģʽ����λ�������������
#define meeting_exit_cnt_rest()			meeting_mode_cnt = MOUSE_MEETING_ACTIVITY_SEC


#define MS_BTN_LEFT 	0X01
#define MS_BTN_RIGHT 	0X02
#define MS_BTN_MIDDLE 	0X04
#define MS_BTN_K4 		0X08
#define MS_BTN_K5 		0X10

#define MS_BTN_MODE     0X20
#define MS_BTN_PAIR     0X40
#define MS_BTN_M 		0X80
#define MS_BTN_AI 		0X100
#define MS_BTN_VOICE	0x200
#define MS_BTN_DPI		0x400
#define MS_BTN_DEVICE_3 0x800
#define MS_BTN_DEVICE_4 0x1000


#if(MCU_CORE_TYPE == MCU_CORE_825x)
		#define DEFAULT_NORMAL_TX_POWER   RF_POWER_P9p81dBm//RF_POWER_P8p13dBm
		#define DEFAULT_PAIR_TX_POWER	  RF_POWER_P0dBm
		#define DEFAULT_EMI_TX_POWER      RF_POWER_P0dBm
#elif(MCU_CORE_TYPE == MCU_CORE_827x)
	#define DEFAULT_NORMAL_TX_POWER   RF_POWER_P8p92dBm
	#define DEFAULT_PAIR_TX_POWER	  RF_POWER_P0dBm
	#define DEFAULT_EMI_TX_POWER      RF_POWER_P0dBm
#endif

typedef struct
{
	u16 cmd;
	u8 buf[32];
	u16 crc;
}ota_data_st;



//------------tx power define-------------------
//--------------------------------------------------


typedef struct
{
    u8   dev_mac[4]; //00
    u16   group_id;//04~05
    u16  rf_vid;	//06~07
    u8  bat_type;	//008
    u8	 tx_power;	//09
    u8	 paring_tx_power;//0a
    u8   emi_tx_power;   //00b
    u8	 wheel_direct;     //0c
    u8	 internal_cap;   //0d
    u8   sensor_direct;  //0e
    u8 	 aes_enable; //0f
    u8   pub_key[16];        //10~1f
    u8   device_name[18];	//20~31
    u8   my_did;

} custom_cfg_t;
extern u8 report_rate;

_attribute_data_retention_user extern custom_cfg_t   user_cfg;
_attribute_data_retention_user extern  u8 pub_key[];
_attribute_data_retention_user extern  u8 device_name_len;
_attribute_data_retention_user extern u8	tbl_advData_aaa[];

 extern u8 sensor_type;
 extern u8 product_id1;
 extern u8 product_id2; 
 extern u8 product_id3;
  extern u8 connect_ok;
 extern u8 has_double_click_left;

typedef enum{
	RF_IDLE_STATUS =	0,
    RF_TX_START_STATUS=1,
    RF_TX_END_STATUS=2,
    RF_RX_START_STATUS=3,
    RF_RX_END_STATUS=4,
	RF_RX_TIMEOUT_STATUS=5,
		
}RF_STATUS_USER;
extern  volatile unsigned int  rf_state;
extern  volatile int	   device_ack_received;
extern  u8	device_channel;
extern volatile unsigned int rf_rx_timeout_us;
extern my_fifo_t	d24g_txfifo;
extern u8 now_vbus_exist_flag;
extern u8 meeting_mode;

typedef enum
{
    TWO_SPEED_SWITCH = 0,
    THREE_SPEED_SWITCH = 1,
} SWITCH_TYPE_AAA;

typedef enum
{
    POWER_ON_ANA_AAA = 0,
    DEEP_SLEEP_ANA_AAA = 1,
    MODE_CHANGE_REBOOT_ANA_AAA = 2,
    BLE_PAIR_REBOOT_ANA_AAA = 3,
    CONN_PARAM_FAIL_REBOOT_ANA_AA = 4,
    CLEAR_FLAG_ANA_AAA = 5,
    MUTI_DEVICE_REBOOT_ANA_AAA = 6,
    RESET_PRODUCT_REBOOT_ANA_AAA=7,
} ANA_STATUS_AAA;


typedef enum
{
    POWER_ON_STATUS_AAA = 0,
    HIGH_ADV_STATUS_AAA = 1,
    LOW_ADV_STATUS_AAA = 2,
    BEGIN_CONNECTED_STATUS_AAA = 3,
    OK_CONNECTED_STATUS_AAA = 4,
    T5S_CONNECTED_STATUS_AAA = 5,
    DEEP_SLEEPE_STATUS_AAA = 6,
    DEEP_TERMINATE_STATUS_AAA = 7,
   // MODE_CHANGE_TERMINATE_STATUS_AAA = 8,
   // CONN_PARAM_FAIL_TERMINATE_STATUS_AAA = 9,
   // MUTI_DEVICE_CHANGE_STATUS_AAA = 10,
} BLE_STATUS_AAA;
typedef enum
{
    KEY_PRESS_EVENT_AAA = BIT(0),
    NEW_KEY_EVENT_AAA = BIT(1),
    SENSOR_DATA_EVENT_AAA = BIT(2),
    WHEEL_DATA_EVENT_AAA = BIT(3),
} key_EVENT_AAA;
typedef enum
{
    UNKNOW_OS_TYPE = 0,
    APPLE_OS_TYPE = 1,
    ANDROID_OS_TYPE = 2,
    WINDOWS_OS_TYPE = 3,
} PC_OS_TYPE_AAA;
typedef enum
{
    HAS_MOUSE_REPORT = BIT(0),
    HAS_KEYBOARD_REPORT = BIT(1),
    HAS_CONSUMER_REPORT = BIT(2),
    HAS_JOYSTIC_REPORT = BIT(3),
} HAS_REPORT_TYPE_AAA;
typedef enum
{
    FN_PRESS_AAA = BIT(0),
    T_BIND_PRESS_AAA = BIT(1),
    MOUSE_KEY_PRESS_AAA = BIT(2),
    T_ESC_PRESS_AAA = BIT(3),
    T_Q_PRESS_AAA = BIT(4),
    T_W_PRESS_AAA = BIT(5),
    T_E_PRESS_AAA = BIT(6),
    T_R_PRESS_AAA = BIT(7),
    T_T_PRESS_AAA = BIT(8),
    T_Y_PRESS_AAA = BIT(9),
    T_U_PRESS_AAA = BIT(10),
    T_I_PRESS_AAA = BIT(11),
    T_O_PRESS_AAA = BIT(12),
    T_F1_PRESS_AAA = BIT(13),
    T_SPACE_PRESS_AAA = BIT(14),
} SPECIAL_KEY_PRESS_FLAG_AAA;

#define MAX_BTN_CNT_AAA 6
typedef struct
{
    u8 cnt;
    u8 keycode[MAX_BTN_CNT_AAA];
    u16 special_key_press_f;
    u8 press_cnt;
} kb_data_t_aaa;
_attribute_data_retention_user extern kb_data_t_aaa key_buf_aaa;

typedef enum
{
    MULTIPIPE_1 = 0,
    MULTIPIPE_1_DOT_5 = 1,
    MULTIPIPE_2_DOT_0 = 2,
    MULTIPIPE_2_DOT_5 = 3,
    MULTIPIPE_3_DOT_0 = 4,
} SENSOR_MULTIPIPE_XY;


#define BUF_SIZE_KEYBOARD_AAA	8
#define BUF_SIZE_CONSUMER_AAA	4


#define TX_FIFO_NUM_AAA   16
#define TX_BUF_SIZE_AAA   10


typedef struct
{
    u8 fifo[TX_FIFO_NUM_AAA][TX_BUF_SIZE_AAA];
    u8 wptr;
    u8 rptr;

} TX_FIFO_AAA_STRUCT;
_attribute_data_retention_user extern TX_FIFO_AAA_STRUCT tx_fifo_aaa;

typedef struct
{
    u8 type;
    u8 len;
    u8 buf[TX_BUF_SIZE_AAA - 2];
} TX_PACKET_AAA;

typedef struct
{
    u32 dongle_id; //4
	
    u8 key[12];//12
	
    u8 slave_mac_addr[4];//4
	
    u8 mode;  //1
    u8 mast_id;   //1
	u16 temp1; //2
	
	u8  temp2[8]; //8
		
} FLASH_DEV_INFO_AAA;
#define SAVE_MAX_IN_FLASH  32
_attribute_data_retention_user extern FLASH_DEV_INFO_AAA flash_dev_info;


typedef struct
{
    u32 bin_crc;
    u8 rsv_1[6];
    u8 sensor_type;
    u8 sensor_pd1;
    u8 sensor_pd2;
    u8 sensor_pd3;
} OUTPUT_DEV_INFO_AAA;
_attribute_data_retention_user extern OUTPUT_DEV_INFO_AAA output_dev_info;
extern u8 ic_inf[];


typedef struct
{
    u8 bt_dpi;
    u8 bt2_dpi;
#if DPI_SAVE_FLASH
    u8 d24g_dpi;
    u8 usb_dpi;
    s16 idx;
#endif
} FLASH_DPI_INFO_AAA;

typedef struct
{
   u8 bte_mode;
   s16 idx;
} FLASH_bte_INFO_AAA;

typedef struct
{
	u8 url_on_off;
	u8 pair;
	s16 idx;
	u32 alarm_bat;
} FLASH_USER_DATA_INFO_AAA;



_attribute_data_retention_user extern FLASH_bte_INFO_AAA flash_mode_info;
_attribute_data_retention_user extern FLASH_DPI_INFO_AAA flash_dpi_info;
_attribute_data_retention_user extern FLASH_USER_DATA_INFO_AAA user_data;

extern device_led_t  ble_hw_led;
extern device_led_t  d24g_hw_led;
extern device_led_t  lvd_hw_led;
extern u32 ota_program_bootAddr;


extern u32 blt_ota_start_tick;
extern u32 ota_start_tick;
extern int bond_device_flash_cfg_idx;
extern u32 ota_program_offset;
extern int	SMP_PARAM_NV_ADDR_START;


_attribute_data_retention_user	extern u8  user_devName[];

extern int		device_sync;

_attribute_data_retention_user extern u8 deep_flag;
_attribute_data_retention_user extern u8 pair_flag;
_attribute_data_retention_user extern u8 ana_reg1_aaa;
_attribute_data_retention_user extern u8 has_been_paired_flag;


_attribute_data_retention_user extern u8 d24g_power_on_Pair_flag;

 extern  u8 suspend_wake_up_enable;
_attribute_data_retention_user extern u8 has_new_key_event;

_attribute_data_retention_user extern u32 row_pins[];
_attribute_data_retention_user extern u32 col_pins[];
_attribute_data_retention_user extern u8 fun_mode;

_attribute_data_retention_user extern u32 btn_tick;
_attribute_data_retention_user  extern u32 power_on_tick;
_attribute_data_retention_user extern u32 start_tick;

_attribute_data_retention_user extern u8 active_disconnect_reason;

_attribute_data_retention_user extern u8 ble_status_aaa;

extern ble_sts_t  blc_att_setServerDataPendingTime_upon_ClientCmd(u8 num_10ms);

extern _attribute_data_retention_user u8 encKey[];
//extern _attribute_data_retention_   ll_mac_t  bltMac;
extern _attribute_data_retention_user u8 	 my_batVal[1] ;
extern _attribute_data_retention_ u8 need_batt_data_notify;


_attribute_data_retention_user extern u32		advertise_begin_tick;
_attribute_data_retention_user extern int binding_master_addr_idx;
_attribute_data_retention_user extern u8 binding_master_addr[];

_attribute_data_retention_user extern mouse_data_t ms_data;
_attribute_data_retention_user extern mouse_data_t ms_buf;

_attribute_data_retention_user extern u8 mouse_btn_in_sensor;

_attribute_data_retention_user extern u8 has_new_report_aaa;
//_attribute_data_retention_user extern u8 combination_flag;

extern u32 adv_begin_tick;
extern u32 adv_count;
extern u32 idle_tick;
extern u32  idle_count;
extern u32 loop_cnt;

_attribute_data_retention_user extern u16 adv_timer_count;
_attribute_data_retention_user extern u32 adv_led_interval;

_attribute_data_retention_user extern u16 btn_value;
_attribute_data_retention_user extern u16 last_btn_value;
extern int deepRetWakeUp;
_attribute_data_retention_user extern u8 device_status;
_attribute_data_retention_user extern u32 wakeup_next_tick;


#if HAS_BACK_LIGHT_AAA
    _attribute_data_retention_user extern u8 back_light_switch_flag;

#endif
#if SENSOR_FUN_ENABLE_AAA
    _attribute_data_retention_user extern u8 sensor_fun;
#endif
#if BATT_CHECK_FUN_ENABLE
    _attribute_data_retention_user extern u8 low_bat_count;
#endif

_attribute_data_retention_user extern int dev_info_idx;

extern u16 led_pin;
extern u8 low_batt_flag;
extern volatile  u8 ok_auth_flag;
extern u8 pc_no_sleep_status;


extern void debug_loop_toggle();

extern void user_init_normal();
extern void user_init_deepRetn();

extern void main_loop(void);
extern void save_dev_info_flash();
extern int cccWrite(void *p);
extern int PC_enter_sleep(void *p);
extern int sppWrite(void *p);

u8 push_data_fifo_aaa(u8 *buf, u8 data_type, u8 len);


extern void ble_pair_process_aaa();
extern void clear_pair_flag();
extern void clear_fifo();

extern void set_pair_flag();
extern void user_reboot(u8 reason);

extern void d24_start_pair();
extern void reset_idle_status();
extern void idle_status_poll();
extern  void adv_count_poll();

extern void wheel_set_wakeup_level_deep();
extern _attribute_ram_code_ u8 wheel_get_value(u32 wheel_prepare_tick);
extern void sensor_gpio_powerDownConfig();
extern void	rf_power_enable(int en);
extern void battery_check();
extern void battery_hw_init(void);
extern void ble_main_loop_aaa();
extern void ble_user_init_aaa();

extern void ble_notify_data_proc_aaa();
extern  u16 btn_scan();
extern  u8 btn_get_value();
extern void btn_set_wakeup_level_deep();
extern void btn_set_wakeup_level_suspend(u8 enable);
extern void sensor_set_wakeup_level_suspend(u8 enable);
extern void sensor_set_wakeup_level_deepsleep(u8 enable);

extern void wheel_set_wakeup_level_suspend(u8 enable);

extern void change_mode_aaa(u8 event_new);
extern u8 check_fifo_has_data();
extern void check_sensor_dircet(u8 sensor_dir);

extern u8 clear_press_key_aaa();
extern void d24_main_loop();
extern void d24_user_init();
extern void enter_deep_aaa();

extern void deep_wakeup_proc_aaa();
extern  _attribute_ram_code_ int device_send_packet(u8 *p, int retry, u16 rx_waittime);
extern void btn_dpi_set();
extern void sensor_dpi_set(u8 dpi);



extern void emi_process();

extern int flash_info_load_aaa(u32 s_addr, u8 *d_addr,  int len);
extern u8 get_ble_data_report_aaa();
extern void get_24g_data_report_aaa();
extern void hw_init();


extern void led_ConnectedStatus();

extern void led_24g_mode_display();
extern void led_ble_mode_display();
extern void led_bat_lvd();
void led_power_off();
extern void led_ble_Adv_poll();
extern void led_2p4_Adv_poll();
extern void dpi_led_set(u8 idx);
extern void app_dpi_set(u8 *p_data, u8 len);
extern u32 mouse_wheel_prepare_tick(void);

extern _attribute_ram_code_ unsigned int OPTSensor_motion_report(u32 no_overflow);
extern void OPTSensor_Shutdown(void);
extern u8 Draw_a_square_test();
void sensor_check_lift(u8 en);


extern void delet_soft_time();
extern void ui_loop();
extern void add_soft_time();
extern void check_softe_time();
extern void ble_pm_aaa();
extern void d24_check_pair_process();
extern void switch_type_poll();
extern void switch_type_init();

extern void user_batt_check_init();
extern void user_batt_check_proc();

extern void aes_ll_decryption(u8 *key, u8 *plaintext, u8 *result);
extern void swapX(const u8 *src, u8 *dst, int len);
extern void aes_user_encryption(u8 *key, u8 *plaintext, u8 *encrypted_data);
extern void aes_user_decryption(u8 *key, u8 *encrypted_data, u8 *decrypted_data);
extern  void aes_user_set_key();

extern void  double_click_left_24G_mode();

extern  int speckWrite(void *p);
extern  void write_deep_ana0(u8 buf);

extern void battery_set_detect_enable(int en);


void btn_event();
void btn_callback();
void ble_rx_data_cope(u8 *p_data, u8 len);
void flash_write_page_user(unsigned long addr, unsigned long len, unsigned char *buf);


void led_init();
void save_user_data();
void user_battery_power_check();
void led_open();


#endif

