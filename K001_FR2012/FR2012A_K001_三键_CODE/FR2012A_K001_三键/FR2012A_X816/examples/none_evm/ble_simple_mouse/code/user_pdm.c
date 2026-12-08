
#include "include.h"

#undef LOG_LOCAL_LEVEL
#define LOG_LOCAL_LEVEL        (LOG_LEVEL_INFO)
const char *pdm_tag = "pdm";

#define PDM_GPIO		    GPIO_D
#define PDM_CLK_PIN			GPIO_PIN_6
#define PDM_DATA_PIN		GPIO_PIN_7

#define SBC_FRAME_SIZE      32
#define SBC_DATA_SIZE       (SBC_FRAME_SIZE*4)

static uint8_t mic_sbc_data[SBC_DATA_SIZE];
static uint8_t mic_data_index = 0;

extern uint8_t app_onoff;

void user_pdm_init(void)
{

    static bool first_init = false;
    
    // 由于2012A硬件使用PA0 PA1作为PDM口，所以打印的时候无法使用MIC
    #if (HARDWARE_SEL != HARDWARE_08_2C_3B)    && \
        (HARDWARE_SEL != HARDWARE_08_2C_3B_V2) && \
        (HARDWARE_SEL != HARDWARE_08_3C_1B_DW) && \
        (defined LOG_ENABLE)
    if ((LOG_UART_TX_GPIO_SEL == GPIO_A) && (LOG_UART_TX_PIN_SEL == GPIO_PIN_1))
        return;
    #endif
    
    __SYSTEM_GPIO_CLK_ENABLE();
    __SYSTEM_PDM_CLK_ENABLE();
    
    GPIO_InitTypeDef 	GPIO_Init;
    
	GPIO_Init.Pin		= PDM_CLK_PIN | PDM_DATA_PIN;
	GPIO_Init.Mode		= GPIO_MODE_AF_PP;
	GPIO_Init.Pull		= GPIO_NOPULL;
	GPIO_Init.Alternate	= GPIO_FUNCTION_7;
    gpio_init(PDM_GPIO, &GPIO_Init);
    pmu_set_pin_to_CPU((enum system_port_t)PDM_GPIO, PDM_CLK_PIN);
    pmu_set_pin_to_CPU((enum system_port_t)PDM_GPIO, PDM_DATA_PIN);
    
    PDM_HandleTypeDef PDM_Handle;
    
    PDM_Handle.Init.SamplingEdge   = SAMPLING_RISING_EDGE;
    PDM_Handle.Init.SamplingRate   = SAMPLING_RATE_16000;
    PDM_Handle.Init.FIFO_Threshold = 32;
    pdm_init(&PDM_Handle);
    
    pdm_set_volume(2000);
    
    /* enable fifo almost full interrupt */
    __PDM_FIFO_THRESHOLD_FULL_INT_ENABLE();
    NVIC_EnableIRQ(PDM_IRQn);
    
    if (first_init == false)
    {
        audio_encoder_init(ENCODE_TYPE_SBC);
        first_init = true;
    }
	printf("user_pdm_init\r\n");
    //LOG_INFO(pdm_tag, "%s，curr_volume:%d\r\n", __func__, pdm_get_volume());
}
void dmic_start(void)
{
	  if(app_onoff == 0)
			return;
    user_pdm_init();
    encode_param_t enc_param =
    {
        .freq = ENC_FREQ_16000,
        .bitpool = 12,
    };
    audio_encode_start(enc_param);
    mic_data_index = 0;
    pdm_enable();
    
    #if MIC_LED_INDICATE_ENABLE
    mode_leds_mode_set(MODE_LEDS_MIC);
    #endif
    
    //LOG_INFO(pdm_tag, "%s\r\n", __func__);
}

void dmic_stop(void)
{
		if(app_onoff == 0)
			return;
    pdm_disable();
    audio_encode_stop();
    
    #if MIC_LED_INDICATE_ENABLE
    mode_leds_mode_set(MODE_LEDS_CLEAR);
    #endif
    
    //LOG_INFO(pdm_tag, "%s\r\n", __func__);
}

__attribute__((section("ram_code"))) void pdm_isr(void)
{
    if (__PDM_IS_FIFO_THRESHOLD_FULL()) 
    {
        uint16_t data[32];
        
        for (uint8_t i = 0; i < __PDM_GET_FIFO_THRESHOLD_LEVEL(); i++)
            data[i] = PDM->DATA;
        
        audio_encode_store_pcm_data(data, 32);
    }
}

void encoder_frame_out_func(uint8_t *frame_data, uint16_t frame_size)
{
	memcpy(&mic_sbc_data[mic_data_index], frame_data, frame_size);
	mic_data_index += frame_size;
    
    if (device_param.mode == WORK_USB_MODE)
    {
				printf("%d\r\n", mic_data_index);
			usb_ssp_endpoint3_report_send(&mic_sbc_data[0]);
				//mic_data_tx(mic_sbc_data, mic_data_index);
				memset(mic_sbc_data, 0x00, mic_data_index);
				mic_data_index = 0;	
    }
    else
    {
        if (mic_data_index >= (SBC_FRAME_SIZE * 4))
        {
            co_printf("mic data size:%d\r\n", mic_data_index);
            mic_data_tx(mic_sbc_data, mic_data_index);
            memset(mic_sbc_data, 0x00, mic_data_index);
            mic_data_index = 0;
        }
    }
		

	#if 0
	co_printf("%s, size:%d.\r\n", __func__, frame_size);
	for (uint32_t i = 0; i < frame_size; i++)
	{
		co_printf("0x%02x, ", frame_data[i]);
	}
	co_printf("\r\n");
	#endif
}
