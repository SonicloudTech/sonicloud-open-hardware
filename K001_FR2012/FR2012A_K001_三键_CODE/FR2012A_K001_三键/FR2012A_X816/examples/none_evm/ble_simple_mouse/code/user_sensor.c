#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *sensor_tag = "sensor";

#define sensor_sclk_set_output()        (SENSOR_SCLK_DIR)  &= ~(SENSOR_SCLK_BITS)
#define sensor_sclk_cpu_set()           (SENSOR_SCLK_DATA) |= (SENSOR_SCLK_BITS)
#define sensor_sclk_cpu_clr()           (SENSOR_SCLK_DATA) &= ~(SENSOR_SCLK_BITS)
#define sensor_sclk_pmu_set()           pmu_set_gpio_value(SENSOR_SCLK_PORT, SENSOR_SCLK_BITS, 1)
#define sensor_sclk_pmu_clr()           pmu_set_gpio_value(SENSOR_SCLK_PORT, SENSOR_SCLK_BITS, 0)
    
#define sensor_sdio_set_output()        (SENSOR_SDIO_DIR)  &= ~(SENSOR_SDIO_BITS)
#define sensor_sdio_set_input()	        (SENSOR_SDIO_DIR)  |= (SENSOR_SDIO_BITS)
#define sensor_sdio_cpu_set()           (SENSOR_SDIO_DATA) |= (SENSOR_SDIO_BITS)
#define sensor_sdio_cpu_clr()           (SENSOR_SDIO_DATA) &= ~(SENSOR_SDIO_BITS)
#define sensor_sdio_read()              (SENSOR_SDIO_DATA) & (SENSOR_SDIO_BITS)
#define sensor_sdio_pmu_set()           pmu_set_gpio_value(SENSOR_SDIO_PORT, SENSOR_SDIO_BITS, 1)
#define sensor_sdio_pmu_clr()           pmu_set_gpio_value(SENSOR_SDIO_PORT, SENSOR_SDIO_BITS, 0)

#define sensor_cs_pmu_set()             //pmu_set_gpio_value(SENSOR_NCS_PORT, SENSOR_NCS_BITS, 1);
#define sensor_cs_pmu_clr()             //pmu_set_gpio_value(SENSOR_NCS_PORT, SENSOR_NCS_BITS, 0);

/* 延时函数 */
#define sensor_delay()                  //__nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop(); // 48M时钟下SPI不加延时,约为1.38MHz
#define sync_delay_1ms()                for (uint16_t i = 0; i < 0x2f00; i++); // 48M时钟下约1ms
#define sync_delay_1us()                for (uint8_t i = 0; i < 0x09; i++);    // 48M时钟下约1us

/* 寄存器定义 */
#define PRODUCT_ID1_REG                 0x00
#define PRODUCT_ID2_REG                 0x01
#define MOTION_STATUS_REG               0x02
#define DELTA_X_REG                     0x03
#define DELTA_Y_REG                     0x04
//#define OPERATION_MODE_REG              0x05
#define CONFIGURATION_REG               0x06
#define WRITE_PROTECT_REG               0x09
//#define SLEEP1_SETTING_REG              0x0A
//#define SLEEP2_SETTING_REG              0x0B
//#define SLEEP3_SETTING_REG              0x0C
#define CPI_X_REG                       0x0D
#define CPI_Y_REG                       0x0E
#define DELTA_XY_HI_REG                 0x12
//#define IQC_REG                         0x13
//#define SHUTTER_REG                     0x14
//#define FRAME_AVG_REG                   0x17
#define MOUSE_OPTION_REG                0x19

/* SiGma */
#define SG_PRODUCT_ID3_REG              0x7A
#define SG_WRITE_PROTECT_REG            0x7F

#define SG8670_CPI_X_REG                0x6E
#define SG8670_CPI_Y_REG                0x6F

#define SG8925_CPI_MODE_REG             0x67
#define SG8925_CPI_H_REG                0x0D
#define SG8925_CPI_L_REG                0x0E

