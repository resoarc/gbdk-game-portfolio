#pragma bank 8

#include <gb/gb.h>
#include <gb/hardware.h>
#include "dialogue.h"
#include "jpfont.h"
#include "audio.h"
#include "window_manager.h"
#include "misakiUTF16.h"

BANKREF(dialogue_bank)

static UINT8 dialogue_active;
static UINT8 dialogue_location_active;
static UINT16 dialogue_location_frames_left;

#define DIALOGUE_FIELD_OAM_COUNT 32u
#define DIALOGUE_HIDE_Y ((UINT8)(JP_WIN_Y))
#define DIALOGUE_LOCATION_MARKER 0x1Eu
/* rpg856: use a slim one-line location window at the bottom of the screen.
 * The GB window always extends from WY to the bottom edge, so placing the
 * facility-name window in the middle leaves stale tilemap content visible
 * underneath.  By moving the dedicated location window to Y=120 and drawing a
 * 3-tile-high frame (top/text/bottom), the visible window area matches the
 * intended height and nothing leaks below it. */
#define DIALOGUE_LOCATION_WIN_Y 120u
#define DIALOGUE_LOCATION_HIDE_Y 120u
#define DIALOGUE_LOCATION_WIN_H 3u
#define DIALOGUE_LOCATION_TEXT_ROW 1u
#define DIALOGUE_LOCATION_FRAMES 120u


/* MC_v048: dialogue-only CGB VRAM partition.
 *
 * Normal messages and the slim location banner no longer feed glyphs into the
 * shared JP cache in BG VRAM bank 0.  They use a small, fixed tile workspace in
 * CGB VRAM bank 1 instead.  The range is deliberately below every bank-1 field
 * asset currently reserved by the renderer:
 *
 *   128..136  dialogue frame (9 tiles)
 *   137..172  one tile per visible text cell (18 x 2 = 36 tiles)
 *   180..199  world biome BG tiles
 *   200..217  airship OBJ tiles
 *   220..227  Kaminoyama BG tiles
 *   233..252  emotion OBJ tiles
 *
 * Only dialogue.c uses this workspace.  Menus and the quick-order window keep
 * their existing renderer, so this change does not alter boot/title/menu VRAM.
 */
#define DIALOGUE_CGB_VRAM_BANK 1u
#define DIALOGUE_CGB_ATTR_BANK_BIT 0x08u
#define DIALOGUE_CGB_ATTR_PRIORITY_BIT 0x80u
#define DIALOGUE_CGB_ATTR_VALUE (DIALOGUE_CGB_ATTR_BANK_BIT | DIALOGUE_CGB_ATTR_PRIORITY_BIT)
#define DIALOGUE_CGB_PAL_AUTOINC 0x80u
#define DIALOGUE_CGB_RGB5(r, g, b) ((UINT16)((r) | ((UINT16)(g) << 5) | ((UINT16)(b) << 10)))
#define DIALOGUE_CGB_PAPER_PALETTE_BYTE 2u
#define DIALOGUE_CGB_PAPER_NEAR_WHITE DIALOGUE_CGB_RGB5(31,31,31)
#define DIALOGUE_CGB_PAPER_FIELD_DEFAULT DIALOGUE_CGB_RGB5(23,22,18)
#define DIALOGUE_CGB_FRAME_BASE 128u
#define DIALOGUE_CGB_FRAME_LAST 136u
#define DIALOGUE_CGB_GLYPH_BASE 137u
#define DIALOGUE_CGB_GLYPH_COUNT 36u
#define DIALOGUE_CGB_GLYPH_LAST 172u

#if DIALOGUE_CGB_FRAME_LAST >= DIALOGUE_CGB_GLYPH_BASE
#error Dialogue CGB frame range overlaps glyph range
#endif
#if DIALOGUE_CGB_GLYPH_LAST >= 180u
#error Dialogue CGB workspace must remain below field bank-1 tiles
#endif
#if DIALOGUE_CGB_GLYPH_COUNT != (JP_TEXT_COLS * JP_TEXT_ROWS)
#error Dialogue CGB glyph workspace must match the visible 18x2 text cells
#endif

