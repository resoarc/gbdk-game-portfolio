#pragma bank 53

#include <gb/gb.h>
#include "airship_runtime.h"
#include "bank_ids.h"
#include "banked_graphics.h"
#include "sprites.h"
#include "world_map_runtime.h"
#include "map_data.h"
#include "audio.h"

BANKREF(airship_runtime_bank)
BANKREF_EXTERN(sprite_data_bank)

#define AIRSHIP_SPRITE_BASE 36u
#define AIRSHIP_PLAYER_SPRITE_BASE 16u
#define AIRSHIP_TILE_BASE 200u
#define AIRSHIP_LEFT_FRAME0_TILE  (AIRSHIP_TILE_BASE + 0u)
#define AIRSHIP_LEFT_FRAME1_TILE  (AIRSHIP_TILE_BASE + 4u)
#define AIRSHIP_RIGHT_FRAME0_TILE (AIRSHIP_TILE_BASE + 8u)
#define AIRSHIP_RIGHT_FRAME1_TILE (AIRSHIP_TILE_BASE + 12u)
#define AIRSHIP_SHADOW_LEFT_TILE  (AIRSHIP_TILE_BASE + 16u)
#define AIRSHIP_SHADOW_RIGHT_TILE (AIRSHIP_TILE_BASE + 17u)
#define AIRSHIP_START_CHUNK_X 7u
#define AIRSHIP_START_CHUNK_Y 7u
#define AIRSHIP_START_TX 4u
#define AIRSHIP_START_TY 3u
#define AIRSHIP_FLOAT_LIFT_PX 6u
#define AIRSHIP_OBJ_PROP 0x08u /* CGB OBJ VRAM bank 1: do not overwrite JP window tiles. */
#define AIRSHIP_OBJ_VRAM_BANK 1u
#define AIRSHIP_RIDER_SCREEN_X 72
#define AIRSHIP_RIDER_SCREEN_Y 64
#define AIRSHIP_ANIM_HOLD_FRAMES 4u /* ~0.13 sec per full 2-frame loop at 59.7 Hz */
#define AIRSHIP_SPOOL_STAGE_FRAMES 16u
#define AIRSHIP_LIFT_TRANSITION_FRAMES 36u
#define AIRSHIP_SPOOL_HOLD_STAGE1 16u
#define AIRSHIP_SPOOL_HOLD_STAGE2 12u
#define AIRSHIP_SPOOL_HOLD_STAGE3  8u
#define AIRSHIP_SPOOL_HOLD_STAGE4 AIRSHIP_ANIM_HOLD_FRAMES
#define AIRSHIP_DIR_LEFT  2u
#define AIRSHIP_DIR_RIGHT 3u

/* Player/world state still lives in main.c so save/battle/menu code stays unchanged. */
extern UINT8 current_area;
extern UINT8 player_tx;
extern UINT8 player_ty;
extern UINT8 player_px;
extern UINT8 player_py;
extern UINT8 player_target_tx;
extern UINT8 player_target_ty;
extern UINT8 player_target_px;
extern UINT8 player_target_py;
extern UINT8 player_dir;
extern UINT8 player_moving;
extern UINT8 move_pixels_remaining;
extern UINT16 player_world_px;
extern UINT16 player_world_py;

UINT8 airship_boarded_public;
static UINT8 airship_home_chunk_x;
static UINT8 airship_home_chunk_y;
static UINT8 airship_home_tx;
static UINT8 airship_home_ty;
static UINT8 airship_anim_counter;
static UINT8 airship_anim_frame;
static UINT8 airship_facing_right;
static UINT8 airship_lift_px;

static UINT8 airship_actor_px(UINT8 tx) BANKED { return (UINT8)(tx << 4u); }
static UINT8 airship_actor_py(UINT8 ty) BANKED { return (UINT8)(ty << 4u); }

static INT16 airship_wrapped_screen_delta(UINT16 object_px, UINT16 camera_px, UINT16 world_span_px) BANKED {
    UINT16 raw;
    raw = (UINT16)((object_px - camera_px) & (UINT16)(world_span_px - 1u));
    if (raw >= (UINT16)(world_span_px >> 1u)) {
        return (INT16)((INT16)raw - (INT16)world_span_px);
    }
    return (INT16)raw;
}

