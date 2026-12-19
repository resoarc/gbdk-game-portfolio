#pragma bank 50

#include <gb/gb.h>
#include "map_data.h"
#include "scenario_map_runtime.h"

BANKREF(scenario_map_runtime_bank)

extern const unsigned char scenario_village_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char scenario_village_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char scenario_laundry_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char scenario_laundry_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char scenario_room_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char scenario_room_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];

static UINT8 scenario_map_is_village(UINT8 area) {
    return (UINT8)(area == MAP_DATA_AREA_SCENARIO_VILLAGE_BASE ||
                   area == MAP_DATA_AREA_SCENARIO_EXTRA_VILLAGE);
}

static const unsigned char (*scenario_object_map_for_area(UINT8 area))[MAP_DATA_WIDTH] {
    if (area == MAP_DATA_AREA_SCENARIO_VILLAGE_BASE) return scenario_laundry_object16_map;
    if (area == MAP_DATA_AREA_SCENARIO_EXTRA_VILLAGE) return scenario_room_object16_map;
    return scenario_village_object16_map;
}

static const unsigned char (*scenario_collision_map_for_area(UINT8 area))[MAP_DATA_WIDTH] {
    if (area == MAP_DATA_AREA_SCENARIO_VILLAGE_BASE) return scenario_laundry_collision16_map;
    if (area == MAP_DATA_AREA_SCENARIO_EXTRA_VILLAGE) return scenario_room_collision16_map;
    return scenario_village_collision16_map;
}

UINT8 scenario_map_runtime_object_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    const unsigned char (*object_map)[MAP_DATA_WIDTH];
    if (tx >= MAP_DATA_WIDTH || ty >= MAP_DATA_HEIGHT) return 1u;
    if (!scenario_map_is_village(area)) return 1u;
    object_map = scenario_object_map_for_area(area);
    return object_map[ty][tx];
}

UINT8 scenario_map_runtime_collision_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    const unsigned char (*collision_map)[MAP_DATA_WIDTH];

    /* V018: the six 16x16 laundry machines are always solid.
     * Keep this explicit guard in addition to collision16 data so a future
     * furniture-map edit cannot accidentally make a machine walk-through. */
    if (area == MAP_DATA_AREA_SCENARIO_VILLAGE_BASE && tx == 10u &&
        (ty == 4u || ty == 5u || ty == 7u || ty == 8u || ty == 10u || ty == 11u)) {
        return 1u;
    }
    if (tx >= MAP_DATA_WIDTH || ty >= MAP_DATA_HEIGHT) return 1u;
    if (!scenario_map_is_village(area)) return 1u;
    collision_map = scenario_collision_map_for_area(area);
    return collision_map[ty][tx];
}