static const unsigned char dialogue_cgb_frame_tiles[] = {
    /* 0: interior opaque light color */
    0xFF,0x00, 0xFF,0x00, 0xFF,0x00, 0xFF,0x00, 0xFF,0x00, 0xFF,0x00, 0xFF,0x00, 0xFF,0x00,
    /* 1: top border */
    0xFF,0xFF, 0x00,0xFF, 0xFF,0x00, 0x00,0xFF, 0xFF,0xFF, 0xFF,0x00, 0xFF,0x00, 0xFF,0x00,
    /* 2: right border */
    0xF5,0x1B, 0xF5,0x1B, 0xF5,0x1B, 0xF5,0x1B, 0xF5,0x1B, 0xF5,0x1B, 0xF5,0x1B, 0xF5,0x1B,
    /* 3: upper-left corner */
    0xFF,0x3F, 0xC0,0x7F, 0x9F,0xE0, 0xB0,0xCF, 0xA7,0xDF, 0xAF,0xD8, 0xAF,0xD8, 0xAF,0xD8,
    /* 4: upper-right corner */
    0xFF,0xFC, 0x03,0xFE, 0xF9,0x07, 0x0D,0xF3, 0xE5,0xFB, 0xF5,0x1B, 0xF5,0x1B, 0xF5,0x1B,
    /* 5: lower-right corner */
    0xF5,0x1B, 0xF5,0x1B, 0xF5,0x1B, 0xE5,0xFB, 0x0D,0xF3, 0xF9,0x07, 0x03,0xFE, 0xFF,0xFC,
    /* 6: lower-left corner */
    0xAF,0xD8, 0xAF,0xD8, 0xAF,0xD8, 0xA7,0xDF, 0xB0,0xCF, 0x9F,0xE0, 0xC0,0x7F, 0xFF,0x3F,
    /* 7: bottom border */
    0xFF,0x00, 0xFF,0x00, 0xFF,0x00, 0xFF,0xFF, 0x00,0xFF, 0xFF,0x00, 0x00,0xFF, 0xFF,0xFF,
    /* 8: left border */
    0xAF,0xD8, 0xAF,0xD8, 0xAF,0xD8, 0xAF,0xD8, 0xAF,0xD8, 0xAF,0xD8, 0xAF,0xD8, 0xAF,0xD8,
};

static const UINT8 dialogue_cgb_attr_row[JP_WIN_W] = {
    DIALOGUE_CGB_ATTR_VALUE, DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE, DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE, DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE, DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE, DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE, DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE, DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE, DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE, DIALOGUE_CGB_ATTR_VALUE,
    DIALOGUE_CGB_ATTR_VALUE, DIALOGUE_CGB_ATTR_VALUE
};

static const UINT8 dialogue_cgb_attr_clear_row[JP_WIN_W] = {
    0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
    0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u
};

/* MC_v056: never mutate field OAM for a dialogue window.
 * CGB WIN tiles use the priority attribute, so characters remain at their
 * current coordinates and are merely occluded where the window is drawn.
 * Closing WIN therefore reveals the current sprites immediately without any
 * saved-coordinate restore path. */

static void dialogue_cgb_write_paper_color(UINT16 color) {
    UINT8 saved_bcps;

    if (_cpu != CGB_TYPE) return;
    /* Palette RAM is inaccessible during LCD transfer mode.  Waiting only for
     * mode 3 to finish is faster than adding a whole-frame delay. */
    while ((STAT_REG & 0x03u) == 0x03u) { }
    saved_bcps = BCPS_REG;
    BCPS_REG = (UINT8)(DIALOGUE_CGB_PAL_AUTOINC | DIALOGUE_CGB_PAPER_PALETTE_BYTE);
    BCPD_REG = (UINT8)(color & 0xFFu);
    BCPD_REG = (UINT8)(color >> 8u);
    BCPS_REG = saved_bcps;
}

static UINT8 dialogue_acquire_window(UINT8 owner) BANKED {
    return window_manager_acquire(owner);
}

static void dialogue_release_window(UINT8 owner) BANKED {
    window_manager_release(owner);
}

static void dialogue_close_window(UINT8 owner) BANKED {
    window_manager_close_owned(owner);
    dialogue_cgb_write_paper_color(DIALOGUE_CGB_PAPER_FIELD_DEFAULT);
}

