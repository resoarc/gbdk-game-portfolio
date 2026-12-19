#ifndef WINDOW_MANAGER_H
#define WINDOW_MANAGER_H

#include <gb/gb.h>

BANKREF_EXTERN(window_manager_bank)

/* MC_v027 stage 4: reserve the single hardware WIN layer before use.
 * This module must not touch OAM, sprites, BG tilemaps, or font cache. */
#define WINDOW_OWNER_NONE          0u
#define WINDOW_OWNER_QUICK_ORDER   1u
#define WINDOW_OWNER_DIALOGUE      2u
#define WINDOW_OWNER_LOCATION      3u

/* MC_v031 stage 8: describe the currently visible WIN rectangle without
 * touching OAM. Coordinates are hardware WIN screen coordinates in pixels.
 * This is groundwork for a later renderer-owned overlap policy. */
#define WINDOW_OVERLAY_NONE         0u
#define WINDOW_OVERLAY_QUICK_ORDER  1u

UINT8 window_manager_acquire(UINT8 owner) BANKED;
void window_manager_show_owned(UINT8 owner, UINT8 x, UINT8 y) BANKED;
void window_manager_hide_owned(UINT8 owner) BANKED;
void window_manager_release(UINT8 owner) BANKED;
void window_manager_close_owned(UINT8 owner) BANKED;
UINT8 window_manager_get_owner(void) BANKED;

void window_manager_set_overlay_rect(UINT8 owner, UINT8 overlay_id, UINT8 x, UINT8 y, UINT8 width, UINT8 height) BANKED;
void window_manager_clear_overlay_rect(UINT8 owner) BANKED;
UINT8 window_manager_get_overlay_rect(UINT8 *overlay_id, UINT8 *x, UINT8 *y, UINT8 *width, UINT8 *height) BANKED;

/* MC_v053: hide only complete 16x16 field characters whose current shadow-OAM
 * rectangle overlaps the visible hardware WIN rectangle.  Coordinates use the
 * same hardware WIN convention as move_win(): x is offset by +7.
 *
 * The function intentionally does not save or restore coordinates.  The field
 * renderer owns the next correct positions after the modal window closes. */
void window_manager_hide_overlapped_field_characters(UINT8 x, UINT8 y, UINT8 width, UINT8 height) BANKED;

/* MC_v028 stage 5: scoped WIN tilemap write guard.
 * Returns the previous VBK value (0 or 1), or 0xFF when the caller does not
 * own the WIN layer. The matching end call always restores the prior VBK. */
#define WINDOW_VBK_GUARD_DENIED 0xFFu
UINT8 window_manager_begin_tile_write(UINT8 owner) BANKED;
void window_manager_end_tile_write(UINT8 saved_vbk) BANKED;

/* Compatibility entry points retained for existing callers. */
void window_manager_show(UINT8 x, UINT8 y) BANKED;
void window_manager_hide(void) BANKED;

#endif
