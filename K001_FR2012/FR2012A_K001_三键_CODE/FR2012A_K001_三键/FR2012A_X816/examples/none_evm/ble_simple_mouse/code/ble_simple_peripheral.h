/**
 * Copyright (c) 2019, Freqchip
 * 
 * All rights reserved.
 * 
 * 
 */
#ifndef BLE_SIMPLE_PERIPHERAL_H
#define BLE_SIMPLE_PERIPHERAL_H
 
 /*
 * INCLUDES (包含头文件)
 */
#include "gap_api.h"

/*
 * MACROS (宏定义)
 */

/*
 * CONSTANTS (常量定义)
 */
#define BLE_CONN_INDEX_INVALID      0xFF
#define SP_TASK_EVT_NOTI            0x0001

/*
 * TYPEDEFS (类型定义)
 */
enum
{
    GATT_SVC_IDX_SP,
    GATT_SVC_NUM    
};



/*
 * GLOBAL VARIABLES (全局变量)
 */
extern uint8_t m_conn_index;
extern volatile uint8_t rf_nb_report;

/*
 * LOCAL VARIABLES (本地变量)
 */
 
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
 
void app_gap_evt_cb(gap_event_t *p_event);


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
void simple_peripheral_init(void);

void sp_start_adv(void);

#endif
