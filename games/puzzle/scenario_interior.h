#ifndef SCENARIO_INTERIOR_H
#define SCENARIO_INTERIOR_H

#include <gb/gb.h>
#include "field_feature_runtime.h"

#define SCENARIO_INTERIOR_NONE 0u
#define SCENARIO_INTERIOR_SITE_COUNT 56u
#define SCENARIO_CHEST_SLOTS_PER_FLOOR 3u
#define SCENARIO_CHEST_FLAG_BYTES 84u

UINT8 scenario_interior_area_for_event(UINT8 event_id) BANKED;
UINT8 scenario_interior_is_village_area(UINT8 area) BANKED;
UINT8 scenario_interior_is_dungeon_area(UINT8 area) BANKED;
UINT8 scenario_interior_is_ruins_area(UINT8 area) BANKED;
UINT8 scenario_interior_is_any_area(UINT8 area) BANKED;
UINT8 scenario_interior_is_single_floor_area(UINT8 area) BANKED;
UINT8 scenario_interior_floor(UINT8 area) BANKED;
UINT8 scenario_interior_next_floor_area(UINT8 area) BANKED;
UINT8 scenario_interior_prev_floor_area(UINT8 area) BANKED;
UINT8 scenario_interior_event_for_area(UINT8 area) BANKED;
UINT8 scenario_interior_village_name_message(UINT8 area) BANKED;
void scenario_interior_capture_return(UINT8 area, UINT8 chunk_x, UINT8 chunk_y, UINT8 tx, UINT8 ty, UINT8 dir) BANKED;
void scenario_interior_return_to_world(UINT8 interior_area, UINT8 before_msg) BANKED;
UINT8 scenario_interior_handle_boss(UINT8 area) BANKED;
UINT8 scenario_interior_guard_defeated(UINT8 area) BANKED;
UINT8 scenario_interior_guard_palette(UINT8 area) BANKED;
UINT8 scenario_interior_handle_chest(UINT8 area, UINT8 tx, UINT8 ty) BANKED;
UINT8 scenario_interior_chest_opened_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED;
UINT8 scenario_interior_battle_pending(void) BANKED;
void scenario_interior_battle_result(UINT8 won) BANKED;
UINT8 scenario_interior_battle_commit(void) BANKED;
/* rpg836: transient WRAM bridge for guarded/dragon chest rewards.
 * These are intentionally data symbols, not new BANKED wrappers, so Bank 0
 * gains no additional trampoline for the reward handoff. */
extern UINT8 scenario_external_reward_flag;
extern UINT8 scenario_external_reward_item;
extern UINT8 scenario_external_reward_pending;
void scenario_interior_chests_clear(void) BANKED;
void scenario_interior_chests_copy_to(UINT8 *dst) BANKED;
void scenario_interior_chests_copy_from(const UINT8 *src) BANKED;

#endif
