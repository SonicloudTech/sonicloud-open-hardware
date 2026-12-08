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
#include "simple_gatt_service.h"
#include "ble_simple_peripheral.h"

#include "driver_uart.h"
#include "co_log.h"
#include "sys_utils.h"

#include "user_task.h"
#include "proj_main.h"

/*
 * MACROS (宏定义)
 */
#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *ble_simple_tag = "ble_simple";

#define CFG_CON     2

/*
 * CONSTANTS (常量定义)
 */

// Simple GATT Profile Service UUID: 0xFFF0
const uint8_t sp_svc_uuid[] = UUID16_ARR(SP_SVC_UUID);

/******************************* Characteristic 1 defination *******************************/
// Characteristic 1 UUID: 0xFFF1
// Characteristic 1 data
#define SP_CHAR1_VALUE_LEN  64
uint8_t sp_char1_value[SP_CHAR1_VALUE_LEN] = {0};
// Characteristic 1 Description
#define SP_CHAR1_DESC_LEN   2
uint8_t sp_char1_desc[SP_CHAR1_DESC_LEN] = {0};

/******************************* Characteristic 2 defination *******************************/
// Characteristic 2 UUID: 0xFFF2
// Characteristic 2 data
#define SP_CHAR2_VALUE_LEN  64
uint8_t sp_char2_value[SP_CHAR2_VALUE_LEN] = {0};
// Characteristic 2 Description
#define SP_CHAR2_DESC_LEN   2
uint8_t sp_char2_desc[SP_CHAR2_DESC_LEN] = {0};

/*
 * TYPEDEFS (类型定义)
 */

/*
 * EXTERNAL VARIABLES (外部变量)
 */

/*
 * GLOBAL VARIABLES (全局变量)
 */
uint8_t sp_svc_id = 0;

/*
 * LOCAL VARIABLES (本地变量)
 */
static gatt_service_t simple_profile_svc;

/*********************************************************************
 * Profile Attributes - Table
 * 每一项都是一个attribute的定义。
 * 第一个attribute为Service 的的定义。
 * 每一个特征值(characteristic)的定义，都至少包含三个attribute的定义；
 * 1. 特征值声明(Characteristic Declaration)
 * 2. 特征值的值(Characteristic value)
 * 3. 特征值描述符(Characteristic description)
 * 如果有notification 或者indication 的功能，则会包含四个attribute的定义，除了前面定义的三个，还会有一个特征值客户端配置(client characteristic configuration)。
 *
 */

const gatt_attribute_t simple_profile_att_table[SP_IDX_NB] =
{
    // Simple gatt Service Declaration
    [SP_IDX_SERVICE]                        =   {
        { UUID_SIZE_2, UUID16_ARR(GATT_PRIMARY_SERVICE_UUID) },     /* UUID */
        GATT_PROP_READ,                                             /* Permissions */
        UUID_SIZE_2,                                                /* Max size of the value */     /* Service UUID size in service declaration */
        (uint8_t*)sp_svc_uuid,                                      /* Value of the attribute */    /* Service UUID value in service declaration */
    },

    // Characteristic 1 Declaration
    [SP_IDX_CHAR1_DECLARATION]          =   {
        { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },           /* UUID */
        GATT_PROP_READ,                                             /* Permissions */
        0,                                                          /* Max size of the value */
        NULL,                                                       /* Value of the attribute */
    },
    
    // Characteristic 1 Value
    [SP_IDX_CHAR1_VALUE]                =   {
        { UUID_SIZE_16, SP_CHAR1_TX_RX_UUID },                       /* UUID */
        GATT_PROP_WRITE | GATT_PROP_NOTI,                           /* Permissions */
        SP_CHAR1_VALUE_LEN,                                         /* Max size of the value */
        NULL,                                                       /* Value of the attribute */    /* Can assign a buffer here, or can be assigned in the application by user */
    },

    // Characteristic 1 client characteristic configuration
    [SP_IDX_CHAR1_CFG]                  =   {
        { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },     /* UUID */
        GATT_PROP_READ | GATT_PROP_WRITE,                           /* Permissions */
        2,                                                          /* Max size of the value */
        NULL,                                                       /* Value of the attribute */    /* Can assign a buffer here, or can be assigned in the application by user */
    },

    // Characteristic 2 Declaration
    [SP_IDX_CHAR2_DECLARATION]          =   {
        { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },           /* UUID */
        GATT_PROP_READ,                                             /* Permissions */
        0,                                                          /* Max size of the value */
        NULL,                                                       /* Value of the attribute */
    },
    
    // Characteristic 2 Value
    [SP_IDX_CHAR2_VALUE]                =   {
        { UUID_SIZE_16, SP_CHAR2_TX_UUID },                         /* UUID */
        GATT_PROP_WRITE | GATT_PROP_NOTI,                                             /* Permissions */
        SP_CHAR2_VALUE_LEN,                                         /* Max size of the value */
        NULL,                                                       /* Value of the attribute */    /* Can assign a buffer here, or can be assigned in the application by user */
    },
    
    // Characteristic 2 client characteristic configuration
    [SP_IDX_CHAR2_CFG]                  =   {
        { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },     /* UUID */
        GATT_PROP_READ | GATT_PROP_WRITE,                           /* Permissions */
        2,                                                          /* Max size of the value */
        NULL,                                                       /* Value of the attribute */    /* Can assign a buffer here, or can be assigned in the application by user */
    },
};

