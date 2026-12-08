/********************************************************************************************************
 * @file     aaa_sensor_pix.h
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


#ifndef PAN3204_H_
#define PAN3204_H_

typedef struct
{
    int mode;
    int value;
} CONFIG_PARA;

typedef struct
{
    /**
     * Add all possible config/init parameters here
     * User app just init this struct and call your init function, then everything will done!
     */
    CONFIG_PARA resolution;
    CONFIG_PARA led_current;
    CONFIG_PARA motion_level;
} OPTSensorST;

typedef enum
{
    /**
     *  mode: 1-->resolution,
     *  param: 0-->default(1000dpi), 1-->250dpi, 2-->500dpi, 3-->1250dpi, 4-->1500dpi, 5-->1750dpi
     *  mode: 2-->LED current,
     *  param: 0-->default(auto LED control), 1-->20mA, 2-->15mA, 3-->36mA, 4-->30m
     *  mode: 3-->Motion control,
     *  param: 0-->level low, 1-->edge low, 2-->level high, 3-->edge high
     */
    CONFIG_MODE_RESOLUTION = 1,
    CONFIG_MODE_LED_CURRENT,
    CONFIG_MODE_MOTION_CONTROL
} OPTICAL_SENSOR_CONFIG_MODE;

unsigned int OPTSensor_Init(unsigned int mode);

void OPTSensor_Shutdown(void);

void sif_init(void);

//---------------------------------------------
// Add by LiuWen. 2012/01/17.
// ---------------------------------------------

// -> decided by mouse shell type!!

//---------------------------------------------
#define PRODUCT_ID1           0x00
#define PRODUCT_ID2           0x01

#define CUR_ID1						PAW3212_PRODUCT_ID1
#define CUR_ID2						PAW3212_PRODUCT_ID2

#define PAW3212_PRODUCT_ID1         0x30
#define PAW3212_PRODUCT_ID2         0x02

#define PAW3220_PRODUCT_ID1         0x30
#define PAW3220_PRODUCT_ID2         0x02

#define PAW3610_PRODUCT_ID1         0x3e
#define PAW3610_PRODUCT_ID2         0x01

//---------------------------------------------
#define REG_MOTION_STATUS         	0x02
#define MOTION_STATUS_MOT           0x80
#define MOTION_STATUS_DYOVF         0x10
#define MOTION_STATUS_DXOVF         0x08

//---------------------------------------------
#define REG_PAN3204LL_DELTA_X               0x03
#define REG_PAN3204LL_DELTA_Y               0x04

//---------------------------------------------
#define REG_PAN3204LL_OPERATION_MODE        0x05

//---------------------------------------------
#define REG_PAN3204LL_CONFIGURATION         0x06
#define CONFIGURATION_RESET                 0x80

//---------------------------------------------
/*
 * add by jiusong, 2016-1-6
 */
#define REG_PAW3212_CPI_X					0x0D
#define REG_PAW3212_CPI_Y					0x0E

//---------------------------------------------


_attribute_ram_code_ u8 I2C_PAN3204LL_ReadRegister(u8 cAddr);
_attribute_ram_code_ void I2C_PAN3204LL_WriteRegister(u8 cAddr, u8 cData);

_attribute_ram_code_ int OPTSensor_resync(u32 retry);


#endif /* PAN3204_H_ */
