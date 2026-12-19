#pragma bank 45

#include <gb/gb.h>
#include "scenario_interior.h"
#include "inventory.h"

BANKREF(scenario_interior_flow_stub_bank)

#define SCENARIO_RETURN_INVALID 0xFFu

/* Keep the public WRAM bridge symbols so map/event/save callers retain ABI. */
UINT8 scenario_external_reward_flag = SCENARIO_RETURN_INVALID;
UINT8 scenario_external_reward_item = ITEM_NONE;
UINT8 scenario_external_reward_pending = 0u;

/* Preserve the historical save payload width.  Fixed-village games do not use
 * dungeon chests, but keeping these bytes prevents all following save fields
 * from shifting when profiles are switched. */
static UINT8 scenario_chest_open_bits[SCENARIO_CHEST_FLAG_BYTES];

void scenario_interior_capture_return(UINT8 area, UINT8 chunk_x, UINT8 chunk_y, UINT8 tx, UINT8 ty, UINT8 dir) BANKED {
    (void)area; (void)chunk_x; (void)chunk_y; (void)tx; (void)ty; (void)dir;
}
void scenario_interior_return_to_world(UINT8 interior_area, UINT8 before_msg) BANKED {
    (void)interior_area; (void)before_msg;
}
UINT8 scenario_interior_handle_boss(UINT8 area) BANKED { (void)area; return 0u; }
UINT8 scenario_interior_guard_defeated(UINT8 area) BANKED { (void)area; return 1u; }
UINT8 scenario_interior_guard_palette(UINT8 area) BANKED { (void)area; return 0u; }
UINT8 scenario_interior_handle_chest(UINT8 area, UINT8 tx, UINT8 ty) BANKED { (void)area; (void)tx; (void)ty; return 0u; }
UINT8 scenario_interior_chest_opened_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED { (void)area; (void)tx; (void)ty; return 0u; }
UINT8 scenario_interior_battle_pending(void) BANKED { return 0u; }
void scenario_interior_battle_result(UINT8 won) BANKED { (void)won; }
UINT8 scenario_interior_battle_commit(void) BANKED { return 0u; }

void scenario_interior_chests_clear(void) BANKED {
    UINT8 i;
    for (i = 0u; i < SCENARIO_CHEST_FLAG_BYTES; i++) scenario_chest_open_bits[i] = 0u;
    scenario_external_reward_flag = SCENARIO_RETURN_INVALID;
    scenario_external_reward_item = ITEM_NONE;
    scenario_external_reward_pending = 0u;
}
void scenario_interior_chests_copy_to(UINT8 *dst) BANKED {
    UINT8 i;
    if (dst == 0) return;
    for (i = 0u; i < SCENARIO_CHEST_FLAG_BYTES; i++) dst[i] = scenario_chest_open_bits[i];
}
void scenario_interior_chests_copy_from(const UINT8 *src) BANKED {
    UINT8 i;
    if (src == 0) { scenario_interior_chests_clear(); return; }
    for (i = 0u; i < SCENARIO_CHEST_FLAG_BYTES; i++) scenario_chest_open_bits[i] = src[i];
    scenario_external_reward_flag = SCENARIO_RETURN_INVALID;
    scenario_external_reward_item = ITEM_NONE;
    scenario_external_reward_pending = 0u;
}