static void airship_hide_aux_sprites(void) BANKED {
    move_sprite(AIRSHIP_SPRITE_BASE + 0u, 0u, 0u);
    move_sprite(AIRSHIP_SPRITE_BASE + 1u, 0u, 0u);
    move_sprite(AIRSHIP_SPRITE_BASE + 2u, 0u, 0u);
    move_sprite(AIRSHIP_SPRITE_BASE + 3u, 0u, 0u);
}

static void airship_set_body_tiles(UINT8 sprite_base, UINT8 facing_right, UINT8 frame) BANKED {
    UINT8 tile_base;
    if (facing_right) tile_base = frame ? AIRSHIP_RIGHT_FRAME1_TILE : AIRSHIP_RIGHT_FRAME0_TILE;
    else tile_base = frame ? AIRSHIP_LEFT_FRAME1_TILE : AIRSHIP_LEFT_FRAME0_TILE;
    SPRITES_8x8;
    set_sprite_prop(sprite_base + 0u, AIRSHIP_OBJ_PROP);
    set_sprite_prop(sprite_base + 1u, AIRSHIP_OBJ_PROP);
    set_sprite_prop(sprite_base + 2u, AIRSHIP_OBJ_PROP);
    set_sprite_prop(sprite_base + 3u, AIRSHIP_OBJ_PROP);
    set_sprite_tile(sprite_base + 0u, tile_base + 0u);
    set_sprite_tile(sprite_base + 1u, tile_base + 1u);
    set_sprite_tile(sprite_base + 2u, tile_base + 2u);
    set_sprite_tile(sprite_base + 3u, tile_base + 3u);
}

static void airship_move_body(UINT8 sprite_base, INT16 px, INT16 py, UINT8 lift_px) BANKED {
    INT16 y;
    if (px < -16 || py < -16 || px > 160 || py > 144) {
        move_sprite(sprite_base + 0u, 0u, 0u);
        move_sprite(sprite_base + 1u, 0u, 0u);
        move_sprite(sprite_base + 2u, 0u, 0u);
        move_sprite(sprite_base + 3u, 0u, 0u);
        return;
    }
    /* rpg794: lift is explicit. Ground spool phases stay at zero; only the
     * dedicated rise/descent phase changes the body height. */
    y = py - (INT16)lift_px;
    move_sprite(sprite_base + 0u, (UINT8)(px + 8),  (UINT8)(y + 16));
    move_sprite(sprite_base + 1u, (UINT8)(px + 16), (UINT8)(y + 16));
    move_sprite(sprite_base + 2u, (UINT8)(px + 8),  (UINT8)(y + 24));
    move_sprite(sprite_base + 3u, (UINT8)(px + 16), (UINT8)(y + 24));
}

static void airship_set_shadow_tiles(void) BANKED {
    set_sprite_prop(AIRSHIP_SPRITE_BASE + 0u, AIRSHIP_OBJ_PROP);
    set_sprite_prop(AIRSHIP_SPRITE_BASE + 1u, AIRSHIP_OBJ_PROP);
    set_sprite_tile(AIRSHIP_SPRITE_BASE + 0u, AIRSHIP_SHADOW_LEFT_TILE);
    set_sprite_tile(AIRSHIP_SPRITE_BASE + 1u, AIRSHIP_SHADOW_RIGHT_TILE);
}

static void airship_move_shadow(INT16 px, INT16 py) BANKED {
    if (px < -16 || py < -16 || px > 160 || py > 144) {
        airship_hide_aux_sprites();
        return;
    }
    move_sprite(AIRSHIP_SPRITE_BASE + 0u, (UINT8)(px + 8),  (UINT8)(py + 27));
    move_sprite(AIRSHIP_SPRITE_BASE + 1u, (UINT8)(px + 16), (UINT8)(py + 27));
    move_sprite(AIRSHIP_SPRITE_BASE + 2u, 0u, 0u);
    move_sprite(AIRSHIP_SPRITE_BASE + 3u, 0u, 0u);
}

