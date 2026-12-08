#ifndef _TELINK_QFN32_AAA_H_
#define _TELINK_QFN32_AAA_H_
//（高八位中最高位6：2026年，低七位3：3号），（低八位中高两位表示版本号，低六位表示日期）。
//例如：0x6305表示20260305_v0版。0x63B1表示20260331_v2版。0x6AE9表示20261029_v3版。
#define	DEVICE_VERSION	 0x6813;

#define DEVICE_USB_MODE		1

#if (PRJ_NAME==Telink_QFN32_PRJ)
	#define ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG    0
    //-----------------------------for debug-----------------------------
	#define TEST_LOST_RATE		 0   //test 2.4g rf lost rate
	
	#define  BLE_SNIFF_DEBUG    0   //for ti packet sniff   if enable mouse do not enter sleep for ever
    #define  BLE_OTA_LED_DEBUG   1   //led show  ota result
    #define DEBUG_GPIO_AAA		 0  //
    #define TEST_DRAW_A_SQUARE	 0   //when mouse  connected auto draw  a square
    
    #define AUDIO_AUTO_OPEN_TEST_DEBUG  0 //823x not support
    #define DEVICE_NAME_INCLUDE_MAC_DEBUG 0 //for debug
    #define MUTI_DEVICE_SWITCH_DEBUG     0 //for debug

    #define ADC_BATT_DEBUG   0  //enbale : in ble mode ��notify adc value.

    // test  mcu current ,in the mode,sensor shut down ,
    // when both left and right  button are pressed ��mouse auto draw a square in conencted
    #define TEST_MCU_CURRENT_DEBUG       0

    #define DEBUG_TOGGLE_GPIO_ENABLE    0
    //-----------------------------PM --------------------------------

    #define BLE_APP_PM_ENABLE					0
    #define PM_DEEPSLEEP_RETENTION_ENABLE		0//must set 0
    #define BLE_ADV_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE_AAA      ((!ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG)&&1)
    #define BLE_CONNECT_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE_AAA  ((!ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG)&&1)


    #define D24G_ADV_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE_AAA     ((!ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG)&&1)
    #define D24G_CONNECT_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE_AAA  ((!ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG)&&1)


    #define BLE_ADV_TIMER_OUT  40 //unit 1s
    #define D24G_ADV_TIMER_OUT  40 //unit 1s

    #define BLE_CONNECT_TIME_OUT  10*60 //unit 1s
    #define D24G_CONNECT_TIME_OUT 10*60 //unit 1s


	#define D24G_PAIR_TIMER_OUT 			300 //unit 1us
	#define D24G_COMMUNICATION_TIMER_OUT	300 //unit 1us


    #if PM_DEEPSLEEP_RETENTION_ENABLE
        #define _attribute_data_retention_user    _attribute_data_retention_
    #else
        #define _attribute_data_retention_user
    #endif

//-----------------------product function referance---------------------------------------
	#define D24G_OTA_ENABLE_AAA	0  //2.4G-OTA Enable
	//****************************************user_data****************************************************//

typedef unsigned          char uint8;
typedef unsigned short     int uint16;
typedef unsigned           int uint32;



	#define USER_URL		"https://imouse.tech/"
	#define USER_URL_LEN 	20
	typedef struct
	{
		uint8  addr[6];           //!< 6-byte array address value
	} mac_addr_t;


	/////////////////////// RCU Board Select Configuration ///////////////////////////////
	/* can only choose BOARD_825X_RCU_C1T139A5*/
	#define BOARD_SELECT							BOARD_825X_RCU_C1T139A5


    //-----------------------product function referance---------------------------------------

	#define DEVICE_APPEARANCE      0X03C2// 0X0XC1 KEYBOARD 0X03C2 MOUSE
