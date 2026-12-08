#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *inflash_tag = "inflash";

#define FLASH_PAGE_SIZE 		0x1000 // 4K一页
#define USER_FLASH_BASE_ADDR 	(0x4B000)//(BLE_BONDING_INFO_SAVE_ADDR - FLASH_PAGE_SIZE)

#define USER_FLASH_BUTTON_ADDR0  		(0x77000)
#define USER_FLASH_BUTTON_ADDR1  		(0x78000)
#define USER_FLASH_BUTTON_ADDR2  		(0x79000)
#define USER_FLASH_BUTTON_ADDR3  		(0x7A000)

#define USER_SN_ADDR				(0x7B000)


user_data_param_t user_data = {
    .reset_status = 0xA5A5A5A5,
    .sensor_model = SG8670,
  	.dpi = 1,
    .led_logo_onoff = 1,
    .url_onoff = 1,
    .url_len = 21,
	  .bt_mode=0,
		.idle_time=10,
		.sleep_time=10,
		.is_24g_paired = false,
		.dpi = 1600,
};

uint8_t sncode[8];
macro_button macro_btn;

void user_data_storage_do(bool is_force);

void myflash_write(uint32_t addr, uint8_t* p_buff, uint16_t len)
{
		GLOBAL_INT_DISABLE();
		flash_erase(addr, FLASH_PAGE_SIZE);
		flash_write(addr, len, &p_buff[0]);
		GLOBAL_INT_RESTORE();
}

void inflash_write(uint32_t addr, uint8_t* p_buff, uint16_t len)
{
		flash_erase(addr, FLASH_PAGE_SIZE);
		flash_write(addr, len, &p_buff[0]);
}

void inflash_read(uint32_t addr, uint8_t *p_buff, uint16_t len)
{
		flash_read(addr, len, &p_buff[0]);
}

static bool check_data_valid(uint8_t * p_data, uint8_t len)
{
    for (uint8_t i = 0; i < len; i++)
    {
        if (p_data[i] != 0xff)
            return true;
    }
    
    return false;
}

