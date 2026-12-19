#ifndef BATTLE_ENEMY_SAFE_RUNTIME_H
#define BATTLE_ENEMY_SAFE_RUNTIME_H

#include <gb/gb.h>

/*
 * rpg553:
 * Safe battle enemy rendering gateway.
 *
 * Keep Bank 0 as a dispatcher.  Enemy rendering experiments go through this
 * banked module instead of growing battle_enter_render_once() in main.c.
 */
#define BATTLE_ENEMY_OBJ_TILE_BASE   46u
#define BATTLE_ENEMY_OBJ_SPRITE_BASE 31u

void battle_enemy_safe_runtime_draw_obj_2x2(void) BANKED;

/*
 * BG path for the next step.
 * This is intentionally not called in rpg553.
 * After rpg553 is confirmed stable, enable this as a 1-tile BG smoke test.
 */
void battle_enemy_safe_runtime_bg_probe_1tile(void) BANKED;
void battle_enemy_safe_runtime_bg_enemy_1tile(void) BANKED;
void battle_enemy_safe_runtime_bg_enemy_2x2(void) BANKED;
void battle_enemy_safe_runtime_bg_enemy_4x4(void) BANKED;
void battle_enemy_safe_runtime_draw_formation(UINT8 count, const UINT8 *sprite_kinds, const UINT8 *size_kinds, const UINT8 *alive_flags) BANKED;

#endif
