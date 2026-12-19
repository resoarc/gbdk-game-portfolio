#pragma bank 47

#include <gb/gb.h>
#include "main_support_runtime.h"
#include "map_data.h"
#include "field_map_render_runtime.h"
#include "audio.h"
#include "airship_runtime.h"
#include "field_feature_runtime.h"
#include "garakuta_dungeon_runtime.h"
#include "world_map_runtime.h"

#define MAIN_SUPPORT_EVENT_FLAG_COUNT 36u
#define MAIN_SUPPORT_TILE16_PX 16u
#define MAIN_SUPPORT_MAP16_W 16u
#define MAIN_SUPPORT_MAP16_H 16u
#define MAIN_SUPPORT_CAMERA_CENTER_X 72u
#define MAIN_SUPPORT_CAMERA_CENTER_Y 64u
#define MAIN_SUPPORT_CAMERA_SPEED_PX 2u

/* rpg788: logical camera movement is calculated during the frame, but SCX/SCY
 * are committed immediately after wait_vbl_done().  This keeps the background
 * scroll and the shadow-OAM DMA on the same displayed frame. */
static UINT8 main_support_camera_scroll_pending;
#define MAIN_SUPPORT_SCREEN_PX_W 160u
#define MAIN_SUPPORT_SCREEN_PX_H 144u
#define MAIN_SUPPORT_CAMERA_MAX_PX_X ((UINT8)((MAIN_SUPPORT_MAP16_W * MAIN_SUPPORT_TILE16_PX > MAIN_SUPPORT_SCREEN_PX_W) ? (MAIN_SUPPORT_MAP16_W * MAIN_SUPPORT_TILE16_PX - MAIN_SUPPORT_SCREEN_PX_W) : 0u))
#define MAIN_SUPPORT_CAMERA_MAX_PX_Y ((UINT8)((MAIN_SUPPORT_MAP16_H * MAIN_SUPPORT_TILE16_PX > MAIN_SUPPORT_SCREEN_PX_H) ? (MAIN_SUPPORT_MAP16_H * MAIN_SUPPORT_TILE16_PX - MAIN_SUPPORT_SCREEN_PX_H) : 0u))

extern UINT8 rand_seed;
extern UINT8 event_flags[MAIN_SUPPORT_EVENT_FLAG_COUNT];
extern UINT8 current_area;
extern UINT8 player_px;
extern UINT8 player_py;
extern UINT8 camera_tx;
extern UINT8 camera_ty;
extern UINT8 camera_px;
extern UINT8 camera_py;
extern UINT8 camera_target_px;
extern UINT8 camera_target_py;

void init_event_flags(void) BANKED {
    UINT8 i;
    for (i = 0u; i < MAIN_SUPPORT_EVENT_FLAG_COUNT; i++) event_flags[i] = 0u;
}

void set_event_flag(UINT8 id) BANKED {
    if (id < MAIN_SUPPORT_EVENT_FLAG_COUNT) event_flags[id] = 1u;
}

UINT8 check_event_flag(UINT8 id) BANKED {
    if (id < MAIN_SUPPORT_EVENT_FLAG_COUNT) return event_flags[id];
    return 0u;
}

UINT8 random_u8(void) BANKED {
    rand_seed = (UINT8)(rand_seed * 17u + 29u);
    return rand_seed;
}

UINT8 current_collision16_at(UINT8 tx, UINT8 ty) BANKED {
    UINT8 event_id;
    UINT8 object_kind;
    if (tx >= MAIN_SUPPORT_MAP16_W || ty >= MAIN_SUPPORT_MAP16_H) return 1u;

    /* V020: dungeon floor items are non-solid and the dungeon owns its wall
     * bitmap directly.  Skip generic object/event/scenario-map routing. */
    if (GARAKUTA_DUNGEON_IS_AREA(current_area)) {
        return garakuta_dungeon_collision_at(current_area, tx, ty);
    }

    /* rpg808: treasure chests are always solid.  This check must happen before
     * the generic event-cell pass-through, because a chest is also an event. */
    object_kind = map_data_object16_at(current_area, tx, ty);
    if (object_kind == 4u) return 1u;

    /* rpg807/rpg808: provisional world entrance cells override old sea or
     * mountain collision, but shop counters remain a real wall.  The player
     * interacts with the counter from the adjacent customer row. */
    event_id = field_feature_map_event(current_area, tx, ty);
    if (event_id == MAP_EVENT_SAVE_POINT ||
        event_id == MAP_EVENT_SHOP_INN ||
        event_id == MAP_EVENT_SHOP_ITEM ||
        event_id == MAP_EVENT_SHOP_EQUIP ||
        event_id == MAP_EVENT_SHOP_ITEM_STRONG ||
        event_id == MAP_EVENT_SHOP_EQUIP_STRONG) return 1u;
    if (event_id != MAP_EVENT_NONE) return 0u;
    return map_data_collision16_at(current_area, tx, ty);
}

