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
#include <stdio.h>
#include <string.h>
#include "gap_api.h"
#include "gatt_api.h"
#include "gatt_sig_uuid.h"
#include "os_task.h"

#include "ble_simple_peripheral.h"
#include "hid_service.h"

#include "driver_uart.h"
#include "co_log.h"
#include "sys_utils.h"

#include "user_func.h"
#include "proj_main.h"

/*
 * MACROS (宏定义)
 */
#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *ble_hid_tag = "ble_hid";

#define CFG_CON                     20

/*
 * CONSTANTS (常量定义)
 */
const uint8_t hid_svc_uuid[] = UUID16_ARR(HID_SERV_UUID);

// HID Information data
const uint8_t hid_info_value[] =
{
    LO_UINT16(0x0111), HI_UINT16(0x0111),             // bcdHID (USB HID version)
    0x00,                                             // bCountryCode
    HID_FLAGS_REMOTE_WAKE | HID_FLAGS_NORMALLY_CONNECTABLE     // Flags
};

/******************************* HID Report Map characteristic defination */
static const uint8_t hid_report_map[] =
{
    0x05, 0x01,       // Usage Page (Generic Desktop)
    0x09, 0x06,       // Usage (Keyboard)
    0xA1, 0x01,       // Collection
    0x85, 0x01,       // Report ID (1)
    0x05, 0x07,       // Usage Page (Keyboard/Keypad)
    0x19, 0xE0,       // Usage Minimum (224)
    0x29, 0xE7,       // Usage Maximum (231)
    0x15, 0x00,       // Logical Minimum (0)
    0x25, 0x01,       // Logical Maximum (1)
    0x75, 0x01,       // Report Size (1)
    0x95, 0x08,       // Report Count (8)
    0x81, 0x02,       // Input (Data, Variable, Absolute)
    0x95, 0x01,       // Report Count (1)
    0x75, 0x08,       // Report Size (8)
    0x81, 0x01,       // Input (Constant, Array, Absolute)
    0x95, 0x05,       // Report Count (5)
    0x75, 0x01,       // Report Size (1)
    0x05, 0x08,       // Usage Page (LEDs)
    0x19, 0x01,       // Usage Minimum (1)
    0x29, 0x05,       // Usage Maximum (5)
    0x91, 0x02,       // Output (Data, Variable, Absolute)
    0x95, 0x01,       // Report Count (1)
    0x75, 0x03,       // Report Size (3)
    0x91, 0x01,       // Output (Constant, Array, Absolute)
    0x95, 0x06,       // Report Count (6)
    0x75, 0x08,       // Report Size (8)
    0x15, 0x00,       // Logical Minimum (0)
    0x25, 0x65,       // Logical Maximum (101)
    0x05, 0x07,       // Usage Page (Keyboard/Keypad)
    0x19, 0x00,       // Usage Minimum (0)
    0x29, 0x65,       // Usage Maximum (101)
    0x81, 0x00,       // Input (Data, Array, Absolute)
    0xC0,             // End Collection
    
    0x05, 0x01,       // Usage Page (Generic Desktop)
    0x09, 0x06,       // Usage (Keyboard)
    0xA1, 0x01,       // Collection
    0x85, 0x02,       // Report ID (2)
    0x05, 0x07,       // Usage Page (Keyboard/Keypad)
    0x19, 0x00,       // Usage Minimum (0)
    0x29, 0x7C,       // Usage Maximum (124)
    0x15, 0x00,       // Logical Minimum (0)
    0x25, 0x01,       // Logical Maximum (1)
    0x95, 0x78,       // Report Count (120)
    0x75, 0x01,       // Report Size (1)
    0x81, 0x00,       // Input (Data, Array, Absolute)
    0x25, 0x01,       // Logical Maximum (1)
    0x95, 0x05,       // Report Count (5)
    0x75, 0x01,       // Report Size (1)
    0x05, 0x08,       // Usage Page (LEDs)
    0x19, 0x01,       // Usage Minimum (1)
    0x29, 0x05,       // Usage Maximum (5)
    0x91, 0x02,       // Output (Data, Variable, Absolute)
    0x95, 0x01,       // Report Count (1)
    0x75, 0x03,       // Report Size (3)
    0x91, 0x03,       // Output (Constant, Variable, Absolute)
    0xC0,             // End Collection
    
    0x06, 0x00, 0xFF, // Usage Page (Vendor)
    0x09, 0x00,       // Usage (Vendor)
    0xA1, 0x01,       // Collection
    0x85, 0x03,       // Report ID (3)
    0x19, 0x00,       // Usage Minimum (0)
    0x2A, 0xFF, 0x00, // Usage Maximum (255)
    0x15, 0x00,       // Logical Minimum (0)
    0x26, 0xFF, 0x00, // Logical Maximum (255)
    0x75, 0x08,       // Report Size (8)
    0x95, 0x1F,       // Report Count (31)
    0x91, 0x00,       // Output (Data, Array, Absolute)
    0x19, 0x00,       // Usage Minimum (0)
    0x2A, 0xFF, 0x00, // Usage Maximum (255)
    0x81, 0x00,       // Input (Data, Array, Absolute)
    0xC0,             // End Collection
    
    //mouse report in
    0x05, 0x01,  // Usage Page (Generic Desktop)
    0x09, 0x02,  // Usage (Mouse)
    0xA1, 0x01,  // Collection (Application)
    0x85, 0x04,  // Report Id
    0x09, 0x01,  //   Usage (Pointer)
    0xA1, 0x00,  //   Collection (Physical)
    0x05, 0x09,  //	 Usage Page (Buttons)
    0x19, 0x01,  //	 Usage Minimum (01) - Button 1
    0x29, 0x05,  //	 Usage Maximum (03) - Button 3
    0x15, 0x00,  //	 Logical Minimum (0)
    0x25, 0x01,  //	 Logical Maximum (1)
    0x75, 0x01,  //	 Report Size (1)
    0x95, 0x05,  //	 Report Count (5)
    0x81, 0x02,  //	 Input (Data, Variable, Absolute) - Button states
    0x75, 0x03,  //	 Report Size (3)
    0x95, 0x01,  //	 Report Count (1)
    0x81, 0x01,  //	 Input (Constant) - Padding or Reserved bits

    0x05, 0x01, 	 //  Usage Page (Generic Desktop Control)
    0x09, 0x30,  // Usage (X)
    0x09, 0x31,  // Usage (Y)

    0x15, 0x81, //  LOGICAL_MINIMUM(0)
    0x25, 0x7f,
    0x75, 0x08, //  Report Size (8)
    0x95, 0x02, //  Report Count (2)
    0x81, 0x06, //  Input (Data, Variable, Relative)

    //0x05,0x01,			 //  Usage Page (Generic Desktop Control)
    0x09, 0x38, 		 //  Usage (Wheel)
    0x15, 0x81, 		 //  Logical Minimum (-4)
    0x25, 0x7F, 		 //  Logical Maximum (3)
    0x75, 0x08, 		 //  Report Size (3)
    0x95, 0x01, 		 //  Report Count (1)
    0x81, 0x06, 		 //  Input (Data, Variable, Relative)

    0xC0,		  //   End Collection
    0xC0,		  // End Collection
    
    0x05, 0x0C,       // Usage Page (Consumer)
    0x09, 0x01,       // Usage (Consumer Control)
    0xA1, 0x01,       // Collection
    0x85, 0x05,       // Report ID (5)
    0x19, 0x01,       // Usage Minimum (1)
    0x2A, 0x3C, 0x02, // Usage Maximum (572)
    0x15, 0x01,       // Logical Minimum (1)
    0x26, 0x3C, 0x02, // Logical Maximum (572)
    0x95, 0x01,       // Report Count (1)
    0x75, 0x10,       // Report Size (16)
    0x81, 0x00,       // Input (Data, Array, Absolute)
    0xC0,             // End Collection
    
    0x05, 0x01,       // Usage Page (Generic Desktop)
    0x09, 0x80,       // Usage (System Control)
    0xA1, 0x01,       // Collection
    0x85, 0x06,       // Report ID (6)
    0x19, 0x81,       // Usage Minimum (129)
    0x29, 0x83,       // Usage Maximum (131)
    0x25, 0x01,       // Logical Maximum (1)
    0x75, 0x01,       // Report Size (1)
    0x95, 0x03,       // Report Count (3)
    0x81, 0x02,       // Input (Data, Variable, Absolute)
    0x95, 0x05,       // Report Count (5)
    0x81, 0x01,       // Input (Constant, Array, Absolute)
    0xC0,             // End Collection
};
/******************************* External Report Reference defination */
// External Report Reference Descriptor UUID
const uint8_t ext_report_ref_uuid[] = UUID16_ARR(0x00);

