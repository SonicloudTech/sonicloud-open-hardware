/**
 * Copyright (c) 2019, Freqchip
 * 
 * All rights reserved.
 * 
 * 
 */
 
 /*
 * INCLUDES (包含头文件)
 */
#include "include.h"

/*
 * MACROS (宏定义)
 */
#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *ble_tag = "ble";

#define BLE_MIN_CONN_INTERVAL               MSEC_TO_UNITS(7.5, UNIT_1_25_MS)
#define BLE_MAX_CONN_INTERVAL               MSEC_TO_UNITS(7.5, UNIT_1_25_MS)
#define BLE_SLAVE_LATENCY                   44
#define BLE_CONN_SUP_TIMEOUT                MSEC_TO_UNITS(1500, UNIT_10_MS)

#define _2_4G_MIN_CONN_INTERVAL             MSEC_TO_UNITS(2.5, UNIT_1_25_MS)
#define _2_4G_MAX_CONN_INTERVAL             MSEC_TO_UNITS(2.5, UNIT_1_25_MS)
#define _2_4G_SLAVE_LATENCY                 100
#define _2_4G_CONN_SUP_TIMEOUT              MSEC_TO_UNITS(1000, UNIT_10_MS)

/*
 * CONSTANTS (常量定义)
 */

// GAP - Advertisement data (max size = 31 bytes, though this is
// best kept short to conserve power while advertisting)
// GAP-广播包的内容,最长31个字节.短一点的内容可以节省广播时的系统功耗.
static uint8_t adv_data[31] =
{
   0x03,
	GAP_ADVTYPE_APPEARANCE,
	(GAP_APPEARE_HID_MOUSE & 0xff),
	((GAP_APPEARE_HID_MOUSE >> 8) & 0xff),

	0x03,
	GAP_ADVTYPE_16BIT_MORE,
    (HID_SERV_UUID & 0xff),
	((HID_SERV_UUID >> 8) & 0xff),

	0x03,
	GAP_ADVTYPE_MANUFACTURER_SPECIFIC,
	0xC1,
	0x88,
};

// GAP - Scan response data (max size = 31 bytes, though this is
// best kept short to conserve power while advertisting)
// GAP-Scan response内容,最长31个字节.短一点的内容可以节省广播时的系统功耗.
static uint8_t scan_rsp_data[] =
{
    // Tx power level 发射功率
    0x02,   // length of this data
    GAP_ADVTYPE_POWER_LEVEL,
    0,      // 0dBm
};

/*
 * TYPEDEFS (类型定义)
 */

/*
 * GLOBAL VARIABLES (全局变量)
 */
uint8_t m_conn_index = BLE_CONN_INDEX_INVALID;
volatile uint8_t rf_nb_report = BLE_STACK_TX_BUFFER_CNT;
uint8_t link_success_flag = 0;  //该变量是控制蓝牙连接成功后，是否开启定时器0

/*
 * LOCAL VARIABLES (本地变量)
 */
static os_timer_t os_timer_update_bt_update;
static uint8_t os_timer_update_bt_update_count = 0;

/* 配对守护定时器: 连接后超时未加密则主动断开, 防止手机配对失败后占线导致设备无法广播 */
static os_timer_t os_timer_pair_guard;

static bool is_gapc_pairing_req = false; // true:首次配对连接

/*
 * LOCAL FUNCTIONS (本地函数)
 */

/*
 * EXTERN FUNCTIONS (外部函数)
 */

/*
 * PUBLIC FUNCTIONS (全局函数)
 */

/** @function group ble peripheral device APIs (ble外设相关的API)
 * @{
 */
 
 void fast_mode_start_timer(void)
 {
	os_timer_start(&os_timer_update_bt_update, 100, true);
 }

/* 配对守护: 手机配对失败后可能占着连接不放(报错弹框期间), 设备不能广播就"消失"了;
 * 15秒内未完成加密则主动断开, 断连事件里会自动重启广播 */
static void os_timer_pair_guard_cb(void *arg)
{
	printf("pair guard timeout, cut link %d\r\n", m_conn_index);
	gap_disconnect_req(m_conn_index);
}