static void simple_gatt_char_report_notify(uint8_t conidx, uint16_t att_idx, uint8_t *data, uint16_t len)
{
    if (rf_nb_report > 0)
    {
        gatt_ntf_t ntf_att;
        
        ntf_att.conidx = conidx;
        ntf_att.att_idx = att_idx;
        ntf_att.svc_id = sp_svc_id;
        ntf_att.data_len = len;
        ntf_att.p_data = data;
        gatt_notification(ntf_att);
        
        rf_nb_report--;
        //uart_putc_noint_no_wait(UART0,'T');
    }
    else
    {
        //uart_putc_noint_no_wait(UART0,'t');
    }
}

/* TX额度查询: 心跳等可弃报文发送前判断, 额度紧张时让路给按键报文
   (额度耗尽时notify被静默丢弃, 丢"按键抬起"会导致电脑认为按键卡住) */
uint8_t simple_gatt_tx_credit_get(void)
{
    return rf_nb_report;
}

void simple_gatt_vendor_report_notify(uint8_t * vendor_buff, uint8_t len)
{
    simple_gatt_char_report_notify(m_conn_index, SP_IDX_CHAR1_VALUE, vendor_buff, len);
}

/* 键盘报文挂起补发(2.4G路径): 额度耗尽时暂存最新一帧(绝对状态表, 后帧覆盖前帧),
   额度回充时补出, 防丢"抬起"帧致OS自动重复多打字符 */
static uint8_t sp_kb_pending_buff[8] = {0};
static volatile bool sp_kb_pending_flag = false;

void simple_gatt_keyboard_byte_report_notify(uint8_t * keys_buff)
{
	uint8_t data_buff[8];

	memcpy(&data_buff[0], keys_buff, 8);

	if (rf_nb_report > 0)
	{
		simple_gatt_char_report_notify(m_conn_index, SP_IDX_CHAR2_VALUE, data_buff, sizeof(data_buff));
	}
	else
	{
		memcpy(&sp_kb_pending_buff[0], &data_buff[0], 8);
		sp_kb_pending_flag = true;
	}
}

void simple_gatt_keyboard_bit_report_notify(uint8_t * keys_buff)
{
	uint8_t data_buff[16];
	
	data_buff[0] = HID_KEYBOARD_BIT_DATA;
	memcpy(&data_buff[1], keys_buff, 15);
	
	simple_gatt_char_report_notify(m_conn_index, SP_IDX_CHAR2_VALUE, data_buff, sizeof(data_buff));
}

void simple_gatt_mouse_report_notify(uint8_t * mouse_buff, uint8_t len)
{
	uint8_t data_buff[17]; // 鼠标一帧数据长度为8，1K时可有两帧数据，因此最长长度为1+8+8=17
	
	if(len == 4)
	{
			memcpy(&data_buff[0], mouse_buff, len);
			simple_gatt_char_report_notify(m_conn_index, SP_IDX_CHAR2_VALUE, data_buff, len);
	}else{
			data_buff[0] = HID_MOUSE_DATA;
			memcpy(&data_buff[1], mouse_buff, len);
			simple_gatt_char_report_notify(m_conn_index, SP_IDX_CHAR2_VALUE, data_buff, (len + 1));
	}
    //co_printf("free:%d\r\n", os_get_free_heap_size());
}

void simple_gatt_consumer_report_notify(uint16_t keycode)
{
	uint8_t data_buff[2];
	
	data_buff[1] = (keycode >> 8) &  0xff;
	data_buff[0] = (keycode >> 0) &  0xff;
	
	simple_gatt_char_report_notify(m_conn_index, SP_IDX_CHAR2_VALUE, data_buff, sizeof(data_buff));
}

void simple_gatt_sysctrl_report_notify(uint8_t keycode)
{
	uint8_t data_buff[2];
	
	data_buff[0] = HID_KEYBOARD_BIT_DATA;
	data_buff[1] = keycode;
	
	simple_gatt_char_report_notify(m_conn_index, SP_IDX_CHAR2_VALUE, data_buff, sizeof(data_buff));
}

