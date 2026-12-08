#ifndef __USER_TIMER_H
#define __USER_TIMER_H

#include <stdbool.h>

void user_timer_init(void);
void user_timer_deinit(void);
void mouse_timer_start(void);
void mouse_timer_stop(void);
bool mouse_timer_status_get(void);

#endif /* __USER_TIMER_H */