uint8_t hid_svc_id = 0;

// HID report information table
static hid_report_ref_t  hid_rpt_info[HID_NUM_REPORTS];
static bool hid_link_ntf_enable[CFG_CON] = {0};
//static bool hid_link_enable[CFG_CON] = {0};

/*
 * TYPEDEFS (类型定义)
 */

/*
 * EXTERNAL VARIABLES (外部变量)
 */

/*
 * GLOBAL VARIABLES (全局变量)
 */

/*
 * LOCAL VARIABLES (本地变量)
 */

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
const gatt_attribute_t hid_profile_att_table[] =
{
    [HID_SERVICE_IDX]               =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_PRIMARY_SERVICE_UUID) },
                                            GATT_PROP_READ, 
                                            UUID_SIZE_2, 
                                            (uint8_t *)hid_svc_uuid,
                                        },

#if ((HID_DEV & HID_DEV_MAP_EXT_REF) == HID_DEV_MAP_EXT_REF)
    //[HID_INCLUDED_SERVICE_IDX]      =   { 
    //                                        { UUID_SIZE_2, UUID16_ARR(GATT_INCLUDE_UUID) },
    //                                        GATT_PROP_READ,
    //                                        0,
    //                                        NULL,
    //                                    },
#endif //((HID_DEV & HID_DEV_MAP_EXT_REF) == HID_DEV_MAP_EXT_REF)

    [HID_INFO_DECL_IDX]             =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                            GATT_PROP_READ,
                                            0, 
                                            NULL,
                                        },
    
    [HID_INFO_IDX]                  =   { 
                                            { UUID_SIZE_2, UUID16_ARR(HID_INFORMATION_UUID) },
                                            GATT_PROP_READ | GATT_PROP_AUTHEN,     //GATT_PROP_AUTHEN
                                            sizeof(hid_info_value), 
                                            NULL,
                                        },


    // HID Control Point characteristic declaration
    [HID_CONTROL_POINT_DECL_IDX]    =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                            GATT_PROP_READ, 
                                            0,
                                            NULL,
                                        },
                                        
    // HID Control Point characteristic value
    [HID_CONTROL_POINT_IDX]         =   { 
                                            { UUID_SIZE_2, UUID16_ARR(HID_CTRL_PT_UUID) },
                                            GATT_PROP_WRITE | GATT_PROP_AUTHEN, 
                                            sizeof(uint8_t), 
                                            NULL,
                                        },

    // HID Report Map characteristic declaration
    [HID_REPORT_MAP_DECL_IDX]       =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                            GATT_PROP_READ, 
                                            0, 
                                            NULL,
                                        },

    // HID Report Map characteristic
    [HID_REPORT_MAP_IDX]            =   { 
                                            { UUID_SIZE_2, UUID16_ARR(REPORT_MAP_UUID) },
                                            GATT_PROP_READ,  
                                            512, 
                                            NULL,
                                        },

