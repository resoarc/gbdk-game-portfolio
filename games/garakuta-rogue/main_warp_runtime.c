#pragma bank 49

#include <gb/gb.h>
#include <gb/hardware.h>
#include "main_warp_runtime.h"
#include "main_support_runtime.h"
#include "field_map_render_runtime.h"
#include "world_map_runtime.h"
#include "actor_runtime.h"
#include "party_runtime.h"
#include "airship_runtime.h"
#include "audio.h"
#include "window_manager.h"

extern UINT8 current_area;
extern UINT8 player_tx;
extern UINT8 player_ty;
extern UINT8 spawn_player_tx;
extern UINT8 spawn_player_ty;
extern UINT8 player_target_tx;
extern UINT8 player_target_ty;
extern UINT8 player_px;
extern UINT8 player_py;
extern UINT8 player_target_px;
extern UINT8 player_target_py;
extern UINT8 player_dir;
extern UINT8 player_moving;
extern UINT8 move_pixels_remaining;
extern UINT8 walk_frame;
extern UINT8 walk_anim_counter;

extern void draw_all_actors(void);


#ifndef VBK_TILES
#define VBK_TILES 0u
#endif
#ifndef VBK_ATTRIBUTES
#define VBK_ATTRIBUTES 1u
#endif

#define FIELD_TRANSITION_BLACK_TILE 228u
#define FIELD_TRANSITION_BLACK_ATTR 0x08u
#define FIELD_TRANSITION_SCREEN_W 20u
#define FIELD_TRANSITION_SCREEN_H 18u
#define FIELD_TRANSITION_PACE_TILES 6u
#define FIELD_TRANSITION_OPEN_PACE_TILES 4u
#define FIELD_TRANSITION_WIN_X 7u
#define FIELD_TRANSITION_WIN_Y 0u

static UINT8 field_transition_window_owned;

static const unsigned char field_transition_black_tile[16u] = {
    0xFFu,0xFFu,0xFFu,0xFFu,0xFFu,0xFFu,0xFFu,0xFFu,
    0xFFu,0xFFu,0xFFu,0xFFu,0xFFu,0xFFu,0xFFu,0xFFu
};

static void field_transition_put_black(UINT8 sx, UINT8 sy, UINT8 *pace) {
    UINT8 bx;
    UINT8 by;
    UINT8 tile;
    UINT8 attr;

    bx = (UINT8)(((SCX_REG >> 3u) + sx) & 31u);
    by = (UINT8)(((SCY_REG >> 3u) + sy) & 31u);
    tile = FIELD_TRANSITION_BLACK_TILE;
    attr = FIELD_TRANSITION_BLACK_ATTR;

    VBK_REG = VBK_ATTRIBUTES;
    set_bkg_tiles(bx, by, 1u, 1u, &attr);
    VBK_REG = VBK_TILES;
    set_bkg_tiles(bx, by, 1u, 1u, &tile);

    (*pace)++;
    if (*pace >= FIELD_TRANSITION_PACE_TILES) {
        *pace = 0u;
        audio_wait_vbl();
    }
}

/* rpg864: once the BG spiral is fully closed, a full-screen black WIN becomes
 * the load mask.  Unlike DISPLAY_OFF, the LCD remains visibly black while the
 * destination map, camera, palettes and actor data are rebuilt behind it. */
static void field_transition_prepare_black_window(void) {
    UINT8 x;
    UINT8 y;
    UINT8 saved_vbk;
    UINT8 black_tiles[FIELD_TRANSITION_SCREEN_W];
    UINT8 black_attrs[FIELD_TRANSITION_SCREEN_W];

    for (x = 0u; x < FIELD_TRANSITION_SCREEN_W; x++) {
        black_tiles[x] = FIELD_TRANSITION_BLACK_TILE;
        black_attrs[x] = FIELD_TRANSITION_BLACK_ATTR;
    }

    saved_vbk = WINDOW_VBK_GUARD_DENIED;
    if (field_transition_window_owned) {
        saved_vbk = window_manager_begin_tile_write(WINDOW_OWNER_TRANSITION);
    }
    for (y = 0u; y < FIELD_TRANSITION_SCREEN_H; y++) {
        VBK_REG = VBK_ATTRIBUTES;
        set_win_tiles(0u, y, FIELD_TRANSITION_SCREEN_W, 1u, black_attrs);
        VBK_REG = VBK_TILES;
        set_win_tiles(0u, y, FIELD_TRANSITION_SCREEN_W, 1u, black_tiles);
    }
    VBK_REG = VBK_TILES;
    if (field_transition_window_owned) {
        window_manager_end_tile_write(saved_vbk);
        window_manager_show_owned(WINDOW_OWNER_TRANSITION, FIELD_TRANSITION_WIN_X, FIELD_TRANSITION_WIN_Y);
    } else {
        move_win(FIELD_TRANSITION_WIN_X, FIELD_TRANSITION_WIN_Y);
        SHOW_WIN;
    }
    audio_wait_vbl();
}

