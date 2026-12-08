#ifndef __USER_CONFIG_H
#define __USER_CONFIG_H

/* ----------------------------------- 宏定义 ---------------------------------- */
/* 支持的通道数 */
#define TWO_CHANNEL   0x02 // 2.4G + BT1
#define THREE_CHANNEL 0x03 // 2.4G + BT1 + BT2

/* 支持的Sensor角度 */
#define ANGLE_0_DEGREES   0
#define ANGLE_90_DEGREES  1
#define ANGLE_180_DEGREES 2
#define ANGLE_270_DEGREES 3

#define URL_SEND_BY_CHAR 0 // 通过字符发送URL
#define UAR_SEND_BY_CMD  1 // 通过命令行发送URL

#define KEYSCAN				1
#define	BUTTON_GND		0

/* ---------------------------------- 用户配置 ---------------------------------- */
#define SENSOR_ANGLE_SEL 					ANGLE_0_DEGREES
#define SENSOR_DPI                          2400
#define USER_URL 							"https://keyboard.imouse.tech/"//"https://imouse.tech/"

/* ---------------------------------- 默认配置 ---------------------------------- */
//光电IC角度配置      默认光电IC角度0度
#ifndef SENSOR_ANGLE_SEL
#define SENSOR_ANGLE_SEL        ANGLE_0_DEGREES
#endif
//麦克风音量配置      默认音量3000
#ifndef DMIC_VOLUME
#define DMIC_VOLUME             3000
#endif
//弹网址方式         默认只弹出网址
#ifndef USER_URL_SEND_WAY
#define USER_URL_SEND_WAY       URL_SEND_BY_CHAR
#endif
//弹网址开关         默认开启
#ifndef USER_URL_ONOFF
#define USER_URL_ONOFF          1
#endif
//弹出网址最大长度      默认100，谨慎修改，需要擦除升级
#ifndef USER_URL_MAX_LEN
#define USER_URL_MAX_LEN        62
#endif
//默认弹出网址
#ifndef USER_URL
#define USER_URL 		"https://imouse.tech"
#endif
//默认dpi     默认1600，因为有些光电IC1600dpi的时候取值不是整数，所以这里写大一些兼容客户端
#ifndef SENSOR_DPI
#define SENSOR_DPI 		1600
#endif
//麦克风打开的时候模式灯闪烁     默认不闪烁
#ifndef MIC_LED_INDICATE_ENABLE
#define MIC_LED_INDICATE_ENABLE     0
#endif

//2.4G名称
#define ADV_NAME_2_4G                   "SY_KB_DG"
#define ADV_NAME_2_4G_PAIR               "SY_KB_DG_P"


//蓝牙通道1名称
#ifndef DEVICE_BT1_NAME
#define DEVICE_BT1_NAME "ukey"
#endif
//蓝牙通道2名称
#ifndef DEVICE_BT2_NAME
#define DEVICE_BT2_NAME "ukey"
#endif
//蓝牙通道3名称
#ifndef DEVICE_BT3_NAME
#define DEVICE_BT3_NAME "ukey"
#endif
//广播时间
#ifndef DEVICE_ADV_TIME_PER_SEC
#define DEVICE_ADV_TIME_PER_SEC 40  // 20秒，单位：秒
#endif
//浅休眠时间
#ifndef DEVICE_IDLE_TIME_PER_SEC
#define DEVICE_IDLE_TIME_PER_SEC 10  // 10秒，单位：秒
#endif
//深度休眠时间
#ifndef DEVICE_SLEEP_TIME_PER_SEC
#define DEVICE_SLEEP_TIME_PER_SEC 600 // 600秒，单位：秒
#endif
//鼠标侧边语音键和M键一起按住开机是否进入测试模式（鼠标自动画方框）
#ifndef MOUSE_TEST_ENABLE
#define MOUSE_TEST_ENABLE                   0
#endif

// USB相关配置
// 产品ID表(11-02定稿): 有线USB(本固件插线)=CAA1:ABCA, fr800x dongle=CAA1:ABCA, TL8251 dongle=CAA1:ABC9
#ifndef USB_PID
#define USB_PID 0xABCA
#endif
#ifndef USB_VID
#define USB_VID 0xCAA1
#endif
/* 2.4G接收器(dongle)的USB标识: fr800x dongle固件(user_config.h)已用CAA1:ABCA,
   本固件插线即进有线USB模式, 不会以24G ID枚举, 此组宏保留作参考 */
#ifndef USB_PID_24G
#define USB_PID_24G 0xCA05
#endif
#ifndef USB_VID_24G
#define USB_VID_24G 0xAB02
#endif
#ifndef USB_MANUFACTURE_NAME
#define USB_MANUFACTURE_NAME "Freqchip" // Max len 16
#endif
#ifndef USB_PRODUCT_NAME
#define USB_PRODUCT_NAME "ukey" // Max len 16
#endif


//LOG
//#define	LOG_ENABLE

#endif /* __USER_CONFIG_H */
