#pragma bank 16

#include <gb/gb.h>
#include "itil_tower_runtime.h"

/*
 * Template phase 4: stable ABI stub used when FEATURE_ITIL=0.
 * Legacy callers remain untouched. The module contributes no quiz data,
 * inventory rewards, dialogue, or tower state when disabled.
 */
BANKREF(itil_tower_runtime_bank)

void itil_tower_start(void) BANKED { }
void itil_tower_next_floor(void) BANKED { }
UINT8 itil_tower_get_floor(void) BANKED { return 1u; }
UINT8 itil_tower_can_advance(void) BANKED { return 0u; }
UINT8 itil_tower_ask_question(void) BANKED { return 0u; }
UINT8 itil_tower_grant_reward(UINT8 random_value) BANKED {
    (void)random_value;
    return 0u;
}
void itil_tower_show_floor_banner(void) BANKED { }
void itil_tower_show_need_answer(void) BANKED { }
void itil_tower_show_wrong_exit(void) BANKED { }
void itil_tower_show_reward(UINT8 item_id) BANKED { (void)item_id; }
