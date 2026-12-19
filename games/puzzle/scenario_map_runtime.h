#ifndef SCENARIO_MAP_RUNTIME_H
#define SCENARIO_MAP_RUNTIME_H

#include <gb/gb.h>

UINT8 scenario_map_runtime_object_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED;
UINT8 scenario_map_runtime_collision_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED;

#endif
