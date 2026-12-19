#ifndef SCENARIO_TRANSITION_TILES_H
#define SCENARIO_TRANSITION_TILES_H

#include <gb/gb.h>

void scenario_transition_tiles_load(UINT8 entrance_first_tile, UINT8 next_first_tile) BANKED;
void scenario_transition_tiles_load_factory_conveyor(UINT8 first_tile) BANKED;

#endif /* SCENARIO_TRANSITION_TILES_H */
