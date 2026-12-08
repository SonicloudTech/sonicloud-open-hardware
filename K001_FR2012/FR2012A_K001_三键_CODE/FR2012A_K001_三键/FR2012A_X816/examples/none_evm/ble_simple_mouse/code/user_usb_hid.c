/*
  ******************************************************************************
  * @file    usb_hid.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2021
  * @brief   This file provides the high layer firmware functions to manage the 
  *          USB HID Device.(Human Interface Device)
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 FreqChip.
  * All rights reserved.
  * 
  ******************************************************************************
  * How to use, for example:
  * 
  *    int main(void)
  *    {
  *        NVIC_ClearPendingIRQ(USBMCU_IRQn);
  *        NVIC_SetPriority(USBMCU_IRQn, 0);
  *        NVIC_EnableIRQ(USBMCU_IRQn);
  *
  *        usb_device_init();
  *        usb_hid_init();
  *        
  *        // Wait for other initialization of the MCU
  * 
  *        usb_DP_Pullup_Enable();
  *
  *        while(1)
  *        {
  *            usb_hid_send_report();
  *        }
  *    }
  ******************************************************************************
*/
#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *usb_hid_tag = "usb_hid";

#define INTERFACE_NUM                   (3) // number of interface

/* Endpoint 1 */
#define ENDPOINT1_REPORT_ID_NUM         (4) // number of report id
#define ENDPOINT1_CONFIG_BLOCKNUM       (5)
#define ENDPOINT1_CONFIG_BLOCKSIZE      (16)

static const uint8_t endpoint1_report_id_map[ENDPOINT1_REPORT_ID_NUM]  = {1, 2, 3, 4}; // report id
static const uint8_t endpoint1_report_len_map[ENDPOINT1_REPORT_ID_NUM] = {8, 8, 2, 1}; // report len

static sApp_BlockRingBuf endpoint1_data_BlockRingBuf;
static uint8_t endpoint1_data_BlockBuf[ENDPOINT1_CONFIG_BLOCKNUM][ENDPOINT1_CONFIG_BLOCKSIZE];

/* Endpoint 2 */
#define ENDPOINT2_REPORT_ID_NUM         (1) // number of report id
#define ENDPOINT2_CONFIG_BLOCKNUM       (15)
#define ENDPOINT2_CONFIG_BLOCKSIZE      (32)

static const uint8_t endpoint2_report_id_map[ENDPOINT2_REPORT_ID_NUM]  = {0};  // report id
static const uint8_t endpoint2_report_len_map[ENDPOINT2_REPORT_ID_NUM] = {15}; // report len

static sApp_BlockRingBuf endpoint2_data_BlockRingBuf;
static uint8_t endpoint2_data_BlockBuf[ENDPOINT2_CONFIG_BLOCKNUM][ENDPOINT2_CONFIG_BLOCKSIZE];

/* Endpoint 3 */
#define ENDPOINT3_REPORT_ID_NUM         (1) // number of report id
#define ENDPOINT3_CONFIG_BLOCKNUM       (15)
#define ENDPOINT3_CONFIG_BLOCKSIZE      (48)

static const uint8_t endpoint3_report_id_map[ENDPOINT3_REPORT_ID_NUM]  = {10}; // report id
static const uint8_t endpoint3_report_len_map[ENDPOINT3_REPORT_ID_NUM] = {62}; // report len

static sApp_BlockRingBuf endpoint3_data_BlockRingBuf;
static uint8_t endpoint3_data_BlockBuf[ENDPOINT3_CONFIG_BLOCKNUM][ENDPOINT3_CONFIG_BLOCKSIZE];

static uint8_t hid_protocol[INTERFACE_NUM];    // 0: Boot Protocol 1: Report Protocol
static uint8_t hid_report[INTERFACE_NUM][64] = // byte[0]=report_idx byte[1]=data_len byte[2:]=data
{
    {1, 8, 0, 0, 0, 0, 0, 0, 0, 0},
};
static uint8_t hid_idle[INTERFACE_NUM] = {0};

static os_timer_t os_timer_set_idle;
static void os_timer_set_idle_cb(void *arg);

/* USB Standard Device Descriptor */
static uint8_t USB_HID_DeviceDesc[] =
{
    0x12,    /* bLength */
    0x01,    /* bDescriptorType */
    0x00,    /* bcdUSB */
    0x02,
    0x00,    /* bDeviceClass */
    0x00,    /* bDeviceSubClass */
    0x00,    /* bDeviceProtocol */
    0x40,    /* bMaxPacketSize */
    0xA1,    /* idVendor 0xCAA1 */
    0xCA,    /* idVendor */
    0xCA,    /* idProduct 0xABCA */
    0xAB,    /* idProduct */
    0x00,    /* bcdDevice 0x0100 */
    0x01,
    0x01,    /* Index of manufacturer string */
    0x02,    /* Index of product string */
    0x00,    /* Index of serial number string */
    0x01,    /* bNumConfigurations */
};