#if ((HID_DEV & HID_DEV_MAP_EXT_REF) == HID_DEV_MAP_EXT_REF)
    // Report Map Characteristic - External Report Reference Descriptor
    [HID_REPORT_MAP_EXT_REP_REF]    =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_EXT_REPORT_REF_UUID) },
                                            GATT_PROP_WRITE, 
                                            sizeof(ext_report_ref_uuid), 
                                            (uint8_t *)ext_report_ref_uuid,
                                        },
#endif //((HID_DEV & HID_DEV_MAP_EXT_REF) == HID_DEV_MAP_EXT_REF)

#if ((HID_DEV & HID_DEV_PROTO_MODE) == HID_DEV_PROTO_MODE)
    // HID Protocol Mode characteristic declaration
    [HID_PROTOCOL_MODE_DECL_IDX]    =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                            GATT_PROP_READ, 
                                            0,
                                            NULL,
                                        },
                                        
    // HID Protocol Mode characteristic
    [HID_PROTOCOL_MODE_IDX]         =   { 
                                            { UUID_SIZE_2, UUID16_ARR(PROTOCOL_MODE_UUID) },
                                            GATT_PROP_READ | GATT_PROP_WRITE, 
                                            sizeof(uint8_t),
                                            NULL,
                                        },
#endif //((HID_DEV & HID_DEV_PROTO_MODE) == HID_DEV_PROTO_MODE)