#define S203_ID3                        0x49

/* Convert deltas to x and y */
#define SENSOR_DELTA_X(xy_high, x_low)	expand_s12((((xy_high) & 0xF0) << 4) | (x_low))
#define SENSOR_DELTA_Y(xy_high, y_low)	expand_s12((((xy_high) & 0x0F) << 8) | (y_low))

const char * sensor_type_str[SENSOR_MAX] =
{
    "UNKNOW",
    "PAW3205",
    "PAW3212",
    "PAW3065",
    "PAW3065XY",
    "KA8",
    "KA8G2",
    "KA5857",
    "PAW3395",
    "SG8670",
    "SG8925",
};

const uint8_t SENSOR_PID_TABLE[SENSOR_MAX][3] =
{
    {0x00, 0x00, 0x00},    // UNKNOWN
    {0x30, 0xD1, 0x00},    // PAW3205
    {0x30, 0x02, 0x00},    // PAW3212
    {0x00, 0x00, 0x00},    // PAW3065
    {0x00, 0x00, 0x00},    // PAW3065XY
    {0x00, 0x00, 0x00},    // KA8
    {0x58, 0x59, 0x00},    // KA8G2
    {0x58, 0x57, 0x00},    // KA5857
    {0x00, 0x00, 0x00},    // PAW3395
    {0x30, 0x5A, 0xC2},    // SG8670
    {0x30, 0x02, 0xC0},    // SG8925
};

/*
Recommended range : SENSOR_DPI_TABLE[x][0] ~ SENSOR_DPI_TABLE[x][1]
Target CPI = SENSOR_DPI_TABLE[x][2] * CPI_X
*/
const uint8_t SENSOR_DPI_TABLE[SENSOR_MAX][3] =
{
    {0},          // UNKNOWN
    {0, 127, 23},          // PAW3205
    {21, 63, 38}, // PAW3212
    {0},          // PAW3065
    {0},          // PAW3065XY
    {0},          // KA8
    {14, 67, 60}, // KA8G2
    {16, 63, 38}, // KA5857
    {0},          // PAW3395
    {0, 127, 23}, // SG8670
    {0, 131, 38}, // SG8925
};

const uint8_t SENSOR_DPI_LEVEL_TABLE[SENSOR_MAX][4] = 
{
    {0},            // UNKNOWN
    {0},            // PAW3205
    {21, 32, 42,63},   // PAW3212
    {0},            // PAW3065
    {0},            // PAW3065XY
    {0},            // KA8
    {14, 40, 66},   // KA8G2
    {16, 32, 63},   // KA5857
		{0}, 
		{0}, 
		{0}, 
};

static int16_t expand_s12(int16_t x)
{
	/* Left shifting of negative values is undefined behavior, so we cannot
	 * depend on automatic integer promotion (it will convert int16_t to int).
	 * To expand sign we cast s16 to unsigned int and left shift it then
	 * cast it to signed integer and do the right shift. Since type is
	 * signed compiler will perform arithmetic shift. This last operation
	 * is implementation defined in C but defined in the compiler's
	 * documentation and common for modern compilers and CPUs.
	 */
	return ((signed int)((unsigned int)x << 20)) >> 20;
}

/************************************************************************************************************************
* 函数名称: sensor_sync_clk
* 功能说明: 用于不带NCS管脚下的Sensor时钟同步
* 输 入: 无
* 输 出: 无
* 注意事项: 无
************************************************************************************************************************/
void sensor_sync_clk(void)
{
    sensor_sclk_cpu_clr();
    for (uint8_t i = 0; i < 10; i++) sync_delay_1ms();
    sensor_sclk_cpu_set();
    for (uint8_t i = 0; i < 30; i++) sync_delay_1ms();
}

void sensor_sync_sdio(void)
{
    sensor_sdio_cpu_clr();
    for (uint8_t i = 0; i < 10; i++) sync_delay_1ms();
    sensor_sdio_cpu_set();
    for (uint8_t i = 0; i < 30; i++) sync_delay_1ms();
}

