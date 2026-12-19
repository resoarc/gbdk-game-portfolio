#ifndef MAP_EVENT_RUNTIME_H
#define MAP_EVENT_RUNTIME_H

#include <gb/gb.h>

#define MAP_EVENT_ACTION_NONE 0u
#define MAP_EVENT_ACTION_HANDLED 1u
#define MAP_EVENT_ACTION_FIELD_REFRESH 2u
#define MAP_EVENT_ACTION_SAVE 3u
#define MAP_EVENT_ACTION_RESTORE_FIELD 4u
#define MAP_EVENT_ACTION_ITIL_NPC 5u
#define MAP_EVENT_ACTION_TILE_REFRESH 6u

UINT8 map_event_runtime_apply_transition(UINT8 event_id, UINT8 current_area) BANKED;
UINT8 map_event_runtime_apply_special_event(UINT8 event_id, UINT8 current_area) BANKED;
UINT8 map_event_runtime_apply_interact_event(UINT8 event_id, UINT8 current_area, UINT8 tx, UINT8 ty, UINT8 player_tx, UINT8 player_ty, UINT8 object_kind) BANKED;

#endif
