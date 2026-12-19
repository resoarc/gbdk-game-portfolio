#ifndef EVENT_SCRIPT_RUNTIME_H
#define EVENT_SCRIPT_RUNTIME_H

#include <gb/gb.h>
#include "map_event_runtime.h"

#define MAP_EVENT_SCRIPT_COUNT 64u
#define EVENT_EDITOR_FLAG_BASE 128u
#define EVENT_EDITOR_FLAG_COUNT 128u

#define EVSCRIPT_OP_END          0u
#define EVSCRIPT_OP_MESSAGE      1u
#define EVSCRIPT_OP_SET_FLAG     2u
#define EVSCRIPT_OP_CLEAR_FLAG   3u
#define EVSCRIPT_OP_IF_FLAG_GOTO 4u
#define EVSCRIPT_OP_GIVE_ITEM    5u
#define EVSCRIPT_OP_CHANGE_AREA  6u
#define EVSCRIPT_OP_BATTLE       7u
#define EVSCRIPT_OP_SHOP         8u
#define EVSCRIPT_OP_SAVE         9u
#define EVSCRIPT_OP_HEAL         10u
#define EVSCRIPT_OP_REFRESH      11u
#define EVSCRIPT_OP_RESTORE_FIELD 12u
#define EVSCRIPT_OP_GIVE_MONEY   13u
#define EVSCRIPT_OP_TAKE_ITEM    14u
#define EVSCRIPT_OP_IF_NOT_FLAG_GOTO 15u
#define EVSCRIPT_OP_IF_ITEM_GOTO 16u
#define EVSCRIPT_OP_TAKE_MONEY   17u
#define EVSCRIPT_OP_IF_MONEY_GOTO 18u
#define EVSCRIPT_OP_PLAY_MUSIC   19u
#define EVSCRIPT_OP_CHEST_ITEM   20u
#define EVSCRIPT_OP_WAIT         21u
#define EVSCRIPT_OP_CALL_EVENT   22u

UINT8 event_script_flag_get(UINT8 flag_id) BANKED;
void event_script_flag_set(UINT8 flag_id, UINT8 value) BANKED;
UINT8 event_script_runtime_run(UINT8 event_id, UINT8 current_area) BANKED;

#endif