static UINT8 airship_kind_is_water(UINT8 kind) BANKED {
    return (UINT8)(kind == 6u || kind == 12u || kind == 13u || kind == 14u ||
                   kind == 15u || kind == 17u || kind == 18u || kind == 19u ||
                   kind == 20u || kind == 21u || kind == 22u || kind == 23u ||
                   kind == 24u);
}

void airship_runtime_init(void) BANKED {
    airship_boarded_public = 0u;
    airship_home_chunk_x = AIRSHIP_START_CHUNK_X;
    airship_home_chunk_y = AIRSHIP_START_CHUNK_Y;
    airship_home_tx = AIRSHIP_START_TX;
    airship_home_ty = AIRSHIP_START_TY;
    airship_anim_counter = 0u;
    airship_anim_frame = 0u;
    airship_facing_right = 0u;
    airship_lift_px = 0u;
}

void airship_runtime_load_tiles(void) BANKED {
    set_banked_sprite_data_vram_bank(AIRSHIP_TILE_BASE, AIRSHIP_TILE_COUNT, airship_tiles, BANK(sprite_data_bank), AIRSHIP_OBJ_VRAM_BANK);
}

UINT8 airship_runtime_is_boarded(void) BANKED { return airship_boarded_public; }

void airship_runtime_set_player_tiles(void) BANKED {
    airship_set_body_tiles(AIRSHIP_PLAYER_SPRITE_BASE, airship_facing_right, airship_anim_frame);
    airship_set_shadow_tiles();
}

void airship_runtime_draw_rider(INT16 px, INT16 py) BANKED {
    airship_set_body_tiles(AIRSHIP_PLAYER_SPRITE_BASE, airship_facing_right, airship_anim_frame);
    airship_set_shadow_tiles();
    airship_move_body(AIRSHIP_PLAYER_SPRITE_BASE, px, py, airship_lift_px);
    airship_move_shadow(px, py);
}

void airship_runtime_move_rider(INT16 px, INT16 py) BANKED {
    /* rpg789: streamed world flight keeps the rider at one exact screen
     * coordinate.  This decision lives in bank 29 rather than main.c so bank 0
     * has enough free space and the OAM/camera lock remains unchanged. */
    if (world_map_runtime_is_chunked_area(current_area)) {
        px = AIRSHIP_RIDER_SCREEN_X;
        py = AIRSHIP_RIDER_SCREEN_Y;
    }

    /* rpg874: the fast B-move path intentionally skips the heavier full actor
     * redraw.  Reassert only the tiny pieces of global/OAM state that the
     * airship shadow depends on.  If a menu/battle/status path left OBJ mode at
     * 8x16, or OAM36-37 kept stale tile ids, the two shadow objects could show
     * an unrelated vertical sprite for one or more frames.  These register/OAM
     * writes are constant-cost and do not change streaming, movement speed or
     * the number of BG tiles pumped per frame. */
    /* rpg875: a right -> down burst turn keeps the same horizontal facing,
     * so tick_animation() legitimately skips a body-tile refresh.  If another
     * field path touched OAM16-19 during the streamed step boundary, those
     * stale tile ids could survive for one frame.  Reassert the complete six
     * airship objects here before moving them.  This is fixed-cost OAM work
     * only: no tile upload, BG redraw, extra VBlank or streaming change. */
    SPRITES_8x8;
    airship_set_body_tiles(AIRSHIP_PLAYER_SPRITE_BASE, airship_facing_right, airship_anim_frame);
    airship_set_shadow_tiles();
    move_sprite(AIRSHIP_SPRITE_BASE + 2u, 0u, 0u);
    move_sprite(AIRSHIP_SPRITE_BASE + 3u, 0u, 0u);

    airship_move_body(AIRSHIP_PLAYER_SPRITE_BASE, px, py, airship_lift_px);
    airship_move_shadow(px, py);
}

static void airship_transition_tick(UINT8 hold_frames) BANKED {
    airship_anim_counter++;
    if (airship_anim_counter >= hold_frames) {
        airship_anim_counter = 0u;
        airship_anim_frame ^= 1u;
        airship_set_body_tiles(AIRSHIP_PLAYER_SPRITE_BASE, airship_facing_right, airship_anim_frame);
    }

    airship_move_body(AIRSHIP_PLAYER_SPRITE_BASE, AIRSHIP_RIDER_SCREEN_X, AIRSHIP_RIDER_SCREEN_Y, airship_lift_px);
    airship_move_shadow(AIRSHIP_RIDER_SCREEN_X, AIRSHIP_RIDER_SCREEN_Y);
    audio_wait_vbl();
}

