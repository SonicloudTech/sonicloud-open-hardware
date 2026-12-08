#ifndef __USER_BOND_H
#define __USER_BOND_H

#include <string.h>
#include "proj_main.h"
#include "gap_api.h"

bool delete_bond_info_by_local_addr(mac_addr_t local_addr);
bool find_bond_info_by_local_addr(mac_addr_t local_addr, gap_mac_addr_t * peer_addr);

void device_mode_select(work_mode_t mode);
void device_pairing_start(work_mode_t curr_mode);

#endif /* __USER_BOND_H */
