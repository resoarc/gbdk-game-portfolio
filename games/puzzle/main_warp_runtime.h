#ifndef MAIN_WARP_RUNTIME_H
#define MAIN_WARP_RUNTIME_H

#include <gb/gb.h>

void field_transition_spiral_close(void) BANKED;
void field_transition_spiral_open(void) BANKED;
void warp_player_to_tile(UINT8 tx, UINT8 ty, UINT8 dir) BANKED;
void respawn_player_at_astel_front(void) BANKED;

#endif