static uint8_t USB_HID_KeyboardMouse_ReportDesc[] = 
{
	0xb2,//0xBE,               /* Length */
    
    0x05, 0x01,         // Usage Page (Generic Desktop)
    0x09, 0x06,         // Usage (Keyboard)
    0xA1, 0x01,         // Collection
    0x85, 0x01,         // Report ID (1)
    0x05, 0x07,         // Usage Page (Keyboard/Keypad)
    0x19, 0xE0,         // Usage Minimum (224)
    0x29, 0xE7,         // Usage Maximum (231)
    0x15, 0x00,         // Logical Minimum (0)
    0x25, 0x01,         // Logical Maximum (1)
    0x75, 0x01,         // Report Size (1)
    0x95, 0x08,         // Report Count (8)
    0x81, 0x02,         // Input (Data, Variable, Absolute)
    0x95, 0x01,         // Report Count (1)
    0x75, 0x08,         // Report Size (8)
    0x81, 0x01,         // Input (Constant, Array, Absolute)
    0x95, 0x05,         // Report Count (5)
    0x75, 0x01,         // Report Size (1)
    0x05, 0x08,         // Usage Page (LEDs)
    0x19, 0x01,         // Usage Minimum (1)
    0x29, 0x05,         // Usage Maximum (5)
    0x91, 0x02,         // Output (Data, Variable, Absolute)
    0x95, 0x01,         // Report Count (1)
    0x75, 0x03,         // Report Size (3)
    0x91, 0x01,         // Output (Constant, Array, Absolute)
    0x95, 0x06,         // Report Count (6)
    0x75, 0x08,         // Report Size (8)
    0x15, 0x00,         // Logical Minimum (0)
    0x26, 0xFF,0x00,    // Logical Maximum (255)
    0x05, 0x07,         // Usage Page (Keyboard/Keypad)
    0x19, 0x00,         // Usage Minimum (0)
    0x2A, 0xFF,0x00,    // Usage Maximum (255)
    0x81, 0x00,         // Input (Data, Array, Absolute)
    0xC0,               // End Collection
    
    0x05, 0x01,         // Usage Page (Generic Desktop)
    0x09, 0x02,         // Usage (Mouse)
    0xA1, 0x01,         // Collection
    0x85, 0x02,         // Report ID (2)
    0x09, 0x01,         // Usage (Pointer)
    0xA1, 0x00,         // Collection
    0x05, 0x09,         // Usage Page (Button)
    0x19, 0x01,         // Usage Minimum (1)
    0x29, 0x05,         // Usage Maximum (5)//3
    0x15, 0x00,         // Logical Minimum (0)
    0x25, 0x01,         // Logical Maximum (1)
    0x95, 0x05,         // Report Count (3)
    0x75, 0x01,         // Report Size (1)
    0x81, 0x02,         // Input (Data, Variable, Absolute)
    0x95, 0x01,         // Report Count (1)
    0x75, 0x03,         // Report Size (3)
    0x81, 0x01,         // Input (Constant, Array, Absolute)
    0x05, 0x01,         // Usage Page (Generic Desktop)
    0x09, 0x30,         // Usage (X)
    0x09, 0x31,         // Usage (Y)
	
//    0x16, 0x01, 0x80,   // Logical Minimum (-32767)
//    0x26, 0xFF, 0x7F,   // Logical Maximum (32767)
//    0x75, 0x10,         // Report Size (16)
//    0x95, 0x02,         // Report Count (2)
//    0x81, 0x06,         // Input (Data, Variable, Relative)
	
    0x09, 0x38,         // Usage (Wheel)
    0x15, 0x81,         // Logical Minimum (-127)
    0x25, 0x7F,         // Logical Maximum (127)
    0x75, 0x08,         // Report Size (8)
    0x95, 0x03,         // Report Count (3)
    0x81, 0x06,         // Input (Data, Variable, Relative)
    0xC0,               // End Collection
    0xC0,               // End Collection
    
    0x05, 0x0C,         // Usage Page (Consumer)
    0x09, 0x01,         // Usage (Consumer Control)
    0xA1, 0x01,         // Collection
    0x85, 0x03,         // Report ID (3)
    0x19, 0x00,         // Usage Minimum (0)
    0x2A, 0x9C, 0x02,   // Usage Maximum (668)
    0x15, 0x00,         // Logical Minimum (0)
    0x26, 0x9C, 0x02,   // Logical Maximum (668)
    0x95, 0x01,         // Report Count (1)
    0x75, 0x10,         // Report Size (16)
    0x81, 0x00,         // Input (Data, Array, Absolute)
    0xC0,               // End Collection
    
    0x05, 0x01,         // Usage Page (Generic Desktop)
    0x09, 0x80,         // Usage (System Control)
    0xA1, 0x01,         // Collection
    0x85, 0x05,         // Report ID (5)
    0x05, 0x01,         // Usage Page (Generic Desktop)
    0x15, 0x00,         // Logical Minimum (0)
    0x25, 0x01,         // Logical Maximum (1)
    0x75, 0x01,         // Report Size (1)
    0x95, 0x02,         // Report Count (2)
    0x09, 0x81,         // Usage (129)
    0x09, 0x82,         // Usage (130)
    0x81, 0x02,         // Input (Data, Variable, Absolute)
    0x75, 0x01,         // Report Size (1)
    0x95, 0x06,         // Report Count (6)
    0x81, 0x03,         // Input (Constant, Variable, Absolute)
    0xC0                // End Collection
};

//static uint8_t USB_HID_Keyboard_ReportDesc[] =
//{
//    0x2B,             // Length
//    
//    0x05, 0x01,       // Usage Page (Generic Desktop)
//    0x09, 0x06,       // Usage (Keyboard)
//    0xA1, 0x01,       // Collection
//    0x05, 0x07,       // Usage Page (Keyboard/Keypad)
//    0x19, 0x00,       // Usage Minimum (0)
//    0x29, 0x7C,       // Usage Maximum (124)
//    0x15, 0x00,       // Logical Minimum (0)
//    0x25, 0x01,       // Logical Maximum (1)
//    0x95, 0x78,       // Report Count (120)
//    0x75, 0x01,       // Report Size (1)
//    0x81, 0x00,       // Input (Data, Array, Absolute)
//    0x25, 0x01,       // Logical Maximum (1)
//    0x95, 0x05,       // Report Count (5)
//    0x75, 0x01,       // Report Size (1)
//    0x05, 0x08,       // Usage Page (LEDs)
//    0x19, 0x01,       // Usage Minimum (1)
//    0x29, 0x05,       // Usage Maximum (5)
//    0x91, 0x02,       // Output (Data, Variable, Absolute)
//    0x95, 0x01,       // Report Count (1)
//    0x75, 0x03,       // Report Size (3)
//    0x91, 0x03,       // Output (Constant, Variable, Absolute)
//    0xC0,             // End Collection
//};

static uint8_t USB_HID_Vendor_ReportDesc[] =
{
    0x1C,               // Length

    0x06, 0x03, 0xFF,   // Usage Page (-253)
    0x09, 0x00,         // Usage (0)
    0xA1, 0x80,         // Collection
    0x85, 0x0A,         // Report ID (10)
    0x15, 0x00,         // Logical Minimum (0)
    0x26, 0xFF, 0x00,   // Logical Maximum (255)
    0x95, 0x3D,         // Report Count (61)
    0x75, 0x08,         // Report Size (8)
    0x09, 0x00,         // Usage (0)
    0x81, 0x02,         // Input (Data, Variable, Absolute)
    0x09, 0x00,         // Usage (0)
    0x91, 0x02,         // Output (Data, Variable, Absolute)
    0xC0                // End Collection
};

/* HID device report Descriptor */
static uint8_t USB_HID_Dfu_ReportDesc[] = 
{
    0x1C,             // Length
    
    0x05, 0x01,       // Usage Page (Generic Desktop)
    0x09, 0x00,       // Usage (Undefined)
    0xA1, 0x01,       // Collection
    0x15, 0x00,       // Logical Minimum (0)
    0x26, 0xFF, 0x00, // Logical Maximum (255)
    0x19, 0x01,       // Usage Minimum (1)
    0x29, 0x08,       // Usage Maximum (8)
    0x95, 0x40,       // Report Count (64)
    0x75, 0x08,       // Report Size (8)
    0x81, 0x02,       // Input (Data, Variable, Absolute)
    0x19, 0x01,       // Usage Minimum (1)
    0x29, 0x08,       // Usage Maximum (8)
    0x91, 0x02,       // Output (Data, Variable, Absolute)
    0xC0              // End Collection
};

