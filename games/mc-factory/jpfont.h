#ifndef JPFONT_H
#define JPFONT_H

#include <gb/gb.h>
#include "misakiUTF16.h"

/* MC_v039: hard VRAM contract for Japanese/UI glyphs.
 * Glyph patterns may use only 180..223 and 233..252 in BG/OBJ tile data bank 0.
 * 224..232 are permanently reserved for the shared window frame. */
#define JP_TILE_BASE       180u
#define JP_TILE_FIRST      180u
#define JP_TILE_LOW_LAST   223u
#define JP_FRAME_BASE      224u
#define JP_FRAME_LAST      232u
#define JP_TILE_HIGH_FIRST 233u
#define JP_TILE_LAST       252u
#define JP_TILE_LOW_COUNT  (JP_TILE_LOW_LAST - JP_TILE_FIRST + 1u)
#define JP_TILE_HIGH_COUNT (JP_TILE_LAST - JP_TILE_HIGH_FIRST + 1u)
#define JP_CACHE_SIZE      (JP_TILE_LOW_COUNT + JP_TILE_HIGH_COUNT)

#if JP_CACHE_SIZE != 64u
#error Japanese glyph VRAM range must contain exactly 64 tiles
#endif
#if JP_TILE_LOW_LAST >= JP_FRAME_BASE
#error Japanese glyph low range overlaps frame tiles
#endif
#if JP_TILE_HIGH_FIRST <= JP_FRAME_LAST
#error Japanese glyph high range overlaps frame tiles
#endif

#define JP_BKG_BUFFER_W 20u
#define JP_BKG_BUFFER_H 18u

#define JP_WIN_X        7u
#define JP_WIN_Y        112u
#define JP_WIN_W        20u
#define JP_WIN_H        4u

#define JP_TEXT_COLS    18u
#define JP_TEXT_ROWS    2u

void jp_init(void);
void jp_reset_cache(void);
void jp_window_hide(void);
void jp_window_prepare(void);
void jp_window_clear_text(void);
UINT8 jp_put_glyph_utf8(UINT8 col, UINT8 row, const char *p, UINT8 *consumed);
void jp_bkg_clear_area(UINT8 x0, UINT8 y0, UINT8 w, UINT8 h);
void jp_draw_bkg_frame(UINT8 x0, UINT8 y0, UINT8 w, UINT8 h);
void jp_put_bkg_text(UINT8 col, UINT8 row, const char *text);
extern UINT8 jp_bkg_buffer_active;
extern UINT8 jp_bkg_backbuffer[];
void jp_bkg_buffer_begin(void) BANKED;
void jp_bkg_buffer_commit(void) BANKED;
UINT8 jp_bkg_buffer_is_active(void) BANKED;
void jp_bkg_buffer_put_tile(UINT8 x, UINT8 y, UINT8 tile) BANKED;
void jp_wait_vbl(UINT8 n);

#endif