static UINT8 airship_spool_hold_frames(UINT8 stage, UINT8 accelerating) BANKED {
    if (accelerating) {
        if (stage == 0u) return AIRSHIP_SPOOL_HOLD_STAGE1;
        if (stage == 1u) return AIRSHIP_SPOOL_HOLD_STAGE2;
        if (stage == 2u) return AIRSHIP_SPOOL_HOLD_STAGE3;
        return AIRSHIP_SPOOL_HOLD_STAGE4;
    }

    if (stage == 0u) return AIRSHIP_SPOOL_HOLD_STAGE4;
    if (stage == 1u) return AIRSHIP_SPOOL_HOLD_STAGE3;
    if (stage == 2u) return AIRSHIP_SPOOL_HOLD_STAGE2;
    return AIRSHIP_SPOOL_HOLD_STAGE1;
}

static void airship_play_ground_spool(UINT8 accelerating) BANKED {
    UINT8 stage;
    UINT8 frame;
    UINT8 hold_frames;

    /* rpg794: all four spool stages happen on the ground.  lift_px stays zero
     * until the takeoff rotor has reached its fastest animation speed. */
    airship_lift_px = 0u;
    for (stage = 0u; stage < 4u; stage++) {
        hold_frames = airship_spool_hold_frames(stage, accelerating);
        for (frame = 0u; frame < AIRSHIP_SPOOL_STAGE_FRAMES; frame++) {
            airship_transition_tick(hold_frames);
        }
    }
}

static void airship_play_takeoff(void) BANKED {
    UINT8 frame;

    airship_lift_px = 0u;
    airship_anim_counter = 0u;
    airship_anim_frame = 0u;
    airship_set_body_tiles(AIRSHIP_PLAYER_SPRITE_BASE, airship_facing_right, airship_anim_frame);
    airship_set_shadow_tiles();
    airship_move_body(AIRSHIP_PLAYER_SPRITE_BASE, AIRSHIP_RIDER_SCREEN_X, AIRSHIP_RIDER_SCREEN_Y, 0u);
    airship_move_shadow(AIRSHIP_RIDER_SCREEN_X, AIRSHIP_RIDER_SCREEN_Y);

    /* rpg795: start the original airship theme with the grounded rotor spool. */
    audio_play_music(AUDIO_TRACK_AIRSHIP);

    /* Grounded spool-up: 16 -> 12 -> 8 -> 4 frame holds. */
    airship_play_ground_spool(1u);

    /* Only after maximum rotor speed is reached does the body rise.  Six
     * one-pixel lift steps over 36 frames make the ascent deliberately slow. */
    for (frame = 0u; frame < AIRSHIP_LIFT_TRANSITION_FRAMES; frame++) {
        if (((frame % 6u) == 5u) && (airship_lift_px < AIRSHIP_FLOAT_LIFT_PX)) {
            airship_lift_px++;
        }
        airship_transition_tick(AIRSHIP_ANIM_HOLD_FRAMES);
    }

    airship_lift_px = AIRSHIP_FLOAT_LIFT_PX;
    airship_anim_counter = 0u;
}

static void airship_play_landing(void) BANKED {
    UINT8 frame;

    airship_lift_px = AIRSHIP_FLOAT_LIFT_PX;
    airship_anim_counter = 0u;

    /* Exact reverse of takeoff: keep maximum rotor speed while descending. */
    for (frame = 0u; frame < AIRSHIP_LIFT_TRANSITION_FRAMES; frame++) {
        if (((frame % 6u) == 5u) && (airship_lift_px > 0u)) {
            airship_lift_px--;
        }
        airship_transition_tick(AIRSHIP_ANIM_HOLD_FRAMES);
    }

    /* Once grounded, slow through 4 -> 8 -> 12 -> 16 frame holds. */
    airship_lift_px = 0u;
    airship_play_ground_spool(0u);

    airship_anim_counter = 0u;
    airship_anim_frame = 0u;
    airship_set_body_tiles(AIRSHIP_PLAYER_SPRITE_BASE, airship_facing_right, airship_anim_frame);
    airship_move_body(AIRSHIP_PLAYER_SPRITE_BASE, AIRSHIP_RIDER_SCREEN_X, AIRSHIP_RIDER_SCREEN_Y, 0u);
    airship_move_shadow(AIRSHIP_RIDER_SCREEN_X, AIRSHIP_RIDER_SCREEN_Y);

    /* Restore the overworld theme only after the rotor has fully stopped. */
    audio_play_music(AUDIO_TRACK_FIELD);
}

