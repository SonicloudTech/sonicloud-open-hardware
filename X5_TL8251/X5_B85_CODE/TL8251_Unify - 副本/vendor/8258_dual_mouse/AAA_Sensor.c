/********************************************************************************************************
 * @file     aaa_sensor.c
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

#include "AAA_public_config.h"
#if SENSOR_FUN_ENABLE_AAA

#define sif_spi_clk_low    gpio_write(PIN_SIF_SCL, 0)
#define sif_spi_clk_high   gpio_write(PIN_SIF_SCL, 1)

#define sif_spi_sda_low    gpio_write(PIN_SIF_SDA, 0)
#define sif_spi_sda_high   gpio_write(PIN_SIF_SDA, 1)
#define get_spi_sda_vaule  gpio_read(PIN_SIF_SDA)

#define sif_spi_sda_output_enable    gpio_set_output_en(PIN_SIF_SDA, 1)
#define sif_spi_sda_output_disable   gpio_set_output_en(PIN_SIF_SDA, 0)

#define sif_spi_sda_input_enable    gpio_set_input_en(PIN_SIF_SDA, 1)
#define sif_spi_sda_input_disable   gpio_set_input_en(PIN_SIF_SDA, 0)
#if SENSOR_CS_ENABLE

    #define sif_spi_cs_high	 gpio_write(PIN_SENSOR_CS,0)
    #define sif_spi_cs_low   gpio_write(PIN_SENSOR_CS,1)
    #define CS_DELAY        sleep_us(2)
#else
    #define sif_spi_cs_high
    #define sif_spi_cs_low
    #define CS_DELAY
#endif


//CLOCK_DLY_6_CYC   370khz

#define		DLY_200NS    CLOCK_DLY_3_CYC//sleep_us(5)//asm("tnop");asm("tnop")
#define		DLY_100NS    CLOCK_DLY_3_CYC//sleep_us(5)//asm("tnop")



////////////////////////////////////////////////////////////////////////////
// serial interface function
////////////////////////////////////////////////////////////////////////////

_attribute_data_retention_user u8	product_id1, product_id2, product_id3;
//u8  reg_0d;
_attribute_data_retention_user  u8	sensor_type = 0xff;

u8 my_dpi;


void sensor_set_wakeup_level_suspend(u8 enable)
{
    if (gpio_read(PIN_SIF_MOTION))
    {
        cpu_set_gpio_wakeup(PIN_SIF_MOTION, 0, enable); //low wakeup suspend

    }
    else
    {
        cpu_set_gpio_wakeup(PIN_SIF_MOTION, 1, enable);

    }
}

void sensor_set_wakeup_level_deepsleep(u8 enable)
{
    cpu_set_gpio_wakeup(PIN_SIF_MOTION, 0, enable); //low wakeup suspend
}

void sif_init(void)
{
    //init in mouse.h
#if 1
    gpio_set_input_en(PIN_SIF_SCL, 0);
    gpio_set_output_en(PIN_SIF_SCL, 1);
    gpio_setup_up_down_resistor(PIN_SIF_SCL, PM_PIN_PULLUP_10K);
    gpio_write(PIN_SIF_SCL, 1);

    gpio_set_input_en(PIN_SIF_SDA, 1);
    gpio_set_output_en(PIN_SIF_SDA, 0);
    gpio_setup_up_down_resistor(PIN_SIF_SDA, PM_PIN_PULLUP_10K);


    gpio_set_input_en(PIN_SIF_MOTION, 1);
    gpio_set_output_en(PIN_SIF_MOTION, 0);
#if(BOARD_TYPE==QFN24_BOARD)
    gpio_setup_up_down_resistor(PIN_SIF_MOTION, PM_PIN_PULLUP_10K);

#elif(BOARD_TYPE==QFN32_BOARD)
    gpio_setup_up_down_resistor(PIN_SIF_MOTION, PM_PIN_PULLUP_1M);
#endif

    //sensor_set_wakeup_level_suspend();
#if SENSOR_CS_ENABLE
    gpio_set_input_en(PIN_SENSOR_CS, 0);
    gpio_set_output_en(PIN_SENSOR_CS, 1);
    gpio_setup_up_down_resistor(PIN_SENSOR_CS, PM_PIN_PULLDOWN_100K);
    gpio_write(PIN_SENSOR_CS, 0);
#endif

#if SENSOR_RES_ENABLE
    gpio_set_input_en(PIN_SIF_RES, 0);
    gpio_set_output_en(PIN_SIF_RES, 1);
    gpio_setup_up_down_resistor(PIN_SIF_RES, PM_PIN_PULLUP_1M);
    gpio_write(PIN_SIF_RES, 1);
#endif

#endif
}

void sensor_gpio_powerDownConfig()
{
    gpio_setup_up_down_resistor(PIN_SIF_SCL, PM_PIN_PULLUP_1M);
    if (gpio_read(PIN_SIF_SDA))
    {
        gpio_setup_up_down_resistor(PIN_SIF_SDA, PM_PIN_PULLUP_1M);
    }
    else
    {
        gpio_setup_up_down_resistor(PIN_SIF_SDA, PM_PIN_PULLDOWN_100K);
    }

    if (!gpio_read(PIN_SIF_MOTION))
    {
        gpio_setup_up_down_resistor(PIN_SIF_MOTION, PM_PIN_PULLDOWN_100K);
    }
}
void  sif_resyn(void)
{
    gpio_write(PIN_SIF_SCL, 1);
    WaitUs(3);
    gpio_write(PIN_SIF_SCL, 0);
    WaitUs(2);
    gpio_write(PIN_SIF_SCL, 1);
    WaitUs(2000);
}


_attribute_ram_code_ void sif_SendByte(u8 data)
{
    u8 i = 0;
    u8 buf = data;

    for (i = 0; i < 8; i++)
    {
        sif_spi_clk_low;
        gpio_write(PIN_SIF_SDA, buf & 0x80);
        DLY_100NS;

        sif_spi_clk_high;
        buf <<= 1;
        DLY_100NS;
    }
}

_attribute_ram_code_ u8 sif_ReadByte()
{
    u8 i = 0;
    int dat = 0;
    for (i = 0; i < 8; i++)
    {
        sif_spi_clk_low;
        dat <<= 1;
        DLY_100NS;

        sif_spi_clk_high;
        DLY_100NS;
        if (get_spi_sda_vaule)
        {
            dat |= 1;
        }
    }
    return dat;
}


_attribute_ram_code_ u8 I2C_PAN3204LL_ReadRegister(u8 cAddr)
{
    u8 dat = 0;

    u8 r = irq_disable();

    sif_spi_sda_output_enable;
    sif_spi_sda_input_disable;
    sif_spi_cs_low;

    CS_DELAY;

    sif_SendByte(cAddr & 0x7f);

    sif_spi_sda_output_disable;// delay 5us
    sif_spi_sda_input_enable;  // delay 15us

    //WaitUs(5);       //this delay is necessary!

    dat = sif_ReadByte();

    CS_DELAY;
    sif_spi_cs_high;

    irq_restore(r);

    return dat;
}

_attribute_ram_code_  void I2C_PAN3204LL_WriteRegister(u8 cAddr, u8 cData)
{
   u8 r = irq_disable();
    gpio_set_output_en(PIN_SIF_SDA, 1);
    gpio_set_input_en(PIN_SIF_SDA, 0);
    sif_spi_cs_low;
    CS_DELAY;
    sif_SendByte((cAddr | 0x80));
    WaitUs(1);
    sif_SendByte(cData);

    CS_DELAY;
    sif_spi_cs_high;

    gpio_set_output_en(PIN_SIF_SDA, 0);
    gpio_set_input_en(PIN_SIF_SDA, 1);


   irq_restore(r);

}

//----------------------------------------------------------------------
// FUNCTION NAME: Sensor3204LL_Optimization_Setting
//
// DESCRIPTION:
//      Do the optimization of the sensor PAN3204LL to consume less current.
//      Also, if need, set a better tracking performance on Critical surfaces.
//
//----------------------------------------------------------------------
void DownloadConfigTable(const unsigned char *ptbl, unsigned int len)
{
    unsigned int i, addr;

    for (i = 0; i < len; i += 2)
    {
        addr = ptbl[0];
        I2C_PAN3204LL_WriteRegister(addr, ptbl[1]);
        ptbl += 2;
    }
}

const unsigned char Config_3212[] =
{
    0x09,  0x5a,
    0x06,  0xa0,
    0x26,  0x34,
    0x09,  0x00,
};


#define Sensor3212_Optimization_Setting()	   DownloadConfigTable(Config_3212, sizeof(Config_3212))


_attribute_ram_code_ int OPTSensor_resync(u32 retry)
{

    for(u8 i=0;i<32;i++)
    {
    	if(((product_id1 = I2C_PAN3204LL_ReadRegister(PRODUCT_ID1)) == CUR_ID1)\
    		&&((product_id2 = I2C_PAN3204LL_ReadRegister(PRODUCT_ID2)) == CUR_ID2))
    	{
    		printf("id1:%x id2:%x NUM:%d\r\n",product_id1,product_id2,i);
    		return 0;
    	}

    	printf("id1:%x id2:%x NUM:%d\r\n",product_id1,product_id2,i);
        gpio_write(PIN_SIF_SCL, 1);
        WaitUs(1000);
        gpio_write(PIN_SIF_SCL, 0);

        WaitUs(3000);
        gpio_write(PIN_SIF_SCL, 1);

    }
    return 1;

}

static inline int sensor_type_identify(unsigned char product_id1,unsigned char product_id2)
{

//	if(product_id1 == 0x30 && product_id2 == 0x02)
//	{
//		sensor_type=SENSOR_PAW3212;
//	}
	if(product_id1 == 0x30 && product_id2 == 0x02)
	{
		sensor_type=SENSOR_PAW3220;
	}
	else if(product_id1 == 0x30 && product_id2 == 0x5a)
	{
		sensor_type=SENSOR_IC8670;
	}
	else if(product_id1 == 0x30 && product_id2 == 0x70)
	{
		sensor_type=SENSOR_PAW3065XY;
	}
	else if(product_id1 == 0x3e && product_id2 == 0x01)
	{
		sensor_type=SENSOR_PAW3610;
	}
	else if(product_id1 == 0x50)
	{
		sensor_type=SENSOR_PAW3311;
	}
	else if(product_id1 == 0x30 && product_id2 == 0xd1)
	{
		sensor_type=SENSOR_PAW3205;
	}
	else
		sensor_type=0;
    return sensor_type;
}

//called when power on, or mouse waked up from deep-sleep
unsigned int OPTSensor_Init(unsigned int poweron)
{
    //sensor_type = analog_read(DEEP_ANA_REG6);
    sif_init();
    if (OPTSensor_resync(32))
    {
        printf("syn clock err\r\n");
    }
    if (poweron)
    {
        //reset sensor would clear all optimization
        I2C_PAN3204LL_WriteRegister(REG_PAN3204LL_CONFIGURATION, CONFIGURATION_RESET);
        WaitUs(1000);
    }
   // product_id3 = I2C_PAN3204LL_ReadRegister(0x60);

    sensor_type = sensor_type_identify(product_id1,product_id2);
    //analog_write(DEEP_ANA_REG6, sensor_type);

    if (sensor_type == SENSOR_PAW3212)
    {
        //Sensor3212_Optimization_Setting();		//PAW3212 do special optimization
#if (MOUSE_DATA_LEN_AAA==6)
        u8 ww = 0;
        for (u8 i = 0; i < 8; i++)
        {
        	 I2C_PAN3204LL_WriteRegister(0x09, 0x5a);
        	 I2C_PAN3204LL_WriteRegister(0x26, 0x34);
        	 I2C_PAN3204LL_WriteRegister(0x09, 0x00);
        	 printf("2 spi\r\n");
        	 I2C_PAN3204LL_WriteRegister(0x09, 0x5a);
        	 I2C_PAN3204LL_WriteRegister(0x06, 0xa0);
        	 //I2C_PAN3204LL_WriteRegister(0x19, 0x04);
        	 I2C_PAN3204LL_WriteRegister(0x0b, 0x40);//20S进入二级睡眠采样频率4*64ms
        	 I2C_PAN3204LL_WriteRegister(0x0c, 0xa0);//20S进入三级睡眠采样频率10*64ms
        	 I2C_PAN3204LL_WriteRegister(0x09, 0x00);
            ww = I2C_PAN3204LL_ReadRegister(0x19);
            if (ww == 0x04)
                break;
        }
#endif
    }
    else if(sensor_type == SENSOR_PAW3220)
    {
    	 I2C_PAN3204LL_WriteRegister(0x09, 0x5A);
    	 I2C_PAN3204LL_WriteRegister(0x26, 0x34);
    	 I2C_PAN3204LL_WriteRegister(0x09, 0x00);
    	 printf("2 spi\r\n");
    	 I2C_PAN3204LL_WriteRegister(0x09, 0x5A);
    	 I2C_PAN3204LL_WriteRegister(0x0a, 0x87);
    	 I2C_PAN3204LL_WriteRegister(0x0D, 0x1A);
    	 I2C_PAN3204LL_WriteRegister(0x0E, 0x1B);
    	 I2C_PAN3204LL_WriteRegister(0x2B, 0x6C);
    	 I2C_PAN3204LL_WriteRegister(0x30, 0x2E);
    	 I2C_PAN3204LL_WriteRegister(0x32, 0x0F);
    	 I2C_PAN3204LL_WriteRegister(0x35, 0x8C);
    	 I2C_PAN3204LL_WriteRegister(0x36, 0x32);
    	 I2C_PAN3204LL_WriteRegister(0x3E, 0x26);
    	 I2C_PAN3204LL_WriteRegister(0x5C, 0xD6);
    	 I2C_PAN3204LL_WriteRegister(0x7F, 0x01);
    	 I2C_PAN3204LL_WriteRegister(0x00, 0x40);
    	 I2C_PAN3204LL_WriteRegister(0x06, 0x28);
    	 I2C_PAN3204LL_WriteRegister(0x07, 0x08);
    	 I2C_PAN3204LL_WriteRegister(0x16, 0x18);
    	 I2C_PAN3204LL_WriteRegister(0x1B, 0x4C);
    	 I2C_PAN3204LL_WriteRegister(0x36, 0x88);
    	 I2C_PAN3204LL_WriteRegister(0x3A, 0x57);
    	 I2C_PAN3204LL_WriteRegister(0x3B, 0x34);
    	 I2C_PAN3204LL_WriteRegister(0x41, 0x22);
    	 I2C_PAN3204LL_WriteRegister(0x42, 0x6D);
    	 I2C_PAN3204LL_WriteRegister(0x43, 0x82);
    	 I2C_PAN3204LL_WriteRegister(0x44, 0x6D);
    	 I2C_PAN3204LL_WriteRegister(0x45, 0x82);
    	 I2C_PAN3204LL_WriteRegister(0x46, 0x22);
    	 I2C_PAN3204LL_WriteRegister(0x47, 0x7C);
    	 I2C_PAN3204LL_WriteRegister(0x48, 0x82);
    	 I2C_PAN3204LL_WriteRegister(0x49, 0x7C);
    	 I2C_PAN3204LL_WriteRegister(0x4A, 0x84);
    	 I2C_PAN3204LL_WriteRegister(0x55, 0x10);
    	 I2C_PAN3204LL_WriteRegister(0x5F, 0x04);
    	 I2C_PAN3204LL_WriteRegister(0x60, 0x02);
    	 I2C_PAN3204LL_WriteRegister(0x62, 0x5C);
    	 I2C_PAN3204LL_WriteRegister(0x64, 0x43);
    	 I2C_PAN3204LL_WriteRegister(0x65, 0x54);
    	 I2C_PAN3204LL_WriteRegister(0x67, 0x93);
    	 I2C_PAN3204LL_WriteRegister(0x68, 0x15);
    	 I2C_PAN3204LL_WriteRegister(0x71, 0x2C);
    	 I2C_PAN3204LL_WriteRegister(0x72, 0x40);
    	 I2C_PAN3204LL_WriteRegister(0x79, 0x08);
    	 I2C_PAN3204LL_WriteRegister(0x7F, 0x00);
    	 I2C_PAN3204LL_WriteRegister(0x2B, 0x6D);
    	 I2C_PAN3204LL_WriteRegister(0x09, 0x00);
    }
    else if(sensor_type == SENSOR_IC8670 || sensor_type == SENSOR_PAW3065XY)
    {

    }
    else if(sensor_type == SENSOR_PAW3610) {
   	u8 dd = 0;
		for (u8 i = 0; i < 8; i++)
		{
			I2C_PAN3204LL_WriteRegister(0x2D, 0x00);
			WaitMs(15);
			I2C_PAN3204LL_ReadRegister(0x2D);
			//���
			I2C_PAN3204LL_ReadRegister(0x02);
			I2C_PAN3204LL_ReadRegister(0x03);
			I2C_PAN3204LL_ReadRegister(0x04);
			I2C_PAN3204LL_ReadRegister(0x05);

			I2C_PAN3204LL_WriteRegister(0x11, 0x0d);
			I2C_PAN3204LL_WriteRegister(0x1B, 0x04);
			I2C_PAN3204LL_WriteRegister(0x1C, 0x04);
			I2C_PAN3204LL_WriteRegister(0x1D, 0x0F);

			dd = I2C_PAN3204LL_ReadRegister(0x11);
			if(dd == 0x0d)
				break;
		}
    }
    else if(sensor_type == SENSOR_PAW3205)
    {
    	I2C_PAN3204LL_WriteRegister(0x09, 0x5A);
    	I2C_PAN3204LL_WriteRegister(0x28, 0xB4);
    	I2C_PAN3204LL_WriteRegister(0x0D, 0x0A);
    	I2C_PAN3204LL_WriteRegister(0x1B, 0x35);
    	I2C_PAN3204LL_WriteRegister(0x1D, 0xDB);
    	I2C_PAN3204LL_WriteRegister(0x29, 0x46);
    	I2C_PAN3204LL_WriteRegister(0x2A, 0x96);
    	I2C_PAN3204LL_WriteRegister(0x2B, 0x8C);
    	I2C_PAN3204LL_WriteRegister(0x2C, 0x6E);
    	I2C_PAN3204LL_WriteRegister(0x2D, 0x64);
    	I2C_PAN3204LL_WriteRegister(0x38, 0x5F);
    	I2C_PAN3204LL_WriteRegister(0x39, 0x0F);
    	I2C_PAN3204LL_WriteRegister(0x3A, 0x32);
    	I2C_PAN3204LL_WriteRegister(0x3B, 0x47);
    	I2C_PAN3204LL_WriteRegister(0x42, 0x10);
    	I2C_PAN3204LL_WriteRegister(0x43, 0x09);
    	I2C_PAN3204LL_WriteRegister(0x54, 0x2E);
    	I2C_PAN3204LL_WriteRegister(0x55, 0xF2);
    	I2C_PAN3204LL_WriteRegister(0x61, 0xF4);
    	I2C_PAN3204LL_WriteRegister(0x63, 0x70);
    	I2C_PAN3204LL_WriteRegister(0x75, 0x52);
    	I2C_PAN3204LL_WriteRegister(0x76, 0x41);
    	I2C_PAN3204LL_WriteRegister(0x77, 0xED);
    	I2C_PAN3204LL_WriteRegister(0x78, 0x23);
    	I2C_PAN3204LL_WriteRegister(0x79, 0x46);
    	I2C_PAN3204LL_WriteRegister(0x7A, 0xE5);
    	I2C_PAN3204LL_WriteRegister(0x7C, 0x48);
    	I2C_PAN3204LL_WriteRegister(0x7D, 0x80);
    	I2C_PAN3204LL_WriteRegister(0x7E, 0x77);
    	I2C_PAN3204LL_WriteRegister(0x7F, 0x01);
    	I2C_PAN3204LL_WriteRegister(0x0B, 0x00);
    	I2C_PAN3204LL_WriteRegister(0x7F, 0x00);
    	I2C_PAN3204LL_WriteRegister(0x09, 0x00);
    	I2C_PAN3204LL_WriteRegister(0x06, 0x01);
    }
    printf("sensor_type:%d\r\n",sensor_type);
    return sensor_type;
}

unsigned int optical_status ;
u8 u8temp[12] = {0};
s16 mx, my;
_attribute_ram_code_ unsigned int OPTSensor_motion_report(u32 no_overflow)
{
    optical_status = 0;
    int reg_x, reg_y;

    if(sensor_type == SENSOR_PAW3311)
    {
    	optical_status = I2C_PAN3204LL_ReadRegister(0x02);
        if (optical_status)
        {
        	u8temp[2] = I2C_PAN3204LL_ReadRegister(0x03);
        	u8temp[3] = I2C_PAN3204LL_ReadRegister(0x04);
        	u8temp[4] = I2C_PAN3204LL_ReadRegister(0x05);
        	u8temp[5] = I2C_PAN3204LL_ReadRegister(0x06);
        	mx = (((u16)u8temp[3] << 8) | u8temp[2]);
        	my = (((u16)u8temp[5] << 8) | u8temp[4]);
        	ms_data.x = mx ;
        	ms_data.y = my ;
        	 return 1;
        }
        else
        	return 0;
    }

    optical_status = I2C_PAN3204LL_ReadRegister(REG_MOTION_STATUS);

    if ((optical_status & MOTION_STATUS_MOT)  \
            || ((optical_status & MOTION_STATUS_DXOVF) || (optical_status & MOTION_STATUS_DYOVF)))
    {
    	reg_x = I2C_PAN3204LL_ReadRegister(REG_PAN3204LL_DELTA_X);	// DIRECTION_CLOCK_12 X
    	reg_y = I2C_PAN3204LL_ReadRegister(REG_PAN3204LL_DELTA_Y);	// DIRECTION_CLOCK_12 Y
    	if (sensor_type == SENSOR_PAW3220 || sensor_type == SENSOR_PAW3212 || sensor_type == SENSOR_IC8670 ||
    		sensor_type == SENSOR_PAW3065XY || sensor_type == SENSOR_PAW3205)
        {
#if (MOUSE_DATA_LEN_AAA==6)
            u8 delta_xy_high = I2C_PAN3204LL_ReadRegister(0x12);
            s16 x, y;
            x = reg_x | ((delta_xy_high & 0xF0) << 4);
            y = reg_y | ((delta_xy_high & 0x0F) << 8);

            x = x * 16;
            y = y * 16;
            ms_data.x = x / 16;
            ms_data.y = y / 16;

#else
            ms_data.x = reg_x;
            ms_data.y = reg_y;
#endif

        }
    	else if(sensor_type == SENSOR_PAW3610)
    	{
    		u8 xyh = I2C_PAN3204LL_ReadRegister(0x05);
    		//sif_spi_cs_high;

    		s16 x, y;
    	    x = reg_x | ((xyh & 0xF0) << 4);
    	    y = reg_y | ((xyh & 0x0F) << 8);

    	    x = x * 16;
    	    y = y * 16;
    	    ms_data.x = x / 16;
    	    ms_data.y = y / 16;

    	}

        if (reg_x == 0x80)
            reg_x = 0x81;
        if (reg_y == 0x80)
            reg_y = 0x81;

        if (optical_status & MOTION_STATUS_DXOVF)
            reg_x = ((signed char)reg_x >= 0) ? 0x81 : 0x7f; //x overflow, current<0,0x7f, current>0, 0xff

        if (optical_status & MOTION_STATUS_DYOVF)
            reg_y = ((signed char)reg_y >= 0) ? 0x81 : 0x7f; //y overflow, current<0,0x7f, current>0, 0xff

        return 1;
    }
    return 0;
}


// Must clear SLP_ENH bit in the OPERATION_MODE register before using Power-Down mode.
void OPTSensor_Shutdown(void)
{
	sensor_gpio_powerDownConfig();
}

const u8 paw3212_dpi_tbl[] =
{
    21, 			// cpi_800 =  21*38 = 798, step = 38
    32, 			// cpi_1200 = 32*38 = 1216
    42, 			// cpi_1600 = 42*38 = 1596
    63, 			// cpi_2400 = 63*38 = 2394

};

const u8 paw3220_dpi_tbl[5][2] =
{
    {20, 22},			// cpi_800 =  20*40 = 800, step = 40  cpi_800 =  22*37 = 814, step = 37
    {30, 32},			// cpi_1200 = 30*40 = 1200  cpi_1200 = 32*37 = 1184
    {40, 43},			// cpi_1600 = 40*40 = 1600  cpi_1600 = 43*37 = 1591
    {60, 49},			// cpi_2400 = 63*40 = 2400  cpi_1800 = 49*37 = 1813
	{100 ,108},			// cpi_4000 = 100*40 = 4000 cpi_4000 = 108*37 = 3996

};

void sensor_dpi_set(u8 dpi)
{
    u8 cnt = 0;
    printf("dpi:%d\r\n",dpi);
    for (u8 i = 0; i < 8; i++)
    {
        u8	reg_1 = 0, reg_2 = 0;
        if (dpi < 4)
        	cnt = dpi;
        else
        	cnt = 3;

//        if (sensor_type == SENSOR_PAW3212)
//        {
//            I2C_PAN3204LL_WriteRegister(REG_PAW3212_CPI_X, paw3212_dpi_tbl[cnt]);
//            I2C_PAN3204LL_WriteRegister(REG_PAW3212_CPI_Y, paw3212_dpi_tbl[cnt]);
//            reg_1 = I2C_PAN3204LL_ReadRegister(REG_PAW3212_CPI_X);
//            reg_2 = I2C_PAN3204LL_ReadRegister(REG_PAW3212_CPI_Y);
//            if ((reg_1 == reg_2) && (reg_2 == paw3212_dpi_tbl[cnt]))
//            {
//            	printf("dpi success:%d\r\n",reg_1);
//                return;
//            }
//        }
        if (sensor_type == SENSOR_PAW3220)
        {
            I2C_PAN3204LL_WriteRegister(REG_PAW3212_CPI_X, paw3220_dpi_tbl[cnt][0]);
            I2C_PAN3204LL_WriteRegister(REG_PAW3212_CPI_Y, paw3220_dpi_tbl[cnt][1]);

            reg_1 = I2C_PAN3204LL_ReadRegister(REG_PAW3212_CPI_X);
            reg_2 = I2C_PAN3204LL_ReadRegister(REG_PAW3212_CPI_Y);
            printf("x:%d,y:%d\r\n",reg_1,reg_2);
            if ((reg_1 == paw3220_dpi_tbl[cnt][0]) && (reg_2 == paw3220_dpi_tbl[cnt][1]))
            {
            	printf("dpi:%d\r\n",reg_1);
                return;
            }
            else{
            	printf("err x:%d,y:%d\r\n",reg_1,reg_2);

            }
        }
        else if(sensor_type == SENSOR_IC8670)
        {
        	I2C_PAN3204LL_WriteRegister(0x06,cnt | 0x04);
        	return;
        }
        else if(sensor_type == SENSOR_PAW3205 || sensor_type == SENSOR_PAW3065XY)
        {
        	I2C_PAN3204LL_WriteRegister(0x06,cnt);
        	return;
        }
    }
}

void app_dpi_set(u8 *p_data, u8 len)
{
	if(p_data[3] == 0x15)
		my_dpi=0;
	else if(p_data[3] == 0x20)
		my_dpi=1;
	else if(p_data[3] == 0x2a)
		my_dpi=2;
	else if(p_data[3] == 0x3f)
		my_dpi=3;
	else
		my_dpi=p_data[3];
	if (fun_mode == RF_1M_BLE_MODE )
		flash_dpi_info.bt_dpi=my_dpi;
	if (fun_mode == RF_1M_BLE2_MODE)
			flash_dpi_info.bt2_dpi=my_dpi;
	else if(fun_mode == RF_2M_2P4G_MODE)
		flash_dpi_info.d24g_dpi=my_dpi;
	else
		flash_dpi_info.usb_dpi=my_dpi;
	sensor_dpi_set(my_dpi);
	flash_dpi_info.idx += 4;
	flash_write_page(MOUSE_DPI_ADDR + flash_dpi_info.idx, 4, (u8 *)&flash_dpi_info.bt_dpi);
}

void btn_dpi_set()
{
    u8 dpi = 0;
    u8 max_cnt = 4;

    if (sensor_type == SENSOR_PAW3212)
    {
        max_cnt = 4;
    }
    if (fun_mode == RF_1M_BLE_MODE )
    {
        flash_dpi_info.bt_dpi++;
        if (flash_dpi_info.bt_dpi >= max_cnt)
        {
            flash_dpi_info.bt_dpi = 0;
        }
        dpi = flash_dpi_info.bt_dpi;
    }
    if ( fun_mode == RF_1M_BLE2_MODE )
        {
            flash_dpi_info.bt2_dpi++;
            if (flash_dpi_info.bt2_dpi >= max_cnt)
            {
                flash_dpi_info.bt2_dpi = 0;
            }
            dpi = flash_dpi_info.bt2_dpi;
        }
    else if(fun_mode == RF_2M_2P4G_MODE )
    {
        flash_dpi_info.d24g_dpi++;
        if (flash_dpi_info.d24g_dpi >= max_cnt)
        {
            flash_dpi_info.d24g_dpi = 0;
        }
        dpi = flash_dpi_info.d24g_dpi;
    }
    else {
    	flash_dpi_info.usb_dpi++;
    	        if (flash_dpi_info.usb_dpi >= max_cnt)
    	        {
    	            flash_dpi_info.usb_dpi = 0;
    	        }
    	        dpi = flash_dpi_info.usb_dpi;
    }

    sensor_dpi_set(dpi);
	device_key_send(0x2e);
    flash_dpi_info.idx += 4;
    flash_write_page(MOUSE_DPI_ADDR + flash_dpi_info.idx, 4, (u8 *)&flash_dpi_info.bt_dpi);

}

void check_sensor_dircet(u8 sensor_dir)
{
    s16 temp;
    {
        if (sensor_dir == SENSOR_DIRECTION_CLOCK_3)
        {
            temp = ms_data.y;
            ms_data.y = ms_data.x;
            ms_data.x = temp;
        }
        else if (sensor_dir == SENSOR_DIRECTION_CLOCK_6)
        {
            ms_data.x = -ms_data.x;
        }
        else if (sensor_dir == SENSOR_DIRECTION_CLOCK_9)
        {
            temp = ms_data.y;
            ms_data.y = -ms_data.x;
            ms_data.x = -temp;
        }
        else if (sensor_dir == SENSOR_DIRECTION_CLOCK_12)
        {
            ms_data.y = -ms_data.y;
        }
    }

}

#endif