static void dialogue_wait_a_newpress(void) {
    audio_waitpadup();
    audio_waitpad(J_A);
    audio_waitpadup();
}


static void dialogue_cgb_rotate_right(const byte *src, byte *dst) {
    UINT8 y;
    UINT8 x;
    byte row;

    for (y = 0u; y < 8u; y++) dst[y] = 0u;
    for (y = 0u; y < 8u; y++) {
        row = src[y];
        for (x = 0u; x < 8u; x++) {
            if (row & (1u << x)) {
                dst[x] |= (byte)(1u << (7u - y));
            }
        }
    }
}

static void dialogue_cgb_font_to_tile(const byte *src, unsigned char *dst) {
    byte rotated[8u];
    UINT8 y;

    dialogue_cgb_rotate_right(src, rotated);
    for (y = 0u; y < 8u; y++) {
        /* MC_v057: color index 0 does not occlude OBJ sprites even when the
         * WIN tile priority bit is set.  Use non-zero index 1 for the paper
         * and index 3 for glyph ink: low plane is solid, high plane is glyph. */
        dst[(UINT8)(y << 1u)] = 0xFFu;
        dst[(UINT8)((y << 1u) + 1u)] = rotated[y];
    }
}

static UINT8 dialogue_cgb_frame_tile(UINT8 x, UINT8 y, UINT8 height) {
    if (y == 0u && x == 0u) return (UINT8)(DIALOGUE_CGB_FRAME_BASE + 3u);
    if (y == 0u && x == (UINT8)(JP_WIN_W - 1u)) return (UINT8)(DIALOGUE_CGB_FRAME_BASE + 4u);
    if (y == (UINT8)(height - 1u) && x == 0u) return (UINT8)(DIALOGUE_CGB_FRAME_BASE + 6u);
    if (y == (UINT8)(height - 1u) && x == (UINT8)(JP_WIN_W - 1u)) return (UINT8)(DIALOGUE_CGB_FRAME_BASE + 5u);
    if (y == 0u) return (UINT8)(DIALOGUE_CGB_FRAME_BASE + 1u);
    if (y == (UINT8)(height - 1u)) return (UINT8)(DIALOGUE_CGB_FRAME_BASE + 7u);
    if (x == 0u) return (UINT8)(DIALOGUE_CGB_FRAME_BASE + 8u);
    if (x == (UINT8)(JP_WIN_W - 1u)) return (UINT8)(DIALOGUE_CGB_FRAME_BASE + 2u);
    return DIALOGUE_CGB_FRAME_BASE;
}

static UINT8 dialogue_cgb_prepare_window(UINT8 owner, UINT8 height, UINT8 win_y) {
    UINT8 saved_vbk;
    UINT8 x;
    UINT8 y;
    UINT8 tile;

    saved_vbk = window_manager_begin_tile_write(owner);
    if (saved_vbk == WINDOW_VBK_GUARD_DENIED) return 0u;

    HIDE_WIN;
    /* MC_v058: tile color index 1 remains opaque, but its palette entry is
     * changed to true CGB white only while this WIN is visible. */
    dialogue_cgb_write_paper_color(DIALOGUE_CGB_PAPER_NEAR_WHITE);
    VBK_REG = DIALOGUE_CGB_VRAM_BANK;
    set_bkg_data(DIALOGUE_CGB_FRAME_BASE, 9u, dialogue_cgb_frame_tiles);
    for (y = 0u; y < height; y++) {
        set_win_tiles(0u, y, JP_WIN_W, 1u, dialogue_cgb_attr_row);
    }

    VBK_REG = 0u;
    for (y = 0u; y < height; y++) {
        for (x = 0u; x < JP_WIN_W; x++) {
            tile = dialogue_cgb_frame_tile(x, y, height);
            set_win_tiles(x, y, 1u, 1u, &tile);
        }
    }

    window_manager_end_tile_write(saved_vbk);
    window_manager_show_owned(owner, JP_WIN_X, win_y);
    return 1u;
}

static void dialogue_cgb_reset_window_attributes(void) {
    UINT8 saved_vbk;
    UINT8 y;

    if (_cpu != CGB_TYPE) return;
    saved_vbk = VBK_REG;
    VBK_REG = DIALOGUE_CGB_VRAM_BANK;
    for (y = 0u; y < JP_WIN_H; y++) {
        set_win_tiles(0u, y, JP_WIN_W, 1u, dialogue_cgb_attr_clear_row);
    }
    VBK_REG = saved_vbk;
}

