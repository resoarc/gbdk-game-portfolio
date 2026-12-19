#pragma bank 8

#include <gb/gb.h>
#include "dialogue.h"
#include "jpfont.h"
#include "audio.h"
#include "window_manager.h"
#include "misakiUTF16.h"

BANKREF(dialogue_bank)

#ifndef VBK_ATTRIBUTES
#define VBK_ATTRIBUTES 1u
#endif

#define DIALOGUE_CGB_VRAM_BANK 1u
#define DIALOGUE_CGB_ATTR_BANK_BIT 0x08u
#define DIALOGUE_CGB_ATTR_PRIORITY_BIT 0x80u
#define DIALOGUE_CGB_ATTR_VALUE (DIALOGUE_CGB_ATTR_BANK_BIT | DIALOGUE_CGB_ATTR_PRIORITY_BIT)
#define DIALOGUE_CGB_FRAME_BASE 128u
#define DIALOGUE_CGB_FRAME_COUNT 9u
#define DIALOGUE_CGB_FRAME_LAST 136u
#define DIALOGUE_CGB_GLYPH_BASE 137u
#define DIALOGUE_CGB_GLYPH_COUNT (JP_TEXT_COLS * JP_TEXT_ROWS)
#define DIALOGUE_CGB_GLYPH_LAST (DIALOGUE_CGB_GLYPH_BASE + DIALOGUE_CGB_GLYPH_COUNT - 1u)
#define DIALOGUE_CGB_FIELD_FIRST 180u
#define DIALOGUE_CGB_PAPER_COLOR_INDEX 1u
#define DIALOGUE_CGB_PAPER_NEAR_WHITE ((UINT16)((31u) | (31u << 5u) | (31u << 10u)))
#define DIALOGUE_CGB_BLANK_LOW 0xFFu
#define DIALOGUE_CGB_BLANK_HIGH 0x00u

#if DIALOGUE_CGB_FRAME_LAST >= DIALOGUE_CGB_GLYPH_BASE
#error Dialogue CGB frame range overlaps glyph range
#endif
#if DIALOGUE_CGB_GLYPH_LAST >= DIALOGUE_CGB_FIELD_FIRST
#error Dialogue CGB workspace overlaps field Bank 1 tiles
#endif
#if DIALOGUE_CGB_GLYPH_COUNT != 36u
#error Dialogue CGB glyph workspace must match 18x2 visible cells
#endif

static const unsigned char dialogue_cgb_frame_tiles[] = {
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0x00,0xFF,0xFF,0xFF,0xFF,0xFF,0x00,0xFF,0x00,0xFF,0x00,
    0xFF,0x1B,0xFF,0x1B,0xFF,0x1B,0xFF,0x1B,0xFF,0x1B,0xFF,0x1B,0xFF,0x1B,0xFF,0x1B,
    0xFF,0x3F,0xFF,0x7F,0xFF,0xE0,0xFF,0xCF,0xFF,0xDF,0xFF,0xD8,0xFF,0xD8,0xFF,0xD8,
    0xFF,0xFC,0xFF,0xFE,0xFF,0x07,0xFF,0xF3,0xFF,0xFB,0xFF,0x1B,0xFF,0x1B,0xFF,0x1B,
    0xFF,0x1B,0xFF,0x1B,0xFF,0x1B,0xFF,0xFB,0xFF,0xF3,0xFF,0x07,0xFF,0xFE,0xFF,0xFC,
    0xFF,0xD8,0xFF,0xD8,0xFF,0xD8,0xFF,0xDF,0xFF,0xCF,0xFF,0xE0,0xFF,0x7F,0xFF,0x3F,
    0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0xFF,0xFF,0xFF,0xFF,0x00,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xD8,0xFF,0xD8,0xFF,0xD8,0xFF,0xD8,0xFF,0xD8,0xFF,0xD8,0xFF,0xD8,0xFF,0xD8,
};

