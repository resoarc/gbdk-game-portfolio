#ifndef HUB_MAP_RUNTIME_H
#define HUB_MAP_RUNTIME_H

#include <gb/gb.h>

BANKREF_EXTERN(hub_map_runtime_bank)

UINT8 hub_map_runtime_is_area(UINT8 area) BANKED;
void hub_map_runtime_draw(UINT8 area) BANKED;
void hub_map_runtime_reload_palette(UINT8 area) BANKED;
void hub_map_laundry_reload_palette(void) BANKED;
void hub_map_room_reload_palette(void) BANKED;
void hub_map_laundry_draw(void) BANKED;
void hub_map_room_draw(void) BANKED;

#endif
