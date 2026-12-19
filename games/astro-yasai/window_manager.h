#ifndef WINDOW_MANAGER_H
#define WINDOW_MANAGER_H

#include <gb/gb.h>

BANKREF_EXTERN(window_manager_bank)

#define WINDOW_OWNER_NONE       0u
#define WINDOW_OWNER_DIALOGUE   1u
#define WINDOW_OWNER_LOCATION   2u
#define WINDOW_OWNER_MENU       3u
#define WINDOW_OWNER_SHOP       4u
#define WINDOW_OWNER_TRANSITION 5u

#define WINDOW_VBK_GUARD_DENIED 0xFFu

UINT8 window_manager_acquire(UINT8 owner) BANKED;
void window_manager_show_owned(UINT8 owner, UINT8 x, UINT8 y) BANKED;
void window_manager_hide_owned(UINT8 owner) BANKED;
void window_manager_close_owned(UINT8 owner) BANKED;
void window_manager_release(UINT8 owner) BANKED;
UINT8 window_manager_get_owner(void) BANKED;
UINT8 window_manager_begin_tile_write(UINT8 owner) BANKED;
void window_manager_end_tile_write(UINT8 saved_vbk) BANKED;

#endif