/* Copy one completed destination BG cell into the full-screen WIN.  During the
 * opening spiral the WIN therefore changes from black to an exact snapshot of
 * the BG under it.  Hiding WIN at the end is visually seamless. */
static void field_transition_reveal_cell(UINT8 sx, UINT8 sy, UINT8 *pace) {
    UINT8 bx;
    UINT8 by;
    UINT8 tile;
    UINT8 attr;

    bx = (UINT8)(((SCX_REG >> 3u) + sx) & 31u);
    by = (UINT8)(((SCY_REG >> 3u) + sy) & 31u);

    VBK_REG = VBK_ATTRIBUTES;
    get_bkg_tiles(bx, by, 1u, 1u, &attr);
    set_win_tiles(sx, sy, 1u, 1u, &attr);
    VBK_REG = VBK_TILES;
    get_bkg_tiles(bx, by, 1u, 1u, &tile);
    set_win_tiles(sx, sy, 1u, 1u, &tile);

    (*pace)++;
    if (*pace >= FIELD_TRANSITION_OPEN_PACE_TILES) {
        *pace = 0u;
        audio_wait_vbl();
    }
}

/* rpg864: overwrite every BG tile touched by the 160x144 viewport from the
 * outer rim toward the centre in a rectangular spiral.  A pixel-offset camera
 * exposes one extra partial column/row, so right/bottom expand dynamically.
 * OBJ and WIN are hidden before the first tile changes, and the LCD is
 * replaced by a full-screen black WIN only after the BG is fully black.
 * The LCD stays on, so map generation never produces a bright blank frame. */
void field_transition_spiral_close(void) BANKED {
    UINT8 left = 0u;
    UINT8 top = 0u;
    UINT8 right = (UINT8)(FIELD_TRANSITION_SCREEN_W - 1u + ((SCX_REG & 7u) ? 1u : 0u));
    UINT8 bottom = (UINT8)(FIELD_TRANSITION_SCREEN_H - 1u + ((SCY_REG & 7u) ? 1u : 0u));
    UINT8 x;
    UINT8 y;
    UINT8 pace = 0u;

    field_transition_window_owned = window_manager_acquire(WINDOW_OWNER_TRANSITION);
    if (field_transition_window_owned) window_manager_hide_owned(WINDOW_OWNER_TRANSITION);
    else HIDE_WIN;
    HIDE_SPRITES;
    SHOW_BKG;
    audio_wait_vbl();

    VBK_REG = VBK_TILES;
    set_bkg_data(FIELD_TRANSITION_BLACK_TILE, 1u, field_transition_black_tile);
    VBK_REG = VBK_ATTRIBUTES;
    set_bkg_data(FIELD_TRANSITION_BLACK_TILE, 1u, field_transition_black_tile);
    VBK_REG = VBK_TILES;

    while (left <= right && top <= bottom) {
        for (x = left; x <= right; x++) field_transition_put_black(x, top, &pace);
        top++;
        if (top > bottom) break;

        for (y = top; y <= bottom; y++) field_transition_put_black(right, y, &pace);
        if (right == 0u) break;
        right--;
        if (left > right) break;

        x = right;
        while (1) {
            field_transition_put_black(x, bottom, &pace);
            if (x == left) break;
            x--;
        }
        if (bottom == 0u) break;
        bottom--;
        if (top > bottom) break;

        y = bottom;
        while (1) {
            field_transition_put_black(left, y, &pace);
            if (y == top) break;
            y--;
        }
        left++;
    }

    VBK_REG = VBK_TILES;
    audio_wait_vbl();
    field_transition_prepare_black_window();
}

/* rpg864: reverse the transition after the destination has finished loading.
 * Rings are restored from the centre toward the outer edge, traversing each
 * ring in the opposite rotational order of the close effect.  OBJ stays hidden
 * until the final black mask is gone. */