UINT8 current_object16_at(UINT8 tx, UINT8 ty) BANKED {
    if (tx >= MAIN_SUPPORT_MAP16_W || ty >= MAIN_SUPPORT_MAP16_H) return 1u;
    if (GARAKUTA_DUNGEON_IS_AREA(current_area)) {
        return garakuta_dungeon_object_at(current_area, tx, ty);
    }
    return map_data_object16_at(current_area, tx, ty);
}

UINT8 actor_px(UINT8 tx) BANKED { return (UINT8)(tx * MAIN_SUPPORT_TILE16_PX); }
UINT8 actor_py(UINT8 ty) BANKED { return (UINT8)(ty * MAIN_SUPPORT_TILE16_PX); }

INT16 main_support_screen_x(UINT8 stream_active, UINT8 px, UINT8 camera_px_value) BANKED {
    if (stream_active) return (INT16)((UINT8)(px - camera_px_value));
    return (INT16)((INT16)px - (INT16)camera_px_value);
}

INT16 main_support_screen_y(UINT8 stream_active, UINT8 py, UINT8 camera_py_value) BANKED {
    if (stream_active) return (INT16)((UINT8)(py - camera_py_value));
    return (INT16)((INT16)py - (INT16)camera_py_value);
}


UINT8 main_support_move_direction_from_keys(UINT8 keys) BANKED {
    if (GARAKUTA_DUNGEON_IS_AREA(current_area)) {
        if ((keys & (J_UP | J_LEFT)) == (J_UP | J_LEFT)) return 6u;
        if ((keys & (J_UP | J_RIGHT)) == (J_UP | J_RIGHT)) return 7u;
        if ((keys & (J_DOWN | J_LEFT)) == (J_DOWN | J_LEFT)) return 4u;
        if ((keys & (J_DOWN | J_RIGHT)) == (J_DOWN | J_RIGHT)) return 5u;
    }
    if (keys & J_LEFT) return 2u;
    if (keys & J_RIGHT) return 3u;
    if (keys & J_UP) return 1u;
    if (keys & J_DOWN) return 0u;
    return 0xFFu;
}

UINT8 main_support_resolve_move(UINT8 area, UINT8 tx, UINT8 ty, UINT8 dir,
                                UINT8 *out_area, UINT8 *out_tx, UINT8 *out_ty,
                                UINT8 *out_face, INT8 *out_vx, INT8 *out_vy) BANKED {
    UINT8 edge_result;
    UINT8 cross_area;
    UINT8 cross_tx;
    UINT8 cross_ty;

    *out_area = area;
    *out_tx = tx;
    *out_ty = ty;
    *out_vx = 0;
    *out_vy = 0;

    if (dir >= 4u) {
        if (dir == 6u || dir == 7u) { *out_face = 1u; *out_vy = -1; }
        else { *out_face = 0u; *out_vy = 1; }
        if (dir == 4u || dir == 6u) *out_vx = -1;
        else *out_vx = 1;
        edge_result = world_map_runtime_try_diagonal_step(area, tx, ty, *out_vx, *out_vy,
                                                          &cross_area, &cross_tx, &cross_ty);
        if (edge_result == WORLD_EDGE_BLOCKED) return 0u;
        *out_area = cross_area;
        *out_tx = cross_tx;
        *out_ty = cross_ty;
        return 1u;
    }

    *out_face = dir;
    if (dir == 2u) *out_vx = -1;
    else if (dir == 3u) *out_vx = 1;
    else if (dir == 1u) *out_vy = -1;
    else if (dir == 0u) *out_vy = 1;
    else return 0u;

    edge_result = world_map_runtime_try_edge_move(area, tx, ty, dir,
                                                  &cross_area, &cross_tx, &cross_ty);
    if (edge_result == WORLD_EDGE_BLOCKED) return 0u;
    if (edge_result == WORLD_EDGE_CROSSED) {
        *out_area = cross_area;
        *out_tx = cross_tx;
        *out_ty = cross_ty;
        return 1u;
    }

    if (*out_vx < 0) { if (tx == 0u) return 0u; (*out_tx)--; }
    else if (*out_vx > 0) (*out_tx)++;
    if (*out_vy < 0) { if (ty == 0u) return 0u; (*out_ty)--; }
    else if (*out_vy > 0) (*out_ty)++;
    return 1u;
}

UINT8 main_support_step_toward_u8(UINT8 current, UINT8 target, UINT8 step) BANKED {
    UINT8 delta;
    if (current < target) {
        delta = (UINT8)(target - current);
        return (UINT8)(current + ((delta < step) ? delta : step));
    }
    if (current > target) {
        delta = (UINT8)(current - target);
        return (UINT8)(current - ((delta < step) ? delta : step));
    }
    return current;
}

UINT8 main_support_camera_tile_from_px(UINT8 px) BANKED {
    return (UINT8)(px / MAIN_SUPPORT_TILE16_PX);
}


UINT8 main_support_field_stream_area_active(void) BANKED {
    return (UINT8)(current_area == MAP_DATA_AREA_FIELD || current_area == MAP_DATA_AREA_FIELD_EAST || current_area == MAP_DATA_AREA_SEA || GARAKUTA_DUNGEON_IS_AREA(current_area));
}

