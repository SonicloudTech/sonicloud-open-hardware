#include "include.h"

os_timer_t macro_task_timer;


uint8_t action_index=0;
uint8_t action_num=0;

/* 宏回放进行中标志: 回放期间报文密集(10ms级连发), 心跳等可弃报文须让路
   (TX额度耗尽时notify静默丢弃, 丢"按键抬起"会让电脑认为按键卡住) */
static volatile bool macro_busy_flag = false;
bool macro_is_busy(void) { return macro_busy_flag; }

uint8_t kb_table[8] = {0};
uint16_t mute_table = 0;
hid_mouse_param_t macro_mouse;


static uint8_t cur_num=0;

void task_macro_timer_handle(void *arg);

void macro_timer_init(void)
{
	os_timer_init(&macro_task_timer, task_macro_timer_handle, NULL);
}

void task_macro_timer_handle(void *arg)
{
	if(macro_btn.action[action_index].state == 0x11)
	{//kb down
		for(uint8_t i=2;i<8;i++){
			if(kb_table[i] == 0){
				kb_table[i] = macro_btn.action[action_index].action;
				break;
			}
		}
		
		kb_table[0] |= macro_btn.action[action_index].action>>8;
		
		hid_keyboard_value_send(kb_table);
		
	}
	else if(macro_btn.action[action_index].state == 0x10)
	{//kb up
		for(uint8_t i=2;i<8;i++){
			if(kb_table[i] == macro_btn.action[action_index].action){
				kb_table[i] = 0;
				break;
			}
		}
		
		kb_table[0] &= (~macro_btn.action[action_index].action>>8);
		hid_keyboard_value_send(kb_table);
		
	}else if((macro_btn.action[action_index].state == 0x21)\
	|| (macro_btn.action[action_index].state == 0x20))
	{//mute up
		mute_table = macro_btn.action[action_index].action;
		hid_consumer_value_send(mute_table);
		
	}else if(macro_btn.action[action_index].state == 0x31)
	{//mouse down
		macro_mouse.click |= macro_btn.action[action_index].action;
		
		hid_mouse_value_send(macro_mouse.click,macro_mouse.delta_x,macro_mouse.delta_y,macro_mouse.wheel);
	}else if(macro_btn.action[action_index].state == 0x30)
	{//mouse up
		macro_mouse.click &= (~macro_btn.action[action_index].action);
		
		hid_mouse_value_send(macro_mouse.click,macro_mouse.delta_x,macro_mouse.delta_y,macro_mouse.wheel);
	}else if(macro_btn.action[action_index].state == 0x04)
	{//wheel
		macro_mouse.wheel = macro_btn.action[action_index].action;
		hid_mouse_value_send(macro_mouse.click,macro_mouse.delta_x,macro_mouse.delta_y,macro_mouse.wheel);
	}else if(macro_btn.action[action_index].state == 0x05)
	{//xy data
		macro_mouse.delta_x = macro_btn.action[action_index].action>>8;
		macro_mouse.delta_y = macro_btn.action[action_index].action;
		hid_mouse_value_send(macro_mouse.click, macro_mouse.delta_x, macro_mouse.delta_y, macro_mouse.wheel);
	}
	action_index++;
	if(action_index<action_num){
		//delay
		os_timer_start(&macro_task_timer, macro_btn.action[action_index].delay, false);
	}else{
		co_delay_100us(100);
		macro_mouse.wheel=macro_mouse.delta_x = macro_mouse.delta_y = macro_mouse.click = 0;
		hid_mouse_value_send(macro_mouse.click,macro_mouse.delta_x,macro_mouse.delta_y,macro_mouse.wheel);
		co_delay_100us(10);
		memset(kb_table,0,8);
		hid_keyboard_value_send(kb_table);
		co_delay_100us(10);
		mute_table=0;
		hid_consumer_value_send(mute_table);
		co_delay_100us(10);
		hid_keyboard_value_send(kb_table);   /* 全零报文补发一次: 万一上一帧被丢, 兜底解除按键卡住 */
		macro_busy_flag = false;
	}
	
}