#define DEVICE_NAME1_AAA   "uMouse"//58:8258  32: QFN32
#define DEVICE_NAME1_SIZE   6//58:8258  32: QFN32
#define DEVICE_NAME2_AAA   "BT2_uMouse"//58:8258  32: QFN32
#define DEVICE_NAME2_SIZE   10//58:8258  32: QFN32

    #define MOUSE_PIPE1_DATA_WITH_DID	1//If you want to fit the old hamster dongle (firmware version :v5.3) it must set 0

    #define MOUSE_DATA_LEN_AAA	6   //If you want to fit the old hamster dongle (firmware version :v5.3)  it must set 4

    #define OTA_ENABLE_AAA     1

    #define EMI_TEST_FUN_ENABLE_AAA   ((!ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG)&&1)//If the flash  is 128k, must be set 0��save 2k

    #define BATT_CHECK_ENABLE      ((!ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG)&&1)

    #define WHEEL_FUN_ENABLE_AAA   ((!ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG)&&1)

    #define BUTTON_FUN_ENABLE_AAA   ((!ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG)&&1)

    #define SENSOR_FUN_ENABLE_AAA   ((!ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG)&&1)
    #define SENSOR_CS_ENABLE        0
	#define SENSOR_RES_ENABLE       0
    #define SENSOR_SHUT_DOWN_ENABLE 0

    #define BLT_APP_LED_ENABLE   ((!ADAPT_ALL_HW_AUTO_DRAW_IN_D24G_MODE_DEBUG)&&1)
    #define	LED_OFF_AAA	0
    #define LED_ON_AAA	1	//1 for high led on, 0 for low led on



    #define DIRECT_ADV_TO_UNDIRECT_ENABLE  0

    #define DOUBLE_CLICK_LEFT_FUN_ENABLE    0

    #define BLE_AUDIO_ENABLE     1
	#define APP_24G_AUDIO_EN	 1
    #define Microsoft_Swift_Pairing_ENABLE 1//if enable then device_name_len<=11

    #define	BLT_SOFTWARE_TIMER_ENABLE	0

    #define MUTI_SENSOR_ENABLE  1
    #define DPI_SAVE_FLASH      1
	#define ENTER_PAIR_WHEN_NEVER_PAIRED_ENABLE 1//For the better production of the factory

    // aes method
    //0:no aes encryption   no key					old method
    //1:aes128 encryption   User burn fixed key   	old method  not used
    //2:aes128 encryption	Dynamic random key
    //3:aes128 decryption	Dynamic random key  for 8366 dongle
    
   // If the dongle  is 8366, it is recommended to set it to 0 or 3
   // if it is set to 3 , the algorithm will consume less time for 8366
   //If the dongle  is 8355, it can be set to any value
   //attention :Keyboard, mouse and receiver must have the same parameters
    #define AES_METHOD 3  

	#define HOPING_METHOD  1
    //---------------------------gpio---------------------------------------------
    #if SENSOR_FUN_ENABLE_AAA
        #define PIN_SIF_MOTION 	GPIO_PB1//39a30_v1.0 j4 S-tx PB1
        #define PB1_INPUT_ENABLE	1
        #define PB1_OUTPUT_ENABLE	0
        #define PB1_DATA_OUT    1
        #define	PULL_WAKEUP_SRC_PB1	PM_PIN_PULLUP_1M


        #define PIN_SIF_SCL 	GPIO_PB4//39a30_v1.0  j15 PB4
        #define PB4_INPUT_ENABLE	0
        #define PB4_OUTPUT_ENABLE	1
        #define PB4_DATA_OUT	1
        #define PULL_WAKEUP_SRC_PB4 PM_PIN_PULLUP_1M

        #define PIN_SIF_SDA 	GPIO_PB5//39a30_v1.0  j15 PB5
        #define PB5_INPUT_ENABLE	1
        #define PB5_OUTPUT_ENABLE	1
        #define PB5_DATA_OUT	1
        #define PULL_WAKEUP_SRC_PB5 PM_PIN_PULLUP_10K

#if(SENSOR_RES_ENABLE)
		#define PIN_SIF_RES 	    GPIO_PA4//   RES
		#define PA4_INPUT_ENABLE	1
		#define PA4_OUTPUT_ENABLE	1
		#define PA4_DATA_OUT	1
		#define PULL_WAKEUP_SRC_PA4 PM_PIN_PULLUP_10K
#endif

#if SENSOR_CS_ENABLE
         #define PIN_SENSOR_CS   GPIO_PD2//39a30_v1.0  SWS PD0
         #define PD2_INPUT_ENABLE	0
         #define PD2_OUTPUT_ENABLE	1
         #define PD2_DATA_OUT	1
         #define PULL_WAKEUP_SRC_PD2 PM_PIN_PULLUP_1M
