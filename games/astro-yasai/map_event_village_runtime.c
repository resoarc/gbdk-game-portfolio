#pragma bank 17

#include <gb/gb.h>
#include "map_event_runtime.h"
#include "field_feature_runtime.h"
#include "messages.h"
#include "shop_runtime.h"
#include "save_runtime.h"
#include "save_bridge_runtime.h"
#include "scenario_interior.h"
#include "event_script_runtime.h"

BANKREF(map_event_village_runtime_bank)

extern SaveSnapshot save_snapshot_work;

/*
 * Template V026 fixed-village map-event runtime.
 *
 * Keep only generic village-safe interactions:
 * - normal scripted/custom NPC talk
 * - village-name NPC talk
 * - shops / inn
 * - save point
 *
 * Deliberately omit RPG world transitions, dungeon stairs, chests, bosses,
 * quest progression and story flags. The fixed-village field feature layer
 * also blocks the village exit, so transitions return no action here.
 */

static UINT8 village_custom_talk_msg(UINT8 event_id) {
    if (event_id >= MAP_EVENT_CUSTOM_TALK0 && event_id <= MAP_EVENT_CUSTOM_TALK7) {
        return (UINT8)(MSG_CUSTOM_TALK0 + (event_id - MAP_EVENT_CUSTOM_TALK0));
    }
    return MSG_NONE;
}

UINT8 map_event_runtime_apply_special_event(UINT8 event_id, UINT8 current_area) BANKED {
    UINT8 msg;
    (void)current_area;

    msg = village_custom_talk_msg(event_id);
    if (msg != MSG_NONE) {
        message_show(msg);
        return 1u;
    }
    return 0u;
}

UINT8 map_event_runtime_apply_interact_event(UINT8 event_id, UINT8 current_area,
                                             UINT8 tx, UINT8 ty,
                                             UINT8 player_tx, UINT8 player_ty,
                                             UINT8 object_kind) BANKED {
    UINT8 script_action;
    (void)tx;
    (void)ty;
    (void)player_tx;
    (void)player_ty;
    (void)object_kind;

    /* Keep editor/scripted village NPCs working. Derived scripts are expected
     * to be data-only interactions; RPG transition/battle semantics are gated
     * by the optional modules behind them. */
    script_action = event_script_runtime_run(event_id, current_area);
    if (script_action != MAP_EVENT_ACTION_NONE) return script_action;

    if (map_event_runtime_apply_special_event(event_id, current_area)) {
        return MAP_EVENT_ACTION_HANDLED;
    }

    if (event_id == MAP_EVENT_SAVE_POINT) {
        save_bridge_build_snapshot(&save_snapshot_work);
        save_runtime_save_select(&save_snapshot_work);
        return MAP_EVENT_ACTION_RESTORE_FIELD;
    }

    if (event_id == MAP_EVENT_TOWN_VILLAGER) {
        message_show(scenario_interior_village_name_message(current_area));
        return MAP_EVENT_ACTION_HANDLED;
    }

    if (shop_runtime_handle_event(event_id)) {
        return MAP_EVENT_ACTION_RESTORE_FIELD;
    }

    return MAP_EVENT_ACTION_NONE;
}

UINT8 map_event_runtime_apply_transition(UINT8 event_id, UINT8 current_area) BANKED {
    (void)event_id;
    (void)current_area;
    return 0u;
}
