#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_NONE)
const char *adc_tag = "adc";

/* VBAT经300K+100K 1/4分压接PD4(K001原理图R16/R18), PDn对应ADC通道(7-n) */
#define BATTERY_ADC_GPIO		    GPIO_D
#define BATTERY_ADC_PIN			    GPIO_PIN_4
#define BATTERY_ADC_CHANNEL		    ADC_CHANNEL_3


static uint16_t adc_voltage[10]={0};
uint8_t adc_volt_num=0;
static uint16_t adc_volt_max=0;
static uint16_t adc_volt_min=0xffff;
uint16_t adc_result=0;

static os_timer_t os_timer_adc_get;
static void os_timer_adc_get_cb(void *arg);

void bat_adc_get(void)
{
    __SYSTEM_GPIO_CLK_ENABLE();
    __SYSTEM_ADC_CLK_ENABLE();
	
	GPIO_InitTypeDef 	GPIO_Init;
	
	GPIO_Init.Pin		= BATTERY_ADC_PIN;
	GPIO_Init.Mode		= GPIO_MODE_AF_PP;
	GPIO_Init.Pull		= GPIO_NOPULL;
	GPIO_Init.Alternate	= GPIO_FUNCTION_8;
	gpio_init(BATTERY_ADC_GPIO, &GPIO_Init);
	
    adc_InitParameter_t InitParam;
    
	InitParam.ADC_CLK_DIV    = 5;
	InitParam.ADC_SetupDelay = 80;
	InitParam.ADC_Reference  = ADC_REF_1P2V;
	InitParam.FIFO_Enable    = FIFO_DISABLE;
	InitParam.FIFO_AlmostFullLevel = 10;
	adc_init(InitParam);
	
	adc_Channel_ConvertConfig(BATTERY_ADC_CHANNEL);

	adc_convert_enable();

	/* 每轮重置采样状态: 上轮若被异常打断, volt_num残留会导致本轮拍数错位/提前汇总 */
	adc_volt_num = 0;
	adc_result = 0;
	adc_volt_max = 0;
	adc_volt_min = 0xffff;

    os_timer_init(&os_timer_adc_get, os_timer_adc_get_cb, false);
		os_timer_start(&os_timer_adc_get, 10, true);
   
    system_nosleep_evt_set(SYSTEM_NOSLEEP_ADC, true);
}

static void os_timer_adc_get_cb(void *arg)
{
	/* 原版缺陷: 每拍都os_timer_stop停掉10ms定时器, 每轮(10s周期触发)只采1拍,
	   凑满10拍需10轮=100秒, 期间precent停留初值100%("连接后一两分钟才变实际值"的根因)。
	   修正: 采样点0~8之间不停表不断电, 10ms连续采满10拍(共100ms); 仅在第10拍收尾停表断电 */
	if(adc_DataValid_status() == true)
	{
		adc_voltage[adc_volt_num] = adc_get_data_FT();
		printf("********[adc]adc_result:%d**********\r\n",adc_voltage[adc_volt_num]);
		if (adc_volt_num == 0)
		{
			/* 电量换算诊断: raw为原始码值, ft为FT校准值; 若ft本身已是mV则vbat应为ft*4 */
			struct_ADC_Cal_Param_t *adc_cal_dbg = pmu_get_adc_cal_param();
			printf("[adc]diag raw:%d ft:%d slopeA:%d constA:%d vbatIfMv:%dmV\r\n",
					(int)adc_get_data(), adc_voltage[0], adc_cal_dbg->u16_slopeA,
					adc_cal_dbg->s16_constantA, adc_voltage[0] * 4);
		}

		if(adc_voltage[adc_volt_num]<500){
			/* 采样异常(<500): 停表断电后走完整的bat_adc_get()重新初始化GPIO/ADC再采,
			   否则死读同一旧值, precent将永久停留在开机初值100% */
			adc_convert_disable();
			pmu_adc_power_control(false);
			os_timer_stop(&os_timer_adc_get);
			printf("[adc]invalid sample:%d, re-init\r\n", adc_voltage[adc_volt_num]);
			bat_adc_get();
			return;
		}

		if(adc_volt_num <9){
			adc_volt_num++;
			return;

		}else{
			/* 第10拍: 收尾停表断电, 汇总换算 */
			adc_convert_disable();
			pmu_adc_power_control(false);
			os_timer_stop(&os_timer_adc_get);

			adc_volt_num=0;
			for(uint8_t i=0;i<10;i++){

				if(adc_volt_max < adc_voltage[i]){
					adc_volt_max=adc_voltage[i];
				}
				if(adc_volt_min > adc_voltage[i]){
					adc_volt_min=adc_voltage[i];
				}
				adc_result += adc_voltage[i];
			}
			//printf("sum:%d, max:%d. min:%d\r\n",pin_voltage,adc_volt_max,adc_volt_min);
			adc_result -= adc_volt_max;
			adc_result -= adc_volt_min;
			adc_result /=8;
		}


			uint16_t pin_voltage = (float)1200 / 1024 * adc_result;
			uint16_t bat_voltage = pin_voltage * 4; // 300K+100K
			bat_info.precent = bat_precent_cal(bat_voltage);
			printf("adc_value:%d, v_pin:%dmV, vbat:%dmV, precent:%d%%\r\n", adc_result, pin_voltage, bat_voltage, bat_info.precent);
			adc_volt_max=0;
			adc_volt_min=0xffff;
			system_nosleep_evt_set(SYSTEM_NOSLEEP_ADC, false);

			bat_status_monitor();
		}
}