void write_dpi(uint8_t *pbuff, uint8_t len)
{
	uint16_t my_dpi = 0;
	printf("[app]set dpi:%d\r\n", pbuff[3]);
			if(pbuff[3] == 0){
				my_dpi = (uint16_t)pbuff[4]<<8 | (uint16_t)pbuff[5];
				user_data.dpi_level[0]=my_dpi/50;
			}else if(pbuff[3] == 1){
				my_dpi = (uint16_t)pbuff[6]<<8 | (uint16_t)pbuff[7];
				user_data.dpi_level[1]=my_dpi/50;
			}else if(pbuff[3] == 2){
				my_dpi = (uint16_t)pbuff[8]<<8 | (uint16_t)pbuff[9];
				user_data.dpi_level[2]=my_dpi/50;
			}else if(pbuff[3] == 3){
				my_dpi = (uint16_t)pbuff[10]<<8 | (uint16_t)pbuff[11];
				user_data.dpi_level[3]=my_dpi/50;
			}else if(pbuff[3] == 4){
				my_dpi = (uint16_t)pbuff[12]<<8 | (uint16_t)pbuff[13];
				user_data.dpi_level[4]=my_dpi/50;
			}else if(pbuff[3] == 5){
				my_dpi = (uint16_t)pbuff[14]<<8 | (uint16_t)pbuff[15];
				user_data.dpi_level[5]=my_dpi/50;
			}
			sensor_dpi_init(pbuff[3]);

}
//------------------write rate-----------------------

void set_rate_init(void)
{
	if(device_param.mode == WORK_BT1_MODE)
		device_param.curr_report_rate=8;
	else if(device_param.mode == WORK_24G_MODE)
		device_param.curr_report_rate=user_data.rate_g24;
	else if(device_param.mode == WORK_USB_MODE)
		device_param.curr_report_rate=user_data.rate_usb;
}

void write_rate(uint16_t rate)
{
	if(device_param.mode == WORK_24G_MODE){
		if(user_data.rate_g24 != rate){
			if(rate<2)
				rate=2;
			user_data.rate_g24 = rate;
			user_data_storage_do(true);
		}
	}else if(device_param.mode == WORK_USB_MODE){
		if(user_data.rate_usb != rate){
			user_data.rate_usb = rate;
			user_data_storage_do(true);
		}
	}
	set_rate_init();
}

//-----------------read dpi+rate--------------------
void mouse_dpi_rate(void)
{
	uint8_t tx_buff[20];
	//printf("dpi:%d\r\n",user_data.dpi);
	tx_buff[0] = 0x0A;
	tx_buff[1] = 0x11;
	tx_buff[2] = 0x0f;
	
//	for(uint8_t i=0;i<14;i++){
//		tx_buff[3+i]=i;
//	}
	tx_buff[3] = user_data.dpi;//current dpi
	tx_buff[4] = (user_data.dpi_level[0]*50)>>8;//level1 high bit
	tx_buff[5] = user_data.dpi_level[0]*50;//level1 low bit
	
	tx_buff[6] = (user_data.dpi_level[1]*50)>>8;//level2 high bit
	tx_buff[7] = user_data.dpi_level[1]*50;//level2 low bit
	
	tx_buff[8] = (user_data.dpi_level[2]*50)>>8;//level3 high bit
	tx_buff[9] = user_data.dpi_level[2]*50;//level3 low bit
	
	tx_buff[10] = (user_data.dpi_level[3]*50)>>8;//level4 high bit
	tx_buff[11] = user_data.dpi_level[3]*50;//level4 low bit
	
	tx_buff[12] = (user_data.dpi_level[4]*50)>>8;//level5 high bit
	tx_buff[13] = user_data.dpi_level[4]*50;//level5 low bit
	
	tx_buff[14] = (user_data.dpi_level[5]*50)>>8;//level6 high bit
	tx_buff[15] = user_data.dpi_level[5]*50;//level6 low bit
	if(device_param.mode == WORK_24G_MODE)
		tx_buff[16] = user_data.rate_g24;//rate
	else if(device_param.mode == WORK_USB_MODE)
		tx_buff[16] = user_data.rate_usb;//rate
	else
		tx_buff[16] = 0x08;
	
	tx_buff[17] = device_param.mode;
	tx_buff[18]=user_data.idle_time;
	tx_buff[19]=user_data.sleep_time;
	//printf("mode:%d\r\n",device_param.mode);
		ble_app_data_tx(tx_buff,sizeof(tx_buff));
}