static UINT8 dialogue_cgb_put_glyph(UINT8 col, UINT8 row, UINT8 slot, const char *p, UINT8 *consumed) {
    byte font8[8u];
    unsigned char tile_data[16u];
    const char *next;
    UINT8 tile;
    UINT8 saved_vbk;

    if (slot >= DIALOGUE_CGB_GLYPH_COUNT || p == 0 || *p == '\0') {
        *consumed = 0u;
        return DIALOGUE_CGB_FRAME_BASE;
    }

    next = getFontData(font8, p, 1);
    if (next == 0) {
        *consumed = 1u;
        tile = DIALOGUE_CGB_FRAME_BASE;
    } else {
        *consumed = (UINT8)(next - p);
        tile = (UINT8)(DIALOGUE_CGB_GLYPH_BASE + slot);
        dialogue_cgb_font_to_tile(font8, tile_data);
        saved_vbk = VBK_REG;
        VBK_REG = DIALOGUE_CGB_VRAM_BANK;
        set_bkg_data(tile, 1u, tile_data);
        VBK_REG = saved_vbk;
    }

    saved_vbk = VBK_REG;
    VBK_REG = 0u;
    set_win_tiles(col, row, 1u, 1u, &tile);
    VBK_REG = saved_vbk;
    return tile;
}

