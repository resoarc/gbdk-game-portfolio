#ifndef MAIN_SUPPORT_RUNTIME_H
#define MAIN_SUPPORT_RUNTIME_H

#include <gb/gb.h>

void init_event_flags(void) BANKED;
void set_event_flag(UINT8 id) BANKED;
UINT8 check_event_flag(UINT8 id) BANKED;
UINT8 random_u8(void) BANKED;
UINT8 current_collision16_at(UINT8 tx, UINT8 ty) BANKED;
UINT8 current_object16_at(UINT8 tx, UINT8 ty) BANKED;
UINT8 actor_px(UINT8 tx) BANKED;
UINT8 actor_py(UINT8 ty) BANKED;
INT16 main_support_screen_x(UINT8 stream_active, UINT8 px, UINT8 camera_px_value) BANKED;
INT16 main_support_screen_y(UINT8 stream_active, UINT8 py, UINT8 camera_py_value) BANKED;
UINT8 main_support_step_toward_u8(UINT8 current, UINT8 target, UINT8 step) BANKED;
UINT8 main_support_camera_tile_from_px(UINT8 px) BANKED;

UINT8 main_support_field_stream_area_active(void) BANKED;
UINT8 main_support_move_direction_from_keys(UINT8 keys) BANKED;
UINT8 main_support_resolve_move(UINT8 area, UINT8 tx, UINT8 ty, UINT8 dir,
                                UINT8 *out_area, UINT8 *out_tx, UINT8 *out_ty,
                                UINT8 *out_face, INT8 *out_vx, INT8 *out_vy) BANKED;
UINT8 main_support_update_camera_for_player(void) BANKED;
void snap_camera_to_player(void) BANKED;
void apply_camera_scroll(void) BANKED;
void main_support_commit_camera_scroll(void) BANKED;
void main_support_finish_frame(UINT8 game_mode_value) BANKED;

#endif
