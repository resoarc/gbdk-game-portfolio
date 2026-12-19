#pragma bank 7

#include <gb/gb.h>
#include "window_manager.h"

#ifndef VBK_TILES
#define VBK_TILES 0u
#endif

BANKREF(window_manager_bank)

static UINT8 window_owner = WINDOW_OWNER_NONE;

UINT8 window_manager_acquire(UINT8 owner) BANKED {
    if (owner == WINDOW_OWNER_NONE) return 0u;
    if (window_owner != WINDOW_OWNER_NONE && window_owner != owner) return 0u;
    window_owner = owner;
    return 1u;
}

void window_manager_show_owned(UINT8 owner, UINT8 x, UINT8 y) BANKED {
    if (owner == WINDOW_OWNER_NONE || window_owner != owner) return;
    move_win(x, y);
    SHOW_WIN;
}

void window_manager_hide_owned(UINT8 owner) BANKED {
    if (owner == WINDOW_OWNER_NONE || window_owner != owner) return;
    HIDE_WIN;
}

void window_manager_close_owned(UINT8 owner) BANKED {
    if (owner == WINDOW_OWNER_NONE || window_owner != owner) return;
    HIDE_WIN;
    window_owner = WINDOW_OWNER_NONE;
}

void window_manager_release(UINT8 owner) BANKED {
    if (owner == WINDOW_OWNER_NONE || window_owner != owner) return;
    window_owner = WINDOW_OWNER_NONE;
}

UINT8 window_manager_get_owner(void) BANKED {
    return window_owner;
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
