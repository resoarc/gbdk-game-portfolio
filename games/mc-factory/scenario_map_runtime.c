#pragma bank 50

#include <gb/gb.h>
#include "map_data.h"
#include "scenario_map_runtime.h"

BANKREF(scenario_map_runtime_bank)

extern const unsigned char scenario_village_object16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char scenario_village_collision16_map[MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char scenario_dungeon_object16_maps[4][MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char scenario_ruins_object16_maps[4][MAP_DATA_HEIGHT][MAP_DATA_WIDTH];
extern const unsigned char scenario_ruins_collision16_maps[4][MAP_DATA_HEIGHT][MAP_DATA_WIDTH];

static UINT8 scenario_map_is_village(UINT8 area) BANKED {
    return (UINT8)((area >= MAP_DATA_AREA_SCENARIO_VILLAGE_BASE &&
                    area < (UINT8)(MAP_DATA_AREA_SCENARIO_VILLAGE_BASE + MAP_DATA_AREA_SCENARIO_VILLAGE_COUNT)) ||
                   area == MAP_DATA_AREA_SCENARIO_EXTRA_VILLAGE);
}

static UINT8 scenario_map_is_extra_dungeon(UINT8 area) BANKED {
    return (UINT8)(area >= MAP_DATA_AREA_SCENARIO_EXTRA_DUNGEON_BASE &&
                   area < (UINT8)(MAP_DATA_AREA_SCENARIO_EXTRA_DUNGEON_BASE + MAP_DATA_AREA_SCENARIO_EXTRA_DUNGEON_COUNT));
}

static UINT8 scenario_map_is_dungeon(UINT8 area) BANKED {
    return (UINT8)((area >= MAP_DATA_AREA_KAMINOYAMA && area <= MAP_DATA_AREA_KAMINOYAMA_LAST) ||
                   (area >= MAP_DATA_AREA_SCENARIO_DUNGEON_BASE &&
                    area < (UINT8)(MAP_DATA_AREA_SCENARIO_DUNGEON_BASE + (MAP_DATA_AREA_SCENARIO_DUNGEON_COUNT << 2u))) ||
                   scenario_map_is_extra_dungeon(area));
}

static UINT8 scenario_map_is_ruins(UINT8 area) BANKED {
    return (UINT8)(area >= MAP_DATA_AREA_SCENARIO_RUINS_BASE &&
                   area < (UINT8)(MAP_DATA_AREA_SCENARIO_RUINS_BASE + (MAP_DATA_AREA_SCENARIO_RUINS_COUNT << 2u)));
}

static UINT8 scenario_map_floor(UINT8 area) BANKED {
    if (area == MAP_DATA_AREA_KAMINOYAMA_F1) return 0u;
    if (area == MAP_DATA_AREA_KAMINOYAMA_F2) return 1u;
    if (area == MAP_DATA_AREA_KAMINOYAMA_F3) return 3u;
    if (scenario_map_is_extra_dungeon(area)) return 3u;
    if (area >= MAP_DATA_AREA_SCENARIO_DUNGEON_BASE && area < (UINT8)(MAP_DATA_AREA_SCENARIO_DUNGEON_BASE + (MAP_DATA_AREA_SCENARIO_DUNGEON_COUNT << 2u))) return (UINT8)((area - MAP_DATA_AREA_SCENARIO_DUNGEON_BASE) & 3u);
    if (scenario_map_is_ruins(area)) return (UINT8)((area - MAP_DATA_AREA_SCENARIO_RUINS_BASE) & 3u);
    return 0u;
}

static UINT8 scenario_map_site(UINT8 area) BANKED {
    /* Reuse the last procedural site style; chest persistence is independent
     * and uses editor flags, so no save bitset is expanded. */
    if (area >= MAP_DATA_AREA_KAMINOYAMA && area <= MAP_DATA_AREA_KAMINOYAMA_LAST) return 55u;
    if (scenario_map_is_extra_dungeon(area)) return (UINT8)(MAP_DATA_AREA_SCENARIO_DUNGEON_COUNT + MAP_DATA_AREA_SCENARIO_RUINS_COUNT + (area - MAP_DATA_AREA_SCENARIO_EXTRA_DUNGEON_BASE));
    if (area >= MAP_DATA_AREA_SCENARIO_DUNGEON_BASE && area < (UINT8)(MAP_DATA_AREA_SCENARIO_DUNGEON_BASE + (MAP_DATA_AREA_SCENARIO_DUNGEON_COUNT << 2u))) return (UINT8)((area - MAP_DATA_AREA_SCENARIO_DUNGEON_BASE) >> 2u);
    if (scenario_map_is_ruins(area)) return (UINT8)(MAP_DATA_AREA_SCENARIO_DUNGEON_COUNT + ((area - MAP_DATA_AREA_SCENARIO_RUINS_BASE) >> 2u));
    if (area == MAP_DATA_AREA_SCENARIO_EXTRA_VILLAGE) return MAP_DATA_AREA_SCENARIO_VILLAGE_COUNT;
    return (UINT8)(area - MAP_DATA_AREA_SCENARIO_VILLAGE_BASE);
}

static UINT8 village_variant_object(UINT8 index, UINT8 tx, UINT8 ty) BANKED {
    UINT8 x1;
    UINT8 x2;
    UINT8 x3;
    x1 = (UINT8)(2u + (index & 3u));
    x2 = (UINT8)(6u + (((index >> 2u) & 3u) << 1u));
    x3 = (UINT8)(13u - ((index + (index >> 2u)) & 3u));
    if (ty == 5u && tx == x1) return (index & 1u) ? 7u : 2u;
    if (ty == 11u && tx == x2) return (index & 2u) ? 7u : 1u;
    if (ty == 13u && tx == x3) return (index & 4u) ? 2u : 7u;
    return 0xFFu;
}

static UINT8 site_variant_object(UINT8 site, UINT8 floor, UINT8 tx, UINT8 ty, UINT8 wall_kind) BANKED {
    UINT8 x1;
    UINT8 y1;
    UINT8 x2;
    UINT8 y2;
    x1 = (UINT8)(3u + ((site + floor) & 3u));
    y1 = (UINT8)(5u + ((site >> 2u) & 3u));
    x2 = (UINT8)(12u - ((site + (floor << 1u)) & 3u));
    y2 = (UINT8)(12u - ((site >> 1u) & 3u));
    if (tx == x1 && ty == y1) return wall_kind;
    if (tx == x2 && ty == y2) return (site & 1u) ? 5u : wall_kind;
    return 0xFFu;
}

static UINT8 final_chamber_object(UINT8 tx, UINT8 ty, UINT8 wall_kind) BANKED {
    /* rpg815: widen the old 5x5 guard alcove into a 10x9 treasure room.
     * The player enters from the south at x=11; the guardian stands in the
     * only opening and all three chests are behind it. */
    if (tx >= 6u && tx <= 15u && ty >= 4u && ty <= 12u) {
        if (ty == 4u || tx == 6u || tx == 15u) return wall_kind;
        if (ty == 12u && tx != 11u) return wall_kind;
        if (ty == 6u && (tx == 8u || tx == 11u || tx == 14u)) return 4u;
        return 0u;
    }
    return 0xFFu;
}

static UINT8 final_chamber_corridor_floor(UINT8 tx, UINT8 ty) BANKED {
    if (ty == 14u && tx >= 2u && tx <= 11u) return 1u;
    if (tx == 11u && ty >= 12u && ty <= 14u) return 1u;
    return 0u;
}

static UINT8 sanitize_template_object(UINT8 value) BANKED {
    /* Kind 3 is reserved for the exact next-floor marker.  Old template maps
     * used it for bars/decorations, which caused stair art to appear everywhere. */
    if (value == 3u) return 0u;
    return value;
}

UINT8 scenario_map_runtime_object_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    UINT8 floor;
    UINT8 site;
    UINT8 value;
    if (tx >= MAP_DATA_WIDTH || ty >= MAP_DATA_HEIGHT) return 1u;
    if (scenario_map_is_village(area)) {
        UINT8 village_index = (area == MAP_DATA_AREA_SCENARIO_EXTRA_VILLAGE) ? MAP_DATA_AREA_SCENARIO_VILLAGE_COUNT : (UINT8)(area - MAP_DATA_AREA_SCENARIO_VILLAGE_BASE);
        if (tx == 2u && (ty == 14u || ty == 15u)) return 0u;
        value = village_variant_object(village_index, tx, ty);
        if (value != 0xFFu) return value;
        return scenario_village_object16_map[ty][tx];
    }
    /* rpg809: use separate object kinds for the entrance/back stair and the
     * forward stair.  Kind 10 uses the supplied entrance art; kind 3 uses the
     * supplied next-floor gate art. */
    if (tx == 2u && ty == 14u) return 10u;
    /* Fourth blue chest for Kaminoyama.  The other three are supplied by the
     * existing final-chamber generator at x=8/11/14, y=6. */
    if (area == MAP_DATA_AREA_KAMINOYAMA_F3 && tx == 8u && ty == 8u) return 4u;
    floor = scenario_map_floor(area);
    if (tx == 14u && ty == 2u) return (UINT8)((floor < 3u && !scenario_map_is_extra_dungeon(area)) ? 3u : 0u);
    site = scenario_map_site(area);
    if (floor == 3u) {
        if (final_chamber_corridor_floor(tx, ty)) return 0u;
        value = final_chamber_object(tx, ty, scenario_map_is_ruins(area) ? 1u : 2u);
        if (value != 0xFFu) return value;
    }
    value = site_variant_object(site, floor, tx, ty, scenario_map_is_ruins(area) ? 1u : 2u);
    if (value != 0xFFu) return value;
    if (scenario_map_is_dungeon(area)) return sanitize_template_object(scenario_dungeon_object16_maps[floor][ty][tx]);
    if (scenario_map_is_ruins(area)) return sanitize_template_object(scenario_ruins_object16_maps[floor][ty][tx]);
    return 1u;
}

UINT8 scenario_map_runtime_collision_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    UINT8 object;
    UINT8 floor;
    UINT8 site;
    UINT8 value;
    if (tx >= MAP_DATA_WIDTH || ty >= MAP_DATA_HEIGHT) return 1u;
    if (scenario_map_is_village(area)) {
        UINT8 village_index = (area == MAP_DATA_AREA_SCENARIO_EXTRA_VILLAGE) ? MAP_DATA_AREA_SCENARIO_VILLAGE_COUNT : (UINT8)(area - MAP_DATA_AREA_SCENARIO_VILLAGE_BASE);
        if (tx == 2u && (ty == 14u || ty == 15u)) return 0u;
        value = village_variant_object(village_index, tx, ty);
        if (value != 0xFFu) return 1u;
        return scenario_village_collision16_map[ty][tx];
    }
    /* Transition markers are walkable event cells. */
    if (tx == 2u && ty == 14u) return 0u;
    if (area == MAP_DATA_AREA_KAMINOYAMA_F3 && tx == 8u && ty == 8u) return 1u;
    floor = scenario_map_floor(area);
    if (tx == 14u && ty == 2u) return 0u;
    site = scenario_map_site(area);
    if (floor == 3u) {
        if (final_chamber_corridor_floor(tx, ty)) return 0u;
        value = final_chamber_object(tx, ty, scenario_map_is_ruins(area) ? 1u : 2u);
        if (value != 0xFFu) return (UINT8)(value == 0u ? 0u : 1u);
    }
    value = site_variant_object(site, floor, tx, ty, scenario_map_is_ruins(area) ? 1u : 2u);
    if (value != 0xFFu) return 1u;
    if (scenario_map_is_ruins(area)) return scenario_ruins_collision16_maps[floor][ty][tx];
    /* rpg805: preserve the previously forgiving cave interior while making
     * the outer edge and the new guarded chamber physically solid. */
    if (tx == 0u || tx == 15u || ty == 0u || ty == 15u) return 1u;
    object = scenario_dungeon_object16_maps[floor][ty][tx];
    (void)object;
    return 0u;
}
