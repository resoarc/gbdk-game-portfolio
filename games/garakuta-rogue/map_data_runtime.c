#include <gb/gb.h>
#include "map_data.h"
#include "world_map_runtime.h"
#include "world_chunk_data.h"
#include "scenario_map_runtime.h"

BANKREF_EXTERN(map_data_bank)

extern const unsigned char collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char town_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char town_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char port_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char port_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char dungeon_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char dungeon_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char ruins_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char ruins_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char field_west_complex_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char field_west_complex_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char field_east_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char field_east_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char sea_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char sea_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char cave1_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char cave1_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char cave2_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char cave2_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char cave3_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char cave3_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char cave4_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char cave4_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char east_town_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char east_town_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];

/* rpg626: safe sea-conversion without camera-loop streaming.
 * Object kind 2(low mountain/rock) and 8(pointed mountain) are displayed as
 * full sea, and sea-like kinds are passable on normal overworld maps.
 * This deliberately does not add any camera-loop / BG streaming logic.
 */
static UINT8 map_data_area_is_sea_test_world(UINT8 area) {
    return (UINT8)(area == MAP_DATA_AREA_FIELD || area == MAP_DATA_AREA_FIELD_EAST || area == MAP_DATA_AREA_SEA);
}


static UINT8 map_data_kind_is_blocking_world(UINT8 kind) {
    /* rpg807 temporary exploration policy:
     * only the pointed mountain and actual sea/coast metatiles are solid.
     * Low mountains, forests, lava/wasteland, towns, caves, bridges and all
     * other land decorations are walkable while the world routes are tested.
     */
    if (kind == 8u) return 1u;                 /* pointed mountain */
    if (kind == 6u) return 1u;                 /* legacy water */
    if (kind >= 12u && kind <= 20u) return 1u; /* sea/coast variants */
    return 0u;
}


/* rpg729: keep these tests NONBANKED/local because map_data_*_at() is called
 * for every visible metatile.  Do not call BANKED scenario_interior helpers here.
 */
static UINT8 map_data_is_scenario_village_area(UINT8 area) {
    return (UINT8)((area >= MAP_DATA_AREA_SCENARIO_VILLAGE_BASE && area < (UINT8)(MAP_DATA_AREA_SCENARIO_VILLAGE_BASE + MAP_DATA_AREA_SCENARIO_VILLAGE_COUNT)) ||
                   area == MAP_DATA_AREA_SCENARIO_EXTRA_VILLAGE);
}
static UINT8 map_data_is_scenario_dungeon_area(UINT8 area) {
    /* rpg859: AREA_KAMINOYAMA reuses the existing banked scenario template.
     * No map array or new REL is introduced. */
    return (UINT8)((area >= MAP_DATA_AREA_KAMINOYAMA && area <= MAP_DATA_AREA_KAMINOYAMA_LAST) ||
                   (area >= MAP_DATA_AREA_SCENARIO_DUNGEON_BASE &&
                    area < (UINT8)(MAP_DATA_AREA_SCENARIO_DUNGEON_BASE + (MAP_DATA_AREA_SCENARIO_DUNGEON_COUNT << 2u))));
}
static UINT8 map_data_is_scenario_ruins_area(UINT8 area) {
    return (UINT8)(area >= MAP_DATA_AREA_SCENARIO_RUINS_BASE && area < (UINT8)(MAP_DATA_AREA_SCENARIO_RUINS_BASE + (MAP_DATA_AREA_SCENARIO_RUINS_COUNT << 2u)));
}
UINT8 map_data_collision16_at(UINT8 area, UINT8 tx, UINT8 ty) NONBANKED {
    UINT8 save_bank;
    UINT8 value;
    UINT8 obj;

    if (tx >= MAP_DATA_WIDTH || ty >= MAP_DATA_HEIGHT) {
        return 1u;
    }
    if (map_data_area_is_sea_test_world(area)) {
        obj = world_chunk_runtime_object16_at(tx, ty);
        return map_data_kind_is_blocking_world(obj);
    }

    /* Legacy caves remain collision-free. Scenario caves now use the
     * banked per-site template so guarded treasure walls are solid. */
    if (area == MAP_DATA_AREA_CAVE_1 || area == MAP_DATA_AREA_CAVE_2 ||
        area == MAP_DATA_AREA_CAVE_3 || area == MAP_DATA_AREA_CAVE_4 ||
        area == MAP_DATA_AREA_DUNGEON || area == MAP_DATA_AREA_TOWER) {
        return 0u;
    }

    if (map_data_is_scenario_village_area(area) || map_data_is_scenario_dungeon_area(area) || map_data_is_scenario_ruins_area(area)) {
        return scenario_map_runtime_collision_at(area, tx, ty);
    }
    save_bank = CURRENT_BANK;
    SWITCH_ROM(BANK(map_data_bank));

    /* Cave/dungeon/tower areas returned before this bank switch.  Keeping
     * their old duplicate tests wasted fixed-bank bytes and made safe AREA
     * expansion impossible. */
    if (area == MAP_DATA_AREA_EAST_TOWN) {
        value = east_town_collision16_map[ty][tx];
    } else if (area == MAP_DATA_AREA_TOWN) {
        value = town_collision16_map[ty][tx];
    } else if (area == MAP_DATA_AREA_PORT) {
        value = port_collision16_map[ty][tx];
    } else if (area == MAP_DATA_AREA_RUINS) {
        value = ruins_collision16_map[ty][tx];
    } else {
        value = collision16_map[ty][tx];
    }

    SWITCH_ROM(save_bank);

    return value;
}

UINT8 map_data_object16_at(UINT8 area, UINT8 tx, UINT8 ty) NONBANKED {
    UINT8 save_bank;
    UINT8 value;

    if (tx >= MAP_DATA_WIDTH || ty >= MAP_DATA_HEIGHT) {
        return 1u;
    }
    if (map_data_area_is_sea_test_world(area)) {
        return world_chunk_runtime_object16_at(tx, ty);
    }

    if (map_data_is_scenario_village_area(area) || map_data_is_scenario_dungeon_area(area) || map_data_is_scenario_ruins_area(area)) {
        return scenario_map_runtime_object_at(area, tx, ty);
    }
    save_bank = CURRENT_BANK;
    SWITCH_ROM(BANK(map_data_bank));

    if (area == MAP_DATA_AREA_EAST_TOWN) {
        value = east_town_object16_map[ty][tx];
    } else if (area == MAP_DATA_AREA_CAVE_1) {
        value = cave1_object16_map[ty][tx];
    } else if (area == MAP_DATA_AREA_CAVE_2) {
        value = cave2_object16_map[ty][tx];
    } else if (area == MAP_DATA_AREA_CAVE_3) {
        value = cave3_object16_map[ty][tx];
    } else if (area == MAP_DATA_AREA_CAVE_4) {
        value = cave4_object16_map[ty][tx];
    } else if (area == MAP_DATA_AREA_TOWN) {
        value = town_object16_map[ty][tx];
    } else if (area == MAP_DATA_AREA_PORT) {
        value = port_object16_map[ty][tx];
    } else if (area == MAP_DATA_AREA_DUNGEON || area == MAP_DATA_AREA_TOWER) {
        value = dungeon_object16_map[ty][tx];
    } else if (area == MAP_DATA_AREA_RUINS) {
        value = ruins_object16_map[ty][tx];
    } else {
        value = object16_map[ty][tx];
    }

    SWITCH_ROM(save_bank);
    return value;
}
