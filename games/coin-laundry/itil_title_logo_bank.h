#ifndef ITIL_TITLE_LOGO_BANK_H
#define ITIL_TITLE_LOGO_BANK_H

#include <gb/gb.h>

BANKREF_EXTERN(itil_title_logo_bank)
void itil_title_logo_draw(void) BANKED;
void itil_title_menu_overlay_init(UINT8 cursor) BANKED;
void itil_title_menu_overlay_set_cursor(UINT8 cursor) BANKED;
void itil_title_menu_overlay_leave(void) BANKED;

#endif
