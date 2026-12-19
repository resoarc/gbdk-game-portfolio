#pragma bank 7

#include <gb/gb.h>
#include <gb/hardware.h>
#include "select_quick_window.h"
#include "factory_event_runtime.h"
#include "jpfont.h"
#include "audio.h"
#include "window_manager.h"
#include "misakiUTF16.h"

BANKREF(select_quick_window_bank)

/* MC_v018: compact order switcher in the lower-right corner.
 * The Game Boy window layer overlays the field, so the field BG/tilemap is
 * never rewritten. Cursor movement updates only two marker cells plus the
 * three detail rows. */
#define QUICK_WIN_X          55u
#define QUICK_WIN_Y          56u
#define QUICK_WIN_W          14u
#define QUICK_WIN_H          11u
#define QUICK_INNER_W        12u
#define QUICK_ORDER_ROW      2u
#define QUICK_DETAIL_ROW     7u

#ifndef VBK_TILES
#define VBK_TILES 0u
#endif
#ifndef VBK_ATTRIBUTES
#define VBK_ATTRIBUTES 1u
#endif

/* MC_v049: quick-order WIN owns a scene-local CGB VRAM bank-1 workspace.
 *
 * The old renderer fed quick-window glyphs into the shared JP cache in VRAM
 * bank 0.  A status redraw could therefore overwrite field/sprite patterns
 * that reused the same numeric tile IDs.  The quick window now uses one fixed
 * tile per interior cell, so cursor/detail redraws always rewrite only their
 * own cell and never evict another glyph.
 *
 *   0..8    frame tiles
 *   9..116  12 x 9 interior cells
 *   117..127 reserved
 *   128..172 dialogue.c workspace
 *   180+    protected field/OBJ assets
 *
 * Attribute bit 7 puts the WIN above overlapping OBJ sprites without touching
 * OAM coordinates.  Bit 3 selects VRAM bank 1; palette bits remain zero so the
 * window stays white. */
#define QUICK_CGB_VRAM_BANK       1u
#define QUICK_CGB_ATTR_VALUE      0x88u
#define QUICK_CGB_PAL_AUTOINC     0x80u
#define QUICK_CGB_RGB5(r, g, b)   ((UINT16)((r) | ((UINT16)(g) << 5) | ((UINT16)(b) << 10)))
#define QUICK_CGB_PAPER_PALETTE_BYTE 2u
#define QUICK_CGB_PAPER_NEAR_WHITE QUICK_CGB_RGB5(31,31,31)
#define QUICK_CGB_PAPER_FIELD_DEFAULT QUICK_CGB_RGB5(23,22,18)
#define QUICK_CGB_FRAME_BASE      0u
#define QUICK_CGB_FRAME_COUNT     9u
#define QUICK_CGB_GLYPH_BASE      9u
#define QUICK_CGB_GLYPH_COUNT     (QUICK_INNER_W * (QUICK_WIN_H - 2u))
#define QUICK_CGB_GLYPH_LAST      (QUICK_CGB_GLYPH_BASE + QUICK_CGB_GLYPH_COUNT - 1u)

#if QUICK_CGB_GLYPH_COUNT != 108u
#error Quick-order CGB workspace must match the 12x9 interior cells
#endif
#if QUICK_CGB_GLYPH_LAST >= 128u
#error Quick-order CGB workspace must remain below dialogue tiles
#endif