/************************************************************************************************************************
* 函数名称: sensor_read_byte
* 功能说明: 读取sensor一个字节的数据
* 输 入: 无
* 输 出: uint8_t 返回的数据
* 注意事项: 无
************************************************************************************************************************/
__attribute__((section("ram_code"))) static uint8_t sensor_read_byte(void)
{
	uint8_t data;
    
	sensor_sdio_set_input();
	for (uint8_t i = 0; i < 8; i++)
	{
		sensor_sclk_cpu_clr();
		sensor_delay();
		sensor_sclk_cpu_set();
		data <<= 1;
		if (sensor_sdio_read())
			data |= 0x01;
		else
			data &= 0xfe;
		sensor_delay();
	}

	return data;
}

/************************************************************************************************************************
* 函数名称: sensor_write_byte
* 功能说明: 向sensor写一个字节的数据
* 输 入: uint8_t data	写入的数据
* 输 出: 无
* 注意事项: 无
************************************************************************************************************************/
__attribute__((section("ram_code"))) static void sensor_write_byte(uint8_t data)
{
	sensor_sdio_set_output();
	for (uint8_t i = 0; i < 8; i++)
	{
		if (data & 0x80)
			sensor_sdio_cpu_set();
		else
			sensor_sdio_cpu_clr();
		data <<= 1;
		sensor_sclk_cpu_clr();
		sensor_delay();
		sensor_sclk_cpu_set();
		sensor_delay();
	}
}

/************************************************************************************************************************
* 函数名称: sensor_write_reg
* 功能说明: 向sensor写寄存器
* 输 入: uint8_t reg_addr 寄存器地址		uint8_t data 写入的数据
* 输 出: 无
* 注意事项: 无
************************************************************************************************************************/
__attribute__((section("ram_code"))) static void sensor_write_reg(uint8_t reg_addr, uint8_t data)
{
    sensor_cs_pmu_clr();
	sensor_write_byte(reg_addr | 0x80);
	sensor_write_byte(data);
    sensor_cs_pmu_set();
}

/************************************************************************************************************************
* 函数名称: sensor_read_reg
* 功能说明: 读取sensor寄存器的数据
* 输 入: uint8_t reg_addr 寄存器地址		uint8_t* p_data	寄存器数据
* 输 出: 无
* 注意事项: 无
************************************************************************************************************************/
__attribute__((section("ram_code"))) static void sensor_read_reg(uint8_t reg_addr, uint8_t* p_data)
{
    sensor_cs_pmu_clr();
	sensor_write_byte(reg_addr);
	*p_data = sensor_read_byte();
    sensor_cs_pmu_set();
}

/************************************************************************************************************************
* 函数名称: sensor_gpio_cpu_init
* 功能说明: 初始化sensor管脚到CPU
* 输 入: 无
* 输 出: 无
* 注意事项: 先配置好IO状态，再切换控制域
************************************************************************************************************************/
__attribute__((section("ram_code"))) void sensor_gpio_cpu_init(void)
{
    __SYSTEM_GPIO_CLK_ENABLE();
	
	
		GPIO_InitTypeDef GPIO_Handle;
    
    GPIO_Handle.Pin = GPIO_PIN_6;
    GPIO_Handle.Mode = GPIO_MODE_OUTPUT_PP;
    gpio_init(GPIO_C, &GPIO_Handle);
    gpio_write_pin(GPIO_C, GPIO_PIN_6, GPIO_PIN_CLEAR);
	
    pmu_set_pin_to_CPU(GPIO_PORT_C, (1 << GPIO_BIT_6));
	
    sensor_sdio_set_output();
    sensor_sdio_cpu_set();
    
    pmu_set_pin_to_CPU(SENSOR_SDIO_PORT, SENSOR_SDIO_BITS);
		
}

