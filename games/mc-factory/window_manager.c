#pragma bank 7

#include <gb/gb.h>
#include "window_manager.h"

BANKREF(window_manager_bank)

static UINT8 window_owner = WINDOW_OWNER_NONE;
static UINT8 window_overlay_id = WINDOW_OVERLAY_NONE;
static UINT8 window_overlay_x;
static UINT8 window_overlay_y;
static UINT8 window_overlay_width;
static UINT8 window_overlay_height;

UINT8 window_manager_acquire(UINT8 owner) BANKED {
    if (owner == WINDOW_OWNER_NONE) return 0u;
    if (window_owner != WINDOW_OWNER_NONE && window_owner != owner) return 0u;
    window_owner = owner;
    return 1u;
}

void window_manager_show_owned(UINT8 owner, UINT8 x, UINT8 y) BANKED {
    if (window_owner != owner || owner == WINDOW_OWNER_NONE) return;
    move_win(x, y);
    SHOW_WIN;
}

void window_manager_hide_owned(UINT8 owner) BANKED {
    if (window_owner != owner || owner == WINDOW_OWNER_NONE) return;
    HIDE_WIN;
}

void window_manager_release(UINT8 owner) BANKED {
    if (window_owner == owner) {
        window_overlay_id = WINDOW_OVERLAY_NONE;
        window_owner = WINDOW_OWNER_NONE;
    }
}

void window_manager_close_owned(UINT8 owner) BANKED {
    if (window_owner != owner || owner == WINDOW_OWNER_NONE) return;
    HIDE_WIN;
    window_overlay_id = WINDOW_OVERLAY_NONE;
    window_owner = WINDOW_OWNER_NONE;
}

UINT8 window_manager_get_owner(void) BANKED {
    return window_owner;
}

void window_manager_set_overlay_rect(UINT8 owner, UINT8 overlay_id, UINT8 x, UINT8 y, UINT8 width, UINT8 height) BANKED {
    if (owner == WINDOW_OWNER_NONE || window_owner != owner) return;
    window_overlay_id = overlay_id;
    window_overlay_x = x;
    window_overlay_y = y;
    window_overlay_width = width;
    window_overlay_height = height;
}

void window_manager_clear_overlay_rect(UINT8 owner) BANKED {
    if (owner == WINDOW_OWNER_NONE || window_owner != owner) return;
    window_overlay_id = WINDOW_OVERLAY_NONE;
}

UINT8 window_manager_get_overlay_rect(UINT8 *overlay_id, UINT8 *x, UINT8 *y, UINT8 *width, UINT8 *height) BANKED {
    if (window_overlay_id == WINDOW_OVERLAY_NONE) return 0u;
    if (overlay_id) *overlay_id = window_overlay_id;
    if (x) *x = window_overlay_x;
    if (y) *y = window_overlay_y;
    if (width) *width = window_overlay_width;
    if (height) *height = window_overlay_height;
    return 1u;
}

/* Field character OAM groups.  Each character is a 2x2 group of 8x8 sprites.
 * 4..15: normal NPC slots, 16..19: player, 20..31: editor NPC slots. */
#define WINDOW_FIELD_CHARACTER_FIRST_BASE 4u
#define WINDOW_FIELD_CHARACTER_LAST_BASE  28u
#define WINDOW_FIELD_CHARACTER_PARTS      4u
#define WINDOW_HW_X_OFFSET                 7
#define WINDOW_OBJ_X_OFFSET                8
#define WINDOW_OBJ_Y_OFFSET                16
#define WINDOW_OBJ_SIZE                    8

static UINT8 window_manager_sprite_overlaps_rect(UINT8 sprite, INT16 left, INT16 top, INT16 right, INT16 bottom) {
    INT16 sprite_left;
    INT16 sprite_top;
    UINT8 oam_x;
    UINT8 oam_y;

    oam_x = shadow_OAM[sprite].x;
    oam_y = shadow_OAM[sprite].y;
    if (oam_x == 0u || oam_y == 0u || oam_x >= 168u || oam_y >= 160u) return 0u;

    sprite_left = (INT16)oam_x - WINDOW_OBJ_X_OFFSET;
    sprite_top = (INT16)oam_y - WINDOW_OBJ_Y_OFFSET;
    return (UINT8)(sprite_left < right &&
                   (INT16)(sprite_left + WINDOW_OBJ_SIZE) > left &&
                   sprite_top < bottom &&
                   (INT16)(sprite_top + WINDOW_OBJ_SIZE) > top);
}

void window_manager_hide_overlapped_field_characters(UINT8 x, UINT8 y, UINT8 width, UINT8 height) BANKED {
    UINT8 base;
    UINT8 part;
    UINT8 overlaps;
    INT16 left;
    INT16 top;
    INT16 right;
    INT16 bottom;

    left = (INT16)x - WINDOW_HW_X_OFFSET;
    top = (INT16)y;
    right = (INT16)(left + width);
    bottom = (INT16)(top + height);

    for (base = WINDOW_FIELD_CHARACTER_FIRST_BASE;
         base <= WINDOW_FIELD_CHARACTER_LAST_BASE;
         base = (UINT8)(base + WINDOW_FIELD_CHARACTER_PARTS)) {
        overlaps = 0u;
        for (part = 0u; part < WINDOW_FIELD_CHARACTER_PARTS; part++) {
            if (window_manager_sprite_overlaps_rect((UINT8)(base + part), left, top, right, bottom)) {
                overlaps = 1u;
                break;
            }
        }
        if (overlaps) {
            for (part = 0u; part < WINDOW_FIELD_CHARACTER_PARTS; part++) {
                hide_sprite((UINT8)(base + part));
            }
        }
    }
}

UINT8 window_manager_begin_tile_write(UINT8 owner) BANKED {
    UINT8 saved_vbk;
    if (owner == WINDOW_OWNER_NONE || window_owner != owner) {
        return WINDOW_VBK_GUARD_DENIED;
    }
    saved_vbk = VBK_REG;
    VBK_REG = VBK_TILES;
    return saved_vbk;
}

void window_manager_end_tile_write(UINT8 saved_vbk) BANKED {
    if (saved_vbk == WINDOW_VBK_GUARD_DENIED) return;
    VBK_REG = saved_vbk;
}

void window_manager_show(UINT8 x, UINT8 y) BANKED {
    move_win(x, y);
    SHOW_WIN;
}

void window_manager_hide(void) BANKED {
    HIDE_WIN;
}