void field_transition_spiral_open(void) BANKED {
    UINT8 saved_vbk;
    UINT8 width = FIELD_TRANSITION_SCREEN_W;
    UINT8 height = FIELD_TRANSITION_SCREEN_H;
    UINT8 min_dim = (width < height) ? width : height;
    UINT8 layers = (UINT8)((min_dim + 1u) >> 1u);
    UINT8 layer = layers;
    UINT8 left;
    UINT8 top;
    UINT8 right;
    UINT8 bottom;
    UINT8 x;
    UINT8 y;
    UINT8 pace = 0u;

    HIDE_SPRITES;
    SHOW_BKG;
    saved_vbk = WINDOW_VBK_GUARD_DENIED;
    if (field_transition_window_owned) {
        saved_vbk = window_manager_begin_tile_write(WINDOW_OWNER_TRANSITION);
        window_manager_show_owned(WINDOW_OWNER_TRANSITION, FIELD_TRANSITION_WIN_X, FIELD_TRANSITION_WIN_Y);
    } else {
        SHOW_WIN;
    }
    DISPLAY_ON;
    audio_wait_vbl();

    while (layer != 0u) {
        layer--;
        left = layer;
        top = layer;
        right = (UINT8)(width - 1u - layer);
        bottom = (UINT8)(height - 1u - layer);

        if (top == bottom) {
            x = right;
            while (1) {
                field_transition_reveal_cell(x, top, &pace);
                if (x == left) break;
                x--;
            }
            continue;
        }
        if (left == right) {
            for (y = top; y <= bottom; y++) {
                field_transition_reveal_cell(left, y, &pace);
            }
            continue;
        }

        if ((UINT8)(top + 1u) < bottom) {
            for (y = (UINT8)(top + 1u); y < bottom; y++) {
                field_transition_reveal_cell(left, y, &pace);
            }
        }

        for (x = left; x < right; x++) {
            field_transition_reveal_cell(x, bottom, &pace);
        }

        y = bottom;
        while (y > top) {
            field_transition_reveal_cell(right, y, &pace);
            y--;
        }

        x = right;
        while (1) {
            field_transition_reveal_cell(x, top, &pace);
            if (x == left) break;
            x--;
        }
    }

    VBK_REG = VBK_TILES;
    if (field_transition_window_owned) window_manager_end_tile_write(saved_vbk);
    audio_wait_vbl();
    if (field_transition_window_owned) {
        window_manager_close_owned(WINDOW_OWNER_TRANSITION);
        field_transition_window_owned = 0u;
    } else {
        HIDE_WIN;
    }
    audio_wait_vbl();
}

void warp_player_to_tile(UINT8 tx, UINT8 ty, UINT8 dir) BANKED {
    player_moving = 0u;
    move_pixels_remaining = 0u;
    walk_frame = 0u;
    walk_anim_counter = 0u;

    player_tx = tx;
    player_ty = ty;
    player_target_tx = tx;
    player_target_ty = ty;
    player_px = actor_px(tx);
    player_py = actor_py(ty);
    player_target_px = player_px;
    player_target_py = player_py;
    player_dir = dir;

    if (main_support_field_stream_area_active()) {
        field_map_render_runtime_sync_player_world();
    }
    snap_camera_to_player();
    field_map_render_runtime_draw(current_area);
    apply_camera_scroll();
    draw_all_actors();
}


/* rpg817: defeat always returns the party to the verified passable tile one
 * step south of Astel village at world coordinate (115,114).  The world chunk,
 * map area, camera, targets and party condition are all reset together so a
 * defeat inside a dungeon cannot leave the player at dungeon area coordinates. */
void respawn_player_at_astel_front(void) BANKED {
    airship_runtime_reset_to_astel_front();
    world_map_runtime_set_chunk(7u, 7u);
    current_area = world_map_runtime_current_area();

    spawn_player_tx = 3u;
    spawn_player_ty = 3u;
    player_moving = 0u;
    move_pixels_remaining = 0u;
    walk_frame = 0u;
    walk_anim_counter = 0u;

    player_tx = spawn_player_tx;
    player_ty = spawn_player_ty;
    player_target_tx = player_tx;
    player_target_ty = player_ty;
    player_px = actor_px(player_tx);
    player_py = actor_py(player_ty);
    player_target_px = player_px;
    player_target_py = player_py;
    player_dir = 1u; /* DIR_UP */

    party_heal_all_active();
    actor_runtime_apply_area_npcs(current_area);
    field_map_render_runtime_sync_player_world();
    snap_camera_to_player();
}