static void main_support_update_camera_target_for_player(void) {
    UINT8 desired_x;
    UINT8 desired_y;

    if (main_support_field_stream_area_active()) {
        camera_target_px = (UINT8)(player_px - MAIN_SUPPORT_CAMERA_CENTER_X);
        camera_target_py = (UINT8)(player_py - MAIN_SUPPORT_CAMERA_CENTER_Y);
        return;
    }

    desired_x = (player_px > MAIN_SUPPORT_CAMERA_CENTER_X) ? (UINT8)(player_px - MAIN_SUPPORT_CAMERA_CENTER_X) : 0u;
    desired_y = (player_py > MAIN_SUPPORT_CAMERA_CENTER_Y) ? (UINT8)(player_py - MAIN_SUPPORT_CAMERA_CENTER_Y) : 0u;
    if (desired_x > MAIN_SUPPORT_CAMERA_MAX_PX_X) desired_x = MAIN_SUPPORT_CAMERA_MAX_PX_X;
    if (desired_y > MAIN_SUPPORT_CAMERA_MAX_PX_Y) desired_y = MAIN_SUPPORT_CAMERA_MAX_PX_Y;
    camera_target_px = desired_x;
    camera_target_py = desired_y;
}

static void main_support_apply_camera_scroll_now(void) {
    move_bkg(camera_px, camera_py);
    /* rpg878: publish the world edge only after SCX/SCY has actually been
     * committed.  All ring-buffer writers consume this committed edge. */
    field_map_render_runtime_commit_camera_view(current_area);
    main_support_camera_scroll_pending = 0u;
}

void apply_camera_scroll(void) BANKED {
    main_support_apply_camera_scroll_now();
}

void main_support_commit_camera_scroll(void) BANKED {
    if (!main_support_camera_scroll_pending) return;
    main_support_apply_camera_scroll_now();
}

void main_support_finish_frame(UINT8 game_mode_value) BANKED {
    /* MODE_MAP is zero in main.c.  Keep audio servicing, the VBlank wait and
     * the deferred SCX/SCY commit together so shadow OAM and background scroll
     * become visible on the same frame without consuming bank-0 space. */
    if (game_mode_value == 0u && airship_boarded_public) {
        airship_runtime_tick_animation();
    }
    audio_update();
    wait_vbl_done();
    if (game_mode_value == 0u && main_support_camera_scroll_pending) {
        main_support_apply_camera_scroll_now();
    }
    audio_update();
}

void snap_camera_to_player(void) BANKED {
    if (main_support_field_stream_area_active()) field_map_render_runtime_sync_player_world();
    main_support_update_camera_target_for_player();
    camera_px = camera_target_px;
    camera_py = camera_target_py;
    camera_tx = main_support_camera_tile_from_px(camera_px);
    camera_ty = main_support_camera_tile_from_px(camera_py);
    apply_camera_scroll();
}

UINT8 main_support_update_camera_for_player(void) BANKED {
    UINT8 old_px = camera_px;
    UINT8 old_py = camera_py;
    UINT8 delta;

    main_support_update_camera_target_for_player();
    if (main_support_field_stream_area_active()) {
        camera_px = camera_target_px;
        camera_py = camera_target_py;
    } else {
        if (camera_px < camera_target_px) {
            delta = (UINT8)(camera_target_px - camera_px);
            camera_px = (UINT8)(camera_px + ((delta < MAIN_SUPPORT_CAMERA_SPEED_PX) ? delta : MAIN_SUPPORT_CAMERA_SPEED_PX));
        } else if (camera_px > camera_target_px) {
            delta = (UINT8)(camera_px - camera_target_px);
            camera_px = (UINT8)(camera_px - ((delta < MAIN_SUPPORT_CAMERA_SPEED_PX) ? delta : MAIN_SUPPORT_CAMERA_SPEED_PX));
        }
        if (camera_py < camera_target_py) {
            delta = (UINT8)(camera_target_py - camera_py);
            camera_py = (UINT8)(camera_py + ((delta < MAIN_SUPPORT_CAMERA_SPEED_PX) ? delta : MAIN_SUPPORT_CAMERA_SPEED_PX));
        } else if (camera_py > camera_target_py) {
            delta = (UINT8)(camera_py - camera_target_py);
            camera_py = (UINT8)(camera_py - ((delta < MAIN_SUPPORT_CAMERA_SPEED_PX) ? delta : MAIN_SUPPORT_CAMERA_SPEED_PX));
        }
    }
    camera_tx = main_support_camera_tile_from_px(camera_px);
    camera_ty = main_support_camera_tile_from_px(camera_py);
    /* rpg788: do not write SCX/SCY in the middle of the visible scan.  OAM
     * coordinates are already staged in shadow OAM and copied at VBlank; queue
     * the BG register pair so both become visible together. */
    main_support_camera_scroll_pending = 1u;
    if (main_support_field_stream_area_active()) field_map_render_runtime_stream_camera_sync(current_area);
    return (UINT8)((old_px != camera_px) || (old_py != camera_py));
}
