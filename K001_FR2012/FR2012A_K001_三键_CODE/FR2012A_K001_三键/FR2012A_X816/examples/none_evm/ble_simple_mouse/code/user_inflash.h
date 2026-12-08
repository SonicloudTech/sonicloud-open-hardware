#ifndef __USER_INFLASH_H
#define __USER_INFLASH_H

#include <string.h>
#include "proj_main.h"
#include "gap_api.h"
#include "user_config.h"



/////这里注意字节对齐
typedef struct
{
	uint32_t reset_status;
	gap_mac_addr_t local_addr;
	gap_mac_addr_t central_addr; // 2.4G主机地址
	gap_mac_addr_t peer_addr[WORK_BT_END_MODE+1]; // 各个模式/通道的地址
	bool is_24g_paired; 		 // 2.4G是否已经配对
	uint8_t bt_mode;
	uint8_t sensor_model;
  uint16_t dpi;
  uint8_t led_logo_onoff;
  uint8_t url_onoff;
	uint8_t url_len;
	uint16_t idle_time;
  uint16_t sleep_time;
	//customize button
	uint16_t dpi_level[6];
	uint8_t	rate_g24;
	uint8_t	rate_usb;
	
} user_data_param_t;


void user_data_init(void);
void user_data_deinit(void);
void user_data_storage(void);
void user_data_storage_do(bool is_force);
void user_button_storage_do(uint8_t btn_idx);
void read_btn_act(uint8_t btn_id);
void read_fl(uint8_t idx);
void button_cfg_boot_dump(void);
void button_cfg_factory_reset(void);

extern user_data_param_t user_data;

#endif /* __USER_INFLASH_H */
