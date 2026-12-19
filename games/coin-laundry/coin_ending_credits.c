#pragma bank 58

#include <gb/gb.h>
#include <gb/hardware.h>
#include <gb/cgb.h>
#include <stddef.h>
#include "coin_ending_credits.h"
#include "window_manager.h"
#include "dialogue.h"
#include "jpfont.h"
#include "misakiUTF16.h"
#include "audio.h"

/*
 * A full-screen, upward moving ending roll on the WIN layer.
 * It does not touch map tiles or saved game state.
 * Bank-0 tiles 180..215 are unique glyph slots, 220 is the dark fill.
 * Shared frame tiles 224..232 and reserved 253..255 are never written.
 */
#define ROLL_BLACK_TILE 220u
#define ROLL_GLYPH_BASE 180u
#define ROLL_COLS 20u
#define ROLL_ROWS 18u
#define ROLL_LINE_MAX 18u
#define ROLL_CARDS 8u
#define ROLL_OWNER WINDOW_OWNER_DIALOGUE

static UINT8 roll_tiles[2u][ROLL_LINE_MAX];
static UINT8 roll_lengths[2u];
static UINT8 roll_black_row[ROLL_COLS];
static const UINT8 roll_dark_pixels[16u] = {
    0xffu,0xffu,0xffu,0xffu,0xffu,0xffu,0xffu,0xffu,
    0xffu,0xffu,0xffu,0xffu,0xffu,0xffu,0xffu,0xffu
};
/* The game uses an inverted CGB palette 0, unlike the default DMG palette. */
static const UINT8 roll_cgb_dark_pixels[16u] = {
    0u,0u,0u,0u,0u,0u,0u,0u,
    0u,0u,0u,0u,0u,0u,0u,0u
};

/* The order matches STORY_END_REALITY ... STORY_END_TRUTH (IDs 1..6). */
static const char * const route_credits[6u][3u][2u] = {
    {
        {"げんじつのまち", "いつものあさへ"},
        {"たおるをたたむ", "それもわたしのしごと"},
        {"またあした", "このみせであおう"}
    },
    {
        {"みらいのとびら", "あすをえらぶひと"},
        {"じかんをこえて", "せんたくきはまわる"},
        {"そのさきのまち", "あすもあけておこう"}
    },
    {
        {"かえれないこえ", "よるのらんどりー"},
        {"なまえをよんだ", "ひとりじゃないよ"},
        {"くらいどらむも", "あさをまっていた"}
    },
    {
        {"あわのむこうへ", "ちいさなおうこく"},
        {"もりといずみを", "みずでむすんで"},
        {"まほうのしごと", "きょうもつづく"}
    },
    {
        {"せかいのさかい", "いくつものあさ"},
        {"ゆめもみらいも", "こわさもだきしめ"},
        {"どのせかいでも", "わたしはここに"}
    },
    {
        {"ほんとうのこと", "ふしぎのむこう"},
        {"しごとのきろく", "うそをあばいた"},
        {"まもったものは", "ふつうのあした"}
    }
};

static const char * const common_credits[5u][2u] = {
    {"COIN LAUNDRY", "TEN DAYS"},
    {"STORY", "あなたのえらんだみち"},
    {"MADE WITH", "GBDK"},
    {"SPECIAL THANKS", "YOU"},
    {"THE END", "またあした"}
};

static void roll_glyph_pattern(const byte *src, UINT8 *dest) {
    UINT8 y, x;
    byte rotated[8u];
    byte mask;
    for (x = 0u; x < 8u; x++) rotated[x] = 0u;
    for (y = 0u; y < 8u; y++) {
        mask = src[y];
        for (x = 0u; x < 8u; x++)
            if (mask & (1u << x)) rotated[x] |= (byte)(1u << (7u - y));
    }
    /* Color 0 is light and color 3 is dark on the default DMG palette.
       Swap background/foreground to make white letters on dark background. */
    for (y = 0u; y < 8u; y++) {
        /* Use opposite bit polarity on CGB's inverted palette 0. */
        byte pixel = (_cpu == CGB_TYPE) ? rotated[y] : (byte)~rotated[y];
        dest[(UINT8)(y * 2u)] = pixel;
        dest[(UINT8)(y * 2u + 1u)] = pixel;
    }
}