void first_get_adc_data(void)
{
	__SYSTEM_GPIO_CLK_ENABLE();
  __SYSTEM_ADC_CLK_ENABLE();
	
	GPIO_InitTypeDef 	GPIO_Init;
	
	GPIO_Init.Pin		= BATTERY_ADC_PIN;
	GPIO_Init.Mode		= GPIO_MODE_AF_PP;
	GPIO_Init.Pull		= GPIO_NOPULL;
	GPIO_Init.Alternate	= GPIO_FUNCTION_8;
	gpio_init(BATTERY_ADC_GPIO, &GPIO_Init);
	
    adc_InitParameter_t InitParam;
    
	InitParam.ADC_CLK_DIV    = 5;
	InitParam.ADC_SetupDelay = 80;
	InitParam.ADC_Reference  = ADC_REF_1P2V;
	InitParam.FIFO_Enable    = FIFO_DISABLE;
	InitParam.FIFO_AlmostFullLevel = 10;
	adc_init(InitParam);
	
	adc_Channel_ConvertConfig(BATTERY_ADC_CHANNEL);

	adc_convert_enable();
	
	
	if(adc_DataValid_status() == true)
	{
			for(uint8_t i=0;i<10;i++){
					adc_voltage[i] = adc_get_data_FT();
					if(adc_volt_max < adc_voltage[i]){
						adc_volt_max=adc_voltage[i];
					}
					if(adc_volt_min > adc_voltage[i]){
						adc_volt_min=adc_voltage[i];
					}
					adc_result += adc_voltage[i];
					co_delay_100us(200);
					printf("********[adc]adc_result:%d********\r\n",adc_voltage[i]);
			}
			adc_convert_disable();
			pmu_adc_power_control(false);
			
			//printf("sum:%d, max:%d. min:%d\r\n",pin_voltage,adc_volt_max,adc_volt_min);
			adc_result -= adc_volt_max;
			adc_result -= adc_volt_min;
			adc_result /=8;	
		
				if(adc_result<500){
					return;	
				}
			uint16_t pin_voltage = (float)1200 / 1024 * adc_result;
			/* 与周期采样os_timer_adc_get_cb保持同一换算: 原首读额外+80mV会让开机首拍电量
			   偏高约10%, 随后周期采样回落, 形成一次无谓的跳变 */
			uint16_t bat_voltage = pin_voltage * 4; // 300K+100K
			bat_info.precent = bat_precent_cal(bat_voltage);
			printf("adc_value:%d, v_pin:%dmV, vbat:%dmV, precent:%d%%\r\n", adc_result, pin_voltage, bat_voltage, bat_info.precent);
			adc_volt_max=0;
			adc_volt_min=0xffff;		
			system_nosleep_evt_set(SYSTEM_NOSLEEP_ADC, false);
			
			bat_status_monitor();
		}
}

void adc_deinit(void)
{
	adc_volt_num=0;
	adc_volt_max=0;
	adc_volt_min=0xffff;
	system_nosleep_evt_set(SYSTEM_NOSLEEP_ADC, false);
}