#if ((HID_DEV & HID_DEV_KEYBOARD) == HID_DEV_KEYBOARD)
    // HID Boot Keyboard Input Report declaration
    [HID_BOOT_KEY_IN_DECL_IDX]      =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                            GATT_PROP_READ,
                                            0,
                                            NULL,
                                        },
    // HID Boot Keyboard Input Report
    [HID_BOOT_KEY_IN_IDX]           =   { 
                                            { UUID_SIZE_2, UUID16_ARR(BOOT_KEY_INPUT_UUID) },
                                            GATT_PROP_READ | GATT_PROP_NOTI,
                                            8,
                                            NULL,
                                        },
    // HID Report characteristic, key input client characteristic configuration
    [HID_BOOT_KEY_IN_CCCD_IDX]      =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },
                                            GATT_PROP_READ | GATT_PROP_WRITE,
                                            0,
                                            NULL,
                                        },

    // HID Boot Keyboard Output Report declaration
    [HID_BOOT_KEY_OUT_DECL_IDX]     =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                            GATT_PROP_READ,
                                            0,
                                            NULL,
                                        },
                                        
    // HID Boot Keyboard Output Report
    [HID_BOOT_KEY_OUT_IDX]          =   { 
                                            { UUID_SIZE_2, UUID16_ARR(BOOT_KEY_OUTPUT_UUID) },
                                            GATT_PROP_READ | GATT_PROP_WRITE,
                                            8,
                                            NULL,
                                        },
#endif //((HID_DEV & HID_DEV_KEYBOARD) == HID_DEV_KEYBOARD)

#if ((HID_DEV & HID_DEV_MOUSE) == HID_DEV_MOUSE)
    // HID Boot Mouse Input Report declaration
    [HID_BOOT_MOUSE_IN_DECL_IDX]    =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                            GATT_PROP_READ,
                                            0,
                                            NULL,
                                        },
                                        
    // HID Boot Mouse Input Report
    [HID_BOOT_MOUSE_IN_IDX]         =   { 
                                            { UUID_SIZE_2, UUID16_ARR(BOOT_MOUSE_INPUT_UUID) },
                                            GATT_PROP_READ | GATT_PROP_WRITE | GATT_PROP_NOTI,
                                            8,
                                            NULL,
                                        },
                                        
    // HID Report characteristic, key input client characteristic configuration
    [HID_BOOT_MOUSE_IN_CCCD_IDX]    =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },
                                            GATT_PROP_READ | GATT_PROP_WRITE,
                                            0,
                                            NULL,
                                        },
