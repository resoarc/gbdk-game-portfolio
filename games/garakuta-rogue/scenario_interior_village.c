#pragma bank 45

#include <gb/gb.h>
#include "scenario_interior.h"
#include "scenario_locations.h"
#include "messages.h"

BANKREF(scenario_interior_village_bank)

/* V024 derived-game implementation: village identities only.  Dungeon, ruins,
 * stair, boss and chest semantics deliberately return false/no-op values. */
static const UINT8 scenario_village_events[AREA_SCENARIO_VILLAGE_COUNT] = {
    MAP_EVENT_SCENARIO_MAIN_BASE + 0u,
    MAP_EVENT_SCENARIO_MAIN_BASE + 3u,
    MAP_EVENT_SCENARIO_MAIN_BASE + 5u,
    MAP_EVENT_SCENARIO_MAIN_BASE + 6u,
    MAP_EVENT_SCENARIO_MAIN_BASE + 10u,
    MAP_EVENT_SCENARIO_MAIN_BASE + 15u,
    MAP_EVENT_SCENARIO_MAIN_BASE + 17u,
    MAP_EVENT_SCENARIO_MAIN_BASE + 20u,
    MAP_EVENT_SCENARIO_MAIN_BASE + 26u,
    MAP_EVENT_SCENARIO_MAIN_BASE + 27u,
    MAP_EVENT_SCENARIO_SQ_BASE + 14u,
    MAP_EVENT_SCENARIO_SQ_BASE + 16u,
    MAP_EVENT_SCENARIO_SQ_BASE + 21u,
    MAP_EVENT_SCENARIO_SQ_BASE + 25u,
    MAP_EVENT_SCENARIO_SQ_BASE + 26u,
    MAP_EVENT_SCENARIO_SQ_BASE + 29u
};

#define SCENARIO_EXTRA_VILLAGE_EVENT (MAP_EVENT_SCENARIO_SQ_BASE + 3u)

static UINT8 village_event_index(UINT8 event_id) BANKED {
    UINT8 i;
    for (i = 0u; i < AREA_SCENARIO_VILLAGE_COUNT; i++) {
        if (scenario_village_events[i] == event_id) return i;
    }
    return 0xFFu;
}

UINT8 scenario_interior_area_for_event(UINT8 event_id) BANKED {
    UINT8 idx = village_event_index(event_id);
    if (idx != 0xFFu) return (UINT8)(AREA_SCENARIO_VILLAGE_BASE + idx);
    if (event_id == SCENARIO_EXTRA_VILLAGE_EVENT) return AREA_SCENARIO_EXTRA_VILLAGE;
    return SCENARIO_INTERIOR_NONE;
}

UINT8 scenario_interior_is_village_area(UINT8 area) BANKED {
    return (UINT8)((area >= AREA_SCENARIO_VILLAGE_BASE &&
                    area < (UINT8)(AREA_SCENARIO_VILLAGE_BASE + AREA_SCENARIO_VILLAGE_COUNT)) ||
                   area == AREA_SCENARIO_EXTRA_VILLAGE);
}
UINT8 scenario_interior_is_dungeon_area(UINT8 area) BANKED { (void)area; return 0u; }
UINT8 scenario_interior_is_ruins_area(UINT8 area) BANKED { (void)area; return 0u; }
UINT8 scenario_interior_is_any_area(UINT8 area) BANKED { return scenario_interior_is_village_area(area); }
UINT8 scenario_interior_is_single_floor_area(UINT8 area) BANKED { (void)area; return 0u; }
UINT8 scenario_interior_floor(UINT8 area) BANKED { (void)area; return 0u; }
UINT8 scenario_interior_next_floor_area(UINT8 area) BANKED { return area; }
UINT8 scenario_interior_prev_floor_area(UINT8 area) BANKED { return area; }

UINT8 scenario_interior_event_for_area(UINT8 area) BANKED {
    if (area == AREA_SCENARIO_EXTRA_VILLAGE) return SCENARIO_EXTRA_VILLAGE_EVENT;
    if (area >= AREA_SCENARIO_VILLAGE_BASE &&
        area < (UINT8)(AREA_SCENARIO_VILLAGE_BASE + AREA_SCENARIO_VILLAGE_COUNT)) {
        return scenario_village_events[(UINT8)(area - AREA_SCENARIO_VILLAGE_BASE)];
    }
    return MAP_EVENT_NONE;
}

UINT8 scenario_interior_village_name_message(UINT8 area) BANKED {
    if (!scenario_interior_is_village_area(area)) return MSG_TOWN_VILLAGER;
    if (area == AREA_SCENARIO_EXTRA_VILLAGE) return (UINT8)(MSG_SCENARIO_VILLAGE_NAME_BASE + 1u);
    return (UINT8)(MSG_SCENARIO_VILLAGE_NAME_BASE + (area - AREA_SCENARIO_VILLAGE_BASE));
}
