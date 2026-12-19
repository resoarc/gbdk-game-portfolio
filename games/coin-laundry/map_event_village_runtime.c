#pragma bank 17

#include <gb/gb.h>
#include "map_event_runtime.h"
#include "field_feature_runtime.h"
#include "messages.h"
#include "dialogue_portrait_runtime.h"
#include "shop_runtime.h"
#include "save_runtime.h"
#include "save_bridge_runtime.h"
#include "scenario_interior.h"
#include "event_script_runtime.h"
#include "hub_map_runtime.h"
#include "hub_flavor_runtime.h"
#include "player_emotion_runtime.h"
#include "coin_story_runtime.h"

BANKREF(map_event_village_runtime_bank)

extern SaveSnapshot save_snapshot_work;
void change_area_marker(UINT8 before_msg, UINT8 area, UINT8 music, UINT8 tx, UINT8 ty, UINT8 dir, UINT8 after_msg);

#define DIR_DOWN_U 0u
#define DIR_UP_U   1u

/*
 * Template V026 fixed-village map-event runtime.
 * This derived game uses two connected hubs:
 * - AREA_SCENARIO_VILLAGE_BASE   = coin laundry
 * - AREA_SCENARIO_EXTRA_VILLAGE  = room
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

    script_action = event_script_runtime_run(event_id, current_area);
    if (script_action != MAP_EVENT_ACTION_NONE) return script_action;

    if (map_event_runtime_apply_transition(event_id, current_area)) {
        return MAP_EVENT_ACTION_HANDLED;
    }

    if (map_event_runtime_apply_special_event(event_id, current_area)) {
        return MAP_EVENT_ACTION_HANDLED;
    }

    /* The coin laundry work loop has priority only for today's assigned machines.
     * All other object dialogue remains fixed for the duration of a hub visit. */
    if (current_area == AREA_SCENARIO_VILLAGE_BASE &&
        event_id >= MAP_EVENT_LAUNDRY_MACHINE0 &&
        event_id <= MAP_EVENT_LAUNDRY_MACHINE5 &&
        coin_story_machine_work(event_id)) return MAP_EVENT_ACTION_RESTORE_FIELD;
    if (current_area == AREA_SCENARIO_EXTRA_VILLAGE && event_id == MAP_EVENT_ROOM_BED) {
        coin_story_bed_interact();
        return MAP_EVENT_ACTION_RESTORE_FIELD;
    }

    {
        const char *flavor_text = hub_flavor_text(event_id);
        if (flavor_text != 0) {
            UINT8 flavor_emotion = hub_flavor_emotion_id(event_id);
            player_emotion_runtime_show(flavor_emotion);
            dialogue_portrait_show(hub_flavor_face_id(event_id), flavor_text);
            player_emotion_runtime_hide();
            hub_flavor_apply_effect(event_id);
            return MAP_EVENT_ACTION_HANDLED;
        }
    }

    if (event_id == MAP_EVENT_SAVE_POINT) {
        save_bridge_build_snapshot(&save_snapshot_work);
        save_runtime_save_select(&save_snapshot_work);
        return MAP_EVENT_ACTION_RESTORE_FIELD;
    }

    if (event_id == MAP_EVENT_TOWN_VILLAGER) {
        if (current_area == AREA_SCENARIO_VILLAGE_BASE) {
            if (!event_script_flag_get(EVENT_EDITOR_FLAG127)) {
                dialogue_portrait_show_pair(0u, message_get_buffered(MSG_CUSTOM_TALK62),
                                            1u, message_get_buffered(MSG_CUSTOM_TALK63));
                event_script_flag_set(EVENT_EDITOR_FLAG127, 1u);
            } else {
                dialogue_portrait_show_pair(1u, message_get_buffered(MSG_CUSTOM_TALK63),
                                            0u, message_get_buffered(MSG_CUSTOM_TALK62));
                event_script_flag_set(EVENT_EDITOR_FLAG127, 0u);
            }
        } else {
            message_show(scenario_interior_village_name_message(current_area));
        }
        return MAP_EVENT_ACTION_HANDLED;
    }

    if (shop_runtime_handle_event(event_id)) {
        return MAP_EVENT_ACTION_RESTORE_FIELD;
    }

    return MAP_EVENT_ACTION_NONE;
}

UINT8 map_event_runtime_apply_transition(UINT8 event_id, UINT8 current_area) BANKED {
    if (event_id != MAP_EVENT_HUB_DOOR) return 0u;

    if (current_area == AREA_SCENARIO_VILLAGE_BASE) {
        change_area_marker(MSG_NONE, AREA_SCENARIO_EXTRA_VILLAGE,
                           field_feature_music_track(AREA_SCENARIO_EXTRA_VILLAGE),
                           8u, 12u, DIR_UP_U, MSG_NONE);
        hub_map_runtime_reload_palette(AREA_SCENARIO_EXTRA_VILLAGE);
        return 1u;
    }
    if (current_area == AREA_SCENARIO_EXTRA_VILLAGE) {
        change_area_marker(MSG_NONE, AREA_SCENARIO_VILLAGE_BASE,
                           field_feature_music_track(AREA_SCENARIO_VILLAGE_BASE),
                           8u, 12u, DIR_UP_U, MSG_NONE);
        hub_map_runtime_reload_palette(AREA_SCENARIO_VILLAGE_BASE);
        return 1u;
    }

    return 0u;
}
