#pragma bank 50

#include <gb/gb.h>
#include "map_data.h"
#include "scenario_map_runtime.h"
#include "garakuta_dungeon_runtime.h"

BANKREF(scenario_map_runtime_bank)

extern const unsigned char scenario_village_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char scenario_village_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];

static UINT8 scenario_map_is_village(UINT8 area) {
    return (UINT8)((area >= MAP_DATA_AREA_SCENARIO_VILLAGE_BASE &&
                    area < (UINT8)(MAP_DATA_AREA_SCENARIO_VILLAGE_BASE + MAP_DATA_AREA_SCENARIO_VILLAGE_COUNT)) ||
                   area == MAP_DATA_AREA_SCENARIO_EXTRA_VILLAGE);
}

UINT8 scenario_map_runtime_object_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    if (tx >= MAP_DATA_WIDTH || ty >= MAP_DATA_HEIGHT) return 1u;
    if (GARAKUTA_DUNGEON_IS_AREA(area)) return garakuta_dungeon_object_at(area, tx, ty);
    if (!scenario_map_is_village(area)) return 1u;
    return scenario_village_object16_map[ty][tx];
}

UINT8 scenario_map_runtime_collision_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    if (tx >= MAP_DATA_WIDTH || ty >= MAP_DATA_HEIGHT) return 1u;
    if (GARAKUTA_DUNGEON_IS_AREA(area)) return garakuta_dungeon_collision_at(area, tx, ty);
    if (!scenario_map_is_village(area)) return 1u;
    return scenario_village_collision16_map[ty][tx];
}