static const unsigned char quick_cgb_frame_tiles[] = {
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

static const UINT8 quick_cgb_attr_row[QUICK_WIN_W] = {
    QUICK_CGB_ATTR_VALUE, QUICK_CGB_ATTR_VALUE, QUICK_CGB_ATTR_VALUE,
    QUICK_CGB_ATTR_VALUE, QUICK_CGB_ATTR_VALUE, QUICK_CGB_ATTR_VALUE,
    QUICK_CGB_ATTR_VALUE, QUICK_CGB_ATTR_VALUE, QUICK_CGB_ATTR_VALUE,
    QUICK_CGB_ATTR_VALUE, QUICK_CGB_ATTR_VALUE, QUICK_CGB_ATTR_VALUE,
    QUICK_CGB_ATTR_VALUE, QUICK_CGB_ATTR_VALUE
};

static const UINT8 quick_cgb_attr_clear_row[QUICK_WIN_W] = {
    0u, 0u, 0u, 0u, 0u, 0u, 0u,
    0u, 0u, 0u, 0u, 0u, 0u, 0u
};

static void quick_cgb_write_paper_color(UINT16 color) {
    UINT8 saved_bcps;

    if (_cpu != CGB_TYPE) return;
    while ((STAT_REG & 0x03u) == 0x03u) { }
    saved_bcps = BCPS_REG;
    BCPS_REG = (UINT8)(QUICK_CGB_PAL_AUTOINC | QUICK_CGB_PAPER_PALETTE_BYTE);
    BCPD_REG = (UINT8)(color & 0xFFu);
    BCPD_REG = (UINT8)(color >> 8u);
    BCPS_REG = saved_bcps;
}

static void quick_cgb_rotate_right(const byte *src, byte *dst) {
    UINT8 y;
    UINT8 x;
    byte row;
    for (y = 0u; y < 8u; y++) dst[y] = 0u;
    for (y = 0u; y < 8u; y++) {
        row = src[y];
        for (x = 0u; x < 8u; x++) {
            if (row & (1u << x)) dst[x] |= (byte)(1u << (7u - y));
        }
    }
}

static void quick_cgb_font_to_tile(const byte *src, unsigned char *dst) {
    byte rotated[8u];
    UINT8 y;
    quick_cgb_rotate_right(src, rotated);
    for (y = 0u; y < 8u; y++) {
        /* MC_v057: color index 0 does not occlude OBJ sprites even when the
         * WIN tile priority bit is set.  Use non-zero index 1 for the paper
         * and index 3 for glyph ink: low plane is solid, high plane is glyph. */
        dst[(UINT8)(y << 1u)] = 0xFFu;
        dst[(UINT8)((y << 1u) + 1u)] = rotated[y];
    }
}

static UINT8 quick_cgb_cell_tile(UINT8 col, UINT8 row) {
    return (UINT8)(QUICK_CGB_GLYPH_BASE +
                   (UINT8)((row - 1u) * QUICK_INNER_W) +
                   (UINT8)(col - 1u));
}

static void quick_cgb_prepare_workspace(void) BANKED {
    UINT8 saved_vbk;
    UINT8 y;
    if (_cpu != CGB_TYPE) return;
    saved_vbk = VBK_REG;
    VBK_REG = QUICK_CGB_VRAM_BANK;
    set_bkg_data(QUICK_CGB_FRAME_BASE, QUICK_CGB_FRAME_COUNT, quick_cgb_frame_tiles);
    for (y = 0u; y < QUICK_WIN_H; y++) {
        set_win_tiles(0u, y, QUICK_WIN_W, 1u, quick_cgb_attr_row);
    }
    VBK_REG = saved_vbk;
}

static void quick_cgb_clear_attributes(void) BANKED {
    UINT8 saved_vbk;
    UINT8 y;
    if (_cpu != CGB_TYPE) return;
    saved_vbk = VBK_REG;
    VBK_REG = VBK_ATTRIBUTES;
    for (y = 0u; y < QUICK_WIN_H; y++) {
        set_win_tiles(0u, y, QUICK_WIN_W, 1u, quick_cgb_attr_clear_row);
    }
    VBK_REG = saved_vbk;
}

static void quick_cgb_put_glyph(UINT8 col, UINT8 row, const char *p, UINT8 *consumed) BANKED {
    byte font8[8u];
    unsigned char tile_data[16u];
    const char *next;
    UINT8 tile;
    UINT8 saved_vbk;

    if (p == 0 || *p == '\0' || col == 0u || col > QUICK_INNER_W ||
        row == 0u || row >= (QUICK_WIN_H - 1u)) {
        *consumed = 0u;
        return;
    }

    tile = quick_cgb_cell_tile(col, row);
    next = getFontData(font8, p, 1);
    if (next == 0) {
        *consumed = 1u;
        tile = QUICK_CGB_FRAME_BASE;
    } else {
        *consumed = (UINT8)(next - p);
        quick_cgb_font_to_tile(font8, tile_data);
        saved_vbk = VBK_REG;
        VBK_REG = QUICK_CGB_VRAM_BANK;
        set_bkg_data(tile, 1u, tile_data);
        VBK_REG = saved_vbk;
    }

    saved_vbk = VBK_REG;
    VBK_REG = VBK_TILES;
    set_win_tiles(col, row, 1u, 1u, &tile);
    VBK_REG = saved_vbk;
}

static UINT8 quick_blank_tile(void) BANKED {
    return (_cpu == CGB_TYPE) ? QUICK_CGB_FRAME_BASE : (UINT8)(JP_FRAME_BASE + 0u);
}

static UINT8 quick_frame_tile(UINT8 offset) BANKED {
    return (_cpu == CGB_TYPE) ? (UINT8)(QUICK_CGB_FRAME_BASE + offset)
                              : (UINT8)(JP_FRAME_BASE + offset);
}

static void quick_set_tile(UINT8 x, UINT8 y, UINT8 tile) BANKED {
    set_win_tiles(x, y, 1u, 1u, &tile);
}

static void quick_clear_row(UINT8 row) BANKED {
    UINT8 x;
    UINT8 tile = quick_blank_tile();
    for (x = 1u; x <= QUICK_INNER_W; x++) quick_set_tile(x, row, tile);
}

static void quick_put_text(UINT8 col, UINT8 row, const char *text, UINT8 max_cols) BANKED {
    UINT8 consumed;
    UINT8 written = 0u;
    const char *p = text;
    while (*p && written < max_cols && col <= QUICK_INNER_W) {
        if (_cpu == CGB_TYPE) quick_cgb_put_glyph(col, row, p, &consumed);
        else jp_put_glyph_utf8(col, row, p, &consumed);
        p += (consumed == 0u) ? 1u : consumed;
        col++;
        written++;
    }
}

static void quick_u16_to_dec(UINT16 value, char *out) BANKED {
    UINT16 div = 10000u;
    UINT8 started = 0u;
    UINT8 i = 0u;
    while (div != 0u) {
        UINT8 digit = 0u;
        while (value >= div) {
            value = (UINT16)(value - div);
            digit++;
        }
        if (digit != 0u || started || div == 1u) {
            out[i++] = (char)('0' + digit);
            started = 1u;
        }
        div /= 10u;
    }
    out[i] = '\0';
}

static const char *quick_product_text(UINT8 product) BANKED {
    switch (product) {
        case FACTORY_PRODUCT_LIGHT: return "ライト";
        case FACTORY_PRODUCT_GEAR:  return "ギア";
        case FACTORY_PRODUCT_MOTOR: return "モーター";
        default:                    return "ミニカー";
    }
}

static const char *quick_phase_text(UINT8 phase) BANKED {
    switch (phase) {
        case FACTORY_PHASE_ORDER_ACCEPTED:  return "発注待ち";
        case FACTORY_PHASE_PARTS_ORDERED:   return "入荷待ち";
        case FACTORY_PHASE_PARTS_RECEIVED:  return "組立待ち";
        case FACTORY_PHASE_ASSEMBLED:       return "検査待ち";
        case FACTORY_PHASE_REWORK_REQUIRED: return "手直し";
        case FACTORY_PHASE_REWORKED:        return "再検査待ち";
        case FACTORY_PHASE_INSPECTION_OK:   return "出荷待ち";
        case FACTORY_PHASE_SHIPPED:         return "出荷済み";
        default:                            return "受注なし";
    }
}

static void quick_draw_frame(void) BANKED {
    UINT8 x, y, tile;
    for (y = 0u; y < QUICK_WIN_H; y++) {
        for (x = 0u; x < QUICK_WIN_W; x++) {
            tile = quick_blank_tile();
            if (y == 0u && x == 0u) tile = quick_frame_tile(3u);
            else if (y == 0u && x == (QUICK_WIN_W - 1u)) tile = quick_frame_tile(4u);
            else if (y == (QUICK_WIN_H - 1u) && x == (QUICK_WIN_W - 1u)) tile = quick_frame_tile(5u);
            else if (y == (QUICK_WIN_H - 1u) && x == 0u) tile = quick_frame_tile(6u);
            else if (y == 0u) tile = quick_frame_tile(1u);
            else if (x == (QUICK_WIN_W - 1u)) tile = quick_frame_tile(2u);
            else if (y == (QUICK_WIN_H - 1u)) tile = quick_frame_tile(7u);
            else if (x == 0u) tile = quick_frame_tile(8u);
            quick_set_tile(x, y, tile);
        }
    }
    /* Divider between list and details. */
    quick_set_tile(0u, 6u, quick_frame_tile(8u));
    quick_set_tile((UINT8)(QUICK_WIN_W - 1u), 6u, quick_frame_tile(2u));
    for (x = 1u; x < (UINT8)(QUICK_WIN_W - 1u); x++) {
        quick_set_tile(x, 6u, quick_frame_tile(1u));
    }
}

static void quick_put_marker(UINT8 order_index, UINT8 cursor, UINT8 active) BANKED {
    UINT8 row = (UINT8)(QUICK_ORDER_ROW + order_index);
    quick_put_text(1u, row, (order_index == cursor) ? ">" : " ", 1u);
    quick_put_text(2u, row, (order_index == active) ? "*" : " ", 1u);
}

static void quick_draw_order_row(UINT8 order_index, UINT8 cursor, UINT8 active) BANKED {
    char id[2];
    UINT8 row = (UINT8)(QUICK_ORDER_ROW + order_index);
    quick_clear_row(row);
    quick_put_marker(order_index, cursor, active);
    id[0] = (char)('1' + order_index);
    id[1] = '\0';
    quick_put_text(3u, row, id, 1u);
    quick_put_text(5u, row, quick_product_text(factory_event_runtime_get_order_product(order_index)), 8u);
}

static void quick_draw_details(UINT8 order_index) BANKED {
    char buf[8];
    UINT8 quantity = factory_event_runtime_get_order_quantity(order_index);
    UINT8 deadline = factory_event_runtime_get_order_deadline(order_index);
    UINT8 phase = factory_event_runtime_get_order_phase(order_index);
    UINT16 reward = factory_event_runtime_get_order_reward(order_index);

    quick_clear_row(QUICK_DETAIL_ROW);
    quick_put_text(1u, QUICK_DETAIL_ROW, "数", 1u);
    quick_u16_to_dec(quantity, buf);
    quick_put_text(3u, QUICK_DETAIL_ROW, buf, 3u);
    quick_put_text(6u, QUICK_DETAIL_ROW, "納期", 2u);
    quick_u16_to_dec(deadline, buf);
    quick_put_text(9u, QUICK_DETAIL_ROW, buf, 2u);
    quick_put_text(11u, QUICK_DETAIL_ROW, "日", 1u);

    quick_clear_row((UINT8)(QUICK_DETAIL_ROW + 1u));
    quick_put_text(1u, (UINT8)(QUICK_DETAIL_ROW + 1u), "工程", 2u);
    quick_put_text(4u, (UINT8)(QUICK_DETAIL_ROW + 1u), quick_phase_text(phase), 8u);

    quick_clear_row((UINT8)(QUICK_DETAIL_ROW + 2u));
    quick_put_text(1u, (UINT8)(QUICK_DETAIL_ROW + 2u), "売上", 2u);
    quick_u16_to_dec(reward, buf);
    quick_put_text(4u, (UINT8)(QUICK_DETAIL_ROW + 2u), buf, 6u);
    quick_put_text(10u, (UINT8)(QUICK_DETAIL_ROW + 2u), "G", 1u);
}

static UINT8 quick_wait_key(void) BANKED {
    static UINT8 last_keys;
    static UINT8 repeat_count;
    UINT8 keys, pressed, dirs;
    while (1) {
        keys = (UINT8)(joypad() & (J_UP | J_DOWN | J_A | J_B | J_SELECT | J_START));
        pressed = (UINT8)(keys & (UINT8)~last_keys);
        if (pressed & (J_A | J_B | J_SELECT | J_START)) {
            last_keys = keys;
            repeat_count = 0u;
            audio_update();
            return (UINT8)(pressed & (J_A | J_B | J_SELECT | J_START));
        }
        dirs = (UINT8)(keys & (J_UP | J_DOWN));
        if (dirs != 0u) {
            if (dirs != (UINT8)(last_keys & (J_UP | J_DOWN))) {
                last_keys = keys;
                repeat_count = 0u;
                audio_update();
                return dirs;
            }
            if (repeat_count < 12u) repeat_count++;
            else {
                repeat_count = 8u;
                last_keys = keys;
                audio_update();
                return dirs;
            }
        } else repeat_count = 0u;
        last_keys = keys;
        audio_wait_vbl();
    }
}

void select_quick_window_open(void) BANKED {
    UINT8 saved_vbk;
    UINT8 i, keys, old_cursor, old_active;
    UINT8 cursor = factory_event_runtime_get_selected_order();
    UINT8 active = cursor;

    if (!factory_event_runtime_has_orders()) return;
    if (!window_manager_acquire(WINDOW_OWNER_QUICK_ORDER)) return;
    saved_vbk = window_manager_begin_tile_write(WINDOW_OWNER_QUICK_ORDER);
    if (saved_vbk == WINDOW_VBK_GUARD_DENIED) {
        window_manager_release(WINDOW_OWNER_QUICK_ORDER);
        return;
    }

    if (_cpu == CGB_TYPE) {
        /* MC_v058: keep the opaque non-zero paper index introduced in v057,
         * but render that index as true white while the quick WIN is open. */
        quick_cgb_write_paper_color(QUICK_CGB_PAPER_NEAR_WHITE);
        quick_cgb_prepare_workspace();
    } else jp_reset_cache();
    quick_draw_frame();
    quick_put_text(1u, 1u, "受注一覧", 4u);
    quick_put_text(7u, 1u, "A決定", 3u);
    quick_put_text(10u, 1u, "B閉", 2u);
    for (i = 0u; i < FACTORY_ORDER_COUNT; i++) quick_draw_order_row(i, cursor, active);
    quick_draw_details(cursor);
    window_manager_end_tile_write(saved_vbk);

    /* MC_v056: QUICK_CGB_ATTR_VALUE already gives every WIN tile CGB priority.
     * Do not hide or restore field OAM.  Overlapping character pixels are
     * covered by WIN and reappear automatically at their current coordinates
     * as soon as WIN is hidden. */
    window_manager_show_owned(WINDOW_OWNER_QUICK_ORDER, QUICK_WIN_X, QUICK_WIN_Y);
    window_manager_set_overlay_rect(WINDOW_OWNER_QUICK_ORDER, WINDOW_OVERLAY_QUICK_ORDER,
                                    QUICK_WIN_X, QUICK_WIN_Y,
                                    (UINT8)(QUICK_WIN_W * 8u), (UINT8)(QUICK_WIN_H * 8u));
    audio_waitpadup();

    while (1) {
        keys = quick_wait_key();
        if (keys & J_UP) {
            saved_vbk = window_manager_begin_tile_write(WINDOW_OWNER_QUICK_ORDER);
            old_cursor = cursor;
            cursor = (cursor == 0u) ? (FACTORY_ORDER_COUNT - 1u) : (UINT8)(cursor - 1u);
            quick_put_marker(old_cursor, cursor, active);
            quick_put_marker(cursor, cursor, active);
            quick_draw_details(cursor);
            window_manager_end_tile_write(saved_vbk);
        } else if (keys & J_DOWN) {
            saved_vbk = window_manager_begin_tile_write(WINDOW_OWNER_QUICK_ORDER);
            old_cursor = cursor;
            cursor = (UINT8)((cursor + 1u) % FACTORY_ORDER_COUNT);
            quick_put_marker(old_cursor, cursor, active);
            quick_put_marker(cursor, cursor, active);
            quick_draw_details(cursor);
            window_manager_end_tile_write(saved_vbk);
        } else if (keys & J_A) {
            if (cursor != active) {
                saved_vbk = window_manager_begin_tile_write(WINDOW_OWNER_QUICK_ORDER);
                old_active = active;
                factory_event_runtime_select_order(cursor);
                active = cursor;
                quick_put_marker(old_active, cursor, active);
                quick_put_marker(active, cursor, active);
                window_manager_end_tile_write(saved_vbk);
            }
            /* MC_v034: A selects the order and keeps the quick window open. */
            audio_waitpadup();
        } else if (keys & (J_B | J_SELECT | J_START)) {
            audio_waitpadup();
            break;
        }
    }

    window_manager_clear_overlay_rect(WINDOW_OWNER_QUICK_ORDER);
    quick_cgb_clear_attributes();
    window_manager_close_owned(WINDOW_OWNER_QUICK_ORDER);
    quick_cgb_write_paper_color(QUICK_CGB_PAPER_FIELD_DEFAULT);
}
