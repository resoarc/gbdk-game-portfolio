#pragma bank 31
#include <gb/gb.h>
#include "battle_enemy_safe_runtime.h"
BANKREF(battle_enemy_safe_runtime_bank)
void battle_enemy_safe_runtime_draw_obj_2x2(void) BANKED { }
void battle_enemy_safe_runtime_bg_probe_1tile(void) BANKED { }
void battle_enemy_safe_runtime_bg_enemy_1tile(void) BANKED { }
void battle_enemy_safe_runtime_bg_enemy_2x2(void) BANKED { }
void battle_enemy_safe_runtime_bg_enemy_4x4(void) BANKED { }
void battle_enemy_safe_runtime_draw_formation(UINT8 count, const UINT8 *sprite_kinds, const UINT8 *size_kinds, const UINT8 *alive_flags) BANKED {
    (void)count; (void)sprite_kinds; (void)size_kinds; (void)alive_flags;
}
