/********************************************************************************************************
 * @file    app_config.h
 *
 * @brief   This is the header file for Telink MCU
 *
 * @author  Driver Group
 * @date    2018
 *
 * @par     Copyright (c) 2018, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
 *
 *          Licensed under the Apache License, Version 2.0 (the "License");
 *          you may not use this file except in compliance with the License.
 *          You may obtain a copy of the License at
 *
 *              http://www.apache.org/licenses/LICENSE-2.0
 *
 *          Unless required by applicable law or agreed to in writing, software
 *          distributed under the License is distributed on an "AS IS" BASIS,
 *          WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *          See the License for the specific language governing permissions and
 *          limitations under the License.
 *
 *******************************************************************************************************/
#pragma once
#include "driver_8258.h"

#if(DEVICE_USB_MODE)

#define	 USB_MOUSE          1
#define	 USB_KEYBOARD		2
#define	 USB_CDC	        3
#if (!MCU_CORE_B80 && !MCU_CORE_B80B  && !MCU_CORE_TC1211)
#define	 USB_MICROPHONE		4
#define	 USB_SPEAKER		5
#endif
#define	 USB_MOUSE_SLEEP    6

#define	 USB_DEMO_TYPE		USB_MOUSE

#define ON            				1
#define OFF           				0

/*config for spk */
#define AUDIO_USB_TO_SDM			1

#define AUDIO_SPK_MODE				1

/* user key config. */
#if (MCU_CORE_TC1211)
#define USB_USER_KEY1 GPIO_PA2
#define USB_USER_KEY2 GPIO_PB0
#else
#define USB_USER_KEY1 GPIO_PD0
#define USB_USER_KEY2 GPIO_PD1
#endif
/* Disable C linkage for C++ Compilers: */
#if defined(__cplusplus)
}
#endif

void usb_main_loop (void);
u8 user_init(void);
void usb_mode_test();
void usb_mode_init(void);
#endif
