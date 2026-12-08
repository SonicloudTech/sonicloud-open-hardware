#include <string.h>
#include "driver_button.h"
#include "user_button.h"

#include "os_mem.h"
//#include "driver_pmu.h"

#include "co_printf.h"

#define EVENT_CB(ev)    \
	if (handle->cb[ev]) \
	handle->cb[ev]((Button_t)handle,(PressEvent)handle->event,(uint8_t)handle->repeat)

typedef void(*BtnCallback)(void*, PressEvent, uint8_t);

typedef struct Button
{
	uint16_t ticks;
	uint8_t repeat : 4; // max 15
	uint8_t event :4;
	uint8_t state : 3;
	uint8_t debounce_cnt : 3;
	uint8_t active_level : 1;
	uint8_t button_level : 1;
	uint32_t GPIOx;
	uint32_t GPIO_PIN_x;
	BtnCallback cb[EVENT_NUM];
	struct Button *next;
} Button;

extern uint8_t button_gpio_level_get(uint8_t port, uint32_t bit);
extern uint32_t buttons_level_status_get(uint8_t port, uint32_t bit);
extern void button_timer_stop(void);

// button handle list head.
static Button *head_handle = NULL;

// button press up count.
uint32_t gpios_level_status = 0;
uint32_t gpios_press_up_cnt = 0;


/**
 * @brief  Initializes the button struct handle.
 * @param  handle: the button handle struct.
 * @param  attr: button attr instance.
 * @retval Button_t: success:handle,failed:NULL.
 */
Button_t button_init(const Btn_init_attr *attr)
{
	// allocate memory.
	Button *thisHandle = (Button*)os_malloc(sizeof(Button));
	if (!thisHandle)
	{
		co_printf("allocate memory failed\r\n");
		return NULL; // allocate memory failed.
	}

	memset(thisHandle, 0, sizeof(Button));
	thisHandle->event = (uint8_t)NONE_PRESS;
	thisHandle->GPIOx = attr->GPIOx;
	thisHandle->GPIO_PIN_x = attr->GPIO_PIN_x;
	thisHandle->active_level = (uint8_t)attr->active_level;
	thisHandle->button_level = !thisHandle->active_level;

	// Attach the button event callback function
	for (uint8_t i = 0; i < attr->event_num; i++)
	{
		thisHandle->cb[attr->event[i]] =
			(void(*)(void*, PressEvent, uint8_t)) button_callback;
	}

	// start button
	thisHandle->next = head_handle;
	head_handle = thisHandle;
	return (Button_t)thisHandle; // success
}

/**
 * @brief  Button driver core function, driver state machine.
 * @param  handle: the button handle struct.
 * @retval none.
 */