/* HID Descriptor */
#define HID_DESCRIPTOR_0        0x09,    /* bLength */                  \
                                0x21,    /* bDescriptorType: HID */     \
                                0x11,    /* bcdHID: 1.11 */             \
                                0x01,                                   \
                                0x21,    /* bCountryCode: US */         \
                                0x01,    /* bNumDescriptors */          \
                                0x22,    /* bDescriptorType: Report */  \
                                sizeof(USB_HID_KeyboardMouse_ReportDesc)-1,    /* wDescriptorLength */  \
                                0x00

///* HID Descriptor */
//#define HID_DESCRIPTOR_1        0x09,    /* bLength */                  \
//                                0x21,    /* bDescriptorType: HID */     \
//                                0x11,    /* bcdHID: 1.11 */             \
//                                0x01,                                   \
//                                0x21,    /* bCountryCode: US */         \
//                                0x01,    /* bNumDescriptors */          \
//                                0x22,    /* bDescriptorType: Report */  \
//                                sizeof(USB_HID_Keyboard_ReportDesc)-1,    /* wDescriptorLength */       \
//                                0x00

/* HID Descriptor */
#define HID_DESCRIPTOR_2        0x09,    /* bLength */                  \
                                0x21,    /* bDescriptorType: HID */     \
                                0x11,    /* bcdHID: 1.11 */             \
                                0x01,                                   \
                                0x21,    /* bCountryCode: US */         \
                                0x01,    /* bNumDescriptors */          \
                                0x22,    /* bDescriptorType: Report */  \
                                sizeof(USB_HID_Vendor_ReportDesc)-1,    /* wDescriptorLength */         \
                                0x00
                                
/* HID Descriptor */
#define HID_DESCRIPTOR_3        0x09,    /* bLength */                  \
                                0x21,    /* bDescriptorType: HID */     \
                                0x11,    /* bcdHID: 1.11 */             \
                                0x01,                                   \
                                0x21,    /* bCountryCode: US */         \
                                0x01,    /* bNumDescriptors */          \
                                0x22,    /* bDescriptorType: Report */  \
                                sizeof(USB_HID_Dfu_ReportDesc)-1,    /* wDescriptorLength */            \
                                0x00

const static uint8_t USB_HID_Desc_0[] =
{
    HID_DESCRIPTOR_0,
};

//const static uint8_t USB_HID_Desc_1[] =
//{
//    HID_DESCRIPTOR_1,
//};

const static uint8_t USB_HID_Desc_2[] = 
{
	HID_DESCRIPTOR_2,
};

const static uint8_t USB_HID_Desc_3[] = 
{
	HID_DESCRIPTOR_3,
};

/* USB Standard Configuration Descriptor */
const static uint8_t USB_HID_ConfigurationDesc[] =
{
    /* Configuration Descriptor */
    0x09,    /* bLength */
    0x02,    /* bDescriptorType: Configuration */
    0x62,    /* wTotalLength */
    0x00,
    INTERFACE_NUM,    /* bNumInterfaces */
    0x01,    /* bConfigurationValue */
    0x00,    /* iConfiguration */
    0xA0,    /* bmAttributes: Bus Powered, Remote Wakeup */
    0xFA,    /* bMaxPower: 500 mA */
    
    /* HID Interface 0/0 Descriptor, 2 Endpoints */
    0x09,    /* bLength */  
    0x04,    /* bDescriptorType: Interface */
    0x00,    /* bInterfaceNumber */
    0x00,    /* bAlternateSetting */
    0x02,    /* bNumEndpoints */
    0x03,    /* bInterfaceClass: HID */
    0x01,    /* bInterfaceSubClass: Boot interface */
    0x02,    /* bInterfaceProtocol: Mouse */
    0x00,    /* iInterface */
    
    /* HID Descriptor */
    HID_DESCRIPTOR_0,
    
    /* Endpoint Descriptor 81 1 In, Interrupt, 1 ms */
    0x07,    /* bLength */
    0x05,    /* bDescriptorType: Endpoint */
    0x81,    /* bEndpointAddress: 1 In */
    0x03,    /* bmAttributes: Interrupt */
    0x40,    /* wMaxPacketSize: 64 bytes */
    0x00,
    0x01,    /* bInterval: 1 ms */
    
    /* Endpoint Descriptor 01 1 Out, Interrupt, 1 ms */
    0x07,    /* bLength */
    0x05,    /* bDescriptorType: Endpoint */
    0x01,    /* bEndpointAddress: 1 Out */
    0x03,    /* bmAttributes: Interrupt */
    0x40,    /* wMaxPacketSize: 64 bytes */
    0x00,
    0x01,    /* bInterval: 1 ms */
    
//    /* HID Interface 1/0 Descriptor, 1 Endpoint */
//    0x09,    /* bLength */
//    0x04,    /* bDescriptorType: Interface */
//    0x01,    /* bInterfaceNumber */
//    0x00,    /* bAlternateSetting */
//    0x01,    /* bNumEndpoints */
//    0x03,    /* bInterfaceClass: HID */
//    0x01,    /* bInterfaceSubClass: Boot interface */
//    0x01,    /* bInterfaceProtocol: Keyboard */
//    0x00,    /* iInterface */

//    /* HID Descriptor */
//    HID_DESCRIPTOR_1,

//    /* Endpoint Descriptor 82 2 In, Interrupt, 10 ms */
//    0x07,    /* bLength */
//    0x05,    /* bDescriptorType: Endpoint */
//    0x82,    /* bEndpointAddress: 2 In */
//    0x03,    /* bmAttributes: Interrupt */
//    0x40,    /* wMaxPacketSize: 64 bytes */
//    0x00,
//    0x0A,    /* bInterval: 10 ms */
    
    /* HID Interface 1/0 Descriptor, 1 Endpoint */
    0x09,    /* bLength */
    0x04,    /* bDescriptorType: Interface */
    0x01,    /* bInterfaceNumber */
    0x00,    /* bAlternateSetting */
    0x01,    /* bNumEndpoints */
    0x03,    /* bInterfaceClass: HID */
    0x00,    /* bInterfaceSubClass */
    0x00,    /* bInterfaceProtocol */
    0x00,    /* iInterface */
    
    /* HID Descriptor */
    HID_DESCRIPTOR_2,
    
    /* Endpoint Descriptor 83 3 In, Interrupt, 1 ms */
    0x07,    /* bLength */
    0x05,    /* bDescriptorType: Endpoint */
    0x83,    /* bEndpointAddress: 3 In */
    0x03,    /* bmAttributes: Interrupt */
    0x40,    /* wMaxPacketSize: 64 bytes */
    0x00,
    0x01,    /* bInterval: 1 ms */
    
    /* HID Interface 2/0 Descriptor, 2 Endpoints */
    0x09,    /* bLength */
    0x04,    /* bDescriptorType: Interface */
    0x02,    /* bInterfaceNumber */
    0x00,    /* bAlternateSetting */
    0x02,    /* bNumEndpoints */
    0x03,    /* bInterfaceClass: HID */
    0x00,    /* bInterfaceSubClass */
    0x00,    /* bInterfaceProtocol */
    0x00,    /* iConfiguration */
    
    /* HID Descriptor */
    HID_DESCRIPTOR_3,
    
    /* Endpoint Descriptor 84 4 In, Interrupt, 1 ms */
    0x07,    /* bLength */
    0x05,    /* bDescriptorType: Endpoint */
    0x84,    /* bEndpointAddress: 5 In */
    0x03,    /* bmAttributes: Interrupt */
    0x40,    /* wMaxPacketSize: 64 bytes */
    0x00,
    0x01,    /* bInterval: 1 ms */
    
    /* Endpoint Descriptor 05 5 Out, Interrupt, 1 ms */
    0x07,    /* bLength */
    0x05,    /* bDescriptorType: Endpoint */
    0x04,    /* bEndpointAddress */
    0x03,    /* bmAttributes: Interrupt */
    0x40,    /* wMaxPacketSize: 64 bytes */
    0x00,
    0x01,    /* bInterval: 1 ms */
};