/************************************************************************************************************************
* 函数名称: sensor_gpio_pmu_init
* 功能说明: 初始化sensor管脚到PMU
* 输 入: 无
* 输 出: 无
* 注意事项: 先配置好IO状态，再切换控制域
************************************************************************************************************************/
__attribute__((section("ram_code"))) void sensor_gpio_pmu_init(void)
{
	pmu_set_pin_dir(SENSOR_SCLK_PORT, SENSOR_SCLK_BITS, GPIO_DIR_OUT);
	pmu_set_pin_pull(SENSOR_SCLK_PORT, SENSOR_SCLK_BITS, GPIO_PULL_NONE);
    
  pmu_set_pin_dir(SENSOR_SDIO_PORT, SENSOR_SDIO_BITS, GPIO_DIR_IN);
	pmu_set_pin_pull(SENSOR_SDIO_PORT, SENSOR_SDIO_BITS, GPIO_PULL_NONE);
    
    sensor_sclk_pmu_set();
    //sensor_sdio_pmu_set();

    pmu_set_pin_to_PMU(SENSOR_SCLK_PORT, SENSOR_SCLK_BITS);
    pmu_set_pin_to_PMU(SENSOR_SDIO_PORT, SENSOR_SDIO_BITS);
}

/************************************************************************************************************************
* 函数名称: sensor_check_id
* 功能说明: 用于不带NCS管脚下的Sensor时钟同步
* 输 入: 无
* 输 出: true:读取成功 false:读取失败
* 注意事项: 该函数不能用于刚上电时读取ID！！该函数主要用于重新同步时钟可能无效的情况作一个补充
************************************************************************************************************************/
static bool sensor_check_id(void)
{
    uint8_t sensor_id1 = 0;
    
    for (uint8_t i = 0; i < 32; i++)
    {
        sensor_sync_clk();
        sensor_read_reg(PRODUCT_ID1_REG, &sensor_id1);
        if (sensor_id1 == SENSOR_PID_TABLE[device_param.sensor_model][0])
            return true;
        LOG_INFO(sensor_tag, "sensor_id1 err: 0x%02x\r\n", sensor_id1);
        sync_delay_1ms();
    }
    
    return false;
}

/************************************************************************************************************************
* 函数名称: sensor_dpi_init
* 功能说明: 设置Sensor dpi
* 输 入: uint8_t dpi  设定的dpi
* 输 出: 无
* 注意事项: 无
************************************************************************************************************************/
void sensor_dpi_init(uint16_t dpi)
{
    /* 如果定时器没有关闭睡眠，则每次定时器唤醒都需要重新初始化GPIO */
    if (system_nosleep_evt_get(SYSTEM_NOSLEEP_TIMER0) == false) sensor_gpio_cpu_init();


	if(device_param.sensor_model == PAW3212) {
	
		 sensor_write_reg(CPI_X_REG, dpi/SENSOR_DPI_TABLE[device_param.sensor_model][2]);
    sensor_write_reg(CPI_Y_REG, dpi/SENSOR_DPI_TABLE[device_param.sensor_model][2]);
    printf("[sensosor]dpi set:%d\r\n", dpi);
	} 
   else if(device_param.sensor_model == SG8670)
    {
        sensor_write_reg(WRITE_PROTECT_REG, 0x5A);
        sensor_write_reg(SG_WRITE_PROTECT_REG, 0x26);
        
        sensor_write_reg(0x7E, 0x00);
        sensor_write_reg(SG8670_CPI_X_REG, 0x80 | (dpi/SENSOR_DPI_TABLE[device_param.sensor_model][2]));
        sensor_write_reg(SG8670_CPI_Y_REG, dpi/SENSOR_DPI_TABLE[device_param.sensor_model][2]);
        
        sensor_write_reg(WRITE_PROTECT_REG, 0x00);
        sensor_write_reg(SG_WRITE_PROTECT_REG, 0x00);
    }
    else if (device_param.sensor_model == SG8925)
    {
        sensor_write_reg(WRITE_PROTECT_REG, 0x5A);
        sensor_write_reg(SG_WRITE_PROTECT_REG, 0xA7);
        
        sensor_write_reg(SG8925_CPI_MODE_REG, 0x13);
        sensor_write_reg(SG8925_CPI_H_REG, ((dpi & 0xff00) >> 8) & 0xff);
        sensor_write_reg(SG8925_CPI_L_REG, ((dpi & 0x00ff) >> 0) & 0xff);
        
        sensor_write_reg(WRITE_PROTECT_REG, 0x00);
        sensor_write_reg(SG_WRITE_PROTECT_REG, 0x00);
    }
    else
    {
        sensor_write_reg(WRITE_PROTECT_REG, 0x5A);
        
        sensor_write_reg(CPI_X_REG, dpi/SENSOR_DPI_TABLE[device_param.sensor_model][2]);
        sensor_write_reg(CPI_Y_REG, dpi/SENSOR_DPI_TABLE[device_param.sensor_model][2]);
        
        sensor_write_reg(WRITE_PROTECT_REG, 0x00);
    }
    user_data.dpi = dpi;
    printf("dpi set:%d\r\n", dpi);

    /* 如果定时器没有关闭睡眠，则每次睡眠前需要稳定电平 */
    if (system_nosleep_evt_get(SYSTEM_NOSLEEP_TIMER0) == false) sensor_gpio_pmu_init();
}