/*********************************************************************
 * @fn      app_gap_evt_cb
 *
 * @brief   Application layer GAP event callback function. Handles GAP evnets.
 *
 * @param   p_event - GAP events from BLE stack.
 *       
 *
 * @return  None.
 */
void app_gap_evt_cb(gap_event_t *p_event)
{
	switch (p_event->type)
	{
		case GAP_EVT_ADV_END:
		{
			LOG_INFO(ble_tag, "adv_end,status:0x%02x\r\n", p_event->param.adv_end.status);
			if ((device_param.ble_status != BLE_IDLE) && (gap_get_connect_status(m_conn_index) == false))
			{
				sp_start_adv();
			}
		}
		break;

		case GAP_EVT_ALL_SVC_ADDED:
		{
			LOG_INFO(ble_tag, "All service added\r\n");
			//sp_start_adv();
		}
		break;

        case GAP_EVT_SLAVE_CONNECT:
        {
					printf("111\r\n");
						work_mode_led_on();
            LOG_INFO(ble_tag, "slave[%d],connect. link_num:%d\r\n",p_event->param.slave_connect.conidx,gap_get_connect_num());
            if (device_param.ble_status == BLE_IDLE)
            {
                gap_disconnect_req(0);
                return;
            }

						m_conn_index = p_event->param.slave_connect.conidx;
						btn_cfg_guard_start(); /* 连接建立即开按键配置保护窗: 拦截重连后自动到达的0xFF抹配置命令 */
						system_latency_disable(m_conn_index);

						/* 配对守护只用于蓝牙模式: 手机配对失败后可能占着连接不放;
						   2.4G dongle连接后通常不做加密, 无条件15s断开会掐断2.4G链路 */
						if (device_param.mode != WORK_24G_MODE)
							os_timer_start(&os_timer_pair_guard, 15000, false);
			
						device_param.ble_status = BLE_CONNECTING;
            device_param.device_sleep_cnt = 0;
            
            if (device_param.mode == WORK_24G_MODE)
            {
								printf("111\r\n");
                if (user_data.is_24g_paired == false)
                {
										printf("222\r\n");
                    if ((p_event->param.slave_connect.peer_addr.addr[5] != 0xff) &&
												(p_event->param.slave_connect.peer_addr.addr[4] != 0xff) &&
												(p_event->param.slave_connect.peer_addr.addr[3] != 0xff) &&
												(p_event->param.slave_connect.peer_addr.addr[2] != 0xff) &&
												(p_event->param.slave_connect.peer_addr.addr[1] != 0xff) &&
												(p_event->param.slave_connect.peer_addr.addr[0] != 0xff))
                    {
                        user_data.is_24g_paired = true;
                        user_data.central_addr.addr_type = p_event->param.slave_connect.addr_type;
                        memcpy(user_data.central_addr.addr.addr, p_event->param.slave_connect.peer_addr.addr, MAC_ADDR_LEN);
												printf("paired\r\n");
                        user_data_storage_do(true);
                    }
                }	
								// 2.4G模式连接后定时更新连接参数
								os_timer_start(&os_timer_update_bt_update, 100, true);
                gap_conn_phy_update(p_event->conidx, GAP_PHY_2MBPS, GAP_PHY_2MBPS, GAP_PHY_CODED_RATE_ALL);
                LOG_INFO(ble_tag, "Phy update\r\n");
            }
						
            
        }
        break;

        case GAP_EVT_DISCONNECT:
        {
            LOG_INFO(ble_tag, "Link[%d] disconnect,reason:0x%02X\r\n", p_event->param.disconnect.conidx, p_event->param.disconnect.reason);
						
            is_gapc_pairing_req = false;
            device_param.keyboard_led = 0x00;
            device_param.central_system = UNKNOWN_SYSTEM;
            device_param.device_sleep_cnt = 0;
            
            os_timer_stop(&os_timer_update_bt_update);
            os_timer_update_bt_update_count = 0;
            os_timer_stop(&os_timer_pair_guard);
            if (device_param.mode != WORK_USB_MODE){
								link_success_flag = 0;
								m_conn_index = BLE_CONN_INDEX_INVALID;
						}
            user_event_send(USER_EVT_BLE_DISCONNECT, NULL, 0);
            
						if (device_param.ble_status != BLE_IDLE)
						{
							/* 断线先退出连接态再重启广播: ble_status残留BLE_CONNECTED时,
							   sp_start_adv内的work_mode_led_start_repeat被"已连接"守卫(user_led.c)吞掉,
							   断连后灯保持常亮60s直到静止灭灯, 而非按需求闪烁指示断连(2.4G/BT同病,
							   实测[adv]call st:3即残留证据) */
							device_param.ble_status = BLE_ADV;
							gap_stop_advertising();
							sp_start_adv();
						}
						
        }
        break;

      case GAP_EVT_LINK_PARAM_REJECT:
				LOG_INFO(ble_tag, "Link[%d]param reject,status:0x%02x\r\n", p_event->param.link_reject.conidx, p_event->param.link_reject.status);
			break;

			case GAP_EVT_LINK_PARAM_UPDATE:
			LOG_INFO(ble_tag, "Link[%d]param update,interval:%d,latency:%d,timeout:%d\r\n", p_event->param.link_update.conidx,
																							p_event->param.link_update.con_interval,
																							p_event->param.link_update.con_latency,
																							p_event->param.link_update.sup_to);
			break;

		case GAP_EVT_PEER_FEATURE:
			LOG_INFO(ble_tag, "peer[%d] feats ind\r\n", p_event->param.peer_feature.conidx);
			break;

		case GAP_EVT_MTU:
			LOG_INFO(ble_tag, "mtu update,conidx=%d,mtu=%d\r\n", p_event->param.mtu.conidx, p_event->param.mtu.value);
			break;

		case GAP_EVT_LINK_RSSI:
			LOG_INFO(ble_tag, "link rssi %d\r\n", p_event->param.link_rssi);
			break;

		case GAP_SEC_EVT_SLAVE_ENCRYPT:
			LOG_INFO(ble_tag, "slave[%d]_encrypted\r\n", p_event->param.slave_encrypt_conidx);
			/* 加密成功, 配对守护退出 */
			os_timer_stop(&os_timer_pair_guard);
			/* 加密完成后立即推一次电量: 原本只在10s周期换算完成时notify,
			   连接瞬间(尤其电脑蓝牙)只能显示缓存旧值, 这里主动推送缩短刷新延迟 */
			if (device_param.mode != WORK_24G_MODE)
				batt_gatt_notify(m_conn_index, bat_info.precent);
            if (is_gapc_pairing_req == true)
            {
                if (device_param.is_bt_pairing == true)
                {
                    device_param.is_bt_pairing = false;
                    // 如果上次的MAC地址与临时配对的MAC一致，意味着该MAC地址没有绑定信息，不需要删除；否则，需要删除绑定信息
                    if (memcmp(user_data.peer_addr[device_param.mode].addr.addr, device_param.bt_temp_mac, MAC_ADDR_LEN) != 0)
                    {
                        // 绑定成功删除之前的绑定信息
                        delete_bond_info_by_local_addr(user_data.peer_addr[device_param.mode].addr);
                        // 绑定成功覆盖原来的地址
                        memcpy(user_data.peer_addr[device_param.mode].addr.addr, device_param.bt_temp_mac, MAC_ADDR_LEN);
                        user_data_storage_do(true);
                    }
                }
            }
            else
            {
                os_timer_start(&os_timer_update_bt_update, 100, true);
            }
			break;

			case GAP_SEC_EVT_BOND_SUCCESS:
				LOG_INFO(ble_tag, "slave bond success\r\n");
					is_gapc_pairing_req = true;
					os_timer_start(&os_timer_update_bt_update, 100, true);
					break;

			/* 配对过程事件补全: 打印失败原因码/PIN要求, 便于定位"PIN码或密钥错误" */
			case GAP_SEC_EVT_BOND_START:
				LOG_INFO(ble_tag, "bond start conidx=%d\r\n", p_event->param.bond_start_conidx);
				break;

			case GAP_SEC_EVT_BOND_FAIL:
				printf("bond FAIL conidx=%d reason=0x%02x\r\n",
				       p_event->param.bond_fail.conidx, p_event->param.bond_fail.reason);
				/* 配对失败后主机可能保持连接导致设备无法被搜索, 主动断开让广播恢复 */
				gap_disconnect_req(p_event->param.bond_fail.conidx);
				break;

			case GAP_SEC_EVT_PIN_CODE_REQ:
				printf("PIN CODE REQ conidx=%d tk_type=%d\r\n",
				       p_event->param.pin_code_req.conidx, p_event->param.pin_code_req.tk_type);
				break;

			case GAP_SEC_EVT_NC_REQ:
				printf("NC REQ nc=%06d\r\n", p_event->param.numeric_comparison_req.nc_data);
				break;

			default:
            break;
    }
}