static const unsigned char dialogue_cgb_blank_tile[16] = {
    DIALOGUE_CGB_BLANK_LOW,DIALOGUE_CGB_BLANK_HIGH,DIALOGUE_CGB_BLANK_LOW,DIALOGUE_CGB_BLANK_HIGH,
    DIALOGUE_CGB_BLANK_LOW,DIALOGUE_CGB_BLANK_HIGH,DIALOGUE_CGB_BLANK_LOW,DIALOGUE_CGB_BLANK_HIGH,
    DIALOGUE_CGB_BLANK_LOW,DIALOGUE_CGB_BLANK_HIGH,DIALOGUE_CGB_BLANK_LOW,DIALOGUE_CGB_BLANK_HIGH,
    DIALOGUE_CGB_BLANK_LOW,DIALOGUE_CGB_BLANK_HIGH,DIALOGUE_CGB_BLANK_LOW,DIALOGUE_CGB_BLANK_HIGH
};

static const UINT8 dialogue_cgb_attr_row[JP_WIN_W] = {
    DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE,DIALOGUE_CGB_ATTR_VALUE
};

static UINT16 dialogue_saved_paper_color;
static UINT8 dialogue_paper_saved;

static void dialogue_cgb_wait_palette_access(void) {
    while ((STAT_REG & 0x03u) == 0x03u) { }
}

static UINT16 dialogue_cgb_read_bg_color(UINT8 color_index) {
    UINT8 saved_bcps = BCPS_REG;
    UINT8 lo;
    UINT8 hi;
    dialogue_cgb_wait_palette_access();
    BCPS_REG = (UINT8)(color_index << 1u);
    lo = BCPD_REG;
    dialogue_cgb_wait_palette_access();
    BCPS_REG = (UINT8)((color_index << 1u) + 1u);
    hi = BCPD_REG;
    BCPS_REG = saved_bcps;
    return (UINT16)lo | ((UINT16)hi << 8u);
}

static void dialogue_cgb_write_bg_color(UINT8 color_index, UINT16 color) {
    UINT8 saved_bcps = BCPS_REG;
    dialogue_cgb_wait_palette_access();
    BCPS_REG = (UINT8)(0x80u | (color_index << 1u));
    BCPD_REG = (UINT8)(color & 0xFFu);
    BCPD_REG = (UINT8)(color >> 8u);
    BCPS_REG = saved_bcps;
}

static void dialogue_cgb_push_paper_color(void) {
    if (_cpu != CGB_TYPE || dialogue_paper_saved) return;
    dialogue_saved_paper_color = dialogue_cgb_read_bg_color(DIALOGUE_CGB_PAPER_COLOR_INDEX);
    dialogue_paper_saved = 1u;
    dialogue_cgb_write_bg_color(DIALOGUE_CGB_PAPER_COLOR_INDEX, DIALOGUE_CGB_PAPER_NEAR_WHITE);
}

static void dialogue_cgb_pop_paper_color(void) {
    if (_cpu != CGB_TYPE || !dialogue_paper_saved) return;
    dialogue_cgb_write_bg_color(DIALOGUE_CGB_PAPER_COLOR_INDEX, dialogue_saved_paper_color);
    dialogue_paper_saved = 0u;
}

static void dialogue_cgb_rotate_right(const byte *src, byte *dst) {
    UINT8 y, x;
    byte row;
    for (y = 0u; y < 8u; y++) dst[y] = 0u;
    for (y = 0u; y < 8u; y++) {
        row = src[y];
        for (x = 0u; x < 8u; x++) {
            if (row & (1u << x)) dst[x] |= (byte)(1u << (7u - y));
        }
    }
}

static void dialogue_cgb_font_to_tile(const byte *src, unsigned char *dst) {
    byte rotated[8];
    UINT8 y;
    dialogue_cgb_rotate_right(src, rotated);
    for (y = 0u; y < 8u; y++) {
        dst[y * 2u] = 0xFFu;
        dst[y * 2u + 1u] = rotated[y];
    }
}

static void dialogue_cgb_reset_window_attributes(UINT8 owner, UINT8 height) {
    UINT8 y;
    static const UINT8 clear_row[JP_WIN_W] = {0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u};
    UINT8 saved_vbk = window_manager_begin_tile_write(owner);
    if (saved_vbk == WINDOW_VBK_GUARD_DENIED) return;
    VBK_REG = VBK_ATTRIBUTES;
    for (y = 0u; y < height; y++) set_win_tiles(0u, y, JP_WIN_W, 1u, clear_row);
    window_manager_end_tile_write(saved_vbk);
}