void btn_dpi_set(void)
{
	user_data.dpi++;
	 if (user_data.dpi >5)
				 user_data.dpi = 0;
	sensor_dpi_init(user_data.dpi);
}

/************************************************************************************************************************
* 函数名称: user_sensor_err_check
* 功能说明: 防止静电将Sensor的寄存器打乱，这里封装一个监测函数
* 输 入: 无
* 输 出: 无
* 注意事项: 无
************************************************************************************************************************/
void user_sensor_err_check(void)
{
		uint8_t sensor_id1 = 0;
    uint8_t sensor_id2 = 0;
    sensor_read_reg(PRODUCT_ID1_REG, &sensor_id1);
		sensor_read_reg(PRODUCT_ID2_REG, &sensor_id2);
		
		LOG_INFO(sensor_tag, "sensor id: 0x%02X 0x%02X\r\n", sensor_id1, sensor_id2);
}




/************************************************************************************************************************
* 函数名称: sensor_init
* 功能说明: 初始化sensor
* 输 入: void
* 输 出: 1:初始化成功  0:初始化失败
* 注意事项: 无
************************************************************************************************************************/
uint8_t user_sensor_init(void)
{
   uint8_t sensor_id1 = 0;
    uint8_t sensor_id2 = 0;
    uint8_t sensor_id3 = 0;
sensor_gpio_pmu_init();
	
    		// MOTSWK PIN
	pmu_port_wakeup_func_set(SENSOR_MOTSWK_PORT, SENSOR_MOTSWK_BITS);
	pmu_set_pin_pull(SENSOR_MOTSWK_PORT, SENSOR_MOTSWK_BITS, GPIO_PULL_NONE);	
    // NCS PIN
    #ifdef SENSOR_NCS_BITS
    pmu_set_pin_to_PMU(SENSOR_NCS_PORT, SENSOR_NCS_BITS);
	pmu_set_pin_dir(SENSOR_NCS_PORT, SENSOR_NCS_BITS, GPIO_DIR_OUT);
	pmu_set_pin_pull(SENSOR_NCS_PORT, SENSOR_NCS_BITS, GPIO_PULL_NONE);
    pmu_set_gpio_value(SENSOR_NCS_PORT, SENSOR_NCS_BITS, 0);
    #endif

    sensor_gpio_cpu_init();
	for (uint8_t j = 0; j < 64; j++)
    {
    sensor_sync_clk();
		//sensor_sync_sdio();

	sensor_read_reg(PRODUCT_ID1_REG, &sensor_id1);
    sensor_read_reg(PRODUCT_ID2_REG, &sensor_id2);
	//  printf("sensor id: 0x%02X 0x%02X 0x%02X\r\n", sensor_id1, sensor_id2, sensor_id3);
    // SiGma Sensor
    if (((sensor_id1 == 0x30) && (sensor_id2 == 0x5A)) || ((sensor_id1 == 0x30) && (sensor_id2 == 0x02)))
    {
        sensor_read_reg(SG_PRODUCT_ID3_REG, &sensor_id3);
    }
    printf("sensor id: 0x%02X 0x%02X 0x%02X\r\n", sensor_id1, sensor_id2, sensor_id3);
    
    for (uint8_t i = 0; i < SENSOR_MAX; i++)
    {
        if (sensor_id1 == SENSOR_PID_TABLE[i][0] && sensor_id2 == SENSOR_PID_TABLE[i][1] && sensor_id3 == SENSOR_PID_TABLE[i][2])
        {
            LOG_INFO(sensor_tag, "model: %s\r\n", sensor_type_str[i]);
             device_param.sensor_model = i;
            
           if(device_param.sensor_model == PAW3205) {

								sensor_write_reg(WRITE_PROTECT_REG, 0x5A);
                sensor_write_reg(0x28, 0xB4);
                sensor_write_reg(0x0D, 0x0A);
								sensor_write_reg(0x1B, 0x35);
								sensor_write_reg(0x1D, 0xDB);
                sensor_write_reg(0x29, 0x46);
                sensor_write_reg(0x2A, 0x96);
                sensor_write_reg(0x2B, 0x8C);
                sensor_write_reg(0x2C, 0x6E);
                sensor_write_reg(0x2D, 0x64);
                sensor_write_reg(0x38, 0x5F);
                sensor_write_reg(0x39, 0x0F);
                sensor_write_reg(0x3A, 0x32);
                sensor_write_reg(0x3B, 0x47);
                sensor_write_reg(0x42, 0x10);
								sensor_write_reg(0x43, 0x09);
                sensor_write_reg(0x54, 0x2E);
                sensor_write_reg(0x55, 0xF2);
                sensor_write_reg(0x61, 0xF4);
                sensor_write_reg(0x63, 0x70);
                sensor_write_reg(0x75, 0x52);
						    sensor_write_reg(0x76, 0x41);
						    sensor_write_reg(0x77, 0xED);
								sensor_write_reg(0x78, 0x23);
							  sensor_write_reg(0x79, 0x46);
							  sensor_write_reg(0x7A, 0xE5);
							  sensor_write_reg(0x7C, 0x48);
							  sensor_write_reg(0x7D, 0x80);				 
							  sensor_write_reg(0x7E, 0x77);
							  sensor_write_reg(0x7F, 0x01);
							  sensor_write_reg(0x0B, 0x00);
								sensor_write_reg(0x7F, 0x00);
							  sensor_write_reg(WRITE_PROTECT_REG, 0x00);
								return 0;
						}
            else if (device_param.sensor_model == PAW3212)
            {
                /* 设置为两线模式 */
                sensor_write_reg(WRITE_PROTECT_REG, 0x5A);
                sensor_write_reg(0x26, 0x34);
                sensor_write_reg(WRITE_PROTECT_REG, 0x00);
            }
            else if (device_param.sensor_model == KA5857)
            {
                sensor_write_reg(WRITE_PROTECT_REG, 0xA5);
                sensor_write_reg(0x69, 0x24);
                sensor_write_reg(0x6A, 0xC0);
                sensor_write_reg(WRITE_PROTECT_REG, 0x00);
            }
            else if (device_param.sensor_model == SG8670)
            {
                sensor_write_reg(WRITE_PROTECT_REG, 0x5A);
                sensor_write_reg(SG_WRITE_PROTECT_REG, 0x26);
                sensor_write_reg(0x28, 0x0E);
                sensor_write_reg(0x29, 0x10);
                sensor_write_reg(0x5B, 0x00);
                sensor_write_reg(0x4E, 0x1A);
                sensor_write_reg(0x4F, 0x00);
                sensor_write_reg(0x7E, 0x01);
                sensor_write_reg(0x40, 0xFF);
                sensor_write_reg(0x41, 0xFF);
                sensor_write_reg(0x42, 0xFF);
                sensor_write_reg(0x43, 0xFF);
                sensor_write_reg(0x47, 0xAF);
                sensor_write_reg(0x4A, 0x00);
                sensor_write_reg(0x4C, 0x04);
                sensor_write_reg(0x4D, 0x00);
                sensor_write_reg(0x4E, 0x03);
                sensor_write_reg(0x7E, 0x00);
//							  sensor_write_reg(0x0f, 0x18);
                sensor_write_reg(WRITE_PROTECT_REG, 0x00);
                sensor_write_reg(SG_WRITE_PROTECT_REG, 0x00);
                
                /* 设置8Bit位移模式 */
                sensor_write_reg(WRITE_PROTECT_REG, 0x5A);
                sensor_write_reg(0x0F, 0x00);
                sensor_write_reg(WRITE_PROTECT_REG, 0x00);
								printf("sensor_init\r\n");
								
								sensor_dpi_init(user_data.dpi);
								return 0;
            }
            else if (device_param.sensor_model == SG8925)
            {
                sensor_write_reg(WRITE_PROTECT_REG, 0x5A);
                sensor_write_reg(SG_WRITE_PROTECT_REG, 0xA7);
                sensor_write_reg(0x19, 0x04);
                sensor_write_reg(0x20, 0xF0);
                sensor_write_reg(0x21, 0x10);
                sensor_write_reg(0x2D, 0x64);
                sensor_write_reg(0x2B, 0x08);
                sensor_write_reg(0x57, 0x08);
                sensor_write_reg(0x1B, 0x5D);
                sensor_write_reg(0x1C, 0x34);
                sensor_write_reg(0x1F, 0x33);
                sensor_write_reg(0x35, 0xC1);
                sensor_write_reg(0x34, 0x4E);
                sensor_write_reg(0x24, 0xFF);
                sensor_write_reg(0x49, 0x96);
                sensor_write_reg(WRITE_PROTECT_REG, 0x00);
                sensor_write_reg(SG_WRITE_PROTECT_REG, 0x00);
                
                /* 设置12Bit位移模式 */
                sensor_write_reg(WRITE_PROTECT_REG, 0x5A);
                sensor_write_reg(MOUSE_OPTION_REG, 0x04);
                sensor_write_reg(WRITE_PROTECT_REG, 0x00);
            }
           
        }
    }
	}
	printf( "sensor unknown!!\r\n");
	return 1;
}

