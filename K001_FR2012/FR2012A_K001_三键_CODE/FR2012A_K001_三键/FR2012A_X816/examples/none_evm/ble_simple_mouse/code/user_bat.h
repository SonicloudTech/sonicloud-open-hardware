#ifndef __USER_BAT_H
#define __USER_BAT_H

typedef enum
{
    BATTERY_NORMAL = 0x00,
	BATTERY_LOW,
    BATTERY_SHUTDOWN,
	BATTERY_CHARGE_NOW,
	BATTERY_CHARGE_DONE,
} bat_status_t;

typedef struct
{
    bat_status_t status;
    uint8_t precent;
} bat_info_t;

uint8_t bat_precent_cal(uint16_t bat_voltage);
void bat_status_monitor(void);

extern bat_info_t bat_info;

#endif /* __USER_BAT_H */