//-------------------write macro_button----------------
void macro_button_set(uint8_t *buff)
{
	if(buff[3] >= 0x05)
	{
		buff[3]=0;
	}
	uint8_t max=0;
	if(buff[4] == 0)
		max = ((buff[1] >= 11) ? 11 : buff[1]);
	else if(buff[4] == 1)
		max = ((buff[1] >= 22) ? 11 : buff[1]-11);
	else if(buff[4] == 2)
		max = ((buff[1] == 33) ? 11 : buff[1]-22);
	else
		return ;
	if (buff[4] == 0)   /* 首包(buff[4]==0)清零累加器: 丢任何一包后cur_num失步, 会让后续所有按键配置永远凑不齐action_max而静默不保存(表现为"宏没存住, 重启失效") */
		cur_num = 0;
	cur_num+=max;
	
	macro_btn.action_max=buff[1];
	for(uint8_t i=1;i<=max;i++){
			macro_btn.action[buff[4]*11+i-1].state=buff[i*5];
			//printf("act_idx:%x\r\n",buff[4]*11+i-1);
			
			macro_btn.action[buff[4]*11+i-1].delay = buff[i*5+1]<<8 | buff[i*5+2];
			macro_btn.action[buff[4]*11+i-1].action = buff[i*5+3]<<8 | buff[i*5+4];
	}
	
	macro_btn.button_fun = 1;
	printf("button_index:%d, num:%x, cur_num:%x, max:%x\r\n",buff[3],max, cur_num, macro_btn.action_max);
	if(macro_btn.action_max == cur_num){
		cur_num=0;
	user_button_storage_do(buff[3]);
	}
}

void macro_function(uint8_t action_max)
{
	action_index = 0;
	action_num = action_max;
	macro_busy_flag = true;
	//printf("macro start\r\n");
	os_timer_start(&macro_task_timer, 10, false);
}

void read_macro_buton(void)
{
	for(uint16_t i=0;i<220;i++)
		printf("state:%02x,delay:%04x,act:%04x\r\n",macro_btn.action[i].state,macro_btn.action[i].delay,macro_btn.action[i].action);
}

//------------------normal button-----------------------
void normal_button_set(uint8_t *buff)
{
	if(buff[3] >= 0x05)
	{
		buff[3]=0;
	}
	macro_btn.key_value = buff[4];
	macro_btn.button_fun = 0;
	user_button_storage_do(buff[3]);
}

//------------------reset button-----------------------
void button_reset(uint8_t *buff)
{
	if(buff[3] >= 0x05)
	{
		buff[3]=0;
	}
	macro_btn.key_value = buff[4];
	macro_btn.button_fun = 0xff;
	user_button_storage_do(buff[3]);
}

//------------------set sleep time-----------------------
void set_sleep(uint8_t sleep1,uint8_t sleep2)
{
	//printf("sleep1:%d,sleep2:%d\r\n",user_data.sleep1,user_data.sleep2);
	
		if((user_data.idle_time != sleep1) || (user_data.sleep_time != sleep2)){
			user_data.idle_time = sleep1;
			user_data.sleep_time = sleep2;
			device_param.device_sleep_cnt = 0;
			user_data_storage_do(true);
		}

}

/* 按键配置保护窗: 重连后~1s会自动到达一条0xFF命令把宏配置抹回默认(fun:255,max:0),
   即"重启后宏失效"真因(配置本身已活过重启, 见boot快照)。连接建立/USB插入后10s内
   拒绝0xFF/0x11改键写flash命令并打印拦截日志; 0x10宏下发不受限, 上位机重推宏不受影响 */
static uint8_t btn_cfg_guard_s = 0;
void btn_cfg_guard_start(void) { btn_cfg_guard_s = 10; }
void btn_cfg_guard_tick(void) { if (btn_cfg_guard_s) btn_cfg_guard_s--; }

void button_func_set(uint8_t *p_data, uint8_t len)
{
	uint8_t buf[16];
	switch (p_data[2])
	{
		
		case 0x0f:
			switch (p_data[1]){
				case 0x0e://write customize button
					break;
				
				case 0x10://write dpi
//					app_dpi_set(p_data, len);
//					user_data_storage_do(true);
					break;
				
				case 0x12://write rate
					write_rate(p_data[3]);
					break;
				
				case 0x11://read dpi+rate
					mouse_dpi_rate();
					break;
				
				case 0x13://read color
					break;
				
				case 0x14://set sleep time
					set_sleep(p_data[3],p_data[4]);
					break;
				
			}
			break;
			
		case 0xFF://reset button: 重连自动同步借此抹宏配置, 保护窗内拦截
			if (btn_cfg_guard_s)
				printf("[btn-cfg]blocked cmd FF idx:%u guard:%us\r\n", p_data[3], btn_cfg_guard_s);
			else
				button_reset(p_data);
			break;
			
		case 0x10://write macro_button
			macro_button_set(p_data);
			break;
		
		case 0x11://write normal_button: 同样纳入保护窗, 防自动同步改键
			if (btn_cfg_guard_s)
				printf("[btn-cfg]blocked cmd 11 idx:%u guard:%us\r\n", p_data[3], btn_cfg_guard_s);
			else
				normal_button_set(p_data);
			break;

	}
}