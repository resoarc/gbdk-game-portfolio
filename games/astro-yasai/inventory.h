#ifndef INVENTORY_H
#define INVENTORY_H

#include <gb/gb.h>

#include "item_ids.h"

void inventory_clear(void) BANKED;
void inventory_seed_defaults(void) BANKED;
UINT8 inventory_get_count(UINT8 item_id) BANKED;
UINT8 inventory_has(UINT8 item_id, UINT8 amount) BANKED;
UINT8 inventory_add(UINT8 item_id, UINT8 amount) BANKED;
UINT8 inventory_remove(UINT8 item_id, UINT8 amount) BANKED;
void inventory_copy_to(UINT8 *dst) BANKED;
void inventory_copy_from(const UINT8 *src) BANKED;
void inventory_precache_field_menu(void) BANKED;
void inventory_menu_show_items_loop(void) BANKED;
UINT16 inventory_get_money(void) BANKED;
void inventory_add_money(UINT16 amount) BANKED;
void inventory_set_money(UINT16 amount) BANKED;
UINT8 inventory_spend_money(UINT16 amount) BANKED;
UINT8 inventory_battle_use_auto(UINT8 active_slot) BANKED;
UINT8 inventory_battle_select_use(UINT8 active_slot) BANKED;
const char *inventory_get_item_name(UINT8 item_id) BANKED;

#endif