/* USB Standard Manufacture Descriptor */
static uint8_t USB_HID_ManufactureDesc[2+16*2] =
{
    0x12,        /* bLength */
    0x03,        /* bDescriptorType */
    'F', 0x00,   /* BString */
    'r', 0x00,
    'e', 0x00,
    'q', 0x00,
    'c', 0x00,
    'h', 0x00,
    'i', 0x00,
    'p', 0x00,
};

/* USB Standard Configuration Descriptor */
static uint8_t USB_HID_ProductDesc[2+16*2] =
{
    0x12,         /* bLength */
    0x03,         /* bDescriptorType */
    'F', 0x00,    /* BString */
    'R', 0x00,
    ' ', 0x00,
    'M', 0x00,
    'o', 0x00,
    'u', 0x00,
    's', 0x00,
    'e', 0x00,
};

/* USB Standard Configuration Descriptor */
//static uint8_t USB_HID_SerialNumberDesc[] =
//{
//    0x24,         /* bLength */
//    0x03,         /* bDescriptorType */
//    'C', 0x00,    /* BString */
//    '0', 0x00,
//    'B', 0x00,
//    '3', 0x00,
//    '7', 0x00,
//    '2', 0x00,
//    '0', 0x00,
//    'C', 0x00,
//    '0', 0x00,
//    '0', 0x00,
//    '0', 0x00,
//    '1', 0x00,
//    '-', 0x00,
//    'D', 0x00,
//    '0', 0x00,
//    '0', 0x00,
//    '0', 0x00,
//};

/* USB Standard Configuration Descriptor */
const static uint8_t USB_HID_LanuageIDDesc[] =
{
    0x04,    /* bLength */
    0x03,    /* bDescriptorType */
    0x09,    /* BString */
    0x04,
};

/*********************************************************************
 * @fn      usb_hid_endpoint1_report_send
 *
 * @brief   send endpoint report to host
 *
 * @param   None.
 * @return  uint8_t 1: success 0: fail
 */
static uint8_t usb_hid_endpoint1_report_send(void)
{
    uint8_t ret = 0;
    
    GLOBAL_INT_DISABLE();
    
    usb_selecet_endpoint(ENDPOINT_1);
    
    /* FIFO empty */
    if (usb_Endpoints_GET_TxPkrRdy() == false) 
    {
        uint8_t * tx_data = app_BlockRingBuf_malloc(&endpoint1_data_BlockRingBuf);
        if (tx_data != NULL)
        {
            usb_write_fifo(ENDPOINT_1, &tx_data[2], tx_data[1]);
            usb_Endpoints_SET_TxPktRdy();
            //uart_putc_noint_no_wait(UART0, 'T');
            
            app_BlockRingBuf_free(&endpoint1_data_BlockRingBuf);
        }
        
        ret = 1;
    }
    
    GLOBAL_INT_RESTORE();
    
    return ret;
}

/*********************************************************************
 * @fn      usb_hid_endpoint1_report_set
 *
 * @brief   set endpoint report data
 *
 * @param   uint8_t report_idx: report index
 *          uint8_t * report: report data
 *          uint8_t len: report data length
 * @return  uint8_t 1: success 0: fail
 */
uint8_t usb_hid_endpoint1_report_set(uint8_t report_idx, uint8_t * report)
{
    if (usbdev_get_device_configuration_num() == 0x00)
        return 0;
    
    if (usb_resume_signal_send() == true)
        return 1;
    
    bool is_full = false;
    
    uint8_t endpoint_buff[10]={0};
 
    if (report_idx == 1) // keyboard
    {
        GLOBAL_INT_DISABLE();
				usb_selecet_endpoint(ENDPOINT_1);
				/* FIFO empty */
				if (usb_Endpoints_GET_TxPkrRdy() == false) 
				{
						printf("!");
						endpoint_buff[0] = 0x01;
            memcpy(&endpoint_buff[1], report, 8);
						usb_write_fifo(ENDPOINT_1, &endpoint_buff[0], 9);
						usb_Endpoints_SET_TxPktRdy();
				}
				GLOBAL_INT_RESTORE();
				return 1;
    }else if(report_idx == 2) //mouse
		{
				GLOBAL_INT_DISABLE();
				usb_selecet_endpoint(ENDPOINT_1);
				/* FIFO empty */
				if (usb_Endpoints_GET_TxPkrRdy() == false) 
				{
						endpoint_buff[0] = 0x02;
            memcpy(&endpoint_buff[1], report, 4);
						usb_write_fifo(ENDPOINT_1, &endpoint_buff[0], 6);
						usb_Endpoints_SET_TxPktRdy();
				}
				GLOBAL_INT_RESTORE();
				return 1;
		}else if(report_idx == 3) //mute
		{
				GLOBAL_INT_DISABLE();
				usb_selecet_endpoint(ENDPOINT_1);
				/* FIFO empty */
				if (usb_Endpoints_GET_TxPkrRdy() == false) 
				{
						endpoint_buff[0] = 0x03;
            memcpy(&endpoint_buff[1], report, 2);
						usb_write_fifo(ENDPOINT_1, &endpoint_buff[0], 4);
						usb_Endpoints_SET_TxPktRdy();
				}
				GLOBAL_INT_RESTORE();
				return 1;
		}
    return 1;
}

