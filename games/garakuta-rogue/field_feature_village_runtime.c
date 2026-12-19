#pragma bank 5

#include <gb/gb.h>
#include "field_feature_runtime.h"
#include "scenario_interior.h"
#include "party_runtime.h"
#include "audio.h"
#include "messages.h"
#include "garakuta_dungeon_runtime.h"
#include "garakuta_rogue_runtime.h"

BANKREF(field_feature_runtime_bank)

/* V025 derived profile: retain only generic village interactions.
 * RPG field/dungeon/chest/boss/encounter semantics are deliberately absent. */
UINT8 field_feature_map_event(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    if (scenario_interior_is_village_area(area)) {
        /* V009: the existing south opening now leads to the generated dungeon. */
        if (tx == 2u && ty == 14u) return MAP_EVENT_DUNGEON;
        if (ty == 3u && (tx == 3u || tx == 4u || tx == 5u)) return MAP_EVENT_SHOP_INN;
        if (ty == 3u && (tx == 7u || tx == 8u || tx == 9u)) return MAP_EVENT_SHOP_ITEM;
        if (ty == 3u && (tx == 11u || tx == 12u || tx == 13u)) return MAP_EVENT_SHOP_EQUIP;
        if (tx == 8u && ty == 8u) return MAP_EVENT_SAVE_POINT;
        if (tx == 5u && ty == 8u) return MAP_EVENT_TOWN_VILLAGER;
        return MAP_EVENT_NONE;
    }

    if (GARAKUTA_DUNGEON_IS_AREA(area)) {
        return garakuta_dungeon_event_at(area, tx, ty);
    }

    /* Preserve the old compact town map if a derived game chooses it directly. */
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
    if (GARAKUTA_DUNGEON_IS_AREA(area)) return AUDIO_TRACK_DUNGEON;
    if (area == AREA_TOWN || area == AREA_PORT || area == AREA_EAST_TOWN || scenario_interior_is_village_area(area)) {
        return AUDIO_TRACK_TOWN;
    }
    return AUDIO_TRACK_FIELD;
}

UINT8 field_feature_random_encounter_should_start_runtime(UINT8 area, UINT8 can_check, UINT8 tx, UINT8 ty, UINT8 *grace_steps, UINT8 *rand_seed_ptr, UINT8 field_rate) BANKED {
    (void)tx; (void)ty; (void)grace_steps; (void)rand_seed_ptr; (void)field_rate;
    /* This callback is already reached once after every committed field step.
     * Reuse it as the rogue turn boundary instead of editing lineage-sensitive
     * main.c. */
    if (can_check && GARAKUTA_DUNGEON_IS_AREA(area)) {
        garakuta_rogue_after_player_step();
    }
    return 0u;
}

UINT8 field_feature_chest_flag(UINT8 area) BANKED {
    (void)area;
    return FLAG_TOWN_CHEST;
}