static void os_timer_bt_update_cb(void *arg)
{
    os_timer_update_bt_update_count++;
    //LOG_INFO(ble_tag, "os_timer_update_bt_update_count:%d\r\n", os_timer_update_bt_update_count);
    if (is_gapc_pairing_req == true) // 首次配对等待配对完成再更新参数
    {
        if (os_timer_update_bt_update_count == 10*5)
        {
            gap_conn_param_update(m_conn_index, BLE_MIN_CONN_INTERVAL, BLE_MAX_CONN_INTERVAL, BLE_SLAVE_LATENCY, BLE_CONN_SUP_TIMEOUT);
            LOG_INFO(ble_tag, "update link param\r\n");
        }
        else if (os_timer_update_bt_update_count == 10*6)
        {
            gap_set_mtu(185+3);
            gatt_mtu_exchange_req(m_conn_index);
            LOG_INFO(ble_tag, "exchange mtu\r\n");
            
            /* 更新完成 */
            system_latency_enable(m_conn_index);
            device_param.ble_status = BLE_CONNECTED;
            
            os_timer_stop(&os_timer_update_bt_update);
            os_timer_update_bt_update_count = 0;
        }
    }
    else // 回连快速更新参数
    {
        if (os_timer_update_bt_update_count == 1)
        {
            if (device_param.mode == WORK_24G_MODE)
                gap_conn_param_update(m_conn_index, _2_4G_MIN_CONN_INTERVAL, _2_4G_MAX_CONN_INTERVAL, _2_4G_SLAVE_LATENCY, _2_4G_CONN_SUP_TIMEOUT);
            else
                gap_conn_param_update(m_conn_index, BLE_MIN_CONN_INTERVAL, BLE_MAX_CONN_INTERVAL, BLE_SLAVE_LATENCY, BLE_CONN_SUP_TIMEOUT);
            LOG_INFO(ble_tag, "update link param\r\n");
        }
        else if (os_timer_update_bt_update_count == 2)
        {
            gap_set_mtu(185+3);
            gatt_mtu_exchange_req(m_conn_index);
            LOG_INFO(ble_tag, "exchange mtu\r\n");
            
            /* 更新完成 */
            system_latency_enable(m_conn_index);
            device_param.ble_status = BLE_CONNECTED;
            
            os_timer_stop(&os_timer_update_bt_update);
            os_timer_update_bt_update_count = 0;
        }
    }
		link_success_flag = 1;
		rf_nb_report = BLE_STACK_TX_BUFFER_CNT;
		work_mode_led_close_repeat();
		bat_status_monitor();
}