#endif // ((HID_DEV & HID_DEV_MOUSE) == HID_DEV_MOUSE)

    // HID Feature Report No 0
    [HID_FEATURE_DECL_IDX]          =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                            GATT_PROP_READ, 
                                            0,
                                            NULL,
                                        },
                                        
    [HID_FEATURE_IDX]               =   { 
                                            { UUID_SIZE_2, UUID16_ARR(REPORT_UUID) },
                                            GATT_PROP_READ | GATT_PROP_NOTI,
                                            60,
                                            NULL,
                                        },
                                        
    [HID_REPORT_REF_FEATURE_IDX]    =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_REPORT_REF_UUID) },
                                            GATT_PROP_READ,
                                            sizeof(hid_report_ref_t), 
                                            NULL,
                                        },
                                        
    [HID_FEATURE_CCCD_IDX]          =   { 
                                            { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },
                                            GATT_PROP_READ | GATT_PROP_WRITE, 
                                            0, 
                                            NULL,
                                        },

    // HID Feature Report No 1
    [HID_FEATURE_DECL_IDX + 4 * 1]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                                    GATT_PROP_READ, 
                                                    0,
                                                    NULL,
                                                },
                                        
    [HID_FEATURE_IDX + 4 * 1]               =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(REPORT_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_WRITE,
                                                    60,
                                                    NULL,
                                                },
                                        
    [HID_REPORT_REF_FEATURE_IDX + 4 * 1]    =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_REPORT_REF_UUID) },
                                                    GATT_PROP_READ,
                                                    sizeof(hid_report_ref_t), 
                                                    NULL,
                                                },
                                                
    [HID_FEATURE_CCCD_IDX + 4 * 1]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_WRITE, 
                                                    0, 
                                                    NULL,
                                                },

    // HID Feature Report No 2
    [HID_FEATURE_DECL_IDX + 4 * 2]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                                    GATT_PROP_READ, 
                                                    0,
                                                    NULL,
                                                },
                                        
    [HID_FEATURE_IDX + 4 * 2]               =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(REPORT_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_NOTI,
                                                    60,
                                                    NULL,
                                                },
                                        
    [HID_REPORT_REF_FEATURE_IDX + 4 * 2]    =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_REPORT_REF_UUID) },
                                                    GATT_PROP_READ,
                                                    sizeof(hid_report_ref_t), 
                                                    NULL,
                                                },
                                                
    [HID_FEATURE_CCCD_IDX + 4 * 2]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_WRITE, 
                                                    0, 
                                                    NULL,
                                                },

    // HID Feature Report No 3
    [HID_FEATURE_DECL_IDX + 4 * 3]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                                    GATT_PROP_READ, 
                                                    0,
                                                    NULL,
                                                },
                                        
    [HID_FEATURE_IDX + 4 * 3]               =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(REPORT_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_WRITE,
                                                    60,
                                                    NULL,
                                                },
                                        
    [HID_REPORT_REF_FEATURE_IDX + 4 * 3]    =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_REPORT_REF_UUID) },
                                                    GATT_PROP_READ,
                                                    sizeof(hid_report_ref_t), 
                                                    NULL,
                                                },
                                                
    [HID_FEATURE_CCCD_IDX + 4 * 3]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_WRITE, 
                                                    0, 
                                                    NULL,
                                                },

    // HID Feature Report No 4
    [HID_FEATURE_DECL_IDX + 4 * 4]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                                    GATT_PROP_READ, 
                                                    0,
                                                    NULL,
                                                },
                                        
    [HID_FEATURE_IDX + 4 * 4]               =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(REPORT_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_NOTI,
                                                    60,
                                                    NULL,
                                                },
                                        
    [HID_REPORT_REF_FEATURE_IDX + 4 * 4]    =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_REPORT_REF_UUID) },
                                                    GATT_PROP_READ,
                                                    sizeof(hid_report_ref_t), 
                                                    NULL,
                                                },
                                                
    [HID_FEATURE_CCCD_IDX + 4 * 4]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_WRITE, 
                                                    0, 
                                                    NULL,
                                                },

    // HID Feature Report No 5
    [HID_FEATURE_DECL_IDX + 4 * 5]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                                    GATT_PROP_READ, 
                                                    0,
                                                    NULL,
                                                },
                                        
    [HID_FEATURE_IDX + 4 * 5]               =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(REPORT_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_WRITE,
                                                    60,
                                                    NULL,
                                                },
                                        
    [HID_REPORT_REF_FEATURE_IDX + 4 * 5]    =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_REPORT_REF_UUID) },
                                                    GATT_PROP_READ,
                                                    sizeof(hid_report_ref_t), 
                                                    NULL,
                                                },
                                                
    [HID_FEATURE_CCCD_IDX + 4 * 5]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_WRITE, 
                                                    0, 
                                                    NULL,
                                                },

    // HID Feature Report No 6
    [HID_FEATURE_DECL_IDX + 4 * 6]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                                    GATT_PROP_READ, 
                                                    0,
                                                    NULL,
                                                },
                                                
    [HID_FEATURE_IDX + 4 * 6]               =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(REPORT_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_NOTI,
                                                    60,
                                                    NULL,
                                                },
                                                
    [HID_REPORT_REF_FEATURE_IDX + 4 * 6]    =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_REPORT_REF_UUID) },
                                                    GATT_PROP_READ,
                                                    sizeof(hid_report_ref_t), 
                                                    NULL,
                                                },
                                                
    [HID_FEATURE_CCCD_IDX + 4 * 6]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_WRITE, 
                                                    0, 
                                                    NULL,
                                                },

    // HID Feature Report No 7
    [HID_FEATURE_DECL_IDX + 4 * 7]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                                    GATT_PROP_READ, 
                                                    0,
                                                    NULL,
                                                },
                                                
    [HID_FEATURE_IDX + 4 * 7]               =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(REPORT_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_NOTI,
                                                    60,
                                                    NULL,
                                                },
                                                
    [HID_REPORT_REF_FEATURE_IDX + 4 * 7]    =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_REPORT_REF_UUID) },
                                                    GATT_PROP_READ,
                                                    sizeof(hid_report_ref_t), 
                                                    NULL,
                                                },
                                                
    [HID_FEATURE_CCCD_IDX + 4 * 7]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_WRITE, 
                                                    0, 
                                                    NULL,
                                                },
    
    // HID Feature Report No 8
    [HID_FEATURE_DECL_IDX + 4 * 8]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CHARACTER_UUID) },
                                                    GATT_PROP_READ, 
                                                    0,
                                                    NULL,
                                                },
                                                
    [HID_FEATURE_IDX + 4 * 8]               =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(REPORT_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_NOTI,
                                                    60,
                                                    NULL,
                                                },
                                                
    [HID_REPORT_REF_FEATURE_IDX + 4 * 8]    =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_REPORT_REF_UUID) },
                                                    GATT_PROP_READ,
                                                    sizeof(hid_report_ref_t), 
                                                    NULL,
                                                },
                                                
    [HID_FEATURE_CCCD_IDX + 4 * 8]          =   { 
                                                    { UUID_SIZE_2, UUID16_ARR(GATT_CLIENT_CHAR_CFG_UUID) },
                                                    GATT_PROP_READ | GATT_PROP_WRITE, 
                                                    0, 
                                                    NULL,
                                                },
};