/*********************************************************************
 * @fn      usb_hid_endpoint2_report_send
 *
 * @brief   send endpoint report to host
 *
 * @param   None.
 * @return  uint8_t 1: success 0: fail
 */
static uint8_t usb_hid_endpoint2_report_send(void)
{
    uint8_t ret = 0;
    
    GLOBAL_INT_DISABLE();
    
    usb_selecet_endpoint(ENDPOINT_2);
    
    /* FIFO empty */
    if (usb_Endpoints_GET_TxPkrRdy() == false) 
    {
        uint8_t * tx_data = app_BlockRingBuf_malloc(&endpoint2_data_BlockRingBuf);
        if (tx_data != NULL)
        {
            usb_write_fifo(ENDPOINT_2, &tx_data[2], tx_data[1]);
            usb_Endpoints_SET_TxPktRdy();
            //uart_putc_noint_no_wait(UART0, 'T');
            
            app_BlockRingBuf_free(&endpoint2_data_BlockRingBuf);
        }
        
        ret = 1;
    }
    
    GLOBAL_INT_RESTORE();
    
    return ret;
}

/*********************************************************************
 * @fn      usb_hid_endpoint2_report_set
 *
 * @brief   set endpoint report data
 *
 * @param   uint8_t * report: report data
 *          uint8_t len: report data length
 * @return  uint8_t 1: success 0: fail
 */
uint8_t usb_hid_endpoint2_report_set(uint8_t report_idx, uint8_t * report)
{
    if (usbdev_get_device_configuration_num() == 0x00)
        return 0;
    
    if (usb_resume_signal_send() == true)
        return 1;
    
    bool is_full = false;
    
    uint8_t endpoint_buff[64];
    uint8_t report_id = endpoint2_report_id_map[report_idx];
    uint8_t data_len  = endpoint2_report_len_map[report_idx];
    
    if (report_id == 0)
    {
        memcpy(endpoint_buff, report, data_len);
    }
    else
    {
        endpoint_buff[0] = report_id;
        memcpy(&endpoint_buff[1], report, data_len);
        data_len += 1;
    }
    
    GLOBAL_INT_DISABLE();
    is_full = app_BlockLoopBuf_write(NULL, &endpoint2_data_BlockRingBuf, (const uint8_t *)endpoint_buff, data_len);
    GLOBAL_INT_RESTORE();
    
    if (is_full == true)
    {
        app_BlockRingBuf_free(&endpoint2_data_BlockRingBuf);
        //uart_putc_noint_no_wait(UART0, 't');
        return 0;
    }
    
    usb_hid_endpoint2_report_send();
        
    return 1;
}

/*********************************************************************
 * @fn      usb_hid_endpoint3_report_send
 *
 * @brief   send endpoint report to host
 *
 * @param   None.
 * @return  uint8_t 1: success 0: fail
 */
static uint8_t usb_hid_endpoint3_report_send(void)
{
    uint8_t ret = 0;
    
    GLOBAL_INT_DISABLE();
    
    usb_selecet_endpoint(ENDPOINT_3);
    
    /* FIFO empty */
    if (usb_Endpoints_GET_TxPkrRdy() == false) 
    {
        uint8_t * tx_data = app_BlockRingBuf_malloc(&endpoint3_data_BlockRingBuf);
        if (tx_data != NULL)
        {
            usb_write_fifo(ENDPOINT_3, &tx_data[2], 62);
            usb_Endpoints_SET_TxPktRdy();
            
            app_BlockRingBuf_free(&endpoint3_data_BlockRingBuf);
        }
        
        ret = 1;
    }
    
    GLOBAL_INT_RESTORE();
    
    return ret;
}

uint8_t usb_ssp_endpoint3_report_send(uint8_t *tx_data)
{
    uint8_t ret = 0;
    
    GLOBAL_INT_DISABLE();
    
    usb_selecet_endpoint(ENDPOINT_3);
    
    /* FIFO empty */
    if (usb_Endpoints_GET_TxPkrRdy() == false) 
    {
       uint8_t buff[33];
			buff[0]=0x0a;
			memcpy(&buff[1],tx_data,32);
        
        {
            usb_write_fifo(ENDPOINT_3, &buff[0], 62);
            usb_Endpoints_SET_TxPktRdy();
            
        }
        
        ret = 1;
    }
    
    GLOBAL_INT_RESTORE();
    
    return ret;
}

/*********************************************************************
 * @fn      usb_hid_endpoint3_report_set
 *
 * @brief   set report data
 *
 * @param   uint8_t * report: report data
 *          uint8_t len: report data length
 * @return  uint8_t 1: success 0: fail
 */
uint8_t usb_hid_endpoint3_report_set(uint8_t report_id, uint8_t * report)
{
    if (usbdev_get_device_configuration_num() == 0x00)
        return 0;
    
    if (usb_resume_signal_send() == true)
        return 1;
    
    bool is_full = false;
    
    uint8_t endpoint_buff[62];
    uint8_t data_len  = 32;
    
    if (report_id == 0)
    {
        memcpy(endpoint_buff, report, data_len);
    }
    else
    {
        endpoint_buff[0] = report_id;
        memcpy(&endpoint_buff[1], report, data_len);
        data_len += 1;
    }
    
    GLOBAL_INT_DISABLE();
    is_full = app_BlockLoopBuf_write(NULL, &endpoint3_data_BlockRingBuf, (const uint8_t *)endpoint_buff, data_len);
    GLOBAL_INT_RESTORE();
    
    if (is_full == true)
    {
        app_BlockRingBuf_free(&endpoint3_data_BlockRingBuf);
        //uart_putc_noint_no_wait(UART0, 't');
        return 0;
    }
    
    usb_hid_endpoint3_report_send();
        
    return 1;
}

/*********************************************************************
 * @fn      usb_hid_send_dfu_report
 *
 * @brief   send report to host
 *
 * @param   None.
 * @return  None.
 */
