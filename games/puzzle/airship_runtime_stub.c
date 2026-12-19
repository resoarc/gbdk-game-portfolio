#pragma bank 53

#include <gb/gb.h>
#include "airship_runtime.h"

/*
 * Optional-module stub for FEATURE_AIRSHIP=0.
 * Keep every legacy caller link-compatible without loading tiles, owning OAM,
 * changing movement, or entering flight mode.
 */
BANKREF(airship_runtime_bank)

UINT8 airship_boarded_public = 0u;

void airship_runtime_init(void) BANKED {
    airship_boarded_public = 0u;
}

void airship_runtime_load_tiles(void) BANKED { }
UINT8 airship_runtime_is_boarded(void) BANKED { return 0u; }
void airship_runtime_set_player_tiles(void) BANKED { }
void airship_runtime_draw_rider(INT16 px, INT16 py) BANKED { (void)px; (void)py; }
void airship_runtime_move_rider(INT16 px, INT16 py) BANKED { (void)px; (void)py; }
void airship_runtime_tick_animation(void) BANKED { }
void airship_runtime_draw_marker(UINT8 current_area_value, UINT8 camera_px_value, UINT8 camera_py_value) BANKED {
    (void)current_area_value;
    (void)camera_px_value;
    (void)camera_py_value;
}
UINT8 airship_runtime_try_action(UINT8 blocked_here, UINT8 object_kind_here) BANKED {
    (void)blocked_here;
    (void)object_kind_here;
    return AIRSHIP_ACTION_NONE;
}
void airship_runtime_get_world_position(UINT8 *world_x, UINT8 *world_y) BANKED {
    if (world_x != 0) *world_x = 0u;
    if (world_y != 0) *world_y = 0u;
}
void airship_runtime_reset_to_astel_front(void) BANKED {
    airship_boarded_public = 0u;
}