void airship_runtime_tick_animation(void) BANKED {
    UINT8 new_facing;
    UINT8 tiles_changed = 0u;

    if (!airship_boarded_public) return;

    new_facing = airship_facing_right;
    if (player_moving) {
        if (player_dir == AIRSHIP_DIR_LEFT) new_facing = 0u;
        else if (player_dir == AIRSHIP_DIR_RIGHT) new_facing = 1u;
    }
    if (new_facing != airship_facing_right) {
        airship_facing_right = new_facing;
        tiles_changed = 1u;
    }

    airship_anim_counter++;
    if (airship_anim_counter >= AIRSHIP_ANIM_HOLD_FRAMES) {
        airship_anim_counter = 0u;
        airship_anim_frame ^= 1u;
        tiles_changed = 1u;
    }

    if (tiles_changed) {
        airship_set_body_tiles(AIRSHIP_PLAYER_SPRITE_BASE, airship_facing_right, airship_anim_frame);
    }
}

void airship_runtime_draw_marker(UINT8 current_area_value, UINT8 camera_px_value, UINT8 camera_py_value) BANKED {
    UINT16 world_w_px;
    UINT16 world_h_px;
    UINT16 home_world_px;
    UINT16 home_world_py;
    UINT16 camera_world_px;
    UINT16 camera_world_py;
    INT16 sx;
    INT16 sy;

    (void)camera_px_value;
    (void)camera_py_value;

    if (airship_boarded_public || !world_map_runtime_is_chunked_area(current_area_value)) {
        if (!airship_boarded_public) airship_hide_aux_sprites();
        return;
    }

    /* rpg888: current_area/world_chunk_x changes as soon as the player crosses
     * a seamless chunk edge, while the camera may still show the parked craft
     * in the neighboring chunk.  Derive its screen position from absolute
     * wrapped world pixels instead of hiding it when chunk ids differ. */
    world_w_px = (UINT16)((UINT16)world_chunk_w_public << 8u);
    world_h_px = (UINT16)((UINT16)world_chunk_h_public << 8u);
    home_world_px = (UINT16)(((UINT16)airship_home_chunk_x << 8u) +
                             ((UINT16)airship_home_tx << 4u));
    home_world_py = (UINT16)(((UINT16)airship_home_chunk_y << 8u) +
                             ((UINT16)airship_home_ty << 4u));
    camera_world_px = (UINT16)((player_world_px - (UINT16)72u) & (UINT16)(world_w_px - 1u));
    camera_world_py = (UINT16)((player_world_py - (UINT16)64u) & (UINT16)(world_h_px - 1u));
    sx = airship_wrapped_screen_delta(home_world_px, camera_world_px, world_w_px);
    sy = airship_wrapped_screen_delta(home_world_py, camera_world_py, world_h_px);

    if (sx < -16 || sy < -16 || sx > 160 || sy > 144) {
        airship_hide_aux_sprites();
        return;
    }

    /* Parked airship is static after landing. */
    airship_set_body_tiles(AIRSHIP_SPRITE_BASE, 0u, 0u);
    airship_move_body(AIRSHIP_SPRITE_BASE, sx, sy, 0u);
}



void airship_runtime_reset_to_astel_front(void) BANKED {
    /* rpg830: a total-party defeat parks the airship beside Astel while
     * leaving all other rpg819 behavior unchanged. */
    airship_boarded_public = 0u;
    airship_home_chunk_x = AIRSHIP_START_CHUNK_X;
    airship_home_chunk_y = AIRSHIP_START_CHUNK_Y;
    airship_home_tx = AIRSHIP_START_TX;
    airship_home_ty = AIRSHIP_START_TY;
    airship_anim_counter = 0u;
    airship_anim_frame = 0u;
    airship_facing_right = 0u;
    airship_lift_px = 0u;
    airship_hide_aux_sprites();
}

