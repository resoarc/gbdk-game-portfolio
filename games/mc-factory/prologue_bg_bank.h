#ifndef PROLOGUE_BG_BANK_H
#define PROLOGUE_BG_BANK_H

#include <gb/gb.h>

BANKREF_EXTERN(prologue_bg_bank)
void prologue_bg_load(void) BANKED;
void prologue_bg_redraw_visible(void) BANKED;
void prologue_bg_draw_window_image(void) BANKED;
void prologue_bg_draw(void) BANKED;

#endif