/*********************************************************************
 * @fn      hid_gatt_msg_handler
 *
 * @brief   HID gatt message handler.
 *
 *
 * @param   p_msg  - messages from GATT layer.
 *
 * @return  none.
 */
/* 键盘报文挂起补发: 额度耗尽时不丢弃而是暂存最新一帧(键盘报文为绝对状态表, 后帧覆盖
   前帧语义正确), 额度回充(GATTC_MSG_CMP_EVT)时立即补出。否则丢"抬起"帧后要等下一帧
   键盘报文才能治愈, 期间OS自动重复会多打出字符 */
static uint8_t kb_pending_buff[8] = {0};
static volatile bool kb_pending_flag = false;

static uint16_t hid_gatt_msg_handler(gatt_msg_t *p_msg)
{
	switch (p_msg->msg_evt)
	{
		case GATTC_MSG_READ_REQ:
			//if(hid_link_enable[p_msg->conn_idx] == false)
			   // return 0xffff;  //save this msg

			if (p_msg->att_idx == HID_REPORT_MAP_IDX)
			{
				LOG_INFO(ble_hid_tag, "report_map request:%d\r\n", sizeof(hid_report_map));
				memcpy(p_msg->param.msg.p_msg_data, hid_report_map, sizeof(hid_report_map));
				return sizeof(hid_report_map);
			}
			else if (p_msg->att_idx == HID_INFO_IDX)
			{
				LOG_INFO(ble_hid_tag, "hid info request\r\n");
				memcpy(p_msg->param.msg.p_msg_data, hid_info_value, sizeof(hid_info_value));
				return sizeof(hid_info_value);
			}
			else
			{
				for (uint8_t idx = 0; idx < HID_NUM_REPORTS; idx++)
				{
					if (p_msg->att_idx == HID_REPORT_REF_FEATURE_IDX + 4 * idx)
					{
						LOG_INFO(ble_hid_tag, "report_ref[%d] request\r\n", idx);
						memcpy(p_msg->param.msg.p_msg_data, (uint8_t *)&hid_rpt_info[idx], sizeof(hid_report_ref_t));
						return sizeof(hid_report_ref_t);
					}
				}
			}
			break;

		case GATTC_MSG_WRITE_REQ:
			//if(hid_link_enable[p_msg->conn_idx] == false)
				//return 0xffff;  //save this msg

			if (p_msg->att_idx == HID_BOOT_KEY_IN_CCCD_IDX)
			{
				LOG_INFO(ble_hid_tag, "boot_key_ntf_enable:");
				show_reg(p_msg->param.msg.p_msg_data, p_msg->param.msg.msg_len, 1);
			}
			else if (p_msg->att_idx == HID_FEATURE_IDX + 4 * 1)
			{
				uint8_t *data = p_msg->param.msg.p_msg_data;
                
                device_param.keyboard_led &= ~0x7f;
                device_param.keyboard_led |= data[0];
                LOG_INFO(ble_hid_tag, "write report id 1: 0x%02x\r\n", data[0]);
                /* 某些IOS笔记本会下发大小写，但是NUMLOCK无法锁定，因此NUMLOCK为0的时候需要判断是否可以设置为1 */
                if ((device_param.keyboard_led & KEYBOARD_LED_NUMLOCK) == 0x00)
                {
                    if (device_param.central_system == UNKNOWN_SYSTEM)
                    {
                        if ((device_param.keyboard_led & 0x80) == 0x00) // 多发一次NUMLOCK判断是否为IOS
                        {
                            user_keyvalue_send(0x00, 0x53);
                            device_param.keyboard_led |= 0x80;
                        }
                        else // IOS SYSTEM
                        {
                            device_param.central_system = IOS_SYSTEM;
                            device_param.keyboard_led &= ~0x80;
                            LOG_INFO(ble_hid_tag, "Central system IOS_SYSTEM\r\n");
                        }
                    }
                }
                else // WINDOWS SYSTEM
                {
                    if (device_param.central_system == UNKNOWN_SYSTEM)
                    {
                        device_param.central_system = WINDOWS_SYSTEM;
                        device_param.keyboard_led &= ~0x80;
                        LOG_INFO(ble_hid_tag, "Central system WINDOWS_SYSTEM\r\n");
                    }
                }
				hid_link_ntf_enable[p_msg->conn_idx] = true;
			}
			else
			{
				for (uint8_t idx = 0; idx < HID_NUM_REPORTS; idx++)
				{
					if (p_msg->att_idx == HID_FEATURE_CCCD_IDX + 4 * idx)
					{
						LOG_INFO(ble_hid_tag, "ntf_enable[%d]:", idx);
						show_reg(p_msg->param.msg.p_msg_data, p_msg->param.msg.msg_len, 1);
					}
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
                    /* 挂起的键盘报文立即补发: 额度一回充就补出, 抬起帧最多迟到一个连接间隔 */
                    if (kb_pending_flag && (rf_nb_report > 0))
                    {
                        kb_pending_flag = false;
                        hid_keyboard_byte_report(kb_pending_buff);
                    }
                    //uart_putc_noint_no_wait(UART0,'+');
                }
			}
			break;
		case GATTC_MSG_LINK_CREATE:
			//LOG_INFO(ble_hid_tag, "link[%d] create\r\n",p_msg->conn_idx);
			hid_link_ntf_enable[p_msg->conn_idx] = true;
			break;
		case GATTC_MSG_LINK_LOST:
			//LOG_INFO(ble_hid_tag, "link[%d] lost\r\n",p_msg->conn_idx);
			hid_link_ntf_enable[p_msg->conn_idx] = false;
			//hid_link_enable[p_msg->conn_idx] = false;
			break;
		default:
			break;
	}
	return 0;
}
void hid_service_enable(uint8_t conidx)
{
	//hid_link_enable[conidx] = true;
	//os_task_process_saved_msg(gatt_get_task_no_from_prf_id(hid_svc_id));
}