void airship_runtime_get_world_position(UINT8 *world_x, UINT8 *world_y) BANKED {
    if (airship_boarded_public) {
        *world_x = (UINT8)((world_chunk_x << 4u) | (player_tx & 0x0Fu));
        *world_y = (UINT8)((world_chunk_y << 4u) | (player_ty & 0x0Fu));
    } else {
        *world_x = (UINT8)((airship_home_chunk_x << 4u) | (airship_home_tx & 0x0Fu));
        *world_y = (UINT8)((airship_home_chunk_y << 4u) | (airship_home_ty & 0x0Fu));
    }
}

UINT8 airship_runtime_try_action(UINT8 blocked_here, UINT8 object_kind_here) BANKED {
    UINT8 gx;
    UINT8 gy;
    UINT8 hx;
    UINT8 hy;

    if (!world_map_runtime_is_chunked_area(current_area)) return AIRSHIP_ACTION_NONE;

    if (airship_boarded_public) {
        if (blocked_here || airship_kind_is_water(object_kind_here)) {
            return AIRSHIP_ACTION_HANDLED;
        }
        /* rpg794: descend at maximum speed, then decelerate on the ground.
         * Only switch back to the walking actor after the final stopped frame. */
        airship_play_landing();
        airship_boarded_public = 0u;
        airship_anim_counter = 0u;
        airship_anim_frame = 0u;
        airship_lift_px = 0u;
        airship_home_chunk_x = world_chunk_x;
        airship_home_chunk_y = world_chunk_y;
        airship_home_tx = player_tx;
        airship_home_ty = player_ty;
        return AIRSHIP_ACTION_LANDED;
    }

    gx = world_map_runtime_world_tx(player_tx);
    gy = world_map_runtime_world_ty(player_ty);
    hx = (UINT8)((airship_home_chunk_x << 4u) + (airship_home_tx & 0x0Fu));
    hy = (UINT8)((airship_home_chunk_y << 4u) + (airship_home_ty & 0x0Fu));

    if (gx != hx || gy != hy) {
        switch (player_dir) {
            case 1u: gy = (UINT8)((gy + (UINT8)WORLD_TILE_H16 - 1u) & ((UINT8)WORLD_TILE_H16 - 1u)); break;
            case 0u: gy = (UINT8)((gy + 1u) & ((UINT8)WORLD_TILE_H16 - 1u)); break;
            case 2u: gx = (UINT8)((gx + (UINT8)WORLD_TILE_W16 - 1u) & ((UINT8)WORLD_TILE_W16 - 1u)); break;
            case 3u: gx = (UINT8)((gx + 1u) & ((UINT8)WORLD_TILE_W16 - 1u)); break;
            default: break;
        }
        if (gx != hx || gy != hy) return AIRSHIP_ACTION_NONE;
    }

    airship_boarded_public = 1u;
    airship_anim_counter = 0u;
    airship_anim_frame = 0u;
    airship_lift_px = 0u;
    if (player_dir == AIRSHIP_DIR_RIGHT) airship_facing_right = 1u;
    else if (player_dir == AIRSHIP_DIR_LEFT) airship_facing_right = 0u;

    /* Keep the currently rendered field/chunk untouched until the takeoff
     * finishes.  This avoids showing a logical chunk switch before its BG
     * stream has caught up. */
    airship_hide_aux_sprites();
    airship_play_takeoff();

    world_map_runtime_set_chunk(airship_home_chunk_x, airship_home_chunk_y);
    current_area = world_map_runtime_current_area();

    player_moving = 0u;
    move_pixels_remaining = 0u;
    player_tx = airship_home_tx;
    player_ty = airship_home_ty;
    player_target_tx = airship_home_tx;
    player_target_ty = airship_home_ty;
    player_px = airship_actor_px(airship_home_tx);
    player_py = airship_actor_py(airship_home_ty);
    player_target_px = player_px;
    player_target_py = player_py;

    return AIRSHIP_ACTION_BOARDED;
}
