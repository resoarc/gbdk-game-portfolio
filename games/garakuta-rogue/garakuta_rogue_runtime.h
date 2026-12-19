#ifndef GARAKUTA_ROGUE_RUNTIME_H
#define GARAKUTA_ROGUE_RUNTIME_H

#include <gb/gb.h>

void garakuta_rogue_reset_run(void) BANKED;
UINT8 garakuta_rogue_enemy_for_area(UINT8 area, UINT8 *tx, UINT8 *ty, UINT8 *hp) BANKED;
void garakuta_rogue_sector_changed(UINT8 area) BANKED;
UINT8 garakuta_rogue_player_attack_tile(UINT8 tx, UINT8 ty) BANKED;
void garakuta_rogue_after_player_step(void) BANKED;
void garakuta_rogue_hud_load(void) BANKED;
void garakuta_rogue_hud_draw(UINT8 area) BANKED;

#endif
