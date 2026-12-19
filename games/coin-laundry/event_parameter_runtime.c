#pragma bank 56

#include <gb/gb.h>
#include <gb/hardware.h>
#include "event_parameter_runtime.h"
#include "jpfont.h"
#include "audio.h"

#ifndef VBK_TILES
#define VBK_TILES 0u
#endif
#ifndef VBK_ATTRIBUTES
#define VBK_ATTRIBUTES 1u
#endif

#define CGB_RGB5(r, g, b) ((UINT16)((r) | ((UINT16)(g) << 5) | ((UINT16)(b) << 10)))

#define PARAM_MENU_VISIBLE_COUNT 14u
#define PARAM_BLOCK_FILLED_TILE 253u
#define PARAM_BLOCK_EMPTY_TILE 254u
#define PARAM_LABEL_X 1u
#define PARAM_BLOCK_X 9u
#define PARAM_FIRST_ROW 3u
#define PARAM_PALETTE_EMPTY 1u
#define PARAM_PALETTE_POSITIVE 2u
#define PARAM_PALETTE_NEGATIVE 3u

static EventParameterSaveState event_parameter_state;
static UINT8 param_attr_row[20u];

static const char * const param_short_labels[EVENT_PARAMETER_COUNT] = {
    "JUSTICE",
    "REALITY",
    "DOUBT",
    "ACTION",
    "EMPATHY",
    "ATTACH",
    "TRUST",
    "CURIOUS",
    "ORDER",
    "MEMORY",
    "CONNECT",
    "DUTY",
    "ACCEPT",
    "OTHERS",
    "NORMAL",
    "TAINT",
    "INTRUDE",
    "DEJAVU",
    "MACHINE",
    "DANGER",
    "TENSION",
    "SECRET"
};

static const unsigned char param_block_tiles[32u] = { 0xFFu, 0x01u, 0x81u, 0x1Fu, 0x81u, 0x7Fu, 0x81u, 0x7Fu, 0x81u, 0x7Fu, 0x81u, 0x7Fu, 0x81u, 0x7Fu, 0xFFu, 0x7Fu, 0x00u, 0xFFu, 0x7Eu, 0xFFu, 0x7Eu, 0xFFu, 0x7Eu, 0xFFu, 0x7Eu, 0xFFu, 0x7Eu, 0xFFu, 0x7Eu, 0xFFu, 0x00u, 0xFFu };

static void param_zero_bytes(UINT8 *p, UINT8 count) {
    UINT8 i;
    for (i = 0u; i < count; i++) p[i] = 0u;
}

void event_parameter_reset(void) BANKED {
    UINT8 i;
    for (i = 0u; i < EVENT_PARAMETER_COUNT; i++) event_parameter_state.values[i] = 0;
    param_zero_bytes(event_parameter_state.read_flags, EVENT_PARAMETER_READ_FLAG_BYTES);
    param_zero_bytes(event_parameter_state.seen_flags, EVENT_PARAMETER_SEEN_FLAG_BYTES);
    param_zero_bytes(event_parameter_state.choice_flags, EVENT_PARAMETER_CHOICE_FLAG_BYTES);
    param_zero_bytes(event_parameter_state.clear_flags, EVENT_PARAMETER_CLEAR_FLAG_BYTES);
    param_zero_bytes(event_parameter_state.ending_flags, EVENT_PARAMETER_ENDING_FLAG_BYTES);
    event_parameter_state.loop_count = 0u;
}

INT8 event_parameter_get(UINT8 param_id) BANKED {
    if (param_id >= EVENT_PARAMETER_COUNT) return 0;
    return event_parameter_state.values[param_id];
}

void event_parameter_change(UINT8 param_id, INT8 delta) BANKED {
    INT16 next;
    if (param_id >= EVENT_PARAMETER_COUNT) return;
    next = (INT16)event_parameter_state.values[param_id] + (INT16)delta;
    if (next > EVENT_PARAMETER_MAX) next = EVENT_PARAMETER_MAX;
    if (next < EVENT_PARAMETER_MIN) next = EVENT_PARAMETER_MIN;
    event_parameter_state.values[param_id] = (INT8)next;
}