static void dialogue_render_location_window(const char *text) BANKED {
    UINT8 saved_vbk;
    UINT8 x;
    UINT8 y;
    UINT8 consumed;
    UINT8 col;
    unsigned char t;
    const char *p = text;

    if (_cpu == CGB_TYPE) {
        if (!dialogue_cgb_prepare_window(WINDOW_OWNER_LOCATION, DIALOGUE_LOCATION_WIN_H, DIALOGUE_LOCATION_WIN_Y)) return;
        col = 1u;
        while (*p && *p != '\n' && *p != '\f' && col <= JP_TEXT_COLS) {
            dialogue_cgb_put_glyph(col, DIALOGUE_LOCATION_TEXT_ROW, (UINT8)(col - 1u), p, &consumed);
            p += (consumed == 0u) ? 1u : consumed;
            col++;
            audio_wait_vbl();
        }
        return;
    }

    saved_vbk = window_manager_begin_tile_write(WINDOW_OWNER_LOCATION);
    if (saved_vbk == WINDOW_VBK_GUARD_DENIED) return;
    for (y = 0u; y < DIALOGUE_LOCATION_WIN_H; y++) {
        for (x = 0u; x < JP_WIN_W; x++) {
            t = JP_FRAME_BASE + 0u;
            if (y == 0u && x == 0u) t = JP_FRAME_BASE + 3u; /* UL */
            else if (y == 0u && x == (UINT8)(JP_WIN_W - 1u)) t = JP_FRAME_BASE + 4u; /* UR */
            else if (y == (UINT8)(DIALOGUE_LOCATION_WIN_H - 1u) && x == 0u) t = JP_FRAME_BASE + 6u; /* LL */
            else if (y == (UINT8)(DIALOGUE_LOCATION_WIN_H - 1u) && x == (UINT8)(JP_WIN_W - 1u)) t = JP_FRAME_BASE + 5u; /* LR */
            else if (y == 0u) t = JP_FRAME_BASE + 1u; /* top */
            else if (y == (UINT8)(DIALOGUE_LOCATION_WIN_H - 1u)) t = JP_FRAME_BASE + 7u; /* bottom */
            else if (x == 0u) t = JP_FRAME_BASE + 8u; /* left */
            else if (x == (UINT8)(JP_WIN_W - 1u)) t = JP_FRAME_BASE + 2u; /* right */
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

    window_manager_end_tile_write(saved_vbk);
    window_manager_show_owned(WINDOW_OWNER_LOCATION, JP_WIN_X, DIALOGUE_LOCATION_WIN_Y);
}

UINT8 dialogue_location_begin(const char *text) BANKED {
    if (dialogue_location_active) return 0u;
    if (!dialogue_acquire_window(WINDOW_OWNER_LOCATION)) return 0u;

    /* MC_v039: location banners are asynchronous. Do not snapshot, hide, or
     * restore field OAM here. Field rendering remains the single owner of
     * sprite coordinates while the hardware WIN is visible. */
    dialogue_active = 1u;
    dialogue_location_active = 1u;
    dialogue_location_frames_left = DIALOGUE_LOCATION_FRAMES;
    dialogue_render_location_window(text);
    return 1u;
}

void dialogue_location_cancel(void) BANKED {
    if (!dialogue_location_active) return;
    dialogue_location_active = 0u;
    dialogue_location_frames_left = 0u;
    dialogue_active = 0u;
    dialogue_close_window(WINDOW_OWNER_LOCATION);
    dialogue_cgb_reset_window_attributes();
    /* MC_v039: no OAM restore. Current field positions must not be replaced
     * with coordinates captured when the banner opened. */
}

void dialogue_location_update(void) BANKED {
    if (!dialogue_location_active) return;
    if (dialogue_location_frames_left != 0u) {
        dialogue_location_frames_left--;
    }
    if (dialogue_location_frames_left == 0u) {
        dialogue_location_cancel();
    }
}

UINT8 dialogue_location_is_active(void) BANKED {
    return dialogue_location_active;
}

static UINT8 dialogue_render_page(const char *text, const char **next_ptr) {
    UINT8 col = 1u;
    UINT8 row = 1u;
    UINT8 consumed;
    UINT8 done = 0u;
    UINT8 slot;
    const char *p = text;

    if (_cpu == CGB_TYPE) {
        if (!dialogue_cgb_prepare_window(WINDOW_OWNER_DIALOGUE, JP_WIN_H, JP_WIN_Y)) {
            *next_ptr = p;
            return 1u;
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

            slot = (UINT8)(((row - 1u) * JP_TEXT_COLS) + (col - 1u));
            dialogue_cgb_put_glyph(col, row, slot, p, &consumed);
            p += (consumed == 0u) ? 1u : consumed;
            col++;
            audio_wait_vbl();
        }

        if (*p == '\0') done = 1u;
        *next_ptr = p;
        return done;
    }

    jp_window_prepare();
    jp_window_clear_text();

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

        jp_put_glyph_utf8(col, row, p, &consumed);
        p += (consumed == 0u) ? 1u : consumed;
        col++;
        audio_wait_vbl();
    }

    if (*p == '\0') done = 1u;
    *next_ptr = p;
    return done;
}

void dialogue_init(void) BANKED {
    jp_init();
}

void dialogue_hide(void) BANKED {
    dialogue_active = 0u;
    dialogue_close_window(WINDOW_OWNER_DIALOGUE);
    dialogue_cgb_reset_window_attributes();
    /* OAM coordinates were never changed; reveal the current field OAM as-is. */
    SHOW_SPRITES;
}

UINT8 dialogue_is_active(void) BANKED {
    return dialogue_active;
}

void dialogue_message_nowait_window(const char *text) BANKED {
    const char *next_ptr;
    if (!dialogue_acquire_window(WINDOW_OWNER_DIALOGUE)) return;
    dialogue_active = 1u;
    dialogue_render_page(text, &next_ptr);
}

void dialogue_message(const char *text) BANKED {
    const char *p = text;
    UINT8 done = 0u;

    /* rpg855: A leading control byte selects a timed facility-name window.
     * MC_v048 keeps the control path unchanged, but CGB dialogue glyphs now
     * live in the dialogue-only VRAM bank-1 workspace. */
    if ((UINT8)*p == DIALOGUE_LOCATION_MARKER) {
        p++;
        if (!dialogue_location_begin(p)) return;
        /* MC_v029 deliberately preserves the original blocking behaviour.
         * The wait is now expressed as one frame + one state update so the
         * exact same state machine can be moved into the field loop later. */
        while (dialogue_location_is_active()) {
            jp_wait_vbl(1u);
            dialogue_location_update();
        }
        return;
    }

    if (!dialogue_acquire_window(WINDOW_OWNER_DIALOGUE)) return;
    dialogue_active = 1u;

    while (!done) {
        done = dialogue_render_page(p, &p);
        dialogue_wait_a_newpress();
    }

    dialogue_hide();
}