static void dialogue_cgb_prepare_window(void) {
    UINT8 x, y;
    UINT8 slot;
    UINT8 saved_vbk = window_manager_begin_tile_write(WINDOW_OWNER_DIALOGUE);
    unsigned char t;
    if (saved_vbk == WINDOW_VBK_GUARD_DENIED) return;
    HIDE_WIN;
    dialogue_cgb_push_paper_color();
    /* Every frame pixel is color 1 or 3, so priority 0x88 cannot leak OBJ. */
    VBK_REG = DIALOGUE_CGB_VRAM_BANK;
    set_bkg_data(DIALOGUE_CGB_FRAME_BASE, DIALOGUE_CGB_FRAME_COUNT, dialogue_cgb_frame_tiles);

    /* rpg868: initialize every visible text cell to opaque paper color 1.
     * Pointing an unused cell at FRAME_BASE used the solid color-3 frame tile,
     * which appeared as a black rectangle after short lines. */
    for (slot = 0u; slot < DIALOGUE_CGB_GLYPH_COUNT; slot++) {
        set_bkg_data((UINT8)(DIALOGUE_CGB_GLYPH_BASE + slot), 1u, dialogue_cgb_blank_tile);
    }

    VBK_REG = VBK_ATTRIBUTES;
    for (y = 0u; y < JP_WIN_H; y++) set_win_tiles(0u, y, JP_WIN_W, 1u, dialogue_cgb_attr_row);
    VBK_REG = VBK_TILES;
    for (y = 0u; y < JP_WIN_H; y++) {
        for (x = 0u; x < JP_WIN_W; x++) {
            if (x > 0u && x < (UINT8)(JP_WIN_W - 1u) &&
                y > 0u && y < (UINT8)(JP_WIN_H - 1u)) {
                t = (UINT8)(DIALOGUE_CGB_GLYPH_BASE +
                    ((y - 1u) * JP_TEXT_COLS) + (x - 1u));
            } else {
                t = DIALOGUE_CGB_FRAME_BASE;
            }
            if (y == 0u && x == 0u) t = DIALOGUE_CGB_FRAME_BASE + 3u;
            else if (y == 0u && x == (UINT8)(JP_WIN_W - 1u)) t = DIALOGUE_CGB_FRAME_BASE + 4u;
            else if (y == (UINT8)(JP_WIN_H - 1u) && x == (UINT8)(JP_WIN_W - 1u)) t = DIALOGUE_CGB_FRAME_BASE + 5u;
            else if (y == (UINT8)(JP_WIN_H - 1u) && x == 0u) t = DIALOGUE_CGB_FRAME_BASE + 6u;
            else if (y == 0u) t = DIALOGUE_CGB_FRAME_BASE + 1u;
            else if (x == (UINT8)(JP_WIN_W - 1u)) t = DIALOGUE_CGB_FRAME_BASE + 2u;
            else if (y == (UINT8)(JP_WIN_H - 1u)) t = DIALOGUE_CGB_FRAME_BASE + 7u;
            else if (x == 0u) t = DIALOGUE_CGB_FRAME_BASE + 8u;
            set_win_tiles(x, y, 1u, 1u, &t);
        }
    }
    window_manager_end_tile_write(saved_vbk);
    window_manager_show_owned(WINDOW_OWNER_DIALOGUE, JP_WIN_X, JP_WIN_Y);
}

static void dialogue_cgb_put_glyph(UINT8 col, UINT8 row, const char *p, UINT8 *consumed) {
    byte font8[8];
    unsigned char tile_data[16];
    UINT8 slot = (UINT8)(((row - 1u) * JP_TEXT_COLS) + (col - 1u));
    UINT8 tile = (UINT8)(DIALOGUE_CGB_GLYPH_BASE + slot);
    const char *next = getFontData(font8, p, 1);
    if (next == NULL) {
        /* The cell is already initialized to an opaque white blank tile. */
        *consumed = 1u;
    } else {
        *consumed = (UINT8)(next - p);
        dialogue_cgb_font_to_tile(font8, tile_data);
        VBK_REG = DIALOGUE_CGB_VRAM_BANK;
        set_bkg_data(tile, 1u, tile_data);
    }
    VBK_REG = VBK_TILES;
    set_win_tiles(col, row, 1u, 1u, &tile);
}