void usb_hid_send_dfu_report(uint8_t * report, uint8_t len)
{
    usb_selecet_endpoint(ENDPOINT_4);

    /* FIFO empty */
    if (usb_Endpoints_GET_TxPkrRdy() == false) 
    {
        uint8_t endpoint_buff[64];
        
        memset(endpoint_buff, 0x00, sizeof(endpoint_buff));
        memcpy(endpoint_buff, report, len);
        
        usb_write_fifo(ENDPOINT_4, endpoint_buff, sizeof(endpoint_buff));
        usb_Endpoints_SET_TxPktRdy();
    }
}

/*********************************************************************
 * @fn      usb_HID_SetReport
 *
 * @brief   
 */
static void usb_HID_SetReport(void)
{
    uint8_t lu8_RxCount;
    uint8_t lu8_RxBuff[64];

    lu8_RxCount = usb_Endpoint0_get_RxCount();
    usb_read_fifo(ENDPOINT_0, lu8_RxBuff, lu8_RxCount);
    usb_Endpoint0_FlushFIFO();
    
    Endpoint_0_DataOut_Handler = NULL;
    
    user_event_send(USER_EVT_APP_RX, lu8_RxBuff, lu8_RxCount);
		if(lu8_RxCount > 16) 
			printf("%d\r\n",lu8_RxCount);
    //DBGHEXDUMP("Recv vendor data:\r\n", lu8_RxBuff, lu8_RxCount);
}

/*********************************************************************
 * @fn      usb_hid_ClassRequest_Handler
 *
 * @brief   HID Class Request Handler
 *
 * @param   None.
 * @return  None.
 */
static void usb_hid_ClassRequest_Handler(usb_StandardRequest_t* pStandardRequest, usb_ReturnData_t* pReturnData)
{
//    LOG_INFO(usb_audio_tag, "\r\n>>>>>bmRequestType:0x%02x, bRequest:0x%02x\r\n", pStandardRequest->bmRequestType, pStandardRequest->bRequest);
//    LOG_INFO(usb_audio_tag, "wValue[0]:0x%02x, wValue[1]:0x%02x\r\n", pStandardRequest->wValue[0], pStandardRequest->wValue[1]);
//    LOG_INFO(usb_audio_tag, "wIndex[0]:0x%02x, wIndex[1]:0x%02x\r\n", pStandardRequest->wIndex[0], pStandardRequest->wIndex[1]);
//    LOG_INFO(usb_audio_tag, "wLength[0]:0x%02x, wLength[1]:0x%02x\r\n", pStandardRequest->wLength[0], pStandardRequest->wLength[1]);
    
    switch (pStandardRequest->bRequest)
    {
        case HID_GET_PROTOCOL:
        {
            LOG_INFO(usb_hid_tag, "HID_GET_PROTOCOL, index:%d value:%d\r\n", pStandardRequest->wIndex[0], pStandardRequest->wValue[0]);
            if (pStandardRequest->wIndex[0] == 0x00)
            {
                pReturnData->DataBuffer = &hid_protocol[0];
                pReturnData->DataLength = 1;
            }
            else if (pStandardRequest->wIndex[0] == 0x01)
            {
                pReturnData->DataBuffer = &hid_protocol[1];
                pReturnData->DataLength = 1;
            }
            else if (pStandardRequest->wIndex[0] == 0x02)
            {
                pReturnData->DataBuffer = &hid_protocol[2];
                pReturnData->DataLength = 1;
            }
            else
            {
                usb_Endpoint0_SendStall();
            }
        } break;

        case HID_SET_PROTOCOL:
        {
            LOG_INFO(usb_hid_tag, "HID_SET_PROTOCOL, index:%d value:%d\r\n", pStandardRequest->wIndex[0], pStandardRequest->wValue[0]);
            if (pStandardRequest->wIndex[0] == 0x00)
                hid_protocol[0] = pStandardRequest->wValue[0];
            else if (pStandardRequest->wIndex[0] == 0x01)
                hid_protocol[1] = pStandardRequest->wValue[0];
            else if (pStandardRequest->wIndex[0] == 0x02)
                hid_protocol[2] = pStandardRequest->wValue[0];
            else
                usb_Endpoint0_SendStall();
        } break;

        case HID_GET_IDLE:
        {
            LOG_INFO(usb_hid_tag, "HID_GET_IDLE, index:%d value:%d\r\n", pStandardRequest->wIndex[0], pStandardRequest->wValue[0]);
            if (pStandardRequest->wIndex[0] == 0x00)
            {
                pReturnData->DataBuffer = &hid_idle[0];
                pReturnData->DataLength = 1;
            }
            else
            {
                usb_Endpoint0_SendStall();
            }
        } break;

        case HID_SET_IDLE:
        {
            LOG_INFO(usb_hid_tag, "HID_SET_IDLE, index:%d value:%d\r\n", pStandardRequest->wIndex[0], pStandardRequest->wValue[1]);
            os_timer_stop(&os_timer_set_idle);
            if (pStandardRequest->wIndex[0] == 0x00)
            {
                if (pStandardRequest->wValue[1] > 0)
                {
                    os_timer_start(&os_timer_set_idle, (pStandardRequest->wValue[1] * 4), true);
                }
                hid_idle[0] = pStandardRequest->wValue[1];
            }
            else
            {
                usb_Endpoint0_SendStall();
            }
        } break;
        
        case HID_GET_REPORT:
        {
            LOG_INFO(usb_hid_tag, "HID_GET_REPORT, index:%d value:%d\r\n", pStandardRequest->wIndex[0], pStandardRequest->wValue[0]);
            if (pStandardRequest->wIndex[0] == 0x00)
            {
                pReturnData->DataBuffer = &hid_report[0][2];
                pReturnData->DataLength = hid_report[0][1];
            }
            else
            {
                usb_Endpoint0_SendStall();
            }
        } break;
        
        case HID_SET_REPORT:
        {
            Endpoint_0_DataOut_Handler = usb_HID_SetReport;
        } break;

        default:
            break; 
    }
    
    if (usb_ready_status_get() == false)
	{
        usb_ready_status_set(true);
		user_event_send(USER_EVT_USB_IN, NULL, 0);
	}
}

static void os_timer_set_idle_cb(void *arg)
{
    usb_hid_endpoint1_report_set(hid_report[0][0], &hid_report[0][2]);
}

/*********************************************************************
 * @fn      usb_hid_StandardClassRequest_Handler
 *
 * @brief   HID Standard Class Request Handler
 *
 * @param   None.
 * @return  None.
 */