/*********************************************************************
 * @fn      sp_gatt_msg_handler
 *
 * @brief   Simple Profile callback funtion for GATT messages. GATT read/write
 *          operations are handeled here.
 *
 * @param   p_msg       - GATT messages from GATT layer.
 *
 * @return  uint16_t    - Length of handled message.
 */
static uint16_t sp_gatt_msg_handler(gatt_msg_t *p_msg)
{
	switch (p_msg->msg_evt)
	{
		case GATTC_MSG_READ_REQ:
		{
			if (p_msg->att_idx == SP_IDX_CHAR1_CFG)
			{
				memcpy(p_msg->param.msg.p_msg_data, sp_char1_desc, SP_CHAR1_DESC_LEN);
				return SP_CHAR1_DESC_LEN;
			}
			else if (p_msg->att_idx == SP_IDX_CHAR2_CFG)
			{
				memcpy(p_msg->param.msg.p_msg_data, sp_char2_desc, SP_CHAR1_DESC_LEN);
				return SP_CHAR2_DESC_LEN;
			}
		}
		break;

		case GATTC_MSG_WRITE_REQ:
		{
			if (p_msg->att_idx == SP_IDX_CHAR1_VALUE)
			{
					LOG_INFO(ble_simple_tag, "char1_recv(handle:0x%02x, att_idx:0x%02x):", p_msg->handle, p_msg->att_idx); /* 调试: 确认厂商特征句柄(2.4G SN查询入口) */
					//show_reg(p_msg->param.msg.p_msg_data, p_msg->param.msg.msg_len, 1);
          user_event_send(USER_EVT_APP_RX, p_msg->param.msg.p_msg_data, p_msg->param.msg.msg_len);
			}
			else if (p_msg->att_idx == SP_IDX_CHAR1_CFG)
			{
				memcpy(sp_char1_desc, p_msg->param.msg.p_msg_data, SP_CHAR1_DESC_LEN);
				if (p_msg->param.msg.p_msg_data[0] & 0x01)
					LOG_INFO(ble_simple_tag, "char1_ntf_enable\r\n");
				else
					LOG_INFO(ble_simple_tag, "char1_ntf_disable\r\n");
			}
			else if (p_msg->att_idx == SP_IDX_CHAR2_CFG)
			{
				memcpy(sp_char2_desc, p_msg->param.msg.p_msg_data, SP_CHAR1_DESC_LEN);
				if (p_msg->param.msg.p_msg_data[0] & 0x01)
					LOG_INFO(ble_simple_tag, "char2_ntf_enable\r\n");
				else
					LOG_INFO(ble_simple_tag, "char2_ntf_disable\r\n");
			}
			
			if (p_msg->att_idx == SP_IDX_CHAR2_VALUE)
			{
					//LOG_INFO(ble_simple_tag, "char2_recv(handle:0x%02x, att_idx:0x%02x):", p_msg->handle, p_msg->att_idx);
					//show_reg(p_msg->param.msg.p_msg_data, p_msg->param.msg.msg_len, 1);
          user_event_send(USER_EVT_APP_RX, p_msg->param.msg.p_msg_data, p_msg->param.msg.msg_len);
			}
			
		}
		break;

		case GATTC_MSG_CMP_EVT:
			if (p_msg->param.op.operation == GATT_OP_NOTIFY)
			{
                if (p_msg->param.op.status == 0x00)
                {
                    // 数据发送完成
                    rf_nb_report++;
                    /* 挂起的键盘报文立即补发(2.4G路径): 同hid_service, 防丢"抬起"多打字符 */
                    if (sp_kb_pending_flag && (rf_nb_report > 0))
                    {
                        sp_kb_pending_flag = false;
                        simple_gatt_keyboard_byte_report_notify(sp_kb_pending_buff);
                    }
                    //uart_putc_noint_no_wait(UART0,'+');
                }
			}
			break;

		case GATTC_MSG_LINK_CREATE:
			LOG_INFO(ble_simple_tag, "link_created\r\n");
			break;

		case GATTC_MSG_LINK_LOST:
			LOG_INFO(ble_simple_tag, "link_lost\r\n");
			break;

		default:
			break;
	}
	
	return p_msg->param.msg.msg_len;
}

/*********************************************************************
 * @fn      sp_gatt_add_service
 *
 * @brief   Simple Profile add GATT service function.
 *          添加GATT service到ATT的数据库里面。
 *
 * @param   None.
 *
 *
 * @return  None.
 */
void sp_gatt_add_service(void)
{
    simple_profile_svc.p_att_tb = simple_profile_att_table;
    simple_profile_svc.att_nb = SP_IDX_NB;
    simple_profile_svc.gatt_msg_handler = sp_gatt_msg_handler;

    sp_svc_id = gatt_add_service(&simple_profile_svc);
}
