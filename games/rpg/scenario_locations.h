#ifndef SCENARIO_LOCATIONS_H
#define SCENARIO_LOCATIONS_H

#include <gb/gb.h>
#include "field_feature_runtime.h"
#include "scenario_flags.h"

UINT8 scenario_locations_event_at(UINT8 chunk_x, UINT8 chunk_y, UINT8 tx, UINT8 ty) BANKED;
UINT8 scenario_locations_is_scenario_event(UINT8 event_id) BANKED;
UINT8 scenario_locations_is_main_event(UINT8 event_id) BANKED;
UINT8 scenario_locations_is_side_event(UINT8 event_id) BANKED;
UINT8 scenario_locations_flag_for_event(UINT8 event_id) BANKED;
UINT8 scenario_locations_msg_for_event(UINT8 event_id) BANKED;
UINT8 scenario_locations_main_id_for_event(UINT8 event_id) BANKED;
UINT8 scenario_locations_side_id_for_event(UINT8 event_id) BANKED;
UINT8 scenario_locations_prev_route_flag_for_event(UINT8 event_id) BANKED;
UINT8 scenario_locations_world_pos_for_event(UINT8 event_id, UINT8 *out_x, UINT8 *out_y) BANKED;

#endif