/*********************************************************************
 * @fn      hid_gatt_report_notify
 *
 * @brief   Send HID notification, keys, mouse values, etc.
 *
 *
 * @param   rpt_info_id - report idx of the hid_rpt_info array.
 *          len         - length of the HID information data.
 *          p_data      - data of the HID information to be sent.
 *
 * @return  none.
 */
static void hid_gatt_report_notify(uint8_t conidx, uint8_t rpt_info_id, uint8_t *p_data, uint16_t len)
{
	if (rpt_info_id < HID_NUM_REPORTS && hid_link_ntf_enable[conidx])
	{
        if (rf_nb_report > 0)
        {
            gatt_ntf_t ntf;
            
            ntf.conidx = conidx;
            ntf.svc_id = hid_svc_id;
            ntf.att_idx = HID_FEATURE_IDX + 4 * (rpt_info_id);
            ntf.data_len = len;
            ntf.p_data = p_data;
            gatt_notification(ntf);
            
            rf_nb_report--;
            //uart_putc_noint_no_wait(UART0,'T');
        }
        else
        {
            //uart_putc_noint_no_wait(UART0,'t');
        }
	}
}

void hid_keyboard_byte_report(uint8_t * keys_buff)
{
	if (rf_nb_report > 0)
	{
		hid_gatt_report_notify(m_conn_index, 0, keys_buff, 8);
	}
	else
	{
		memcpy(&kb_pending_buff[0], keys_buff, 8);
		kb_pending_flag = true;
	}
}