#endif

    #endif

    #if BUTTON_FUN_ENABLE_AAA

        #define BTN_NUM_AAA  8

        #define BTN_PM_WAKEUP_SRC   PM_PIN_PULLUP_1M

        #define PIN_BTN_LEFT  GPIO_PB0	//���
        #define PB0_INPUT_ENABLE	1
        #define PB0_OUTPUT_ENABLE	0
        #define PB0_DATA_OUT	1
        #define PULL_WAKEUP_SRC_PB0 BTN_PM_WAKEUP_SRC

        #define PIN_BTN_RIGHT  GPIO_PD3	//�Ҽ�
        #define PD3_INPUT_ENABLE	1
        #define PD3_OUTPUT_ENABLE	0
        #define PD3_DATA_OUT	1
        #define PULL_WAKEUP_SRC_PD3 BTN_PM_WAKEUP_SRC


        #define PIN_BTN_MIDDLE  GPIO_PD1	//�м� D1
        #define PD1_INPUT_ENABLE	1
        #define PD1_OUTPUT_ENABLE	0
        #define PD1_DATA_OUT	1
        #define PULL_WAKEUP_SRC_PD1 BTN_PM_WAKEUP_SRC

        #define PIN_BTN_PAIR  GPIO_PD2	//��Լ�
        #define PD2_INPUT_ENABLE	1
        #define PD2_OUTPUT_ENABLE	0
        #define PD2_DATA_OUT	1
        #define PULL_WAKEUP_SRC_PD2 BTN_PM_WAKEUP_SRC

        #define PIN_BIN_M  GPIO_PA0	//AI��
        #define PA0_INPUT_ENABLE	1
        #define PA0_OUTPUT_ENABLE	0
        #define PA0_DATA_OUT	1
        #define PULL_WAKEUP_SRC_PA0 BTN_PM_WAKEUP_SRC


        #define PIN_BTN_VOICE  GPIO_PA3	//������
        #define PA3_INPUT_ENABLE	1
        #define PA3_OUTPUT_ENABLE	0
        #define PA3_DATA_OUT	1
        #define PULL_WAKEUP_SRC_PA3 BTN_PM_WAKEUP_SRC

		#define PIN_BTN_AI  GPIO_PA2	//M��
        #define PA2_INPUT_ENABLE	1
        #define PA2_OUTPUT_ENABLE	0
        #define PA2_DATA_OUT	1
        #define PULL_WAKEUP_SRC_PA2  BTN_PM_WAKEUP_SRC

		#define PIN_BIN_TRANSLATE  GPIO_PA1	//��ͼ��
		#define PA1_INPUT_ENABLE	1
		#define PA1_OUTPUT_ENABLE	0
		#define PA1_DATA_OUT	1
		#define PULL_WAKEUP_SRC_PA1  BTN_PM_WAKEUP_SRC


		#define PIN_MODE_SWITCH      GPIO_PB3	//��������ģʽѡ��	//PD2
//        #define PB3_INPUT_ENABLE	1
//        #define PB3_OUTPUT_ENABLE	0
//        #define PB3_DATA_OUT	1
//        #define PULL_WAKEUP_SRC_PB3 BTN_PM_WAKEUP_SRC
		#define IS_BLE_MODE_AAA		!(gpio_read( PIN_MODE_SWITCH )==0)

        #define BTN_MATRIX 		{PIN_BTN_LEFT,PIN_BTN_RIGHT,PIN_BTN_MIDDLE,PIN_BTN_AI,PIN_BTN_VOICE,PIN_BIN_M,PIN_BTN_PAIR,PIN_MODE_SWITCH}

    #endif

    #if WHEEL_FUN_ENABLE_AAA
        #define PIN_WHEEL_1 GPIO_PC3 //39a30_v1.0 j15
        #define PC3_INPUT_ENABLE	1
        #define PC3_OUTPUT_ENABLE	0
        #define PC3_DATA_OUT	1
        #define PULL_WAKEUP_SRC_PC3 PM_PIN_PULLUP_1M


        #define PIN_WHEEL_2 GPIO_PC2 //39a30_v1.0 j22 d7
        #define PC2_INPUT_ENABLE	1
        #define PC2_OUTPUT_ENABLE	0
        #define PC2_DATA_OUT	1
        #define PULL_WAKEUP_SRC_PC2 PM_PIN_PULLUP_1M

        #define WHEEL_ADDRES_D2   0X05
        #define WHEEL_ADDRES_D3   0X04
    #endif


    #if BLT_APP_LED_ENABLE

	#define PIN_BLE2_LED	GPIO_PC5  //G
	#define PC5_INPUT_ENABLE	0
	#define PC5_OUTPUT_ENABLE	1
	#define PC5_DATA_OUT	LED_OFF_AAA
	#define PULL_WAKEUP_SRC_PC5 PM_PIN_UP_DOWN_FLOAT

	#define PIN_BLE_LED	GPIO_PB2  //B
	#define PB2_INPUT_ENABLE	0
	#define PB2_OUTPUT_ENABLE	1
	#define PB2_DATA_OUT	LED_OFF_AAA
	#define PULL_WAKEUP_SRC_PB2 PM_PIN_UP_DOWN_FLOAT

	#define PIN_24G_LED GPIO_PA4 //R
	#define PA4_INPUT_ENABLE	0
	#define PA4_OUTPUT_ENABLE	1
	#define PA4_DATA_OUT	LED_OFF_AAA
	#define PULL_WAKEUP_SRC_PA4 PM_PIN_UP_DOWN_FLOAT

