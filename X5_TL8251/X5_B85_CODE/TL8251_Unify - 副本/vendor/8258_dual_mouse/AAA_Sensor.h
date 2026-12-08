/********************************************************************************************************
 * @file     aaa_sensor.h
 *
 * @brief    for TLSR chips
 *
 * @author	 telink
 * @date     Sep. 30, 2010
 *
 * @par      Copyright (c) 2010, Telink Semiconductor (Shanghai) Co., Ltd.
 *           All rights reserved.
 *
 *			 The information contained herein is confidential and proprietary property of Telink
 * 		     Semiconductor (Shanghai) Co., Ltd. and is available under the terms
 *			 of Commercial License Agreement between Telink Semiconductor (Shanghai)
 *			 Co., Ltd. and the licensee in separate contract or the terms described here-in.
 *           This heading MUST NOT be removed from this file.
 *
 * 			 Licensees are granted free, non-transferable use of the information in this
 *			 file under Mutual Non-Disclosure Agreement. NO WARRENTY of ANY KIND is provided.
 *
 *******************************************************************************************************/

#ifndef MOUSE_SENSOR_H_
#define MOUSE_SENSOR_H_



#include "aaa_sensor_pix.h"
//#include "mouse.h"

//#include "mouse_pm.h"

#define SENSOR_DIRECTION_CLOCK_12	0
#define SENSOR_DIRECTION_CLOCK_3	1
#define SENSOR_DIRECTION_CLOCK_9	2
#define SENSOR_DIRECTION_CLOCK_6	3

#define SENSOR_MODE_POWERDOWN  0x40
#define SENSOR_MODE_WORKING    0x20
#define SENSOR_MODE_POWERUP    0x10
#define SENSOR_MODE_A3000      0x80

#define SENSOR_STATUS_CTRL  0xf0
#define SENSOR_TYPE_CTRL    0x0f

//---------------------------------------------
// Sensor type
//---------------------------------------------

#define SENSOR_UNKNOW	  	0x00
#define SENSOR_IC8670	  	0x01
#define SENSOR_PAW3212	  	0x02
#define SENSOR_PAW3065XY	0x03
#define SENSOR_PAW3610	  	0x04
#define SENSOR_PAW3311	  	0x05
#define SENSOR_PAW3205	  	0x06
#define SENSOR_PAW3220		0x07

#define SENSOR_A3000	  	0x08//sensor number

#define LAST_SUPPORT_SENSOR SENSOR_A3000   //Must keep this as the last sensor type!!!!!

#define	SENSOR_IS_8589(sensor)     ( (sensor&SENSOR_TYPE_CTRL) == SENSOR_M8589)
#define SENSOR_IS_SIGMA_8640(sensor) ( (sensor&SENSOR_TYPE_CTRL) == SENSOR_SIGMA_8630)
#define SENSOR_IS_SUNPLUS(sensor)   ( (sensor&SENSOR_TYPE_CTRL) == SENSOR_M8589)
#define SENSOR_IS_XIWANG(sensor)    ( (sensor&SENSOR_TYPE_CTRL) == SENSOR_VT108)





extern int (*pf_sensor_motion_report)(signed char *pBuf, u32 no_overflow);

u32 mouse_sensor_sleep_wakeup(u8 *p_sensor, u8 *sleep, u32 wakeup);
#if 0
//sim sensor blinky when mouse is in sensor sleep mode
static inline u32 mouse_sensor_blinky_wkup(u32 blink_en)
{
    _attribute_data_retention_user  static u8 sns_blnky_cnt  = 0;
    if (blink_en)
        sns_blnky_cnt++;
    else
        sns_blnky_cnt = 0;
    return sns_blnky_cnt & 0x08;
}

static inline void mouse_sensor_dir_adjust(signed char *px, signed char *py, unsigned char sensor_dir)
{
    if (sensor_dir & SENSOR_X_REVERSE)
        *px = - *px;

    if (sensor_dir & SENSOR_Y_REVERSE)
        *py = - *py;

    if (sensor_dir & SENSOR_XY_SWITCH)
    {
        s8 tmp = *py;
        *py = *px;
        *px = tmp;
    }
}
#endif


#endif /* MOUSE_SENSOR_H_ */