void hid_mouse_report(uint8_t * mouse_buff)
{
	hid_gatt_report_notify(m_conn_index, 6, mouse_buff, 8);
    //uart_putc_noint_no_wait(UART0,'T');
}

void hid_mouse_old_report(uint8_t * mouse_buff)
{
	if(m_conn_index != BLE_CONN_INDEX_INVALID)
		hid_gatt_report_notify(m_conn_index, 6, mouse_buff, 4);
    //uart_putc_noint_no_wait(UART0,'T');
}

void hid_consumer_report(uint16_t keycode)
{
	uint8_t keys_code[2];
        
	keys_code[1] = (keycode >> 8) &  0xff;
	keys_code[0] = (keycode >> 0) &  0xff;
	hid_gatt_report_notify(m_conn_index, 7, keys_code, 2);
}

void hid_sysctrl_report(uint8_t keycode)
{
	hid_gatt_report_notify(m_conn_index, 8, &keycode, 1);
}

/*********************************************************************
 * @fn      hid_gatt_add_service
 *
 * @brief   Simple Profile add GATT service function.
 *          添加GATT service到ATT的数据库里面。
 *
 * @param   None.
 *
 *
 * @return  None.
 */
void hid_gatt_add_service(void)
{
	gatt_service_t hid_profie_svc;

	hid_profie_svc.p_att_tb = hid_profile_att_table;
	hid_profie_svc.att_nb = HID_ATT_NB;
	hid_profie_svc.gatt_msg_handler = hid_gatt_msg_handler;

	hid_rpt_info[0].report_id = 1;      //refer to report map, this is Keyboard input.
	hid_rpt_info[0].report_type = HID_REPORT_TYPE_INPUT;     //att_table, perm must be GATT_PROP_READ | GATT_PROP_NOTI

	hid_rpt_info[1].report_id = 1;      //refer to report map, this is Keyboard output.
	hid_rpt_info[1].report_type = HID_REPORT_TYPE_OUTPUT;   //att_table, perm must be GATT_PROP_READ | GATT_PROP_WRITE
    
    hid_rpt_info[2].report_id = 2;      //refer to report map, this is Keyboard input.
	hid_rpt_info[2].report_type = HID_REPORT_TYPE_INPUT;     //att_table, perm must be GATT_PROP_READ | GATT_PROP_NOTI

	hid_rpt_info[3].report_id = 2;      //refer to report map, this is Keyboard output.
	hid_rpt_info[3].report_type = HID_REPORT_TYPE_OUTPUT;   //att_table, perm must be GATT_PROP_READ | GATT_PROP_WRITE
    
    hid_rpt_info[4].report_id = 3;      //refer to report map, this is Vendor input.
	hid_rpt_info[4].report_type = HID_REPORT_TYPE_INPUT;     //att_table, perm must be GATT_PROP_READ | GATT_PROP_NOTI

	hid_rpt_info[5].report_id = 3;      //refer to report map, this is Vendor output.
	hid_rpt_info[5].report_type = HID_REPORT_TYPE_OUTPUT;   //att_table, perm must be GATT_PROP_READ | GATT_PROP_WRITE
    
    hid_rpt_info[6].report_id = 4;     //refer to report map, this is Mouse
	hid_rpt_info[6].report_type = HID_REPORT_TYPE_INPUT;
    
	hid_rpt_info[7].report_id = 5;      //refer to report map, this is Cosumer Controller
	hid_rpt_info[7].report_type = HID_REPORT_TYPE_INPUT;

	hid_rpt_info[8].report_id = 6;      //refer to report map, this is System Controller
	hid_rpt_info[8].report_type = HID_REPORT_TYPE_INPUT;

	hid_svc_id = gatt_add_service(&hid_profie_svc);
}