/*********************************************************************
 * @fn      sp_start_adv
 *
 * @brief   Set advertising data & scan response & advertising parameters and start advertising
 *
 * @param   None. 
 *       
 *
 * @return  None.
 */
void sp_start_adv(void)
{
	/* 调用现场快照: 连接中被莫名重启广播的隐藏调用者定位(合法调用: ADV_END/断连/切档/配对, 各有前置打印) */
	printf("[adv]call st:%d conn0:%d\r\n", device_param.ble_status, gap_get_connect_status(0));

	if (device_param.mode == WORK_USB_MODE)
	{
		return;
	}
	/* 连接中禁止重启广播: 连接建立后仍存在旁路调用者重启广播(18:29起未定位), gap_start_advertising
	   会打断已连接链路→断连→回连, 表现为2.4G连接后灯偶发闪烁(灭→慢闪→常亮);
	   所有合法路径(开机/断连/ADV_END/切档)都在未连接状态调用, 已连接时直接忽略并打印 */
	if (gap_get_connect_status(0) == true)
	{
		printf("[adv]block: connected(st:%d), ignore restart\r\n", device_param.ble_status);
		return;
	}
	
    mac_addr_t addr;
    enum ble_addr_type addr_type;
    
    if (device_param.is_bt_pairing == true){
        memcpy(addr.addr, device_param.bt_temp_mac, MAC_ADDR_LEN);
		}
    else{
        memcpy(addr.addr, user_data.peer_addr[device_param.mode].addr.addr, MAC_ADDR_LEN);
		}
    addr_type = (enum ble_addr_type)user_data.peer_addr[device_param.mode].addr_type;
    gap_address_set_running(&addr, addr_type);
    //LOG_INFO(ble_tag, "Local BDADDR: %02X:%02X:%02X:%02X:%02X:%02X\r\n", addr.addr[5], addr.addr[4], addr.addr[3], addr.addr[2], addr.addr[1], addr.addr[0]);
	
	if (device_param.mode == WORK_24G_MODE)
	{
		printf("2.4G mode\r\n");
		//2.4G模式不开启弹窗
		adv_data[9]=0x00;
		if (user_data.is_24g_paired == false)
    {
			printf("2.4G pair \r\n");
            // Set advertising parameters
            gap_adv_param_t adv_param;
            	
            adv_param.adv_mode = GAP_ADV_MODE_UNDIRECT;
            adv_param.adv_chnl_map = GAP_ADV_CHAN_ALL;
            adv_param.adv_filt_policy = GAP_ADV_ALLOW_SCAN_ANY_CON_ANY;
            adv_param.adv_intv_min = MSEC_TO_UNITS(20, UNIT_0_625_MS);
            adv_param.adv_intv_max = MSEC_TO_UNITS(20, UNIT_0_625_MS);
            adv_param.disc_mode = GAP_ADV_DISC_MODE_NON_DISC;
            gap_set_advertising_param(&adv_param);
            
            uint8_t adv_name[15] = ADV_NAME_2_4G_PAIR;
            uint8_t name_len = strlen(ADV_NAME_2_4G_PAIR);
            uint8_t adv_len = 8;
			
            adv_data[adv_len++] = name_len + 1;
            adv_data[adv_len++] = GAP_ADVTYPE_LOCAL_NAME_COMPLETE;
            memcpy(&adv_data[adv_len], adv_name, name_len);
            adv_len += name_len;
            
            // Set advertising data & scan response data
            gap_set_advertising_data(adv_data, adv_len);
            gap_set_advertising_rsp_data(scan_rsp_data, sizeof(scan_rsp_data));
			
						// Start advertising
						LOG_INFO(ble_tag, "Start 2.4g pair advertising...\r\n");
						gap_start_advertising(0);
						work_mode_led_start_fast_repeat();
            
        }
        else
        {
						work_mode_led_close_repeat();
						printf("2.4G reconnnect\r\n");
            // Set advertising parameters
            gap_adv_param_t adv_param;
            
            adv_param.adv_mode = GAP_ADV_MODE_UNDIRECT;//GAP_ADV_MODE_HDC_DIRECT;
            adv_param.adv_chnl_map = GAP_ADV_CHAN_ALL;
            adv_param.adv_filt_policy = GAP_ADV_ALLOW_SCAN_ANY_CON_ANY;
            adv_param.adv_intv_min = MSEC_TO_UNITS(20, UNIT_0_625_MS);
            adv_param.adv_intv_max = MSEC_TO_UNITS(20, UNIT_0_625_MS);
						//adv_param.disc_mode = GAP_ADV_DISC_MODE_NON_DISC;
            //memcpy(&adv_param.peer_mac_addr, &user_data.central_addr, sizeof(gap_mac_addr_t));
            gap_set_advertising_param(&adv_param);
			
						int8_t adv_name[15] = ADV_NAME_2_4G;
            uint8_t name_len = strlen(ADV_NAME_2_4G);
            uint8_t adv_len = 8;
			
            adv_data[adv_len++] = name_len + 1;
            adv_data[adv_len++] = GAP_ADVTYPE_LOCAL_NAME_COMPLETE;
            memcpy(&adv_data[adv_len], adv_name, name_len);
            adv_len += name_len;
            
            // Set advertising data & scan response data
            gap_set_advertising_data(adv_data, adv_len);
            gap_set_advertising_rsp_data(scan_rsp_data, sizeof(scan_rsp_data));
						
						// Start advertising
						LOG_INFO(ble_tag, "Start 2.4g direct advertising...\r\n");
						gap_start_advertising(0);
						
						work_mode_led_start_repeat();
            
        }
	}
	else
	{
			gap_mac_addr_t central_peer_addr;
			bool bond_flag = find_bond_info_by_local_addr(addr, &central_peer_addr);
	
			adv_data[8] = 0x03;
			adv_data[9] = GAP_ADVTYPE_MANUFACTURER_SPECIFIC;
			adv_data[10] = 0xC1;
			adv_data[11] = 0x88;

			char adv_name[15];
			uint8_t name_len = 0;
			uint8_t adv_len = 12;
			if (device_param.mode == WORK_BT1_MODE)
			{
					printf("bt1\r\n");
					name_len = strlen(DEVICE_BT1_NAME);
					memcpy(adv_name, DEVICE_BT1_NAME, name_len);
			}
			else if (device_param.mode == WORK_BT2_MODE)
			{
					printf("bt2\r\n");
					name_len = strlen(DEVICE_BT2_NAME);
					memcpy(adv_name, DEVICE_BT2_NAME, name_len);
			}
			else
			{
					printf("bt3\r\n");
					name_len = strlen(DEVICE_BT3_NAME);
					memcpy(adv_name, DEVICE_BT3_NAME, name_len);
			}
        
        // set local device name
		gap_dev_name_set((void *)adv_name, name_len);
		
		// Set advertising name
		adv_data[adv_len++] = name_len + 1;
		adv_data[adv_len++] = GAP_ADVTYPE_LOCAL_NAME_COMPLETE;
		memcpy(&adv_data[adv_len], adv_name, name_len);
		adv_len += name_len;
		adv_data[9]= 0xff;
		if (bond_flag == true)
		{
			work_mode_led_close_repeat();
			if (central_peer_addr.addr_type == GAP_ADDR_TYPE_PUBLIC) // 定向广播
			{
				// Set advertising parameters
				gap_adv_param_t adv_param;
        printf("ble direct\r\n");        
				memset(&adv_param, 0, sizeof(adv_param));

				adv_param.adv_mode = GAP_ADV_MODE_DIRECT;
				adv_param.adv_chnl_map = GAP_ADV_CHAN_ALL;
				adv_param.adv_filt_policy = GAP_ADV_ALLOW_SCAN_ANY_CON_ANY;
				adv_param.adv_intv_min = MSEC_TO_UNITS(20, UNIT_0_625_MS);
				adv_param.adv_intv_max = MSEC_TO_UNITS(20, UNIT_0_625_MS);
				memcpy(&adv_param.peer_mac_addr, &central_peer_addr, sizeof(central_peer_addr));
				gap_set_advertising_param(&adv_param);
				
				// Start advertising
        LOG_INFO(ble_tag, "Start direct advertising...\r\n");
        gap_start_advertising(0);
			}
			else // 普通不可发现广播
			{
				// Set advertising parameters
				gap_adv_param_t adv_param;
                
				memset(&adv_param, 0, sizeof(adv_param));
				printf("ble undirect\r\n");
				adv_param.adv_mode = GAP_ADV_MODE_UNDIRECT;
				adv_param.adv_chnl_map = GAP_ADV_CHAN_ALL;
				adv_param.adv_filt_policy = GAP_ADV_ALLOW_SCAN_ANY_CON_ANY;
				adv_param.adv_intv_min = MSEC_TO_UNITS(20, UNIT_0_625_MS);
				adv_param.adv_intv_max = MSEC_TO_UNITS(20, UNIT_0_625_MS);
				adv_param.disc_mode = GAP_ADV_DISC_MODE_NON_DISC;
				gap_set_advertising_param(&adv_param);
				
				// Set advertising data & scan response data
				gap_set_advertising_data(adv_data, adv_len);
				gap_set_advertising_rsp_data(scan_rsp_data, sizeof(scan_rsp_data));
				
				// Start advertising
        LOG_INFO(ble_tag, "Start normal advertising...\r\n");
				gap_start_advertising(0);
				
			}
			work_mode_led_start_repeat();
            
		}
		else // 无绑定信息
		{
			// Set advertising parameters
			gap_adv_param_t adv_param;
			printf("ble pair\r\n");
            memset(&adv_param, 0, sizeof(adv_param));

			adv_param.adv_mode = GAP_ADV_MODE_UNDIRECT;
			adv_param.adv_chnl_map = GAP_ADV_CHAN_ALL;
			adv_param.adv_filt_policy = GAP_ADV_ALLOW_SCAN_ANY_CON_ANY;
			adv_param.adv_intv_min = MSEC_TO_UNITS(20, UNIT_0_625_MS);
			adv_param.adv_intv_max = MSEC_TO_UNITS(20, UNIT_0_625_MS);
			//adv_param.disc_mode = GAP_ADV_DISC_MODE_NON_DISC;
			gap_set_advertising_param(&adv_param);
			
			// Set advertising data & scan response data
			gap_set_advertising_data(adv_data, adv_len);
			gap_set_advertising_rsp_data(scan_rsp_data, sizeof(scan_rsp_data));
			for(uint8_t i=0;i<adv_len;i++)
				printf("%01x ",adv_data[i]);
			printf("************\r\n");
			// Start advertising
			LOG_INFO(ble_tag, "Start public advertising...\r\n");
			gap_start_advertising(0);
			work_mode_led_start_fast_repeat();
            
		}
	}
    device_param.ble_status = BLE_ADV;
    device_param.device_status = DEVICE_WORK;
		
}