static UINT8 dialogue_active;
static UINT8 dialogue_location_active;
static UINT8 dialogue_location_frames_remaining;

#define DIALOGUE_LOCATION_MARKER 0x1Eu
/* rpg856: use a slim one-line location window at the bottom of the screen.
 * The GB window always extends from WY to the bottom edge, so placing the
 * facility-name window in the middle leaves stale tilemap content visible
 * underneath.  By moving the dedicated location window to Y=120 and drawing a
 * 3-tile-high frame (top/text/bottom), the visible window area matches the
 * intended height and nothing leaks below it. */
#define DIALOGUE_LOCATION_WIN_Y 120u
#define DIALOGUE_LOCATION_HIDE_Y 120u /* legacy guard marker; OBJ layer is now modal-hidden */
#define DIALOGUE_LOCATION_WIN_H 3u
#define DIALOGUE_LOCATION_TEXT_ROW 1u
#define DIALOGUE_LOCATION_FRAMES 120u

static UINT8 dialogue_owner = WINDOW_OWNER_NONE;

/* rpg866: never save and restore OAM screen coordinates around a window.
 * Camera/NPC updates can make those coordinates stale. The hardware OBJ layer
 * is modal-hidden while dialogue owns WIN, then normal field rendering resumes. */
static void dialogue_hide_field_sprites(void) BANKED {
    HIDE_SPRITES;
}

static void dialogue_show_field_sprites(void) BANKED {
    SHOW_SPRITES;
}


static void dialogue_wait_a_newpress(void) {
    audio_waitpadup();
    audio_waitpad(J_A);
    audio_waitpadup();
}