static void button_handler(Button *handle)
{
	uint8_t read_gpio_level = button_gpio_level_get(handle->GPIOx, handle->GPIO_PIN_x);
	if (read_gpio_level == handle->active_level)
		gpios_level_status |= buttons_level_status_get(handle->GPIOx, handle->GPIO_PIN_x);
	else
		gpios_level_status &= ~buttons_level_status_get(handle->GPIOx, handle->GPIO_PIN_x);

	// ticks counter working..
	if ((handle->state) > 0)
		handle->ticks++;

	/*------------button debounce handle---------------*/
	if (read_gpio_level != handle->button_level)
	{ // not equal to prev one
	 // continue read 3 times same new level change
		if (++(handle->debounce_cnt) >= DEBOUNCE_TICKS)
		{
			handle->button_level = read_gpio_level;
			handle->debounce_cnt = 0;
		}
	}
	else
	{ // leved not change ,counter reset.
		handle->debounce_cnt = 0;
	}

	/*-----------------State machine-------------------*/
	switch (handle->state)
	{
		case 0:
			if (handle->button_level == handle->active_level)
			{ // start press down
				handle->event = (uint8_t)PRESS_DOWN;
				EVENT_CB(PRESS_DOWN);
				handle->ticks = 0;
				handle->repeat = 1;
				handle->state = 1;
			}
			else
			{
				handle->event = (uint8_t)NONE_PRESS;
			}
			break;

		case 1:
			if (handle->button_level != handle->active_level)
			{ // released press up
				handle->event = (uint8_t)PRESS_UP;
				EVENT_CB(PRESS_UP);
				handle->ticks = 0;
				handle->state = 2;
			}
			else if (handle->ticks > LONG_TICKS)
			{
				handle->event = (uint8_t)LONG_PRESS_START;
				EVENT_CB(LONG_PRESS_START);
				handle->state = 5;
			}
			break;

		case 2:
			if (handle->button_level == handle->active_level)
			{ // press down again
				handle->event = (uint8_t)PRESS_DOWN;
				EVENT_CB(PRESS_DOWN);
				handle->repeat++;
				handle->event = (uint8_t)PRESS_REPEAT;
				EVENT_CB(PRESS_REPEAT); // repeat hit
				handle->ticks = 0;
				handle->state = 3;
			}
			else if (handle->ticks > SHORT_TICKS)
			{ // released timeout
				if (handle->repeat == 1)
				{
					handle->event = (uint8_t)SINGLE_CLICK;
					EVENT_CB(SINGLE_CLICK);
				}
				else if (handle->repeat == 2)
				{
					handle->event = (uint8_t)DOUBLE_CLICK;
					EVENT_CB(DOUBLE_CLICK); // repeat hit
				}
				handle->state = 0;
			}
			break;

		case 3:
			if (handle->button_level != handle->active_level)
			{ // released press up
				handle->event = (uint8_t)PRESS_UP;
				EVENT_CB(PRESS_UP);
				if (handle->ticks < SHORT_TICKS)
				{
					handle->ticks = 0;
					handle->state = 2; // repeat press
				}
				else
				{
					handle->state = 0;
				}
			}
			else if (handle->ticks > SHORT_TICKS)
			{
				handle->state = 0;
			}
			break;

		case 5:
			if (handle->button_level == handle->active_level)
			{
				// continue hold trigger
				handle->event = (uint8_t)LONG_PRESS_HOLD;
				EVENT_CB(LONG_PRESS_HOLD);
			}
			else
			{ // released
				handle->event = (uint8_t)PRESS_UP;
				EVENT_CB(PRESS_UP);
				handle->state = 0; // reset
			}
			break;
	}
}

/**
 * @brief  Stop the button work, remove the handle off work list.
 * @param  handle: target handle struct.
 * @retval none.
 */
void button_deInit(Button_t handle)
{
	Button **curr;
	for (curr = &head_handle; *curr;)
	{
		Button *entry = *curr;
		if (entry == (Button*)handle)
		{
			*curr = entry->next;
			os_free(entry);
		}
		else
			curr = &entry->next;
	}
}

/**
 * @brief  background ticks, timer repeat invoking interval 5ms.
 * @param  none.
 * @retval none.
 */
void button_ticks()
{
	Button *target;

	for (target = head_handle; target; target = target->next)
	{
		button_handler(target);
	}
	// add.
	if (gpios_level_status == 0)	// nothing button to press
	{
		if ((++gpios_press_up_cnt) > (SHORT_TICKS + 1))
		{
			gpios_press_up_cnt = 0;
			for (target = head_handle; target; target = target->next)
				target->state = 0;
			button_timer_stop();
		}
	}
	else
	{
		gpios_press_up_cnt = 0;
	}
}

/**
 * @brief Callback Function.
 * @param btn: button instance.
 * @param event: button event.
 * @param repeat: button repeat.
 * @retval none.
 */
void __attribute__((weak)) button_callback(Button_t btn, PressEvent event,
										   uint8_t repeat)
{
	// nothing to do,please rewrite.
}