UINT8 event_parameter_apply_read(UINT8 read_id, UINT8 param_a, INT8 delta_a, UINT8 param_b, INT8 delta_b) BANKED {
    UINT8 byte_id;
    UINT8 mask;
    if (read_id >= (EVENT_PARAMETER_READ_FLAG_BYTES * 8u)) return 0u;
    byte_id = (UINT8)(read_id >> 3u);
    mask = (UINT8)(1u << (read_id & 7u));
    if (event_parameter_state.read_flags[byte_id] & mask) return 0u;
    event_parameter_state.read_flags[byte_id] |= mask;
    if (param_a != EVENT_PARAMETER_NONE) event_parameter_change(param_a, delta_a);
    if (param_b != EVENT_PARAMETER_NONE) event_parameter_change(param_b, delta_b);
    return 1u;
}

UINT8 event_parameter_at_least(UINT8 param_id, INT8 threshold) BANKED {
    if (param_id >= EVENT_PARAMETER_COUNT) return 0u;
    return (UINT8)(event_parameter_state.values[param_id] >= threshold);
}

UINT8 event_parameter_at_most(UINT8 param_id, INT8 threshold) BANKED {
    if (param_id >= EVENT_PARAMETER_COUNT) return 0u;
    return (UINT8)(event_parameter_state.values[param_id] <= threshold);
}

void event_parameter_copy_to(EventParameterSaveState *out) BANKED {
    UINT8 i;
    if (out == 0) return;
    for (i = 0u; i < EVENT_PARAMETER_COUNT; i++) out->values[i] = event_parameter_state.values[i];
    for (i = 0u; i < EVENT_PARAMETER_READ_FLAG_BYTES; i++) out->read_flags[i] = event_parameter_state.read_flags[i];
    for (i = 0u; i < EVENT_PARAMETER_SEEN_FLAG_BYTES; i++) out->seen_flags[i] = event_parameter_state.seen_flags[i];
    for (i = 0u; i < EVENT_PARAMETER_CHOICE_FLAG_BYTES; i++) out->choice_flags[i] = event_parameter_state.choice_flags[i];
    for (i = 0u; i < EVENT_PARAMETER_CLEAR_FLAG_BYTES; i++) out->clear_flags[i] = event_parameter_state.clear_flags[i];
    for (i = 0u; i < EVENT_PARAMETER_ENDING_FLAG_BYTES; i++) out->ending_flags[i] = event_parameter_state.ending_flags[i];
    out->loop_count = event_parameter_state.loop_count;
}

void event_parameter_copy_from(const EventParameterSaveState *in) BANKED {
    UINT8 i;
    if (in == 0) return;
    for (i = 0u; i < EVENT_PARAMETER_COUNT; i++) event_parameter_state.values[i] = in->values[i];
    for (i = 0u; i < EVENT_PARAMETER_READ_FLAG_BYTES; i++) event_parameter_state.read_flags[i] = in->read_flags[i];
    for (i = 0u; i < EVENT_PARAMETER_SEEN_FLAG_BYTES; i++) event_parameter_state.seen_flags[i] = in->seen_flags[i];
    for (i = 0u; i < EVENT_PARAMETER_CHOICE_FLAG_BYTES; i++) event_parameter_state.choice_flags[i] = in->choice_flags[i];
    for (i = 0u; i < EVENT_PARAMETER_CLEAR_FLAG_BYTES; i++) event_parameter_state.clear_flags[i] = in->clear_flags[i];
    for (i = 0u; i < EVENT_PARAMETER_ENDING_FLAG_BYTES; i++) event_parameter_state.ending_flags[i] = in->ending_flags[i];
    event_parameter_state.loop_count = in->loop_count;
}

static void param_write_bg_palette(UINT8 pal, UINT16 c0, UINT16 c1, UINT16 c2, UINT16 c3) {
    if (_cpu != CGB_TYPE) return;
    BCPS_REG = (UINT8)(0x80u | (UINT8)(pal << 3u));
    BCPD_REG = (UINT8)(c0 & 0xFFu); BCPD_REG = (UINT8)(c0 >> 8u);
    BCPD_REG = (UINT8)(c1 & 0xFFu); BCPD_REG = (UINT8)(c1 >> 8u);
    BCPD_REG = (UINT8)(c2 & 0xFFu); BCPD_REG = (UINT8)(c2 >> 8u);
    BCPD_REG = (UINT8)(c3 & 0xFFu); BCPD_REG = (UINT8)(c3 >> 8u);
}