static void usb_hid_StandardClassRequest_Handler(usb_StandardRequest_t* pStandardRequest, usb_ReturnData_t* pReturnData)
{
    switch (pStandardRequest->wValue[1])
    {
        case DESCRIPTOR_HID_REPORT:
        {
            if (pStandardRequest->wIndex[0] == 0)
            {
                pReturnData->DataLength =  USB_HID_KeyboardMouse_ReportDesc[0];
                pReturnData->DataBuffer = &USB_HID_KeyboardMouse_ReportDesc[1];
            }
//            else if (pStandardRequest->wIndex[0] == 1)
//            {
//                pReturnData->DataLength =  USB_HID_Keyboard_ReportDesc[0];
//                pReturnData->DataBuffer = &USB_HID_Keyboard_ReportDesc[1];
//            }
            else if (pStandardRequest->wIndex[0] == 1)
            {
                pReturnData->DataLength =  USB_HID_Vendor_ReportDesc[0];
                pReturnData->DataBuffer = &USB_HID_Vendor_ReportDesc[1];
            }
            else if (pStandardRequest->wIndex[0] == 2)
            {
                pReturnData->DataLength =  USB_HID_Dfu_ReportDesc[0];
                pReturnData->DataBuffer = &USB_HID_Dfu_ReportDesc[1];
            }
        } break;

        case DESCRIPTOR_HID:
        {
            if (pStandardRequest->wIndex[0] == 0)
            {
                pReturnData->DataLength = 9;
                pReturnData->DataBuffer = (uint8_t *)USB_HID_Desc_0;
            }
//            else if (pStandardRequest->wIndex[0] == 1)
//            {
//                pReturnData->DataLength = 9;
//                pReturnData->DataBuffer = (uint8_t *)USB_HID_Desc_1;
//            }
            else if (pStandardRequest->wIndex[0] == 1)
            {
                pReturnData->DataLength = 9;
                pReturnData->DataBuffer = (uint8_t *)USB_HID_Desc_2;
            }
            else if (pStandardRequest->wIndex[0] == 2)
            {
                pReturnData->DataLength = 9;
                pReturnData->DataBuffer = (uint8_t *)USB_HID_Desc_3;
            }
        } break;

        default:
            break; 
    }
}

/*********************************************************************
 * @fn      usb_hid_Endpoints_Handler
 *
 * @brief   hid Endpoints Handler
 *
 * @param   None.
 * @return  None.
 */
static void usb_hid_Endpoints_Handler(uint8_t RxStatus, uint8_t TxStatus)
{
    uint8_t lu8_RxCount;
    uint8_t lu8_Buffer[64];
    
    if (TxStatus & 1 << ENDPOINT_1)
    {
        //uart_putc_noint_no_wait(UART0,'+');
        usb_hid_endpoint1_report_send();
    }
    
    if (RxStatus & 1 << ENDPOINT_1) 
    {
        usb_selecet_endpoint(ENDPOINT_1);
        lu8_RxCount = usb_Endpoints_get_RxCount();
        usb_read_fifo(ENDPOINT_1, lu8_Buffer, lu8_RxCount);
        usb_Endpoints_FlushRxFIFO();
        
        device_param.keyboard_led &= ~0x7f;
        device_param.keyboard_led |= lu8_Buffer[1];
        LOG_INFO(usb_hid_tag, "write report id %d: 0x%02x\r\n", lu8_Buffer[0], lu8_Buffer[1]);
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
                    LOG_INFO(usb_hid_tag, "Central system IOS_SYSTEM\r\n");
                }
            }
        }
        else // WINDOWS SYSTEM
        {
            if (device_param.central_system == UNKNOWN_SYSTEM)
            {
                device_param.central_system = WINDOWS_SYSTEM;
                device_param.keyboard_led &= ~0x80;
                LOG_INFO(usb_hid_tag, "Central system WINDOWS_SYSTEM\r\n");
            }
        }
    }
    
    if (TxStatus & 1 << ENDPOINT_2)
    {
        //uart_putc_noint_no_wait(UART0,'-');
        usb_hid_endpoint2_report_send();
    }
    
    if (TxStatus & 1 << ENDPOINT_3)
    {
        //uart_putc_noint_no_wait(UART0,'*');
        usb_hid_endpoint3_report_send();
    }
    
    if (RxStatus & 1 << ENDPOINT_4)
    {
        usb_selecet_endpoint(ENDPOINT_4);
        lu8_RxCount = usb_Endpoints_get_RxCount();
        usb_read_fifo(ENDPOINT_4, lu8_Buffer, lu8_RxCount);
        usb_Endpoints_FlushRxFIFO();
        
        if ((lu8_Buffer[0] == 0x0A) && (lu8_Buffer[1] == 0x00) && (lu8_Buffer[2] == 0x01))
            usb_hid_send_dfu_report(lu8_Buffer, lu8_RxCount);
        else
            app_otas_recv_data(0xff, lu8_Buffer, lu8_RxCount);
    }
}

/*********************************************************************
 * @fn      usb_device_PIDVID_Init
 *
 * @brief   Init pid vid
 *
 * @param   None.
 * @return  None.
 */
static void usb_device_PIDVID_Init(void)
{
    USB_HID_DeviceDesc[8]  = (USB_VID & 0x00ff) >> 0;
    USB_HID_DeviceDesc[9]  = (USB_VID & 0xff00) >> 8;
    USB_HID_DeviceDesc[10] = (USB_PID & 0x00ff) >> 0;
    USB_HID_DeviceDesc[11] = (USB_PID & 0xff00) >> 8;
    
    USB_HID_DeviceDesc[12]  = (FIREWARE_VERSION & 0x00ff) >> 0;
    USB_HID_DeviceDesc[13]  = (FIREWARE_VERSION & 0xff00) >> 8;
}

/*********************************************************************
 * @fn      usb_device_Manufacture_Init
 *
 * @brief   Init manufacture name
 *
 * @param   None.
 * @return  None.
 */
static void usb_device_Manufacture_Init(void)
{
    uint8_t manufacture_name[] = USB_MANUFACTURE_NAME;
    uint8_t manufacture_len = strlen(USB_MANUFACTURE_NAME);
    
    USB_HID_ManufactureDesc[0] = 2 + (manufacture_len * 2); // Length
    
    for (uint8_t i = 0; i < manufacture_len; i++)
    {
        USB_HID_ManufactureDesc[2+2*i]   = manufacture_name[i];
        USB_HID_ManufactureDesc[2+2*i+1] = 0x00;
    }
}

/*********************************************************************
 * @fn      usb_device_Product_Init
 *
 * @brief   Init paroduct name
 *
 * @param   None.
 * @return  None.
 */