static void roll_prepare_line(UINT8 line, const char *text) {
    UINT8 index = 0u;
    byte font8[8u];
    UINT8 tile_pixels[16u];
    const char *next;
    UINT8 tile;
    while (*text && index < ROLL_LINE_MAX) {
        next = getFontData(font8, text, 1);
        if (next == NULL || next <= text) break;
        tile = (UINT8)(ROLL_GLYPH_BASE + (line * ROLL_LINE_MAX) + index);
        roll_glyph_pattern(font8, tile_pixels);
        set_bkg_data(tile, 1u, tile_pixels);
        roll_tiles[line][index] = tile;
        text = next;
        index++;
    }
    roll_lengths[line] = index;
}

static void roll_clear_line(INT8 y) {
    if (y < 0 || y >= ROLL_ROWS) return;
    set_win_tiles(0u, (UINT8)y, ROLL_COLS, 1u, roll_black_row);
}

static void roll_show_line(INT8 y, UINT8 line) {
    UINT8 count;
    if (y < 0 || y >= ROLL_ROWS) return;
    count = roll_lengths[line];
    if (count == 0u) return;
    set_win_tiles((UINT8)((ROLL_COLS - count) / 2u), (UINT8)y,
                  count, 1u, roll_tiles[line]);
}

static UINT8 roll_scroll_card(UINT8 ending, UINT8 card) {
    const char *upper;
    const char *lower;
    INT8 position, previous;
    UINT8 i, frames;
    if (card < 3u) {
        upper = route_credits[(UINT8)(ending - 1u)][card][0u];
        lower = route_credits[(UINT8)(ending - 1u)][card][1u];
    } else {
        upper = common_credits[(UINT8)(card - 3u)][0u];
        lower = common_credits[(UINT8)(card - 3u)][1u];
    }
    roll_prepare_line(0u, upper);
    roll_prepare_line(1u, lower);
    previous = 19;
    for (position = 18; position >= -3; position--) {
        roll_clear_line(previous);
        roll_clear_line((INT8)(previous + 2));
        roll_show_line(position, 0u);
        roll_show_line((INT8)(position + 2), 1u);
        previous = position;
        frames = (joypad() & J_A) ? 1u : 5u;
        for (i = 0u; i < frames; i++) {
            audio_wait_vbl();
            if (joypad() & (J_B | J_START)) return 0u;
        }
    }
    /* Brief black separator between scroll segments. */
    for (i = 0u; i < 16u; i++) {
        audio_wait_vbl();
        if (joypad() & (J_B | J_START)) return 0u;
    }
    return 1u;
}

void coin_ending_credits_play(UINT8 ending) BANKED {
    UINT8 i, row, saved_vbk;
    if (ending < 1u || ending > 6u) return;
    /* Clear any previous dialogue first; the owner must be ours alone. */
    dialogue_location_cancel();
    if (!window_manager_acquire(ROLL_OWNER)) return;
    HIDE_WIN;
    HIDE_SPRITES;
    saved_vbk = window_manager_begin_tile_write(ROLL_OWNER);
    if (saved_vbk == WINDOW_VBK_GUARD_DENIED) {
        window_manager_close_owned(ROLL_OWNER);
        SHOW_SPRITES;
        return;
    }
    VBK_REG = 0u;
    for (i = 0u; i < ROLL_COLS; i++) roll_black_row[i] = ROLL_BLACK_TILE;
    set_bkg_data(ROLL_BLACK_TILE, 1u,
                 (_cpu == CGB_TYPE) ? roll_cgb_dark_pixels : roll_dark_pixels);
    if (_cpu == CGB_TYPE) {
        UINT8 attrs[ROLL_COLS];
        for (i = 0u; i < ROLL_COLS; i++) attrs[i] = 0u;
        VBK_REG = 1u;
        for (row = 0u; row < ROLL_ROWS; row++)
            set_win_tiles(0u, row, ROLL_COLS, 1u, attrs);
        VBK_REG = 0u;
    }
    for (row = 0u; row < ROLL_ROWS; row++)
        set_win_tiles(0u, row, ROLL_COLS, 1u, roll_black_row);
    window_manager_end_tile_write(saved_vbk);
    window_manager_show_owned(ROLL_OWNER, 7u, 0u);
    audio_waitpadup();
    for (i = 0u; i < ROLL_CARDS; i++) {
        if (!roll_scroll_card(ending, i)) break;
    }
    window_manager_close_owned(ROLL_OWNER);
    SHOW_SPRITES;
    jp_reset_cache();
    audio_waitpadup();
}