static void dialogue_render_location_window(const char *text) BANKED {
    UINT8 x;
    UINT8 y;
    UINT8 consumed;
    UINT8 col;
    UINT8 slot;
    unsigned char t;
    const char *p = text;
    UINT8 saved_vbk = window_manager_begin_tile_write(WINDOW_OWNER_LOCATION);

    if (saved_vbk == WINDOW_VBK_GUARD_DENIED) return;

    if (_cpu == CGB_TYPE) {
        HIDE_WIN;
        dialogue_cgb_push_paper_color();

        /* rpg869: the timed facility-name window reuses the already reserved
         * dialogue Bank-1 workspace because both owners are mutually exclusive. */
        VBK_REG = DIALOGUE_CGB_VRAM_BANK;
        set_bkg_data(DIALOGUE_CGB_FRAME_BASE, DIALOGUE_CGB_FRAME_COUNT, dialogue_cgb_frame_tiles);
        for (slot = 0u; slot < JP_TEXT_COLS; slot++) {
            set_bkg_data((UINT8)(DIALOGUE_CGB_GLYPH_BASE + slot), 1u, dialogue_cgb_blank_tile);
        }

        VBK_REG = VBK_ATTRIBUTES;
        for (y = 0u; y < DIALOGUE_LOCATION_WIN_H; y++) {
            set_win_tiles(0u, y, JP_WIN_W, 1u, dialogue_cgb_attr_row);
        }

        VBK_REG = VBK_TILES;
        for (y = 0u; y < DIALOGUE_LOCATION_WIN_H; y++) {
            for (x = 0u; x < JP_WIN_W; x++) {
                if (y == DIALOGUE_LOCATION_TEXT_ROW && x > 0u && x < (UINT8)(JP_WIN_W - 1u))
                    t = (UINT8)(DIALOGUE_CGB_GLYPH_BASE + (x - 1u));
                else
                    t = DIALOGUE_CGB_FRAME_BASE;
                if (y == 0u && x == 0u) t = DIALOGUE_CGB_FRAME_BASE + 3u;
                else if (y == 0u && x == (UINT8)(JP_WIN_W - 1u)) t = DIALOGUE_CGB_FRAME_BASE + 4u;
                else if (y == (UINT8)(DIALOGUE_LOCATION_WIN_H - 1u) && x == 0u) t = DIALOGUE_CGB_FRAME_BASE + 6u;
                else if (y == (UINT8)(DIALOGUE_LOCATION_WIN_H - 1u) && x == (UINT8)(JP_WIN_W - 1u)) t = DIALOGUE_CGB_FRAME_BASE + 5u;
                else if (y == 0u) t = DIALOGUE_CGB_FRAME_BASE + 1u;
                else if (y == (UINT8)(DIALOGUE_LOCATION_WIN_H - 1u)) t = DIALOGUE_CGB_FRAME_BASE + 7u;
                else if (x == 0u) t = DIALOGUE_CGB_FRAME_BASE + 8u;
                else if (x == (UINT8)(JP_WIN_W - 1u)) t = DIALOGUE_CGB_FRAME_BASE + 2u;
                set_win_tiles(x, y, 1u, 1u, &t);
            }
        }

        col = 1u;
        while (*p && *p != '\n' && *p != '\f' && col <= JP_TEXT_COLS) {
            dialogue_cgb_put_glyph(col, DIALOGUE_LOCATION_TEXT_ROW, p, &consumed);
            p += (consumed == 0u) ? 1u : consumed;
            col++;
        }
    } else {
        VBK_REG = VBK_TILES;
        for (y = 0u; y < DIALOGUE_LOCATION_WIN_H; y++) {
            for (x = 0u; x < JP_WIN_W; x++) {
                t = JP_FRAME_BASE + 0u;
                if (y == 0u && x == 0u) t = JP_FRAME_BASE + 3u;
                else if (y == 0u && x == (UINT8)(JP_WIN_W - 1u)) t = JP_FRAME_BASE + 4u;
                else if (y == (UINT8)(DIALOGUE_LOCATION_WIN_H - 1u) && x == 0u) t = JP_FRAME_BASE + 6u;
                else if (y == (UINT8)(DIALOGUE_LOCATION_WIN_H - 1u) && x == (UINT8)(JP_WIN_W - 1u)) t = JP_FRAME_BASE + 5u;
                else if (y == 0u) t = JP_FRAME_BASE + 1u;
                else if (y == (UINT8)(DIALOGUE_LOCATION_WIN_H - 1u)) t = JP_FRAME_BASE + 7u;
                else if (x == 0u) t = JP_FRAME_BASE + 8u;
                else if (x == (UINT8)(JP_WIN_W - 1u)) t = JP_FRAME_BASE + 2u;
                set_win_tiles(x, y, 1u, 1u, &t);
                jp_wait_vbl(1u);
            }
        }
        for (x = 1u; x <= JP_TEXT_COLS; x++) {
            t = JP_FRAME_BASE + 0u;
            set_win_tiles(x, DIALOGUE_LOCATION_TEXT_ROW, 1u, 1u, &t);
            jp_wait_vbl(1u);
        }
        col = 1u;
        while (*p && *p != '\n' && *p != '\f' && col <= JP_TEXT_COLS) {
            jp_put_glyph_utf8(col, DIALOGUE_LOCATION_TEXT_ROW, p, &consumed);
            p += (consumed == 0u) ? 1u : consumed;
            col++;
        }
    }

    window_manager_end_tile_write(saved_vbk);
    window_manager_show_owned(WINDOW_OWNER_LOCATION, JP_WIN_X, DIALOGUE_LOCATION_WIN_Y);
}

static UINT8 dialogue_render_page(const char *text, const char **next_ptr) {
    UINT8 col = 1u;
    UINT8 row = 1u;
    UINT8 consumed;
    UINT8 done = 0u;
    UINT8 saved_vbk = window_manager_begin_tile_write(WINDOW_OWNER_DIALOGUE);
    const char *p = text;

    if (saved_vbk == WINDOW_VBK_GUARD_DENIED) {
        *next_ptr = text;
        return 1u;
    }

    if (_cpu == CGB_TYPE) {
        dialogue_cgb_prepare_window();
    } else {
        jp_window_prepare();
        jp_window_clear_text();
    }

    while (*p) {
        if (*p == '\f') { p++; break; }
        if (*p == '\n') {
            p++;
            col = 1u;
            row++;
            if (row > JP_TEXT_ROWS) break;
            continue;
        }
        if (col > JP_TEXT_COLS) {
            col = 1u;
            row++;
            if (row > JP_TEXT_ROWS) break;
        }

        if (_cpu == CGB_TYPE) dialogue_cgb_put_glyph(col, row, p, &consumed);
        else jp_put_glyph_utf8(col, row, p, &consumed);
        p += (consumed == 0u) ? 1 : consumed;
        col++;
        audio_wait_vbl();
    }

    if (*p == '\0') done = 1u;
    *next_ptr = p;
    window_manager_end_tile_write(saved_vbk);
    return done;
}