static void usb_device_Product_Init(void)
{
    uint8_t product_name[] = USB_PRODUCT_NAME;
    uint8_t product_len = strlen(USB_PRODUCT_NAME);
    
    USB_HID_ProductDesc[0] = 2 + (product_len * 2); // Length
    
    for (uint8_t i = 0; i < product_len; i++)
    {
        USB_HID_ProductDesc[2+2*i]   = product_name[i];
        USB_HID_ProductDesc[2+2*i+1] = 0x00;
    }
}

/*********************************************************************
 * @fn      usb_device_SerialNumber_Init
 *
 * @brief   Init unique serial numbers
 *
 * @param   None.
 * @return  None.
 */
//static void usb_device_SerialNumber_Init(void)
//{
//    uint8_t device_id[6];
//    system_get_unique_ID(device_id);
//    uint8_t fw_version[3] = FIREWARE_VERSION;
//    
//    for (uint8_t i = 0; i < 6; i++)
//    {
//        uint8_t chr0 = (device_id[i] & 0xf0) >> 4;
//        if (chr0 >= 0x0A)
//            chr0 = (chr0 - 0x0A) + 'A';
//        else
//            chr0 += '0';
//        USB_HID_SerialNumberDesc[2+4*i] = chr0;
//        
//        uint8_t chr1 = (device_id[i] & 0x0f) >> 0;
//        if (chr1 >= 0x0A)
//            chr1 = (chr1 - 0x0A) + 'A';
//        else
//            chr1 += '0';
//        USB_HID_SerialNumberDesc[2+4*i+2] = chr1;
//    }
//    USB_HID_SerialNumberDesc[30] = fw_version[0];
//    USB_HID_SerialNumberDesc[32] = fw_version[1];
//    USB_HID_SerialNumberDesc[34] = fw_version[2];
//}

static void usb_hid_ringbuff_init(void)
{
    /* Endpoint 1 */
    app_blockRingBuf_setup(&endpoint1_data_BlockRingBuf,
                           endpoint1_data_BlockBuf,
                           ENDPOINT1_CONFIG_BLOCKNUM,
                           ENDPOINT1_CONFIG_BLOCKSIZE);
    app_BlockRingBuf_flush(&endpoint1_data_BlockRingBuf);
    
    /* Endpoint 2 */
    app_blockRingBuf_setup(&endpoint2_data_BlockRingBuf,
                           endpoint2_data_BlockBuf,
                           ENDPOINT2_CONFIG_BLOCKNUM,
                           ENDPOINT2_CONFIG_BLOCKSIZE);
    app_BlockRingBuf_flush(&endpoint2_data_BlockRingBuf);
    
    /* Endpoint 3 */
    app_blockRingBuf_setup(&endpoint3_data_BlockRingBuf,
                           endpoint3_data_BlockBuf,
                           ENDPOINT3_CONFIG_BLOCKNUM,
                           ENDPOINT3_CONFIG_BLOCKSIZE);
    app_BlockRingBuf_flush(&endpoint3_data_BlockRingBuf);
}

/*********************************************************************
 * @fn      usb_hid_init
 *
 * @brief   hid device parameter initialization 
 *
 * @param   None.
 * @return  None.
 */
void usb_hid_init(void)
{
    usb_hid_ringbuff_init();
    
    usb_device_PIDVID_Init();
    usb_device_Manufacture_Init();
    usb_device_Product_Init();
    //usb_device_SerialNumber_Init();
    
    /* Initialize the relevant pointer  */
    usbdev_get_dev_desc((uint8_t *)USB_HID_DeviceDesc);
    usbdev_get_config_desc((uint8_t *)USB_HID_ConfigurationDesc);
    usbdev_get_string_Manufacture((uint8_t *)USB_HID_ManufactureDesc);
    usbdev_get_string_Product((uint8_t *)USB_HID_ProductDesc);
    //usbdev_get_string_SerialNumber((uint8_t *)USB_HID_SerialNumberDesc);
    usbdev_get_string_LanuageID((uint8_t *)USB_HID_LanuageIDDesc);

    Endpoint_0_StandardClassRequest_Handler = usb_hid_StandardClassRequest_Handler;
    Endpoint_0_ClassRequest_Handler = usb_hid_ClassRequest_Handler;
    
    USB_Reset_Handler   = usb_hid_init;
    USB_Resume_Handler  = usb_Resume_Handler;
    USB_Suspend_Handler = usb_Suspend_Handler;
    Endpoints_Handler   = usb_hid_Endpoints_Handler;

    /* config data endpoint fifo */
    usb_selecet_endpoint(ENDPOINT_1);
    usb_endpoint_Txfifo_config(64/8, 3);
    usb_endpoint_Rxfifo_config(128/8, 3);
    usb_TxMaxP_set(8);
    usb_RxMaxP_set(8);
    usb_TxInt_Enable(ENDPOINT_1);
    usb_RxInt_Enable(ENDPOINT_1);

    usb_selecet_endpoint(ENDPOINT_2);
    usb_endpoint_Txfifo_config(192/8, 3);
    usb_TxMaxP_set(8);
    usb_TxInt_Enable(ENDPOINT_2);
    
    usb_selecet_endpoint(ENDPOINT_3);
    usb_endpoint_Txfifo_config(256/8, 3);
    usb_endpoint_Rxfifo_config(320/8, 3);
    usb_TxMaxP_set(8);
    usb_RxMaxP_set(8);
    usb_TxInt_Enable(ENDPOINT_3);
    usb_RxInt_Enable(ENDPOINT_3);
    
    usb_selecet_endpoint(ENDPOINT_4);
    usb_endpoint_Txfifo_config(384/8, 3);
    usb_endpoint_Rxfifo_config(448/8, 3);
    usb_TxMaxP_set(8);
    usb_RxMaxP_set(8);
    usb_RxInt_Enable(ENDPOINT_4);
    
    usb_SuspendDetectEn();
    usb_SingleInt_Enable(USB_INT_STATUS_RESUME|USB_INT_STATUS_SUSPEND);
    
    static bool set_idle_timer_inited = false;   /* USB总线复位会经USB_Reset_Handler从中断重入本函数, os_timer重复初始化会损坏定时器链表(os_timer.c:148断言死机) — 只允许首次初始化 */
    if (set_idle_timer_inited == false)
    {
        set_idle_timer_inited = true;
        os_timer_init(&os_timer_set_idle, os_timer_set_idle_cb, NULL);
        os_timer_stop(&os_timer_set_idle);
    }
    
    memset(hid_protocol, 0x01, sizeof(hid_protocol));
    memset(hid_idle, 0x00, sizeof(hid_idle));
    
    usb_ready_status_set(false);
    usb_suspend_status_set(false);
    
    LOG_INFO(usb_hid_tag, "%s\r\n", __func__);
}
