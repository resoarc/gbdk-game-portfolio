#ifndef ENEMY_TOWER_L_BANK_H
#define ENEMY_TOWER_L_BANK_H

#include <gb/gb.h>

BANKREF_EXTERN(enemy_tower_l_bank)

#define BATTLE_ENEMY_TOWER_L_COLS 13u
#define BATTLE_ENEMY_TOWER_L_ROWS 12u
#define BATTLE_ENEMY_TOWER_L_TILES 156u

void battle_enemy_tower_l_load_tiles_bank1(UINT8 first_tile) BANKED;
void battle_enemy_tower_l_draw_masked(UINT8 x, UINT8 y, UINT8 first_tile, UINT8 attr) BANKED;

#endif
