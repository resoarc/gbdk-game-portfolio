#pragma bank 44
#include <gb/gb.h>
#include "scenario_events.h"
#include "scenario_locations.h"
#include "scenario_dialogue.h"
#include "scenario_rewards.h"
#include "scenario_interior.h"
#include "audio.h"
#include "event_script_runtime.h"
#include "messages.h"
#include "world_map_runtime.h"
BANKREF(scenario_events_bank)

#define MSG_NONE_LOCAL 0xFFu
#define DIR_DOWN_U 0u

/* rpg807: temporary content-test switch.  All scenario towns, star-vein
 * facilities, ruins and dungeons may be entered without route flags. */
#define SCENARIO_TEMP_OPEN_ALL_ENTRANCES 1u
void change_area_marker(UINT8 before_msg, UINT8 area, UINT8 music, UINT8 tx, UINT8 ty, UINT8 dir, UINT8 after_msg);
extern UINT8 player_tx;
extern UINT8 player_ty;
extern UINT8 player_dir;
UINT8 scenario_events_handle(UINT8 event_id, UINT8 current_area) BANKED {
    UINT8 flag_id;
    UINT8 prev_flag;
    UINT8 msg_id;
    UINT8 interior_area;
    UINT8 music;
    if (!scenario_locations_is_scenario_event(event_id)) return 0u;
    flag_id = scenario_locations_flag_for_event(event_id);
    if (scenario_locations_is_main_event(event_id)) {
        prev_flag = scenario_locations_prev_route_flag_for_event(event_id);
        if (!SCENARIO_TEMP_OPEN_ALL_ENTRANCES && prev_flag != 0u && !event_script_flag_get(prev_flag)) {
            message_show(SCENARIO_MSG_LOCKED);
            return 1u;
        }
    }
    msg_id = scenario_dialogue_message_for_event(event_id);
    interior_area = scenario_interior_area_for_event(event_id);
    /* rpg808: entering a town/dungeon is immediate.  Village names are spoken
     * by the guide NPC inside; non-interior scenario events keep their text. */
    if (interior_area == SCENARIO_INTERIOR_NONE) message_show(msg_id);

    /* Villages and non-interior events complete immediately. Dungeon/ruins
     * route flags and rewards are deferred until the fourth-floor boss wins. */
    if (!event_script_flag_get(flag_id) &&
        (interior_area == SCENARIO_INTERIOR_NONE || scenario_interior_is_village_area(interior_area))) {
        event_script_flag_set(flag_id, 1u);
        scenario_rewards_apply(event_id);
    }

    if (interior_area != SCENARIO_INTERIOR_NONE) {
        scenario_interior_capture_return(current_area, world_chunk_x, world_chunk_y,
                                         player_tx, player_ty, player_dir);
        if (scenario_interior_is_village_area(interior_area)) music = AUDIO_TRACK_TOWN;
        else if (scenario_interior_is_ruins_area(interior_area)) music = AUDIO_TRACK_RUINS;
        else music = AUDIO_TRACK_DUNGEON;
        change_area_marker(MSG_NONE_LOCAL, interior_area, music, 2u, 14u, DIR_DOWN_U, msg_id);
    }
    return 1u;
}
