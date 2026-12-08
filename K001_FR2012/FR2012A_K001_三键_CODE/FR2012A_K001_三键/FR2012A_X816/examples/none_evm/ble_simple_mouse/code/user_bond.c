#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *bond_tag = "bond";

/************************************************************************************************************************
* 函数名称: delete_bond_info_by_local_addr()
* 功能说明: 删除当前MAC所对应的绑定信息
* 输 入: mac_addr_t local_addr 当前设备的MAC地址
* 输 出: true: 删除成功
*        false: 删除失败
* 注意事项: 无
************************************************************************************************************************/
bool delete_bond_info_by_local_addr(mac_addr_t local_addr)
{
    for (uint8_t i = 0; i < 3; i++)
    {
        gap_bond_info_t bond_info;
        
        gap_bond_manager_get_info(i, &bond_info);
        if (bond_info.bond_flag == true &&
            memcmp(local_addr.addr, bond_info.local_addr.addr.addr, MAC_ADDR_LEN) == 0)
        {
            gap_bond_manager_delete_by_index(i);
            LOG_INFO(bond_tag, "Delete bonding %d info, mac:%02X:%02X:%02X:%02X:%02X:%02X\r\n", i, local_addr.addr[5], local_addr.addr[4], local_addr.addr[3], local_addr.addr[2], local_addr.addr[1], local_addr.addr[0]);
            return true;
        }
    }
    
    return false;
}

/************************************************************************************************************************
* 函数名称: find_bond_info_by_local_addr()
* 功能说明: 寻找当前MAC所对应的绑定信息
* 输 入: mac_addr_t   local_addr     当前设备的MAC地址
* 输 出: true:  查找成功
*        false: 查找失败
* 注意事项: 无
************************************************************************************************************************/
bool find_bond_info_by_local_addr(mac_addr_t local_addr, gap_mac_addr_t * peer_addr)
{
	gap_bond_info_t bond_info;
	
    for (uint8_t i = 0; i < 3; i++)
    {
        gap_bond_manager_get_info(i, &bond_info);
        
        if (bond_info.bond_flag == true &&
            memcmp(bond_info.local_addr.addr.addr, local_addr.addr, MAC_ADDR_LEN) == 0)
        {
			if (peer_addr != NULL)
			{
				memcpy(peer_addr, (uint8_t *)&bond_info.peer_addr, sizeof(gap_mac_addr_t));
			}
            return true;
        }
    }
    
    return false;
}

void device_mode_select(work_mode_t mode)
{
		device_param.is_bt_pairing = false;
		if (mode == WORK_USB_MODE)
		{
					device_param.ble_status = BLE_IDLE;
					if (gap_get_connect_status(0) == true)
							gap_disconnect_req(0);
					else
							gap_stop_advertising();
					work_mode_led_close_repeat();
					usb_led_open();   /* USB模式: 白色常亮(插线即亮) */
		}
		else
		{
			user_data.bt_mode = mode;
			user_data_storage_do(1);
			if (device_param.ble_status == BLE_IDLE)
			{
				 sp_start_adv();
			}
			else
			{
				if (gap_get_connect_status(0) == true)
					gap_disconnect_req(0);
				else
				{
					/* 广播中切模式: 停了马上用新模式重启(与断连事件处理的停开模式一致),
					   只停不开会导致广播死掉, 手机搜不到 */
					gap_stop_advertising();
					sp_start_adv();
				}
			}
		}
		if(device_param.cloud_mode){
			device_param.curr_report_rate = 8;
		}else{
			if(device_param.mode == WORK_24G_MODE)
				device_param.curr_report_rate=4;
			else
				device_param.curr_report_rate = 8;
		}
}

void device_pairing_start(work_mode_t curr_mode)
{
    if (curr_mode == WORK_24G_MODE)
    {
        user_data.is_24g_paired = false;
				user_data.central_addr.addr_type = BLE_ADDR_TYPE_PRIVATE;
				memset(user_data.central_addr.addr.addr, 0xff, MAC_ADDR_LEN);
        user_data_storage_do(true);
    }
    else if (curr_mode <= WORK_BT_END_MODE)
    {
        if (device_param.mouse_type == TWO_CHANNEL)
        {
            /* 每次进配对模式都换新地址并立即保存: 前次配对失败在手机里残留的坏记录
               不会再命中同一MAC(避免"密钥错误"死循环), 同时清掉旧地址绑定防止表满 */
            delete_bond_info_by_local_addr(user_data.peer_addr[curr_mode].addr);
            memcpy(device_param.bt_temp_mac, user_data.peer_addr[curr_mode].addr.addr, MAC_ADDR_LEN);
            device_param.bt_temp_mac[curr_mode]++;
            memcpy(user_data.peer_addr[curr_mode].addr.addr, device_param.bt_temp_mac, MAC_ADDR_LEN);
            user_data_storage_do(true);
        }
        else if (device_param.mouse_type == THREE_CHANNEL)
        {
            memcpy(device_param.bt_temp_mac, user_data.peer_addr[curr_mode].addr.addr, MAC_ADDR_LEN);
            
            gap_mac_addr_t central_peer_addr;
            bool bond_flag = find_bond_info_by_local_addr(user_data.peer_addr[curr_mode].addr, &central_peer_addr);
            
            if (bond_flag == true)
            {
								device_param.bt_temp_mac[curr_mode]++;
            }
        }
        device_param.is_bt_pairing = true;
    }
		work_mode_led_start_fast_repeat();
    if (gap_get_connect_status(0) == true)
        gap_disconnect_req(0);
    else
    {
        /* 配对模式: 停旧广播后立即用配对MAC(is_bt_pairing)重启, 不能只依赖ADV_END事件回调 */
        gap_stop_advertising();
        sp_start_adv();
    }

    LOG_INFO(bond_tag, "Start pairing\r\n");
}