void dialogue_init(void) BANKED {
    jp_init();
}

void dialogue_hide(void) BANKED {
    UINT8 owner = dialogue_owner;
    dialogue_active = 0u;
    if ((owner == WINDOW_OWNER_DIALOGUE || owner == WINDOW_OWNER_LOCATION) && _cpu == CGB_TYPE) {
        window_manager_hide_owned(owner);
        dialogue_cgb_reset_window_attributes(owner,
            (owner == WINDOW_OWNER_LOCATION) ? DIALOGUE_LOCATION_WIN_H : JP_WIN_H);
        dialogue_cgb_pop_paper_color();
        window_manager_release(owner);
    } else if (owner != WINDOW_OWNER_NONE) {
        window_manager_close_owned(owner);
    }
    dialogue_owner = WINDOW_OWNER_NONE;
    dialogue_show_field_sprites();
}

UINT8 dialogue_is_active(void) BANKED {
    return dialogue_active;
}

void dialogue_location_cancel(void) BANKED {
    if (!dialogue_location_active && dialogue_owner != WINDOW_OWNER_LOCATION) return;
    dialogue_location_active = 0u;
    dialogue_location_frames_remaining = 0u;
    if (dialogue_owner == WINDOW_OWNER_LOCATION) dialogue_hide();
}

UINT8 dialogue_location_is_active(void) BANKED {
    return dialogue_location_active;
}

void dialogue_location_begin(const char *text) BANKED {
    dialogue_location_cancel();
    if (!window_manager_acquire(WINDOW_OWNER_LOCATION)) return;
    dialogue_owner = WINDOW_OWNER_LOCATION;
    if (_cpu != CGB_TYPE) dialogue_hide_field_sprites();
    dialogue_render_location_window(text);
    dialogue_location_frames_remaining = DIALOGUE_LOCATION_FRAMES;
    dialogue_location_active = 1u;
}

void dialogue_location_update(void) BANKED {
    if (!dialogue_location_active) return;
    if (dialogue_location_frames_remaining != 0u) {
        dialogue_location_frames_remaining--;
    }
    if (dialogue_location_frames_remaining == 0u) dialogue_location_cancel();
}

void dialogue_message_nowait_window(const char *text) BANKED {
    const char *next_ptr;
    dialogue_location_cancel();
    if (!window_manager_acquire(WINDOW_OWNER_DIALOGUE)) return;
    dialogue_owner = WINDOW_OWNER_DIALOGUE;
    if (_cpu != CGB_TYPE) dialogue_hide_field_sprites();
    dialogue_active = 1u;
    dialogue_render_page(text, &next_ptr);
}

void dialogue_message(const char *text) BANKED {
    const char *p = text;
    UINT8 done = 0u;

    /* rpg855: A leading control byte selects a timed facility-name window.
     * The existing WIN tilemap and existing dialogue OAM backup are reused.
     * No field BG tilemap, OBJ pattern data, Bank0 code or persistent WRAM is
     * added. Normal messages still follow the original A-button path. */
    if ((UINT8)*p == DIALOGUE_LOCATION_MARKER) {
        p++;
        dialogue_location_begin(p);
        return;
    }

    dialogue_location_cancel();
    if (!window_manager_acquire(WINDOW_OWNER_DIALOGUE)) return;
    dialogue_owner = WINDOW_OWNER_DIALOGUE;
    if (_cpu != CGB_TYPE) dialogue_hide_field_sprites();
    dialogue_active = 1u;

    while (!done) {
        done = dialogue_render_page(p, &p);
        dialogue_wait_a_newpress();
    }

    dialogue_hide();
}