//	#define PIN_BLE2_LED	GPIO_PC5  //G
//	#define PC5_INPUT_ENABLE	0
//	#define PC5_OUTPUT_ENABLE	1
//	#define PC5_DATA_OUT	LED_OFF_AAA
//	#define PULL_WAKEUP_SRC_PC5 PM_PIN_UP_DOWN_FLOAT
//
//	#define PIN_BLE_LED	GPIO_PD6  //B
//	#define PD6_INPUT_ENABLE	0
//	#define PD6_OUTPUT_ENABLE	1
//	#define PD6_DATA_OUT	LED_OFF_AAA
//	#define PULL_WAKEUP_SRC_PD6 PM_PIN_UP_DOWN_FLOAT
//
//	#define PIN_24G_LED GPIO_PD5 //R
//	#define PD5_INPUT_ENABLE	0
//	#define PD5_OUTPUT_ENABLE	1
//	#define PD5_DATA_OUT	LED_OFF_AAA
//	#define PULL_WAKEUP_SRC_PD5 PM_PIN_UP_DOWN_FLOAT

	#define PIN_BAT_LED		GPIO_PC6//GPIO_PC5
	#define PC6_INPUT_ENABLE	0
	#define PC6_OUTPUT_ENABLE	1
	#define PC6_DATA_OUT	LED_OFF_AAA
	#define PULL_WAKEUP_SRC_PC6 PM_PIN_UP_DOWN_FLOAT


    #define PIN_usb_MODE      GPIO_PC7//GPIO_PC7
//    #define PC7_INPUT_ENABLE	1
//    #define PC7_OUTPUT_ENABLE	0
//    #define PC7_DATA_OUT	0
//    #define PULL_WAKEUP_SRC_PC7 PM_PIN_UP_DOWN_FLOAT
	#define IS_usb_MODE_AAA		(gpio_read( PIN_usb_MODE)==0)


    #endif


    #if (BATT_CHECK_ENABLE)
        //telink device: you must choose one gpio with adc function to output high level(voltage will equal to vbat), then use adc to measure high level voltage
        //use PB7 output high level, then adc measure this high level voltage
        #define GPIO_VBAT_DETECT				GPIO_PB7
        #define PB7_FUNC						AS_GPIO
        #define PB7_INPUT_ENABLE				0
        #define ADC_INPUT_PCHN					B7P    //corresponding  ADC_InputPchTypeDef in adc.h
    #endif

	/**
 	 *  @brief  AUDIO Configuration
 	 */
	#if (BLE_AUDIO_ENABLE)

		#define BLE_DMIC_ENABLE					0  //0: Amic   1: Dmic
		#define IIR_FILTER_ENABLE				0


		#define GPIO_AMIC_BIAS					GPIO_PC4
		#define GPIO_AMIC_SP					GPIO_PC0
		#define GPIO_AMIC_SN					GPIO_PC1

		/* RCU Audio MODE:
	 	 * TL_AUDIO_RCU_ADPCM_GATT_TLEINK
	 	 * TL_AUDIO_RCU_ADPCM_GATT_GOOGLE
	 	 * TL_AUDIO_RCU_ADPCM_HID
	 	 * TL_AUDIO_RCU_SBC_HID						//need config 32k retention
	 	 * TL_AUDIO_RCU_ADPCM_HID_DONGLE_TO_STB
	 	 * TL_AUDIO_RCU_SBC_HID_DONGLE_TO_STB		//need config 32k retention
	 	 * TL_AUDIO_RCU_MSBC_HID					//need config 32k retention
	 	 */
		#define TL_AUDIO_MODE  						TL_AUDIO_RCU_ADPCM_GATT_TLEINK////TL_AUDIO_RCU_SBC_HID //TL_AUDIO_RCU_ADPCM_HID

	#endif

	#define PIN_VOICE 		GPIO_PD4


#endif

#endif
