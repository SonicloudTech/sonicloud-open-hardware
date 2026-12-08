/*
  ******************************************************************************
  * @file    usb_hid.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2021
  * @brief   Header file for usb_hid.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __USER_USB_HID_H__
#define __USER_USB_HID_H__

#include "stdint.h"
#include "stdbool.h"
#include "string.h"

#include "usb_core.h"
#include "usb_dev.h"

#define KEY_LEFT_CONTROL    (0x1001)
#define KEY_LEFT_SHIFT      (0x1002)
#define KEY_LEFT_ALT        (0x1004)
#define KEY_LEFT_GUI        (0x1008)
#define KEY_RIGHT_CONTROL   (0x1010)
#define KEY_RIGHT_SHIFT     (0x1020)
#define KEY_RIGHT_ALT       (0x1040)
#define KEY_RIGHT_GUI       (0x1080)

/*------------------------------------------------------------------*/
/*  HID Class-Specific Requests                                     */
/*------------------------------------------------------------------*/
#define HID_GET_REPORT      (0x01)
#define HID_GET_IDLE        (0x02)
#define HID_GET_PROTOCOL    (0x03)
#define HID_SET_REPORT      (0x09)
#define HID_SET_IDLE        (0x0A)
#define HID_SET_PROTOCOL    (0x0B)

/* Exported inline functions --------------------------------------------------------*/

/* usb_hid_init */
void usb_hid_init(void);

/* usb_hid_endpoint1_report_set */
uint8_t usb_hid_endpoint1_report_set(uint8_t report_idx, uint8_t * report);

/* usb_hid_endpoint2_report_set */
uint8_t usb_hid_endpoint2_report_set(uint8_t report_idx, uint8_t * report);

/* usb_hid_endpoint3_report_set */
uint8_t usb_hid_endpoint3_report_set(uint8_t report_id, uint8_t * report);

/* usb_hid_send_dfu_report */
void usb_hid_send_dfu_report(uint8_t * report, uint8_t len);

#endif