__attribute__((section("ram_code"))) void sensor_motion_pin_irq_cb(uint32_t pin_value)
{
    static bool is_init = false;
    static uint32_t last_pin_value = 0;
    
    uint32_t curr_pin_value = pin_value & SENSOR_MOTSWK_GPIO;
    
    if (((curr_pin_value ^ last_pin_value) == SENSOR_MOTSWK_GPIO) || (is_init == false))
    {
        if (device_param.device_status == DEVICE_IDLE)
        {
            user_event_send(USER_EVT_EXIT_IDLE, NULL, 0);
        }
        is_init = true;
        last_pin_value = curr_pin_value;
    }
}

/************************************************************************************************************************
* 函数名称: sensor_poweron
* 功能说明: sensor上电
* 输 入: 无
* 输 出: 无
* 注意事项: 无
************************************************************************************************************************/
void sensor_poweron(void)
{
    uint8_t reg_val = 0;
    
    LOG_INFO(sensor_tag, "%s\r\n", __func__);
    
    sensor_gpio_cpu_init();
    sensor_check_id();
    
    sensor_read_reg(CONFIGURATION_REG, &reg_val);
    LOG_INFO(sensor_tag, "cfg get reg_val: 0x%02x\r\n", reg_val);
    reg_val &= ~0x08; // Set powerdown disable
    
    sensor_write_reg(CONFIGURATION_REG, reg_val);
    LOG_INFO(sensor_tag, "cfg set reg_val: 0x%02x\r\n", reg_val);
    
    // check reg value
    sensor_read_reg(CONFIGURATION_REG, &reg_val);
    LOG_INFO(sensor_tag, "cfg curr: 0x%02x\r\n", reg_val);
}

