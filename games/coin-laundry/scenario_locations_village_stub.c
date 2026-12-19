#pragma bank 44

#include <gb/gb.h>
#include "scenario_locations.h"

BANKREF(scenario_locations_bank)

/* V025 fixed-village profile: there is no world-map scenario location registry.
 * Keep the public ABI so legacy callers remain link-compatible. */
UINT8 scenario_locations_event_at(UINT8 chunk_x, UINT8 chunk_y, UINT8 tx, UINT8 ty) BANKED {
    (void)chunk_x; (void)chunk_y; (void)tx; (void)ty;
    return MAP_EVENT_NONE;
}
UINT8 scenario_locations_is_scenario_event(UINT8 event_id) BANKED { (void)event_id; return 0u; }
UINT8 scenario_locations_is_main_event(UINT8 event_id) BANKED { (void)event_id; return 0u; }
UINT8 scenario_locations_is_side_event(UINT8 event_id) BANKED { (void)event_id; return 0u; }
UINT8 scenario_locations_flag_for_event(UINT8 event_id) BANKED { (void)event_id; return 0u; }
UINT8 scenario_locations_msg_for_event(UINT8 event_id) BANKED { (void)event_id; return SCENARIO_MSG_LOCKED; }
UINT8 scenario_locations_main_id_for_event(UINT8 event_id) BANKED { (void)event_id; return 0u; }
UINT8 scenario_locations_side_id_for_event(UINT8 event_id) BANKED { (void)event_id; return 0u; }
UINT8 scenario_locations_prev_route_flag_for_event(UINT8 event_id) BANKED { (void)event_id; return 0u; }
UINT8 scenario_locations_world_pos_for_event(UINT8 event_id, UINT8 *out_x, UINT8 *out_y) BANKED {
    (void)event_id;
    if (out_x) *out_x = 0u;
    if (out_y) *out_y = 0u;
    return 0u;
}
