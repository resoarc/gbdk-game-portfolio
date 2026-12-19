#pragma bank 5

#include <gb/gb.h>
#include "field_feature_runtime.h"
#include "scenario_interior.h"
#include "party_runtime.h"
#include "audio.h"
#include "messages.h"

BANKREF(field_feature_runtime_bank)

/* V025 derived profile: retain only the interactions used by the custom
 * two-hub layout.
 */
UINT8 field_feature_map_event(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    if (area == AREA_SCENARIO_VILLAGE_BASE) {
        /* Six right-wall machines.  They are also hard-solid in
         * scenario_map_runtime_village.c. */
        if (tx == 10u && ty == 4u) return MAP_EVENT_LAUNDRY_MACHINE0;
        if (tx == 10u && ty == 5u) return MAP_EVENT_LAUNDRY_MACHINE1;
        if (tx == 10u && ty == 7u) return MAP_EVENT_LAUNDRY_MACHINE2;
        if (tx == 10u && ty == 8u) return MAP_EVENT_LAUNDRY_MACHINE3;
        if (tx == 10u && ty == 10u) return MAP_EVENT_LAUNDRY_MACHINE4;
        if (tx == 10u && ty == 11u) return MAP_EVENT_LAUNDRY_MACHINE5;

        /* Laundry flavor objects, matched to the compact 16x16 art. */
        if (tx == 4u && ty == 3u) return MAP_EVENT_LAUNDRY_POSTER0;
        if (tx == 5u && ty == 3u) return MAP_EVENT_LAUNDRY_POSTER1;
        if (tx == 4u && ty == 4u) return MAP_EVENT_LAUNDRY_PLANT;
        if (tx == 4u && (ty == 6u || ty == 8u || ty == 10u)) return MAP_EVENT_LAUNDRY_CHAIR;
        if (tx == 4u && ty == 7u) return MAP_EVENT_LAUNDRY_TABLE0;
        if (tx == 4u && ty == 11u) return MAP_EVENT_LAUNDRY_TABLE1;
        if (tx == 7u && ty == 7u) return MAP_EVENT_LAUNDRY_MAT;
        if (ty == 2u && (tx == 7u || tx == 8u)) return MAP_EVENT_LAUNDRY_BACKDOOR;

        if (ty == 13u && (tx == 7u || tx == 8u)) return MAP_EVENT_HUB_DOOR;
        return MAP_EVENT_NONE;
    }
    if (area == AREA_SCENARIO_EXTRA_VILLAGE) {
        /* Room flavor objects. */
        if (tx == 4u && ty == 3u) return MAP_EVENT_ROOM_POSTER0;
        if (tx == 5u && ty == 3u) return MAP_EVENT_ROOM_POSTER1;
        if (tx == 4u && ty == 4u) return MAP_EVENT_ROOM_PLANT;
        if (tx == 11u && ty == 4u) return MAP_EVENT_ROOM_SHELF;
        if (tx == 11u && ty == 5u) return MAP_EVENT_ROOM_VANITY;
        if (tx == 4u && ty == 6u) return MAP_EVENT_ROOM_DESK;
        if (tx == 4u && ty == 7u) return MAP_EVENT_ROOM_CHAIR;
        if (tx == 4u && ty == 9u) return MAP_EVENT_ROOM_STOOL;
        if (tx == 10u && ty == 7u) return MAP_EVENT_ROOM_DRESSER;
        if (tx == 4u && ty == 11u) return MAP_EVENT_ROOM_BEAR;
        if ((tx == 10u || tx == 11u) && ty >= 8u && ty <= 11u) return MAP_EVENT_ROOM_BED;
        if (tx >= 6u && tx <= 8u && ty >= 8u && ty <= 10u) return MAP_EVENT_ROOM_RUG;
        if (ty == 2u && (tx == 7u || tx == 8u)) return MAP_EVENT_ROOM_BACKDOOR;

        if (ty == 13u && (tx == 7u || tx == 8u)) return MAP_EVENT_HUB_DOOR;
        return MAP_EVENT_NONE;
    }

    if (scenario_interior_is_village_area(area)) return MAP_EVENT_NONE;

    if (area == AREA_TOWN || area == AREA_EAST_TOWN || area == AREA_PORT) {
        if (ty == 3u && (tx == 3u || tx == 4u || tx == 5u)) return MAP_EVENT_SHOP_INN;
        if (ty == 3u && (tx == 7u || tx == 8u || tx == 9u)) return MAP_EVENT_SHOP_ITEM;
        if (ty == 3u && (tx == 11u || tx == 12u || tx == 13u)) return MAP_EVENT_SHOP_EQUIP;
        if (tx == 8u && ty == 8u) return MAP_EVENT_SAVE_POINT;
        if (tx == 5u && ty == 8u) return MAP_EVENT_TOWN_VILLAGER;
    }
    return MAP_EVENT_NONE;
}

UINT8 field_feature_chest_flag_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    (void)area; (void)tx; (void)ty;
    return FLAG_TOWN_CHEST;
}

UINT8 field_feature_encounter_rate(UINT8 area, UINT8 field_rate) BANKED {
    (void)area; (void)field_rate;
    return 0u;
}

void field_feature_activate_heal_spring_runtime(void) BANKED {
    party_heal_all_active();
    message_show(MSG_HEAL_SPRING);
}

UINT8 field_feature_music_track(UINT8 area) BANKED {
    if (area == AREA_TOWN || area == AREA_PORT || area == AREA_EAST_TOWN || scenario_interior_is_village_area(area)) {
        return AUDIO_TRACK_TOWN;
    }
    return AUDIO_TRACK_FIELD;
}

UINT8 field_feature_random_encounter_should_start_runtime(UINT8 area, UINT8 can_check, UINT8 tx, UINT8 ty, UINT8 *grace_steps, UINT8 *rand_seed_ptr, UINT8 field_rate) BANKED {
    (void)area; (void)can_check; (void)tx; (void)ty; (void)grace_steps; (void)rand_seed_ptr; (void)field_rate;
    return 0u;
}

UINT8 field_feature_chest_flag(UINT8 area) BANKED {
    (void)area;
    return FLAG_TOWN_CHEST;
}