void user_data_init(void)
{
		user_data_param_t user_data_tmp;
		flash_read(USER_FLASH_BASE_ADDR, sizeof(user_data_param_t), (uint8_t *)&user_data_tmp);
    flash_read(USER_SN_ADDR, 8, (uint8_t *)&sncode[0]);
		if (user_data_tmp.reset_status == 0xA5A5A5A5)
		{
				memcpy(&user_data, &user_data_tmp, sizeof(user_data_param_t));
				printf("[inflash]>>>>>>>>load user data\r\n");
		}
			else
		{//flash init
				system_get_unique_ID(user_data.local_addr.addr.addr);
        user_data.local_addr.addr_type = BLE_ADDR_TYPE_PRIVATE;
        /* MAC高两字节固定C1:88供上位机识别(原|=0xC0仅规范置位,C0~FF随唯一ID变化,
           上位机按macH==0xC1匹配无法命中); 0xC1高两位仍为11满足BLE静态随机地址规范,
           唯一性由低4字节唯一ID保证 */
        user_data.local_addr.addr.addr[5] = 0xC1;
				user_data.local_addr.addr.addr[4] = 0x88;
        gap_address_set(&user_data.local_addr.addr, (enum ble_addr_type)user_data.local_addr.addr_type);
        LOG_INFO(inflash_tag, "Local addr:%02X:%02X:%02X:%02X:%02X:%02X\r\n", user_data.local_addr.addr.addr[5],
                                                                              user_data.local_addr.addr.addr[4],
                                                                              user_data.local_addr.addr.addr[3],
                                                                              user_data.local_addr.addr.addr[2],
                                                                              user_data.local_addr.addr.addr[1],
                                                                              user_data.local_addr.addr.addr[0]);
				for (uint8_t i = WORK_24G_MODE; i <= WORK_BT_END_MODE; i++)
        {
            user_data.peer_addr[i].addr_type = user_data.local_addr.addr_type;
            memcpy(user_data.peer_addr[i].addr.addr, user_data.local_addr.addr.addr, MAC_ADDR_LEN);
            user_data.peer_addr[i].addr.addr[i]++;
        }
				user_data.is_24g_paired = false;
        user_data.central_addr.addr_type = BLE_ADDR_TYPE_PRIVATE;
        memset(user_data.central_addr.addr.addr, 0xff, MAC_ADDR_LEN);
		}
		/* 新增APP设置参数 */
    user_data.url_len = strlen(USER_URL);
   
    user_data_storage_do(true);
		LOG_INFO(inflash_tag, "%s\r\n", __func__);
	
    #ifdef LOG_ENABLE
    co_printf(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\r\n");
    const char * device_mode_str[] = {"WORK_24G_MODE", "WORK_BT1_MODE", "WORK_BT2_MODE", "WORK_BT3_MODE", "WORK_USB_MODE"};
		LOG_INFO(inflash_tag, "curr mode:%s\r\n", device_mode_str[device_param.mode]);
		LOG_INFO(inflash_tag, "%s\r\n", user_data.is_24g_paired == false ? "2.4G not be paired" : "2.4G is paired");
		for(uint8_t i=0;i<8;i++)
			printf("%x ",sncode[i]);
		printf("\r\n");
    co_printf("<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\r\n");
    #endif
		
}

void user_data_deinit(void)
{
    user_data_param_t user_tmp_data;
    
    memset(&user_tmp_data, 0x00, sizeof(user_data_param_t));
    
    // 保留起始的MAC地址
    memcpy(&user_tmp_data.local_addr, &user_data.local_addr, sizeof(user_data.local_addr));
    
    // 保留2.4G的配对信息
    user_tmp_data.is_24g_paired = user_data.is_24g_paired;
    user_tmp_data.central_addr.addr_type = user_data.central_addr.addr_type;
    memcpy(user_tmp_data.central_addr.addr.addr, user_data.central_addr.addr.addr, MAC_ADDR_LEN);

    GLOBAL_INT_DISABLE();
    flash_erase(USER_FLASH_BASE_ADDR, FLASH_PAGE_SIZE);
    flash_write(USER_FLASH_BASE_ADDR, sizeof(user_data_param_t), (uint8_t *)&user_tmp_data);
    GLOBAL_INT_RESTORE();
    LOG_INFO(inflash_tag, "flash write addr:0x%X\r\n", USER_FLASH_BASE_ADDR);
    
    LOG_INFO(inflash_tag, "%s\r\n", __func__);
}


void user_data_storage_do(bool is_force)
{
    if (is_force == true)
    {
        user_data.reset_status = 0xA5A5A5A5;
        GLOBAL_INT_DISABLE();
        flash_erase(USER_FLASH_BASE_ADDR, FLASH_PAGE_SIZE);
        flash_write(USER_FLASH_BASE_ADDR, sizeof(user_data_param_t), (uint8_t *)&user_data);
        GLOBAL_INT_RESTORE();
        LOG_INFO(inflash_tag, "flash write addr:0x%X\r\n", USER_FLASH_BASE_ADDR);
    }
}


/*********************************MACRO BUTTON**********************************/

/* 开机快照: 4个按键配置页的fun/max一览, 配合saved/verify打印可判定宏是"没写进"还是"重启后被抹" */
void button_cfg_boot_dump(void)
{
	static macro_button d;
	const uint32_t addrs[4] = {USER_FLASH_BUTTON_ADDR0, USER_FLASH_BUTTON_ADDR1, USER_FLASH_BUTTON_ADDR2, USER_FLASH_BUTTON_ADDR3};
	for (uint8_t i = 0; i < 4; i++)
	{
		inflash_read(addrs[i], (uint8_t *)&d, sizeof(d));
		printf("[inflash]boot btn%u 0x%X fun:%d max:%d\r\n", i, addrs[i], d.button_fun, d.action_max);
	}
}

void read_fl(uint8_t idx)
{
	switch(idx)
	{
		case 0:
			inflash_read(USER_FLASH_BUTTON_ADDR0, (uint8_t *)&macro_btn, sizeof(macro_btn));
			break;
		case 1:
			inflash_read(USER_FLASH_BUTTON_ADDR1, (uint8_t *)&macro_btn, sizeof(macro_btn));
			break;
		case 2:
			inflash_read(USER_FLASH_BUTTON_ADDR2, (uint8_t *)&macro_btn, sizeof(macro_btn));
			break;
		case 3:
			inflash_read(USER_FLASH_BUTTON_ADDR3, (uint8_t *)&macro_btn, sizeof(macro_btn));
			break;
	}

	/* 配置有效性防御: K001默认K2/K3/K4=1/2/Enter(键盘模式0xff)。
	   flash残留的垃圾数据若button_fun恰为0/1会让按键误入鼠标/宏模式(表现为"变成左右键"),
	   仅当宏配置的动作数与首动作类型都合法才认其为上位机下发的有效配置, 其余强制回键盘 */
	if ((macro_btn.button_fun != 0) && (macro_btn.button_fun != 1) && (macro_btn.button_fun != 0xff))
	{
		macro_btn.button_fun = 0xff;
	}
	if (macro_btn.button_fun == 1)
	{
		uint16_t st = macro_btn.action[0].state;
		if ((macro_btn.action_max == 0) || (macro_btn.action_max > 50)
			|| (st != 0x11) && (st != 0x10) && (st != 0x21) && (st != 0x20)
			&& (st != 0x31) && (st != 0x30) && (st != 0x04) && (st != 0x05))
		{
			printf("[inflash]invalid button cfg(fun:%d max:%d st:%x), fallback to keyboard\r\n",
					macro_btn.button_fun, macro_btn.action_max, st);
			macro_btn.button_fun = 0xff;
		}
	}
}

/* 恢复全部按键默认配置: 擦除4个按键配置页(全0xff=键盘模式), K4长按3秒触发 */
void button_cfg_factory_reset(void)
{
	GLOBAL_INT_DISABLE();
	flash_erase(USER_FLASH_BUTTON_ADDR0, FLASH_PAGE_SIZE);
	flash_erase(USER_FLASH_BUTTON_ADDR1, FLASH_PAGE_SIZE);
	flash_erase(USER_FLASH_BUTTON_ADDR2, FLASH_PAGE_SIZE);
	flash_erase(USER_FLASH_BUTTON_ADDR3, FLASH_PAGE_SIZE);
	GLOBAL_INT_RESTORE();
	macro_btn.button_fun = 0xff;
	printf("[inflash]button cfg factory reset done\r\n");
}


/*********************************MACRO BUTTON**********************************/
//write
void user_button_storage_do(uint8_t btn_idx)
{
	uint32_t addr = USER_FLASH_BUTTON_ADDR0;
	if (btn_idx == 1)
		addr = USER_FLASH_BUTTON_ADDR1;
	else if (btn_idx == 2)
		addr = USER_FLASH_BUTTON_ADDR2;
	else if (btn_idx == 3)
		addr = USER_FLASH_BUTTON_ADDR3;
	myflash_write(addr, (uint8_t *)&macro_btn, sizeof(macro_btn));
	/* 保存确认打印: macro_button_set只在3包收齐才调到这里, 没有此打印=配置没存进flash(丢包/失步), 上位机重连自动重推会掩盖该问题 */	printf("[inflash]btn%u saved 0x%X fun:%d max:%d\r\n", btn_idx, addr, macro_btn.button_fun, macro_btn.action_max);
	{   /* 写后回读校验: 分辨"写失败"还是"写后被抹"(宏重启丢失定位) */
		static macro_button vfy;
		inflash_read(addr, (uint8_t *)&vfy, sizeof(vfy));
		if (memcmp((void *)&vfy, (void *)&macro_btn, sizeof(macro_button)) != 0)
			printf("[inflash]btn%u VERIFY FAIL rd fun:%d max:%d\r\n", btn_idx, vfy.button_fun, vfy.action_max);
		else
			printf("[inflash]btn%u verify ok\r\n", btn_idx);
	}
}


