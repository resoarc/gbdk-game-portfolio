#ifndef BATTLE_BANK0_TRIM_RUNTIME_H
#define BATTLE_BANK0_TRIM_RUNTIME_H

#include <gb/gb.h>

/* rpg722:
 * Small battle helpers moved out of non-banked main.c to recover Bank 0 space.
 * All returned strings are copied into a WRAM buffer before returning, so callers
 * never keep a pointer into the banked ROM page.
 */
BANKREF_EXTERN(battle_bank0_trim_runtime_bank)

#define BATTLE_B0TRIM_MSG_EMPTY          0u
#define BATTLE_B0TRIM_MSG_SELECT_TARGET  1u
#define BATTLE_B0TRIM_MSG_MAGIC          2u
#define BATTLE_B0TRIM_MSG_SKILL          3u
#define BATTLE_B0TRIM_MSG_SPARK          4u
#define BATTLE_B0TRIM_MSG_ATTACK         5u
#define BATTLE_B0TRIM_MSG_HEAL           6u
#define BATTLE_B0TRIM_MSG_MAGIC_SPARK    7u
#define BATTLE_B0TRIM_MSG_ITEM_USED      8u
#define BATTLE_B0TRIM_MSG_ENEMY_ATTACK   9u
#define BATTLE_B0TRIM_MSG_DEFEND         10u

UINT16 battle_b0trim_attack_damage(UINT16 attack, UINT16 defense) BANKED;
void battle_b0trim_copy_enemy_line(UINT8 line, const char *name, UINT8 count) BANKED;
const char *battle_b0trim_enemy_line(UINT8 line) BANKED;
const char *battle_b0trim_text(UINT8 id) BANKED;
void battle_b0trim_target_bg_origin(UINT8 slot, UINT8 enemy_count, const UINT8 *size_kinds, UINT8 *col, UINT8 *row) BANKED;
UINT8 battle_b0trim_music_track(UINT8 force_boss, UINT8 palette_set) BANKED;

#endif
