#ifndef AIRSHIP_RUNTIME_H
#define AIRSHIP_RUNTIME_H

#include <gb/gb.h>

BANKREF_EXTERN(airship_runtime_bank)

#define AIRSHIP_ACTION_NONE    0u
#define AIRSHIP_ACTION_HANDLED 1u
#define AIRSHIP_ACTION_BOARDED 2u
#define AIRSHIP_ACTION_LANDED  3u
/* rpg786: faster flight while preserving exact 16-pixel tile boundaries.
 * Normal flight advances 4 pixels per frame. Holding B advances 8 pixels.
 * update_player_movement() caps each frame at move_pixels_remaining, so the
 * higher speed cannot skip tile arrival, step events, or landing checks.
 */
#define AIRSHIP_FAST_STEP_PX 4u
#define AIRSHIP_BURST_STEP_PX 8u

extern UINT8 airship_boarded_public;

void airship_runtime_init(void) BANKED;
void airship_runtime_load_tiles(void) BANKED;
UINT8 airship_runtime_is_boarded(void) BANKED;
void airship_runtime_set_player_tiles(void) BANKED;
void airship_runtime_draw_rider(INT16 px, INT16 py) BANKED;
void airship_runtime_move_rider(INT16 px, INT16 py) BANKED;
void airship_runtime_tick_animation(void) BANKED;
void airship_runtime_draw_marker(UINT8 current_area_value, UINT8 camera_px_value, UINT8 camera_py_value) BANKED;
UINT8 airship_runtime_try_action(UINT8 blocked_here, UINT8 object_kind_here) BANKED;
void airship_runtime_get_world_position(UINT8 *world_x, UINT8 *world_y) BANKED;
void airship_runtime_reset_to_astel_front(void) BANKED;

#endif