/*********************************************************************
 * @fn      simple_peripheral_init
 *
 * @brief   Initialize simple peripheral profile, BLE related parameters.
 *
 * @param   None. 
 *       
 *
 * @return  None.
 */
void simple_peripheral_init(void)
{
    gap_set_dev_appearance(GAP_APPEARE_HID_MOUSE);
    gap_set_dev_pref_param(BLE_MIN_CONN_INTERVAL, BLE_SLAVE_LATENCY, BLE_CONN_SUP_TIMEOUT);

    // Initialize security related settings.
    // 免密配对(Just Works): 手机连接后直接绑定, 不弹配对码输入框
    gap_security_param_t param =
    {
        .mitm = false,
        .ble_secure_conn = false,
        .io_cap = GAP_IO_CAP_NO_INPUT_NO_OUTPUT,
        .pair_init_mode = GAP_PAIRING_MODE_WAIT_FOR_REQ,
        .bond_auth = true,
        .password = 0,
    };
    
    gap_security_param_init(&param);
    
    gap_set_cb_func(app_gap_evt_cb);
    
    // Adding services to database
    dis_gatt_add_service();
	sp_gatt_add_service();
	hid_gatt_add_service();
	ota_gatt_add_service();
	batt_gatt_add_service();
    
    os_timer_init(&os_timer_update_bt_update, os_timer_bt_update_cb, NULL);
    os_timer_init(&os_timer_pair_guard, os_timer_pair_guard_cb, NULL);
}
