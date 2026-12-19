#pragma bank 24

#include <gb/gb.h>
#include "bank_ids.h"
#include "field_debug_runtime.h"
#include "jpfont.h"
#include "audio.h"

BANKREF(field_debug_runtime)

UINT8 field_debug_stage = 0u;
#if FIELD_DEBUG_RUNTIME_ENABLED && FIELD_DEBUG_STEP_ENABLED
UINT8 field_debug_step_mode = 1u;
static UINT8 field_debug_runtime_active = 1u;
#else
UINT8 field_debug_step_mode = 0u;
static UINT8 field_debug_runtime_active = 0u;
#endif
extern UINT8 current_area;
extern UINT8 player_tx;
extern UINT8 player_ty;

static UINT8 debug_last_stage = 0xFFu;
static UINT8 debug_last_area = 0xFFu;
static UINT8 debug_last_tx = 0xFFu;
static UINT8 debug_last_ty = 0xFFu;
static UINT8 debug_refresh_count = 0u;

static char debug_line[18];
static char debug_step_line[18];

static char debug_hex(UINT8 v) BANKED {
    v &= 0x0Fu;
    return (char)((v < 10u) ? ('0' + v) : ('A' + (v - 10u)));
}

static void debug_put_win_text(UINT8 col, UINT8 row, const char *text) BANKED {
    UINT8 consumed;
    const char *p;
    p = text;
    while (*p && col < 20u) {
        jp_put_glyph_utf8(col, row, p, &consumed);
        p += (consumed == 0u) ? 1u : consumed;
        col++;
    }
}

static void field_debug_runtime_wait_a(void) BANKED {
    UINT8 keys;

    if (!field_debug_step_mode) return;

    /* Wait for A release first, then a new A press.
     * Use wait_vbl_done() instead of audio_wait_vbl() so stepping itself does
     * not advance BGM code while we are isolating audio/flash freezes.
     */
    while (joypad() & J_A) {
        wait_vbl_done();
    }
    while (1) {
        keys = joypad();
        if (keys & J_A) break;
        wait_vbl_done();
    }
    while (joypad() & J_A) {
        wait_vbl_done();
    }
}

static void field_debug_runtime_redraw(UINT8 stage, UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    /* rpg474:
     * Persistent field-to-battle debug HUD.
     * Window stays visible at the bottom so the last stage remains readable
     * immediately before a battle freeze.
     */
    jp_window_prepare();
    jp_window_clear_text();

    debug_line[0] = 'D';
    debug_line[1] = ':';
    debug_line[2] = debug_hex((UINT8)(stage >> 4));
    debug_line[3] = debug_hex(stage);
    debug_line[4] = ' ';
    debug_line[5] = 'A';
    debug_line[6] = ':';
    debug_line[7] = debug_hex((UINT8)(area >> 4));
    debug_line[8] = debug_hex(area);
    debug_line[9] = ' ';
    debug_line[10] = 'X';
    debug_line[11] = ':';
    debug_line[12] = debug_hex(tx);
    debug_line[13] = ' ';
    debug_line[14] = 'Y';
    debug_line[15] = ':';
    debug_line[16] = debug_hex(ty);
    debug_line[17] = '\0';

    debug_put_win_text(1u, 1u, debug_line);

    debug_step_line[0] = 'A';
    debug_step_line[1] = ':';
    debug_step_line[2] = 'N';
    debug_step_line[3] = 'E';
    debug_step_line[4] = 'X';
    debug_step_line[5] = 'T';
    debug_step_line[6] = ' ';
    debug_step_line[7] = 'S';
    debug_step_line[8] = 'T';
    debug_step_line[9] = 'E';
    debug_step_line[10] = 'P';
    debug_step_line[11] = 0u;
    debug_put_win_text(1u, 2u, debug_step_line);

    DISPLAY_ON;
    move_win(JP_WIN_X, JP_WIN_Y);
    SHOW_WIN;

    debug_last_stage = stage;
    debug_last_area = area;
    debug_last_tx = tx;
    debug_last_ty = ty;
    debug_refresh_count = 0u;
}

void field_debug_runtime_force(UINT8 stage, UINT8 area, UINT8 tx, UINT8 ty) BANKED {
#if FIELD_DEBUG_RUNTIME_ENABLED
    if (!field_debug_runtime_active) return;
    field_debug_runtime_redraw(stage, area, tx, ty);
#else
    (void)stage; (void)area; (void)tx; (void)ty;
#endif
}

void field_debug_runtime_step_values(UINT8 stage, UINT8 area, UINT8 tx, UINT8 ty) BANKED {
#if FIELD_DEBUG_RUNTIME_ENABLED
    if (!field_debug_runtime_active) return;
    field_debug_runtime_show(stage, area, tx, ty);
    field_debug_runtime_wait_a();
#else
    (void)stage;
    (void)area;
    (void)tx;
    (void)ty;
    field_debug_step_mode = 0u;
#endif
}

void field_debug_runtime_show(UINT8 stage, UINT8 area, UINT8 tx, UINT8 ty) BANKED {
#if FIELD_DEBUG_RUNTIME_ENABLED
    if (!field_debug_runtime_active) return;
#endif
    debug_refresh_count++;
    if (stage != debug_last_stage || area != debug_last_area || tx != debug_last_tx || ty != debug_last_ty || debug_refresh_count >= 24u) {
        field_debug_runtime_redraw(stage, area, tx, ty);
    } else {
        move_win(JP_WIN_X, JP_WIN_Y);
        SHOW_WIN;
    }
}

void field_debug_runtime_show_global(void) BANKED {
#if FIELD_DEBUG_RUNTIME_ENABLED
    if (!field_debug_runtime_active) return;
    field_debug_runtime_show(field_debug_stage, current_area, player_tx, player_ty);
    field_debug_runtime_wait_a();
#else
    /* rpg496: normal build bypasses debug HUD and A-step wait. */
    (void)field_debug_stage;
    field_debug_step_mode = 0u;
#endif
}

void field_debug_runtime_step_enable(void) BANKED {
#if FIELD_DEBUG_RUNTIME_ENABLED && FIELD_DEBUG_STEP_ENABLED
    field_debug_runtime_active = 1u;
    field_debug_step_mode = 1u;
#else
    field_debug_step_mode = 0u;
#endif
}

void field_debug_runtime_step_disable(void) BANKED {
    field_debug_step_mode = 0u;
}

void field_debug_runtime_stop_and_hide(void) BANKED {
    field_debug_step_mode = 0u;
    field_debug_runtime_active = 0u;
    HIDE_WIN;
}

void field_debug_runtime_hide(void) BANKED {
    HIDE_WIN;
}