/************************************************************************************************************************
* 函数名称: sensor_powerdown
* 功能说明: sensor掉电
* 输 入: 无
* 输 出: 无
* 注意事项: 无
************************************************************************************************************************/
void sensor_powerdown(void)
{
	uint8_t reg_val = 0;

	LOG_INFO(sensor_tag, "%s\r\n", __func__);
    
    sensor_gpio_cpu_init();
    sensor_check_id();
    
    sensor_read_reg(CONFIGURATION_REG, &reg_val);
    LOG_INFO(sensor_tag, "cfg get reg_val: 0x%02x\r\n", reg_val);
    reg_val |= 0x08; // Set powerdown enable
    
    sensor_write_reg(CONFIGURATION_REG, reg_val);
    LOG_INFO(sensor_tag, "cfg set reg_val: 0x%02x\r\n", reg_val);
    
    // check reg value
    sensor_read_reg(CONFIGURATION_REG, &reg_val);
    LOG_INFO(sensor_tag, "cfg curr reg_val: 0x%02x\r\n", reg_val);
}

/************************************************************************************************************************
* 函数名称: sensor_get_motion
* 功能说明: 获取sensor移动
* 输 入: int8_t * p_x_delta 横向偏移
*        int8_t * p_y_delta 纵向偏移
* 输 出: 1:获取成功  0:获取失败
* 注意事项: 无
************************************************************************************************************************/
__attribute__((section("ram_code"))) uint8_t sensor_get_motion(int8_t * p_x_delta, int8_t * p_y_delta)
{
    {
        uint8_t reg_value = 0;
        uint8_t ret = 0;
        
        /* 如果定时器没有关闭睡眠，则每次定时器唤醒都需要重新初始化GPIO */
        //if (system_nosleep_evt_get(SYSTEM_NOSLEEP_TIMER0) == false) sensor_gpio_cpu_init();
        
        //user_sensor_err_check();
        
        sensor_read_reg(MOTION_STATUS_REG, &reg_value);
				//printf("%01x\r\n",reg_value);
				if(reg_value == 0)
					user_sensor_init();
			
        if (reg_value & 0x80)
        {
									
            uint8_t delta_x_lo = 0, delta_y_lo = 0;
            uint8_t delta_xy_hi = 0;
            
            sensor_read_reg(DELTA_X_REG, &delta_x_lo);
            sensor_read_reg(DELTA_Y_REG, &delta_y_lo);
            //sensor_read_reg(DELTA_XY_HI_REG, &delta_xy_hi);
            
            int8_t x_delta = ((delta_xy_hi & 0xf0)<<4) | delta_x_lo;
            int8_t y_delta = ((delta_xy_hi & 0xf0)<<8) | delta_y_lo;
            
            /* XY轴方向调整 */
            if (device_param.sensor_angle == ANGLE_0_DEGREES)
            {
                *p_x_delta = x_delta;
                *p_y_delta = -y_delta;
            }
            else if (device_param.sensor_angle == ANGLE_90_DEGREES)
            {
                *p_x_delta = y_delta;
                *p_y_delta = x_delta;
            }
            else if (device_param.sensor_angle == ANGLE_180_DEGREES)
            {
                *p_x_delta = -x_delta;
                *p_y_delta = y_delta;
            }
            else if (device_param.sensor_angle == ANGLE_270_DEGREES)
            {
                *p_y_delta = -x_delta;
                *p_x_delta = -y_delta;
            }
            
            //co_printf("(%d,%d)\r\n", *p_x_delta, *p_y_delta);
            ret = 1;
        }
        else
        {
            *p_x_delta = 0;
            *p_y_delta = 0;
            
            ret = 0;
        }

        /* 如果定时器没有关闭睡眠，则每次睡眠前需要稳定电平 */
        if (system_nosleep_evt_get(SYSTEM_NOSLEEP_TIMER0) == false) sensor_gpio_pmu_init();

        return ret;
    }
}
