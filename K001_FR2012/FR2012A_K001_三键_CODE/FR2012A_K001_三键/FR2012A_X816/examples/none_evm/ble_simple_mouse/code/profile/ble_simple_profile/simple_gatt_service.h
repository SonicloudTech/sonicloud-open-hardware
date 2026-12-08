/**
 * Copyright (c) 2019, Freqchip
 *
 * All rights reserved.
 *
 *
 */

#ifndef SP_GATT_PROFILE_H
#define SP_GATT_PROFILE_H

/*
 * INCLUDES (包含头文件)
 */
#include <stdio.h>
#include <string.h>
#include "gap_api.h"
#include "gatt_api.h"
#include "gatt_sig_uuid.h"


/*
 * MACROS (宏定义)
 */

/*
 * CONSTANTS (常量定义)
 */
// Simple Profile attributes index.
enum
{
    SP_IDX_SERVICE,

    SP_IDX_CHAR1_DECLARATION,
    SP_IDX_CHAR1_VALUE,
    SP_IDX_CHAR1_CFG,

    SP_IDX_CHAR2_DECLARATION,
    SP_IDX_CHAR2_VALUE,
    SP_IDX_CHAR2_CFG,

    SP_IDX_NB,
};

// Simple GATT Profile Service UUID
#define SP_SVC_UUID             0xFFF0

#define SP_CHAR1_TX_RX_UUID     {0xb8, 0x5c, 0x49, 0xd2, 0x04, 0xa3, 0x40, 0x71, 0xa0, 0xb5, 0x35, 0x85, 0x3e, 0xb0, 0x83, 0x07}
#define SP_CHAR2_TX_UUID        {0xb9, 0x5c, 0x49, 0xd2, 0x04, 0xa3, 0x40, 0x71, 0xa0, 0xb5, 0x35, 0x85, 0x3e, 0xb0, 0x83, 0x07}

/*
 * TYPEDEFS (类型定义)
 */

/*
 * GLOBAL VARIABLES (全局变量)
 */

/*
 * LOCAL VARIABLES (本地变量)
 */

/*
 * PUBLIC FUNCTIONS (全局函数)
 */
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
void sp_gatt_add_service(void);

void simple_gatt_vendor_report_notify(uint8_t * vendor_buff, uint8_t len);
void simple_gatt_keyboard_byte_report_notify(uint8_t * keys_buff);
void simple_gatt_keyboard_bit_report_notify(uint8_t * keys_buff);
void simple_gatt_mouse_report_notify(uint8_t * mouse_buff, uint8_t len);
void simple_gatt_consumer_report_notify(uint16_t keycode);
void simple_gatt_sysctrl_report_notify(uint8_t keycode);
uint8_t simple_gatt_tx_credit_get(void);   /* 剩余TX额度, 可弃报文(心跳)发送前让路判断 */

#endif