static void param_load_block_palettes(void) {
    /* Palette 1: neutral/empty blocks, 2: blue-positive, 3: red-negative. */
    param_write_bg_palette(PARAM_PALETTE_EMPTY,    CGB_RGB5(31,31,31), CGB_RGB5(24,24,24), CGB_RGB5(14,14,14), CGB_RGB5(4,4,4));
    param_write_bg_palette(PARAM_PALETTE_POSITIVE, CGB_RGB5(31,31,31), CGB_RGB5(25,28,31), CGB_RGB5(12,20,29), CGB_RGB5(3,8,18));
    param_write_bg_palette(PARAM_PALETTE_NEGATIVE, CGB_RGB5(31,31,31), CGB_RGB5(31,24,24), CGB_RGB5(29,12,12), CGB_RGB5(18,3,3));
}

static void param_attr_rect0(void) {
    UINT8 x;
    UINT8 y;
    for (x = 0u; x < 20u; x++) param_attr_row[x] = 0u;
    VBK_REG = VBK_ATTRIBUTES;
    for (y = 0u; y < 18u; y++) set_bkg_tiles(0u, y, 20u, 1u, param_attr_row);
    VBK_REG = VBK_TILES;
}

static UINT8 param_block_count(INT8 value) {
    UINT8 a;
    if (value == 0) return 0u;
    a = (value < 0) ? (UINT8)(-(INT16)value) : (UINT8)value;
    return (UINT8)((a + 9u) / 10u);
}

static void param_clear_row(UINT8 row) {
    UINT8 x;
    unsigned char blank = JP_FRAME_BASE + 0u;
    VBK_REG = VBK_TILES;
    for (x = 1u; x < 19u; x++) set_bkg_tiles(x, row, 1u, 1u, &blank);
}

static void param_draw_block_attrs(UINT8 row, UINT8 count, UINT8 filled_palette) {
    UINT8 i;
    UINT8 attr;
    VBK_REG = VBK_ATTRIBUTES;
    for (i = 0u; i < 10u; i++) {
        attr = (i < count) ? filled_palette : PARAM_PALETTE_EMPTY;
        set_bkg_tiles((UINT8)(PARAM_BLOCK_X + i), row, 1u, 1u, &attr);
    }
    VBK_REG = VBK_TILES;
}

static void param_draw_row(UINT8 row, UINT8 param_id) {
    UINT8 i;
    UINT8 count;
    UINT8 tile;
    UINT8 filled_palette;
    INT8 value;

    param_clear_row(row);
    if (param_id >= PARAM_MENU_VISIBLE_COUNT) return;

    value = event_parameter_state.values[param_id];
    count = param_block_count(value);
    filled_palette = (value < 0) ? PARAM_PALETTE_NEGATIVE : PARAM_PALETTE_POSITIVE;
    jp_put_bkg_text(PARAM_LABEL_X, row, param_short_labels[param_id]);

    VBK_REG = VBK_TILES;
    for (i = 0u; i < 10u; i++) {
        tile = (i < count) ? PARAM_BLOCK_FILLED_TILE : PARAM_BLOCK_EMPTY_TILE;
        set_bkg_tiles((UINT8)(PARAM_BLOCK_X + i), row, 1u, 1u, &tile);
    }
    param_draw_block_attrs(row, count, filled_palette);
}


static void param_draw_visible_rows(void) {
    UINT8 i;
    UINT8 row;
    for (i = 0u; i < PARAM_MENU_VISIBLE_COUNT; i++) {
        row = (UINT8)(PARAM_FIRST_ROW + i);
        param_draw_row(row, i);
    }
}

static void param_draw_menu_shell(void) {
    jp_reset_cache();
    jp_bkg_clear_area(0u, 0u, 20u, 18u);
    jp_draw_bkg_frame(0u, 0u, 20u, 18u);
    param_attr_rect0();
    VBK_REG = VBK_TILES;
    set_bkg_data(PARAM_BLOCK_FILLED_TILE, 2u, param_block_tiles);
    param_load_block_palettes();

    jp_put_bkg_text(1u, 1u, "PARAM");
}

static UINT8 param_wait_keys(void) {
    UINT8 keys;
    audio_waitpadup();
    keys = audio_waitpad(J_B | J_START);
    audio_waitpadup();
    return keys;
}

void event_parameter_menu_loop(void) BANKED {
    UINT8 keys;

    param_draw_menu_shell();
    param_draw_visible_rows();

    while (1) {
        keys = param_wait_keys();
        if (keys & (J_B | J_START)) return;
    }
}

