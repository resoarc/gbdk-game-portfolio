#pragma bank 62

#include <gb/gb.h>
#include <gb/hardware.h>
#include "puzzle_app_runtime.h"
#include "puzzle_audio_runtime.h"
#include "jpfont.h"
#include "puzzle_face_tiles.h"

#define PUZZLE_W 10u
#define PUZZLE_H 12u
#define BOARD_X  1u
#define BOARD_Y  3u
#define PUZZLE_MAX_PIECES 120u
#define PUZZLE_MAX_ANIM_SPRITES 40u
#define PIECE_CRACK_FLAG 0x80u
#define PIECE_ID_MASK    0x7Fu
#define PIECE_MASK_BYTES 15u

/* V007-style connected-piece graphics.  The 2-bit patterns intentionally
 * use different shades for 1/2/3-cell chunks, so the piece length is easy
 * to read at a glance on CGB while remaining distinct on DMG. */
#define TILE_BLOCK_SINGLE 128u
#define TILE_BLOCK_LEFT   129u
#define TILE_BLOCK_MID    130u
#define TILE_BLOCK_RIGHT  131u
#define TILE_HELD_SINGLE  132u
#define TILE_HELD_LEFT    133u
#define TILE_HELD_MID     134u
#define TILE_HELD_RIGHT   135u
#define TILE_GHOST        136u
#define TILE_CURSOR_EMPTY 137u
#define TILE_DANGER_EMPTY 138u
#define TILE_CRACK_LEFT   139u
#define TILE_CRACK_MID    140u
#define TILE_CRACK_RIGHT  141u
#define TILE_HELD_CRACK_LEFT  142u
#define TILE_HELD_CRACK_MID   143u
#define TILE_HELD_CRACK_RIGHT 144u
#define TILE_COUNT         17u

/* V019 top-right face portrait.
 * Tile slots 145..174 stay below JP_TILE_BASE=180. Only one 48x40 face is
 * resident at a time, so the three expressions do not consume 90 VRAM tiles.
 * The source art is cropped only; no pixel scaling is performed. */
#define FACE_TILE_BASE      145u
#define FACE_TILE_COUNT     30u
#define FACE_X              13u
#define FACE_Y              3u
#define FACE_W              6u
#define FACE_H              5u
#define FACE_STATE_NORMAL   0u
#define FACE_STATE_CHAIN    1u
#define FACE_STATE_DANGER   2u
#define FACE_STATE_INVALID  0xFFu
#define FACE_DANGER_HEIGHT  8u
#define FACE_CRITICAL_HEIGHT 10u
#define FACE_CHAIN_HOLD_FRAMES 75u

#if (FACE_TILE_BASE + FACE_TILE_COUNT) > JP_TILE_BASE
#error "Puzzle face tiles overlap the Japanese dynamic font cache"
#endif

#define OBJ_BLOCK_SINGLE   0u
#define OBJ_BLOCK_LEFT     1u
#define OBJ_BLOCK_MID      2u
#define OBJ_BLOCK_RIGHT    3u
#define OBJ_CRACK_LEFT     4u
#define OBJ_CRACK_MID      5u
#define OBJ_CRACK_RIGHT    6u

#define START_ROWS 4u
#define INITIAL_RISE_FRAMES 240u
#define MIN_RISE_FRAMES     105u

/* V015 horizontal key repeat. A tap still moves exactly once. Holding LEFT
 * or RIGHT for a short DAS delay then repeats quickly across the 10-cell row. */
#define HREPEAT_DELAY_FRAMES    7u
#define HREPEAT_INTERVAL_FRAMES 2u

#define GRAVITY_UNKNOWN       0u
#define GRAVITY_MOVING        1u
#define GRAVITY_BLOCKED       2u
#define GRAVITY_MOVING_NOSPR  3u

#ifndef VBK_TILES
#define VBK_TILES 0u
#endif
#ifndef VBK_ATTRIBUTES
#define VBK_ATTRIBUTES 1u
#endif

/* Board cells store a piece id, not just a boolean. This keeps a 1-3 cell
 * horizontal chunk rigid even when it touches a neighboring chunk. */
static UINT8 board[PUZZLE_H][PUZZLE_W];
static UINT8 gravity_state[PUZZLE_MAX_PIECES + 1u];
static UINT8 cursor_x;
static UINT8 cursor_y;
static UINT8 carrying;
static UINT8 carry_x;
static UINT8 carry_y;
static UINT8 carry_source_x;
static UINT8 carry_source_y;
static UINT8 carry_width;
static UINT8 carry_piece_id;
/* V014: set once background gravity changes the board while a chunk is held. */
static UINT8 carry_world_changed;
/* V012: original row snapshot lets B truly cancel even after chain-pushing. */
static UINT8 carry_row_backup[PUZZLE_W];
static UINT8 next_piece_id;
static UINT8 gravity_animating;
static UINT8 game_over;
static UINT8 paused;
static UINT8 lines;
static UINT16 score;
static UINT16 rise_timer;
static UINT16 rng_state;
/* V019 portrait state. Two bytes only: current VRAM face and CHAIN hold time. */
static UINT8 face_state;
static UINT8 face_hold_frames;

/* Five small monochrome BG tiles. They live below JP_TILE_BASE (180), so they
 * do not collide with the dynamic Japanese glyph cache or frame tiles. */
static const unsigned char puzzle_tiles[TILE_COUNT * 16u] = {
    /* single */
    0xFF,0xFF, 0x81,0xFF, 0xBD,0xC3, 0xBD,0xC3,
    0xBD,0xC3, 0xBD,0xC3, 0x81,0xFF, 0xFF,0xFF,
    /* left: open right edge */
    0xFF,0xFF, 0x80,0xFF, 0xBC,0xC0, 0xBC,0xC0,
    0xBC,0xC0, 0xBC,0xC0, 0x80,0xFF, 0xFF,0xFF,
    /* middle: open both edges */
    0xFF,0xFF, 0x00,0xFF, 0x3C,0x00, 0x3C,0x00,
    0x3C,0x00, 0x3C,0x00, 0x00,0xFF, 0xFF,0xFF,
    /* right: open left edge */
    0xFF,0xFF, 0x01,0xFF, 0x3D,0x03, 0x3D,0x03,
    0x3D,0x03, 0x3D,0x03, 0x01,0xFF, 0xFF,0xFF,
    /* held single */
    0xFF,0xFF, 0xC3,0xFF, 0x99,0xFF, 0xBD,0xFF,
    0xBD,0xFF, 0x99,0xFF, 0xC3,0xFF, 0xFF,0xFF,
    /* held left */
    0xFF,0xFF, 0xC0,0xFF, 0x98,0xFC, 0xBC,0xFC,
    0xBC,0xFC, 0x98,0xFC, 0xC0,0xFF, 0xFF,0xFF,
    /* held middle */
    0xFF,0xFF, 0x00,0xFF, 0x18,0xFF, 0x3C,0xFF,
    0x3C,0xFF, 0x18,0xFF, 0x00,0xFF, 0xFF,0xFF,
    /* held right */
    0xFF,0xFF, 0x03,0xFF, 0x19,0x3F, 0x3D,0x3F,
    0x3D,0x3F, 0x19,0x3F, 0x03,0xFF, 0xFF,0xFF,
    /* ghost */
    0xAA,0xAA, 0x81,0x81, 0x00,0x00, 0x81,0x81,
    0x00,0x00, 0x81,0x81, 0x00,0x00, 0x55,0x55,
    /* cursor on empty cell */
    0xFF,0x00, 0x81,0x00, 0x81,0x00, 0x81,0x00,
    0x81,0x00, 0x81,0x00, 0x81,0x00, 0xFF,0x00,
    /* empty danger-row marker */
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0xAA,0x00, 0x55,0x00,
    /* cracked left: first landing leaves a visible diagonal fracture */
    0xFF,0xFF, 0x80,0xFF, 0xBC,0xC0, 0xB4,0xC8,
    0xAC,0xD0, 0xBC,0xC0, 0x80,0xFF, 0xFF,0xFF,
    /* cracked middle */
    0xFF,0xFF, 0x00,0xFF, 0x3C,0x00, 0x34,0x08,
    0x2C,0x10, 0x3C,0x00, 0x00,0xFF, 0xFF,0xFF,
    /* cracked right */
    0xFF,0xFF, 0x01,0xFF, 0x3D,0x03, 0x35,0x0B,
    0x2D,0x13, 0x3D,0x03, 0x01,0xFF, 0xFF,0xFF,
    /* held cracked left */
    0xFF,0xFF, 0xC0,0xFF, 0x98,0xFC, 0xA8,0xEC,
    0xB0,0xDC, 0x98,0xFC, 0xC0,0xFF, 0xFF,0xFF,
    /* held cracked middle */
    0xFF,0xFF, 0x00,0xFF, 0x18,0xFF, 0x28,0xEF,
    0x30,0xDF, 0x18,0xFF, 0x00,0xFF, 0xFF,0xFF,
    /* held cracked right */
    0xFF,0xFF, 0x03,0xFF, 0x19,0x3F, 0x29,0x2F,
    0x31,0x1F, 0x19,0x3F, 0x03,0xFF, 0xFF,0xFF
};

static void puzzle_wait_vbl(void) {
    wait_vbl_done();
    puzzle_audio_update();
}

static void puzzle_wait_release(void) {
    while (joypad()) puzzle_wait_vbl();
}

static UINT8 puzzle_rand8(void) {
    rng_state = (UINT16)(rng_state * 109u + 89u);
    return (UINT8)(rng_state >> 8u);
}

static void puzzle_clear_attributes(void) {
    UINT8 saved_vbk;
    UINT8 y;
    UINT8 x;
    UINT8 attrs[20u];

    if (_cpu != CGB_TYPE) return;
    for (x = 0u; x < 20u; x++) attrs[x] = 0u;
    saved_vbk = VBK_REG;
    VBK_REG = VBK_ATTRIBUTES;
    for (y = 0u; y < 18u; y++) set_bkg_tiles(0u, y, 20u, 1u, attrs);
    VBK_REG = saved_vbk;
}

static void puzzle_load_tiles(void) {
    UINT8 saved_vbk;
    saved_vbk = VBK_REG;
    VBK_REG = VBK_TILES;
    set_bkg_data(TILE_BLOCK_SINGLE, TILE_COUNT, puzzle_tiles);
    /* Gravity animation uses the same four normal connected-piece tiles in
     * OBJ VRAM, so falling chunks keep the same readable appearance. */
    set_sprite_data(OBJ_BLOCK_SINGLE, 4u, puzzle_tiles);
    set_sprite_data(OBJ_CRACK_LEFT, 3u, &puzzle_tiles[(TILE_CRACK_LEFT - TILE_BLOCK_SINGLE) * 16u]);
    VBK_REG = saved_vbk;
}


/* Return occupied height measured from the bottom. Start position is normally
 * around four rows; 8+ rows is danger and 10+ rows is critical. */
static UINT8 puzzle_stack_height(void) {
    UINT8 y;
    UINT8 x;
    for (y = 0u; y < PUZZLE_H; y++) {
        for (x = 0u; x < PUZZLE_W; x++) {
            if (board[y][x] != 0u) return (UINT8)(PUZZLE_H - y);
        }
    }
    return 0u;
}

static void puzzle_face_load(UINT8 state) {
    UINT8 saved_vbk;

    if (state == face_state) return;
    saved_vbk = VBK_REG;
    VBK_REG = VBK_TILES;
    if (state == FACE_STATE_CHAIN) {
        set_bkg_data(FACE_TILE_BASE, FACE_TILE_COUNT, puzzle_face_chain_tiles);
    } else if (state == FACE_STATE_DANGER) {
        set_bkg_data(FACE_TILE_BASE, FACE_TILE_COUNT, puzzle_face_danger_tiles);
    } else {
        state = FACE_STATE_NORMAL;
        set_bkg_data(FACE_TILE_BASE, FACE_TILE_COUNT, puzzle_face_normal_tiles);
    }
    VBK_REG = saved_vbk;
    face_state = state;
}

/* Map is always the same 6x5 sequential tile rectangle. Only tile pixels are
 * swapped on an expression change, which keeps the right panel layout stable. */
static void puzzle_face_draw_map(void) {
    UINT8 y;
    UINT8 x;
    UINT8 row[FACE_W];
    UINT8 saved_vbk;

    saved_vbk = VBK_REG;
    VBK_REG = VBK_TILES;
    for (y = 0u; y < FACE_H; y++) {
        for (x = 0u; x < FACE_W; x++) {
            row[x] = (UINT8)(FACE_TILE_BASE + (UINT8)(y * FACE_W) + x);
        }
        set_bkg_tiles(FACE_X, (UINT8)(FACE_Y + y), FACE_W, 1u, row);
    }
    VBK_REG = saved_vbk;
}

static void puzzle_face_refresh_height(void) {
    UINT8 height;

    height = puzzle_stack_height();
    if (height >= FACE_CRITICAL_HEIGHT) {
        face_hold_frames = 0u;
        puzzle_face_load(FACE_STATE_DANGER);
        return;
    }
    if (face_hold_frames != 0u) return;
    if (height >= FACE_DANGER_HEIGHT) puzzle_face_load(FACE_STATE_DANGER);
    else puzzle_face_load(FACE_STATE_NORMAL);
}

static void puzzle_face_show_chain(UINT8 chain) {
    if (chain < 2u) return;
    if (puzzle_stack_height() >= FACE_CRITICAL_HEIGHT) {
        face_hold_frames = 0u;
        puzzle_face_load(FACE_STATE_DANGER);
        return;
    }
    face_hold_frames = FACE_CHAIN_HOLD_FRAMES;
    puzzle_face_load(FACE_STATE_CHAIN);
}

static void puzzle_face_tick(void) {
    if (face_hold_frames != 0u) {
        face_hold_frames--;
        if (face_hold_frames == 0u) puzzle_face_refresh_height();
    }
}

static void puzzle_u16_to_text(UINT16 value, char *out, UINT8 digits) {
    UINT8 i;
    UINT16 div;
    UINT8 d;

    div = 1u;
    for (i = 1u; i < digits; i++) div = (UINT16)(div * 10u);
    for (i = 0u; i < digits; i++) {
        d = (UINT8)(value / div);
        out[i] = (char)('0' + d);
        value = (UINT16)(value - (UINT16)d * div);
        if (div > 1u) div = (UINT16)(div / 10u);
    }
    out[digits] = '\0';
}

static void puzzle_hide_anim_sprites(void) {
    UINT8 i;
    for (i = 0u; i < PUZZLE_MAX_ANIM_SPRITES; i++) move_sprite(i, 0u, 0u);
}

static UINT8 puzzle_cell_screen_x(UINT8 cell_x) {
    return (UINT8)(((UINT8)(BOARD_X + cell_x) << 3u) + 8u);
}

static UINT8 puzzle_cell_screen_y(UINT8 cell_y) {
    return (UINT8)(((UINT8)(BOARD_Y + cell_y) << 3u) + 16u);
}

static UINT8 puzzle_piece_base(UINT8 id) {
    return (UINT8)(id & PIECE_ID_MASK);
}

static UINT8 puzzle_piece_is_cracked(UINT8 id) {
    return (UINT8)((id & PIECE_CRACK_FLAG) != 0u);
}

static void puzzle_piece_mask_clear(UINT8 *mask) {
    UINT8 i;
    for (i = 0u; i < PIECE_MASK_BYTES; i++) mask[i] = 0u;
}

static void puzzle_piece_mask_set(UINT8 *mask, UINT8 base_id) {
    UINT8 index;
    UINT8 bit;
    if (base_id == 0u || base_id > PUZZLE_MAX_PIECES) return;
    base_id--;
    index = (UINT8)(base_id >> 3u);
    bit = (UINT8)(1u << (base_id & 7u));
    mask[index] |= bit;
}

static UINT8 puzzle_piece_mask_get(const UINT8 *mask, UINT8 base_id) {
    UINT8 index;
    UINT8 bit;
    if (base_id == 0u || base_id > PUZZLE_MAX_PIECES) return 0u;
    base_id--;
    index = (UINT8)(base_id >> 3u);
    bit = (UINT8)(1u << (base_id & 7u));
    return (UINT8)((mask[index] & bit) != 0u);
}

static UINT8 puzzle_piece_id_used(UINT8 id) {
    UINT8 x;
    UINT8 y;
    if (id == 0u) return 1u;
    for (y = 0u; y < PUZZLE_H; y++) {
        for (x = 0u; x < PUZZLE_W; x++) if (puzzle_piece_base(board[y][x]) == id) return 1u;
    }
    return 0u;
}

static UINT8 puzzle_alloc_piece_id(void) {
    UINT8 tries;
    UINT8 id;

    for (tries = 0u; tries < PUZZLE_MAX_PIECES; tries++) {
        id = next_piece_id;
        next_piece_id++;
        if (next_piece_id == 0u || next_piece_id > PUZZLE_MAX_PIECES) next_piece_id = 1u;
        if (!puzzle_piece_id_used(id)) return id;
    }
    return 1u;
}

static UINT8 puzzle_find_piece(UINT8 id, UINT8 *out_x, UINT8 *out_y, UINT8 *out_width) {
    UINT8 x;
    UINT8 y;
    UINT8 first;
    UINT8 width;

    if (id == 0u) return 0u;
    for (y = 0u; y < PUZZLE_H; y++) {
        first = PUZZLE_W;
        width = 0u;
        for (x = 0u; x < PUZZLE_W; x++) {
            if (board[y][x] == id) {
                if (first == PUZZLE_W) first = x;
                width++;
            }
        }
        if (width != 0u) {
            *out_x = first;
            *out_y = y;
            *out_width = width;
            return 1u;
        }
    }
    return 0u;
}

static UINT8 puzzle_piece_cell_count(UINT8 id) {
    UINT8 x;
    UINT8 y;
    UINT8 count;
    count = 0u;
    for (y = 0u; y < PUZZLE_H; y++) {
        for (x = 0u; x < PUZZLE_W; x++) if (board[y][x] == id) count++;
    }
    return count;
}

static UINT8 puzzle_piece_cell_count_base(UINT8 base_id) {
    UINT8 x;
    UINT8 y;
    UINT8 count;
    count = 0u;
    for (y = 0u; y < PUZZLE_H; y++) {
        for (x = 0u; x < PUZZLE_W; x++) {
            if (puzzle_piece_base(board[y][x]) == base_id) count++;
        }
    }
    return count;
}

static UINT8 puzzle_piece_full_id_from_base(UINT8 base_id) {
    UINT8 x;
    UINT8 y;
    for (y = 0u; y < PUZZLE_H; y++) {
        for (x = 0u; x < PUZZLE_W; x++) {
            if (puzzle_piece_base(board[y][x]) == base_id) return board[y][x];
        }
    }
    return 0u;
}

/* Long chunks become easier to handle through use rather than through a menu.
 * First real gravity landing sets the crack bit on the piece id. The second
 * landing replaces each cell with a fresh id, turning a 2/3-cell rigid chunk
 * into independent single blocks. The high bit stores wear without adding a
 * new persistent WRAM array. */
static UINT8 puzzle_apply_fall_wear(const UINT8 *fallen_mask) {
    UINT8 base_id;
    UINT8 full_id;
    UINT8 x;
    UINT8 y;
    UINT8 changed;

    changed = 0u;
    for (base_id = 1u; base_id <= PUZZLE_MAX_PIECES; base_id++) {
        if (!puzzle_piece_mask_get(fallen_mask, base_id)) continue;
        full_id = puzzle_piece_full_id_from_base(base_id);
        if (full_id == 0u) continue;
        if (puzzle_piece_cell_count(full_id) <= 1u) continue;

        if (!puzzle_piece_is_cracked(full_id)) {
            for (y = 0u; y < PUZZLE_H; y++) {
                for (x = 0u; x < PUZZLE_W; x++) {
                    if (board[y][x] == full_id) board[y][x] = (UINT8)(full_id | PIECE_CRACK_FLAG);
                }
            }
            /* Preserve the strongest result when several long pieces land in
             * the same gravity pass. A later first-crack must not hide that a
             * different piece already split during this pass. */
            if (changed < 1u) changed = 1u;
        } else {
            /* Second landing: every occupied cell receives its own new id. */
            for (y = 0u; y < PUZZLE_H; y++) {
                for (x = 0u; x < PUZZLE_W; x++) {
                    if (board[y][x] == full_id) board[y][x] = puzzle_alloc_piece_id();
                }
            }
            changed = 2u;
        }
    }
    return changed;
}

static UINT8 puzzle_piece_visual_tile(UINT8 x, UINT8 y, UINT8 held) {
    UINT8 id;
    UINT8 left;
    UINT8 right;
    UINT8 width;
    UINT8 cracked;

    id = board[y][x];
    if (id == 0u) return held ? TILE_HELD_SINGLE : TILE_BLOCK_SINGLE;
    cracked = puzzle_piece_is_cracked(id);
    left = x;
    right = x;
    while (left > 0u && board[y][(UINT8)(left - 1u)] == id) left--;
    while ((UINT8)(right + 1u) < PUZZLE_W && board[y][(UINT8)(right + 1u)] == id) right++;
    width = (UINT8)(right - left + 1u);

    if (width <= 1u) return held ? TILE_HELD_SINGLE : TILE_BLOCK_SINGLE;
    if (cracked) {
        if (x == left) return held ? TILE_HELD_CRACK_LEFT : TILE_CRACK_LEFT;
        if (x == right) return held ? TILE_HELD_CRACK_RIGHT : TILE_CRACK_RIGHT;
        return held ? TILE_HELD_CRACK_MID : TILE_CRACK_MID;
    }
    if (x == left) return held ? TILE_HELD_LEFT : TILE_BLOCK_LEFT;
    if (x == right) return held ? TILE_HELD_RIGHT : TILE_BLOCK_RIGHT;
    return held ? TILE_HELD_MID : TILE_BLOCK_MID;
}

static UINT8 puzzle_chunk_visual_tile(UINT8 index, UINT8 width, UINT8 held, UINT8 cracked) {
    if (width <= 1u) return held ? TILE_HELD_SINGLE : TILE_BLOCK_SINGLE;
    if (cracked) {
        if (index == 0u) return held ? TILE_HELD_CRACK_LEFT : TILE_CRACK_LEFT;
        if ((UINT8)(index + 1u) == width) return held ? TILE_HELD_CRACK_RIGHT : TILE_CRACK_RIGHT;
        return held ? TILE_HELD_CRACK_MID : TILE_CRACK_MID;
    }
    if (index == 0u) return held ? TILE_HELD_LEFT : TILE_BLOCK_LEFT;
    if ((UINT8)(index + 1u) == width) return held ? TILE_HELD_RIGHT : TILE_BLOCK_RIGHT;
    return held ? TILE_HELD_MID : TILE_BLOCK_MID;
}

static UINT8 puzzle_piece_obj_tile(UINT8 x, UINT8 y) {
    UINT8 id;
    UINT8 left;
    UINT8 right;
    UINT8 width;
    UINT8 cracked;

    id = board[y][x];
    if (id == 0u) return OBJ_BLOCK_SINGLE;
    cracked = puzzle_piece_is_cracked(id);
    left = x;
    right = x;
    while (left > 0u && board[y][(UINT8)(left - 1u)] == id) left--;
    while ((UINT8)(right + 1u) < PUZZLE_W && board[y][(UINT8)(right + 1u)] == id) right++;
    width = (UINT8)(right - left + 1u);
    if (width <= 1u) return OBJ_BLOCK_SINGLE;
    if (cracked) {
        if (x == left) return OBJ_CRACK_LEFT;
        if (x == right) return OBJ_CRACK_RIGHT;
        return OBJ_CRACK_MID;
    }
    if (x == left) return OBJ_BLOCK_LEFT;
    if (x == right) return OBJ_BLOCK_RIGHT;
    return OBJ_BLOCK_MID;
}

static UINT8 puzzle_chunk_landing_y(UINT8 start_x, UINT8 start_y, UINT8 width) {
    UINT8 y;
    UINT8 i;
    UINT8 blocked;

    y = start_y;
    while ((UINT8)(y + 1u) < PUZZLE_H) {
        blocked = 0u;
        for (i = 0u; i < width; i++) {
            if (board[(UINT8)(y + 1u)][(UINT8)(start_x + i)] != 0u) {
                blocked = 1u;
                break;
            }
        }
        if (blocked) break;
        y++;
    }
    return y;
}

static UINT8 puzzle_landing_y(void) {
    return puzzle_chunk_landing_y(carry_x, carry_y, carry_width);
}

static UINT8 puzzle_render_tile_cached(UINT8 x, UINT8 y, UINT8 land) {
    UINT8 tile;
    UINT8 id;
    UINT8 index;

    id = board[y][x];
    if (gravity_animating && id != 0u && gravity_state[puzzle_piece_base(id)] == GRAVITY_MOVING) id = 0u;
    tile = id ? puzzle_piece_visual_tile(x, y, 0u) : (UINT8)(JP_FRAME_BASE + 0u);
    if (y == 0u && id == 0u) tile = TILE_DANGER_EMPTY;

    if (carrying) {
        if (x >= carry_x && x < (UINT8)(carry_x + carry_width)) {
            index = (UINT8)(x - carry_x);
            if (y == carry_y && y != land) tile = TILE_GHOST;
            if (y == land) tile = puzzle_chunk_visual_tile(index, carry_width, 1u, puzzle_piece_is_cracked(carry_piece_id));
        }
    } else if (!gravity_animating && y == cursor_y && board[cursor_y][cursor_x] != 0u &&
               id == board[cursor_y][cursor_x]) {
        /* Highlight the whole rigid chunk, not only the cursor cell. */
        tile = puzzle_piece_visual_tile(x, y, 1u);
    } else if (!gravity_animating && x == cursor_x && y == cursor_y) {
        tile = TILE_CURSOR_EMPTY;
    }
    return tile;
}

static void puzzle_draw_board(void) {
    UINT8 x;
    UINT8 y;
    UINT8 land;
    UINT8 row[PUZZLE_W];
    UINT8 saved_vbk;

    /* V017: the ghost landing row is constant for this draw. V016 recomputed
     * the full collision search once per cell (up to 120 times), which was a
     * major source of input hitching while a chunk was held. */
    land = carrying ? puzzle_landing_y() : 0u;
    saved_vbk = VBK_REG;
    VBK_REG = VBK_TILES;
    for (y = 0u; y < PUZZLE_H; y++) {
        for (x = 0u; x < PUZZLE_W; x++) row[x] = puzzle_render_tile_cached(x, y, land);
        set_bkg_tiles(BOARD_X, (UINT8)(BOARD_Y + y), PUZZLE_W, 1u, row);
    }
    VBK_REG = saved_vbk;
}

/* V017 fast path used while gravity sprites are already animating. Horizontal
 * carry movement only changes one logical row, so avoid redrawing all 120
 * cells and the HUD on every key-repeat tick. */
static void puzzle_draw_board_row(UINT8 y) {
    UINT8 x;
    UINT8 land;
    UINT8 row[PUZZLE_W];
    UINT8 saved_vbk;

    land = carrying ? puzzle_landing_y() : 0u;
    for (x = 0u; x < PUZZLE_W; x++) row[x] = puzzle_render_tile_cached(x, y, land);
    saved_vbk = VBK_REG;
    VBK_REG = VBK_TILES;
    set_bkg_tiles(BOARD_X, (UINT8)(BOARD_Y + y), PUZZLE_W, 1u, row);
    VBK_REG = saved_vbk;
}

/* V011 clear feedback: completed rows flash together before disappearing.
 * A 12-bit row mask keeps the effect local to the stack, with no new WRAM
 * ownership and no extra persistent state. */
static void puzzle_draw_clear_row(UINT8 y, UINT8 held) {
    UINT8 x;
    UINT8 row[PUZZLE_W];
    UINT8 saved_vbk;

    for (x = 0u; x < PUZZLE_W; x++) row[x] = puzzle_piece_visual_tile(x, y, held);
    saved_vbk = VBK_REG;
    VBK_REG = VBK_TILES;
    set_bkg_tiles(BOARD_X, (UINT8)(BOARD_Y + y), PUZZLE_W, 1u, row);
    VBK_REG = saved_vbk;
}

static void puzzle_flash_full_rows(UINT16 full_mask) {
    UINT8 pulse;
    UINT8 y;
    UINT8 hold;
    UINT16 bit;

    for (pulse = 0u; pulse < 2u; pulse++) {
        bit = 1u;
        for (y = 0u; y < PUZZLE_H; y++) {
            if (full_mask & bit) puzzle_draw_clear_row(y, 1u);
            bit = (UINT16)(bit << 1u);
        }
        for (hold = 0u; hold < 1u; hold++) puzzle_wait_vbl();

        bit = 1u;
        for (y = 0u; y < PUZZLE_H; y++) {
            if (full_mask & bit) puzzle_draw_clear_row(y, 0u);
            bit = (UINT16)(bit << 1u);
        }
        puzzle_wait_vbl();
    }
}

/* Tiny whole-screen recoil.  Chains and multi-line clears receive the
 * stronger two-pixel kick, while a normal clear stays at one pixel. */
static void puzzle_screen_shake(UINT8 chain, UINT8 cleared) {
    UINT8 amount;

    amount = (chain >= 2u || cleared >= 2u) ? 2u : 1u;
    SCX_REG = amount;
    puzzle_wait_vbl();
    SCX_REG = (UINT8)(0u - amount);
    puzzle_wait_vbl();
    SCX_REG = 0u;
}

static void puzzle_show_clear_status(UINT8 cleared, UINT8 chain) {
    char text[7u];
    UINT8 shown;

    if (cleared > 1u) {
        shown = (cleared > 9u) ? 9u : cleared;
        text[0] = (char)('0' + shown);
        text[1] = 'L';
        text[2] = 'I';
        text[3] = 'N';
        text[4] = 'E';
        text[5] = '!';
        text[6] = '\0';
        jp_put_bkg_text(13u, 14u, text);
    }
    if (chain > 1u) {
        shown = (chain > 9u) ? 9u : chain;
        text[0] = 'C';
        text[1] = 'H';
        text[2] = 'A';
        text[3] = 'I';
        text[4] = 'N';
        text[5] = (char)('0' + shown);
        text[6] = '\0';
        jp_put_bkg_text(13u, 15u, text);
    }
}

static UINT8 puzzle_chain_multiplier(UINT8 chain) {
    if (chain <= 1u) return 1u;
    if (chain == 2u) return 4u;
    if (chain == 3u) return 12u;
    if (chain >= 6u) return 32u;
    return (UINT8)(12u + (UINT8)(chain - 3u) * 8u);
}

static void puzzle_add_score_saturating(UINT16 add) {
    if ((UINT16)(65535u - score) < add) score = 65535u;
    else score = (UINT16)(score + add);
}

/* One-line chain awards are 100 -> 400 -> 1200. Simultaneous clears square
 * the line count before applying that chain multiplier, so a two-line clear
 * is much more rewarding than two ordinary clears. */
static void puzzle_award_clear_score(UINT8 cleared, UINT8 chain) {
    UINT8 repeats;
    UINT8 i;
    UINT16 unit;

    repeats = (UINT8)(cleared * cleared);
    unit = (UINT16)puzzle_chain_multiplier(chain) * 100u;
    for (i = 0u; i < repeats; i++) puzzle_add_score_saturating(unit);
}

static UINT16 puzzle_rise_limit(void) {
    UINT16 reduction;
    reduction = (UINT16)lines * 4u;
    if (reduction >= (UINT16)(INITIAL_RISE_FRAMES - MIN_RISE_FRAMES)) return MIN_RISE_FRAMES;
    return (UINT16)(INITIAL_RISE_FRAMES - reduction);
}

/* V017: update only the HUD fields that actually changed. This keeps cursor
 * movement, gravity and chains from repeatedly redrawing every text label. */
static void puzzle_draw_score_lines(void) {
    char num5[6u];
    char num3[4u];

    puzzle_u16_to_text(score, num5, 5u);
    puzzle_u16_to_text(lines, num3, 3u);
    jp_put_bkg_text(13u, 9u, num5);
    jp_put_bkg_text(15u, 11u, num3);
}

static void puzzle_draw_rise_meter(void) {
    UINT16 remain;
    UINT16 limit;
    UINT8 meter;
    UINT8 i;
    char meter_text[7u];

    limit = puzzle_rise_limit();
    remain = (rise_timer >= limit) ? 0u : (UINT16)(limit - rise_timer);
    meter = (UINT8)((remain * 5u) / limit);
    if (meter > 5u) meter = 5u;
    for (i = 0u; i < 5u; i++) meter_text[i] = (i < meter) ? '#' : '.';
    meter_text[5u] = '\0';
    jp_put_bkg_text(13u, 13u, meter_text);
}

static void puzzle_draw_hud(void) {
    char num5[6u];
    char num3[4u];
    UINT16 remain;
    UINT16 limit;
    UINT8 meter;
    UINT8 i;
    char meter_text[7u];

    puzzle_u16_to_text(score, num5, 5u);
    puzzle_u16_to_text(lines, num3, 3u);
    /* V019: 48x40 portrait owns rows 3..7. Compact HUD continues below it. */
    jp_put_bkg_text(13u, 8u, "SCORE");
    jp_put_bkg_text(13u, 9u, num5);
    jp_put_bkg_text(13u, 10u, "LINES");
    jp_put_bkg_text(15u, 11u, num3);
    jp_put_bkg_text(13u, 12u, "RISE");
    /* V011 effect slots moved below the meter so they never overwrite the face. */
    jp_put_bkg_text(13u, 14u, "      ");
    jp_put_bkg_text(13u, 15u, "      ");

    limit = puzzle_rise_limit();
    remain = (rise_timer >= limit) ? 0u : (UINT16)(limit - rise_timer);
    meter = (UINT8)((remain * 5u) / limit);
    if (meter > 5u) meter = 5u;
    for (i = 0u; i < 5u; i++) meter_text[i] = (i < meter) ? '#' : '.';
    meter_text[5u] = '\0';
    jp_put_bkg_text(13u, 13u, meter_text);

}

static void puzzle_draw_static_screen(void) {
    DISPLAY_OFF;
    HIDE_WIN;
    HIDE_SPRITES;
    move_bkg(0u, 0u);
    jp_init();
    jp_bkg_clear_area(0u, 0u, 20u, 18u);
    puzzle_clear_attributes();
    puzzle_load_tiles();
    jp_put_bkg_text(3u, 0u, "RISING BLOCKS");
    jp_draw_bkg_frame(0u, 2u, 12u, 14u);
    jp_draw_bkg_frame(12u, 2u, 8u, 14u);
    puzzle_face_draw_map();
    puzzle_face_refresh_height();
    jp_put_bkg_text(1u, 16u, "A:DROP B:BACK");
    SPRITES_8x8;
    puzzle_hide_anim_sprites();
    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;
}

static UINT8 puzzle_top_occupied(void) {
    UINT8 x;
    for (x = 0u; x < PUZZLE_W; x++) if (board[0u][x]) return 1u;
    return 0u;
}

static void puzzle_set_game_over(void) {
    if (game_over) return;
    game_over = 1u;
    face_hold_frames = 0u;
    puzzle_face_load(FACE_STATE_DANGER);
    puzzle_audio_game_over();
}

static UINT8 puzzle_choose_chunk_width(UINT8 remain) {
    UINT8 r;
    UINT8 width;

    r = puzzle_rand8();
    if (lines < 4u) {
        width = (r < 160u) ? 1u : ((r < 232u) ? 2u : 3u);
    } else if (lines < 10u) {
        width = (r < 104u) ? 1u : ((r < 208u) ? 2u : 3u);
    } else {
        width = (r < 64u) ? 1u : ((r < 168u) ? 2u : 3u);
    }
    if (width > remain) width = remain;
    return width;
}

static void puzzle_make_bottom_row(void) {
    UINT8 x;
    UINT8 placed;
    UINT8 width;
    UINT8 remain;
    UINT8 i;
    UINT8 id;

    for (x = 0u; x < PUZZLE_W; x++) board[PUZZLE_H - 1u][x] = 0u;

    x = 0u;
    placed = 0u;
    while (x < PUZZLE_W) {
        if ((puzzle_rand8() & 1u) != 0u) {
            x++;
            continue;
        }
        remain = (UINT8)(PUZZLE_W - x);
        width = puzzle_choose_chunk_width(remain);
        id = puzzle_alloc_piece_id();
        for (i = 0u; i < width; i++) {
            board[PUZZLE_H - 1u][(UINT8)(x + i)] = id;
            placed++;
        }
        x = (UINT8)(x + width);
        if (x < PUZZLE_W) x++;
    }

    if (placed < 5u) {
        x = 0u;
        while (placed < 5u && x < PUZZLE_W) {
            if (board[PUZZLE_H - 1u][x] == 0u) {
                id = puzzle_alloc_piece_id();
                board[PUZZLE_H - 1u][x] = id;
                placed++;
                if ((UINT8)(x + 1u) < PUZZLE_W && placed < 5u && board[PUZZLE_H - 1u][x + 1u] == 0u) {
                    board[PUZZLE_H - 1u][x + 1u] = id;
                    placed++;
                }
            }
            x = (UINT8)(x + 2u);
        }
    }
}

static UINT8 puzzle_rise(UINT8 check_top) {
    INT8 y;
    UINT8 x;

    if (check_top && puzzle_top_occupied()) {
        puzzle_set_game_over();
        return 0u;
    }

    for (y = 0; y < (INT8)(PUZZLE_H - 1u); y++) {
        for (x = 0u; x < PUZZLE_W; x++) board[(UINT8)y][x] = board[(UINT8)(y + 1)][x];
    }
    puzzle_make_bottom_row();
    rise_timer = 0u;
    if (cursor_y > 0u) cursor_y--;
    score = (UINT16)(score + 2u);
    if (check_top) {
        puzzle_audio_sfx_rise();
        puzzle_draw_score_lines();
        puzzle_draw_rise_meter();
        puzzle_face_refresh_height();
    }
    return 1u;
}

/* Compute every piece that can move down by one tile. A piece may move when
 * cells below are empty OR belong to another piece that is itself moving.
 * Processing from bottom to top makes vertical stacks fall together rather
 * than one piece waiting a tile behind the piece below it. */
static UINT8 puzzle_prepare_gravity_step(void) {
    INT8 y;
    UINT8 x;
    UINT8 xx;
    UINT8 id;
    UINT8 below;
    UINT8 movable;
    UINT8 any;
    UINT8 sprite_cells;
    UINT8 count;

    for (id = 0u; id <= PUZZLE_MAX_PIECES; id++) gravity_state[id] = GRAVITY_UNKNOWN;
    any = 0u;

    for (y = (INT8)(PUZZLE_H - 1u); y >= 0; y--) {
        for (x = 0u; x < PUZZLE_W; x++) {
            id = board[(UINT8)y][x];
            if (id == 0u || gravity_state[puzzle_piece_base(id)] != GRAVITY_UNKNOWN) continue;

            movable = ((UINT8)y < (PUZZLE_H - 1u)) ? 1u : 0u;
            if (movable) {
                for (xx = 0u; xx < PUZZLE_W; xx++) {
                    if (board[(UINT8)y][xx] != id) continue;
                    /* A held chunk is not stored in board[][], but it still
                     * occupies its current cells. Treat that footprint as a
                     * solid support so background gravity never falls through
                     * the piece the player is actively sliding. */
                    if (carrying && (UINT8)(y + 1) == carry_y &&
                        xx >= carry_x && xx < (UINT8)(carry_x + carry_width)) {
                        movable = 0u;
                        break;
                    }
                    below = board[(UINT8)(y + 1)][xx];
                    if (below != 0u && below != id && gravity_state[puzzle_piece_base(below)] != GRAVITY_MOVING && gravity_state[puzzle_piece_base(below)] != GRAVITY_MOVING_NOSPR) {
                        movable = 0u;
                        break;
                    }
                }
            }

            gravity_state[puzzle_piece_base(id)] = movable ? GRAVITY_MOVING : GRAVITY_BLOCKED;
            if (movable) any = 1u;
        }
    }

    if (!any) return 0u;

    /* Game Boy has 40 OAM entries. Keep the logical step simultaneous even if
     * an extreme board has >40 moving cells; overflow pieces still move on the
     * same tile step, but stay as BG for those eight animation frames. */
    sprite_cells = 0u;
    for (id = 1u; id <= PUZZLE_MAX_PIECES; id++) {
        if (gravity_state[id] != GRAVITY_MOVING) continue;
        count = puzzle_piece_cell_count_base(id);
        if ((UINT8)(sprite_cells + count) <= PUZZLE_MAX_ANIM_SPRITES) {
            sprite_cells = (UINT8)(sprite_cells + count);
        } else {
            gravity_state[id] = GRAVITY_MOVING_NOSPR;
        }
    }
    return 1u;
}

static UINT8 puzzle_prepare_gravity_sprites(void) {
    UINT8 x;
    UINT8 y;
    UINT8 id;
    UINT8 sprite;
    UINT8 visible;

    sprite = 0u;
    for (y = 0u; y < PUZZLE_H; y++) {
        for (x = 0u; x < PUZZLE_W; x++) {
            id = board[y][x];
            if (id != 0u && gravity_state[puzzle_piece_base(id)] == GRAVITY_MOVING && sprite < PUZZLE_MAX_ANIM_SPRITES) {
                set_sprite_tile(sprite, puzzle_piece_obj_tile(x, y));
                set_sprite_prop(sprite, 0u);
                move_sprite(sprite, puzzle_cell_screen_x(x), puzzle_cell_screen_y(y));
                sprite++;
            }
        }
    }
    visible = sprite;
    while (sprite < PUZZLE_MAX_ANIM_SPRITES) {
        move_sprite(sprite, 0u, 0u);
        sprite++;
    }
    return visible;
}

static void puzzle_step_gravity_sprites(UINT8 sprite_count) {
    UINT8 sprite;
    for (sprite = 0u; sprite < sprite_count; sprite++) scroll_sprite(sprite, 0, 1);
}

static void puzzle_commit_gravity_step(void) {
    INT8 y;
    UINT8 x;
    UINT8 id;

    for (y = (INT8)(PUZZLE_H - 2u); y >= 0; y--) {
        for (x = 0u; x < PUZZLE_W; x++) {
            id = board[(UINT8)y][x];
            if (id != 0u && (gravity_state[puzzle_piece_base(id)] == GRAVITY_MOVING || gravity_state[puzzle_piece_base(id)] == GRAVITY_MOVING_NOSPR)) {
                board[(UINT8)(y + 1)][x] = id;
                board[(UINT8)y][x] = 0u;
            }
        }
    }
}

/* V014 live-carry gravity control.  During the eight 1px animation frames
 * of other pieces, the held chunk remains responsive.  To keep the prepared
 * gravity step deterministic we only let the held chunk move into a genuinely
 * empty edge cell during that step; full chain-push resumes immediately after
 * the falling step settles. */
static UINT8 puzzle_carry_edge_safe_during_gravity(INT8 dx) {
    INT8 nx;
    UINT8 edge;
    UINT8 above;

    if (!carrying) return 0u;
    nx = (INT8)carry_x + dx;
    if (nx < 0) return 0u;
    if ((INT8)(nx + (INT8)carry_width - 1) >= (INT8)PUZZLE_W) return 0u;

    if (dx > 0) edge = (UINT8)(carry_x + carry_width);
    else edge = (UINT8)(carry_x - 1u);
    if (board[carry_y][edge] != 0u) return 0u;

    /* Do not slide under a cell that is already committed to enter this row
     * at the end of the current gravity pixel-step. */
    if (carry_y > 0u) {
        above = board[(UINT8)(carry_y - 1u)][edge];
        if (above != 0u &&
            (gravity_state[puzzle_piece_base(above)] == GRAVITY_MOVING ||
             gravity_state[puzzle_piece_base(above)] == GRAVITY_MOVING_NOSPR)) return 0u;
    }
    return 1u;
}

static UINT8 puzzle_live_move_carry_during_gravity(INT8 dx) {
    if (!puzzle_carry_edge_safe_during_gravity(dx)) return 0u;
    carry_x = (UINT8)((INT8)carry_x + dx);
    puzzle_audio_sfx_slide();
    return 1u;
}

static UINT8 puzzle_apply_gravity_animated(void) {
    UINT8 moved;
    UINT8 phase_moved;
    UINT8 wear_result;
    UINT8 pixel;
    UINT8 x;
    UINT8 y;
    UINT8 id;
    UINT8 keys;
    UINT8 repeat_wait;
    UINT8 carry_moved;
    UINT8 sprite_count;
    UINT8 fallen_mask[PIECE_MASK_BYTES];

    moved = 0u;
    repeat_wait = 0u;

    /* V016 gravity is a settle loop, not a one-shot collapse. A cracked
     * 2/3-cell piece can split only after its second landing. Once split, the
     * new one-cell pieces may have empty space beneath them that the rigid
     * parent could not use. Re-enter gravity immediately until those new
     * singles also settle. */
    while (1) {
        phase_moved = 0u;
        puzzle_piece_mask_clear(fallen_mask);

        while (puzzle_prepare_gravity_step()) {
            moved = 1u;
            phase_moved = 1u;

            /* Remember the piece once for this entire fall, not once per tile.
             * A three-row drop still counts as one landing for crack wear. */
            for (y = 0u; y < PUZZLE_H; y++) {
                for (x = 0u; x < PUZZLE_W; x++) {
                    id = board[y][x];
                    if (id != 0u && (gravity_state[puzzle_piece_base(id)] == GRAVITY_MOVING || gravity_state[puzzle_piece_base(id)] == GRAVITY_MOVING_NOSPR)) {
                        puzzle_piece_mask_set(fallen_mask, puzzle_piece_base(id));
                    }
                }
            }

            gravity_animating = 1u;
            puzzle_draw_board();
            sprite_count = puzzle_prepare_gravity_sprites();
            for (pixel = 1u; pixel <= 8u; pixel++) {
                puzzle_step_gravity_sprites(sprite_count);
                puzzle_wait_vbl();

                /* V014/V015: background falling does not steal horizontal
                 * control from the held chunk; hold-repeat stays fast. */
                carry_moved = 0u;
                if (carrying) {
                    keys = joypad();
                    if (repeat_wait > 0u) repeat_wait--;
                    else if (keys & J_LEFT) {
                        carry_moved = puzzle_live_move_carry_during_gravity(-1);
                        repeat_wait = 1u;
                    } else if (keys & J_RIGHT) {
                        carry_moved = puzzle_live_move_carry_during_gravity(1);
                        repeat_wait = 1u;
                    } else {
                        repeat_wait = 0u;
                    }
                    if (carry_moved) {
                        /* Falling OBJ keep their own positions; only the held
                         * row needs a BG refresh for this horizontal move. */
                        puzzle_draw_board_row(carry_y);
                    }
                }
            }
            puzzle_commit_gravity_step();
            gravity_animating = 0u;
            puzzle_hide_anim_sprites();
        }

        if (!phase_moved) break;

        wear_result = puzzle_apply_fall_wear(fallen_mask);
        if (carrying) carry_world_changed = 1u;
        puzzle_draw_board();
        puzzle_audio_sfx_land();

        /* wear_result == 2 means at least one cracked long piece has just
         * become independent one-cell pieces. Loop immediately so unsupported
         * split cells fall now, before any line-clear test is performed. */
        if (wear_result != 2u) break;
    }

    gravity_animating = 0u;
    puzzle_hide_anim_sprites();
    puzzle_face_refresh_height();
    return moved;
}

static void puzzle_apply_gravity(void) {
    while (puzzle_prepare_gravity_step()) puzzle_commit_gravity_step();
    gravity_animating = 0u;
}

static UINT8 puzzle_row_full(UINT8 y) {
    UINT8 x;
    for (x = 0u; x < PUZZLE_W; x++) if (board[y][x] == 0u) return 0u;
    return 1u;
}

static UINT8 puzzle_resolve_lines(void) {
    UINT8 y;
    UINT8 x;
    UINT8 cleared;
    UINT8 total;
    UINT8 chain;
    UINT16 full_mask;
    UINT16 bit;

    total = 0u;
    chain = 0u;
    while (1) {
        cleared = 0u;
        full_mask = 0u;
        bit = 1u;
        for (y = 0u; y < PUZZLE_H; y++) {
            if (puzzle_row_full(y)) {
                full_mask |= bit;
                cleared++;
            }
            bit = (UINT16)(bit << 1u);
        }
        if (!cleared) break;

        /* Rows found in the same pass are one simultaneous clear. A second
         * pass created by the gravity collapse becomes the next CHAIN. */
        chain++;
        puzzle_face_show_chain(chain);
        total = (UINT8)(total + cleared);
        lines = (UINT8)(lines + cleared);
        puzzle_award_clear_score(cleared, chain);

        puzzle_draw_score_lines();
        puzzle_show_clear_status(cleared, chain);
        /* Multi-line clears also receive a higher first impact tone. */
        puzzle_audio_sfx_line((UINT8)(chain + cleared - 1u));
        puzzle_flash_full_rows(full_mask);

        /* Commit every completed row at once. */
        bit = 1u;
        for (y = 0u; y < PUZZLE_H; y++) {
            if (full_mask & bit) {
                for (x = 0u; x < PUZZLE_W; x++) board[y][x] = 0u;
            }
            bit = (UINT16)(bit << 1u);
        }

        puzzle_draw_board();
        puzzle_show_clear_status(cleared, chain);
        puzzle_screen_shake(chain, cleared);

        /* V010 simultaneous one-pixel gravity is retained. If it completes
         * another row, the while loop detects it as CHAIN2/3/... . */
        puzzle_apply_gravity_animated();
    }
    return total;
}

static void puzzle_begin_pick(void) {
    UINT8 id;
    UINT8 left;
    UINT8 right;
    UINT8 width;
    UINT8 x;
    UINT8 gravity_moved;

    id = board[cursor_y][cursor_x];
    if (id == 0u) return;

    /* V012 keeps the complete source row so B can undo any neighboring
     * chunks that were pushed while this piece was in hand. */
    for (x = 0u; x < PUZZLE_W; x++) carry_row_backup[x] = board[cursor_y][x];

    left = cursor_x;
    right = cursor_x;
    while (left > 0u && board[cursor_y][(UINT8)(left - 1u)] == id) left--;
    while ((UINT8)(right + 1u) < PUZZLE_W && board[cursor_y][(UINT8)(right + 1u)] == id) right++;
    width = (UINT8)(right - left + 1u);

    carrying = 1u;
    carry_piece_id = id;
    carry_source_x = left;
    carry_source_y = cursor_y;
    carry_x = left;
    carry_y = cursor_y;
    carry_width = width;
    carry_world_changed = 0u;
    for (x = 0u; x < width; x++) board[cursor_y][(UINT8)(left + x)] = 0u;
    puzzle_audio_sfx_pick();

    /* Removing a support may immediately free blocks above it. Let them fall
     * now, but keep the selected chunk live and horizontally steerable.
     * V016 also resolves a line immediately after any split->re-fall sequence. */
    gravity_moved = puzzle_apply_gravity_animated();
    if (gravity_moved) puzzle_resolve_lines();
}

static void puzzle_cancel_pick(void) {
    UINT8 i;
    UINT8 can_return;
    if (!carrying) return;

    if (!carry_world_changed) {
        /* No background gravity occurred, so V012 can still perform a true
         * row-level undo including every neighbor that was chain-pushed. */
        for (i = 0u; i < PUZZLE_W; i++) board[carry_source_y][i] = carry_row_backup[i];
        cursor_x = carry_source_x;
        cursor_y = carry_source_y;
    } else {
        /* Once the rest of the board has fallen, restoring an old whole-row
         * snapshot could duplicate/overwrite pieces. Prefer returning only
         * the held chunk to its original cells when those cells are still
         * free. If they are occupied, keep the chunk in hand instead. */
        can_return = 1u;
        for (i = 0u; i < carry_width; i++) {
            if (board[carry_source_y][(UINT8)(carry_source_x + i)] != 0u) {
                can_return = 0u;
                break;
            }
        }
        if (!can_return) {
            puzzle_audio_sfx_slide();
            return;
        }
        for (i = 0u; i < carry_width; i++) board[carry_source_y][(UINT8)(carry_source_x + i)] = carry_piece_id;
        cursor_x = carry_source_x;
        cursor_y = carry_source_y;
    }

    carrying = 0u;
    carry_width = 0u;
    carry_piece_id = 0u;
    carry_world_changed = 0u;
    puzzle_audio_sfx_slide();
}

static void puzzle_drop_pick(void) {
    UINT8 i;
    UINT8 dropped_id;
    UINT8 px;
    UINT8 py;
    UINT8 pw;

    if (!carrying) return;

    /* Confirm into the current row first. Gravity then owns EVERY unsupported
     * piece at once, including this moved chunk and blocks that became loose
     * above its old position. This removes the old sequential-drop pause. */
    dropped_id = carry_piece_id;
    for (i = 0u; i < carry_width; i++) board[carry_y][(UINT8)(carry_x + i)] = dropped_id;
    cursor_x = carry_x;
    cursor_y = carry_y;
    carrying = 0u;
    carry_width = 0u;
    carry_piece_id = 0u;
    carry_world_changed = 0u;

    puzzle_audio_sfx_drop();
    puzzle_draw_board();
    puzzle_apply_gravity_animated();

    if (puzzle_find_piece(dropped_id, &px, &py, &pw)) {
        cursor_x = px;
        cursor_y = py;
    }
    puzzle_resolve_lines();
}

/* V012 horizontal chain-push.
 *
 * The held chunk no longer stops just because its neighboring cell is
 * occupied. If there is an empty cell somewhere beyond the contiguous run in
 * the requested direction, every intervening board cell shifts by one and
 * the held chunk advances into the newly opened cell. Piece ids move with the
 * cells, so 1-3 cell rigid chunks remain intact.
 */
static UINT8 puzzle_push_row_for_carry(INT8 dx) {
    UINT8 edge;
    UINT8 gap;
    UINT8 pos;

    if (dx > 0) {
        edge = (UINT8)(carry_x + carry_width);
        if (edge >= PUZZLE_W) return 0u;
        if (board[carry_y][edge] == 0u) return 1u;

        gap = edge;
        while (gap < PUZZLE_W && board[carry_y][gap] != 0u) gap++;
        if (gap >= PUZZLE_W) return 0u;

        /* Shift the whole occupied run right into the final gap. */
        pos = gap;
        while (pos > edge) {
            board[carry_y][pos] = board[carry_y][(UINT8)(pos - 1u)];
            pos--;
        }
        board[carry_y][edge] = 0u;
        return 1u;
    }

    if (carry_x == 0u) return 0u;
    edge = (UINT8)(carry_x - 1u);
    if (board[carry_y][edge] == 0u) return 1u;

    gap = edge;
    while (gap > 0u && board[carry_y][gap] != 0u) gap--;
    if (board[carry_y][gap] != 0u) return 0u;

    /* Shift the whole occupied run left into the final gap. */
    pos = gap;
    while (pos < edge) {
        board[carry_y][pos] = board[carry_y][(UINT8)(pos + 1u)];
        pos++;
    }
    board[carry_y][edge] = 0u;
    return 1u;
}

static void puzzle_move_carry(INT8 dx) {
    INT8 nx;
    UINT8 gravity_moved;

    nx = (INT8)carry_x + dx;
    if (nx < 0) return;
    if ((INT8)(nx + (INT8)carry_width - 1) >= (INT8)PUZZLE_W) return;
    if (!puzzle_push_row_for_carry(dx)) return;

    carry_x = (UINT8)nx;
    puzzle_audio_sfx_slide();

    /* A horizontal push/removal can expose unsupported blocks elsewhere.
     * Resolve that gravity immediately without freezing this held chunk.
     * If a worn long piece splits, its singles re-fall before this clear test. */
    gravity_moved = puzzle_apply_gravity_animated();
    if (gravity_moved) puzzle_resolve_lines();
}

static void puzzle_pause_screen(void) {
    paused = 1u;
    jp_draw_bkg_frame(4u, 6u, 12u, 5u);
    jp_put_bkg_text(7u, 7u, "PAUSE");
    jp_put_bkg_text(5u, 9u, "START RESUME");
    puzzle_wait_release();
    while (1) {
        puzzle_wait_vbl();
        if (joypad() & J_START) break;
    }
    puzzle_wait_release();
    paused = 0u;
    puzzle_draw_static_screen();
    puzzle_draw_board();
    puzzle_draw_hud();
}

static void puzzle_game_over_screen(void) {
    char num5[6u];
    puzzle_u16_to_text(score, num5, 5u);
    jp_draw_bkg_frame(3u, 5u, 14u, 8u);
    jp_put_bkg_text(5u, 6u, "GAME OVER");
    jp_put_bkg_text(5u, 8u, "SCORE");
    jp_put_bkg_text(11u, 8u, num5);
    jp_put_bkg_text(5u, 10u, "A RETRY");
    jp_put_bkg_text(5u, 11u, "TOP = LOSE");
}

static void puzzle_new_game(void) {
    UINT8 x;
    UINT8 y;
    UINT8 i;

    for (y = 0u; y < PUZZLE_H; y++) for (x = 0u; x < PUZZLE_W; x++) board[y][x] = 0u;
    cursor_x = 0u;
    cursor_y = PUZZLE_H - 1u;
    carrying = 0u;
    carry_width = 0u;
    carry_piece_id = 0u;
    carry_world_changed = 0u;
    next_piece_id = 1u;
    gravity_animating = 0u;
    game_over = 0u;
    paused = 0u;
    lines = 0u;
    score = 0u;
    rise_timer = 0u;
    face_state = FACE_STATE_INVALID;
    face_hold_frames = 0u;
    rng_state = (UINT16)(0x4A3Du ^ (UINT16)DIV_REG);
    for (i = 0u; i < START_ROWS; i++) puzzle_rise(0u);
    puzzle_apply_gravity();
    score = 0u;
    puzzle_draw_static_screen();
    puzzle_draw_board();
    puzzle_draw_hud();
    puzzle_audio_start();
}

static UINT8 puzzle_handle_normal_input(UINT8 pressed) {
    UINT8 changed;

    changed = 0u;
    if (pressed & J_LEFT) {
        if (cursor_x > 0u) cursor_x--;
        changed = 1u;
    } else if (pressed & J_RIGHT) {
        if ((UINT8)(cursor_x + 1u) < PUZZLE_W) cursor_x++;
        changed = 1u;
    } else if (pressed & J_UP) {
        if (cursor_y > 0u) cursor_y--;
        changed = 1u;
    } else if (pressed & J_DOWN) {
        if ((UINT8)(cursor_y + 1u) < PUZZLE_H) cursor_y++;
        changed = 1u;
    }

    if (pressed & J_A) {
        puzzle_begin_pick();
        changed = 1u;
    }
    if (pressed & J_SELECT) {
        if (puzzle_rise(1u)) {
            puzzle_apply_gravity_animated();
            /* V014: a rise can create a support change; after all automatic
             * falling settles, run the same full-row/chain resolver as a
             * player-confirmed move. */
            puzzle_resolve_lines();
        }
        changed = 1u;
    }
    if (pressed & J_START) puzzle_pause_screen();
    return changed;
}

static UINT8 puzzle_handle_carry_input(UINT8 pressed) {
    UINT8 changed;

    changed = 0u;
    if (pressed & J_LEFT) {
        puzzle_move_carry(-1);
        changed = 1u;
    } else if (pressed & J_RIGHT) {
        puzzle_move_carry(1);
        changed = 1u;
    }
    if (pressed & (J_A | J_DOWN)) {
        puzzle_drop_pick();
        changed = 1u;
    } else if (pressed & J_B) {
        puzzle_cancel_pick();
        changed = 1u;
    }
    return changed;
}

/* Add a synthetic LEFT/RIGHT press after the initial hold delay. Keeping this
 * state local to the app loop avoids adding persistent WRAM just for input. */
static UINT8 puzzle_horizontal_repeat(UINT8 keys, UINT8 pressed, INT8 *held_dir, UINT8 *held_frames) {
    INT8 dir;
    UINT8 bit;

    dir = 0;
    bit = 0u;
    if ((keys & J_LEFT) && !(keys & J_RIGHT)) {
        dir = -1;
        bit = J_LEFT;
    } else if ((keys & J_RIGHT) && !(keys & J_LEFT)) {
        dir = 1;
        bit = J_RIGHT;
    }

    if (dir == 0) {
        *held_dir = 0;
        *held_frames = 0u;
        return pressed;
    }

    if (dir != *held_dir || (pressed & bit)) {
        *held_dir = dir;
        *held_frames = 0u;
        return pressed;
    }

    if (*held_frames < 255u) (*held_frames)++;
    if (*held_frames >= HREPEAT_DELAY_FRAMES) {
        if ((UINT8)((*held_frames - HREPEAT_DELAY_FRAMES) % HREPEAT_INTERVAL_FRAMES) == 0u) {
            pressed |= bit;
        }
    }
    return pressed;
}

void puzzle_app_runtime_run(void) BANKED {
    UINT8 keys;
    UINT8 prev;
    UINT8 pressed;
    UINT8 changed;
    INT8 held_hdir;
    UINT8 held_hframes;

    puzzle_new_game();
    prev = 0u;
    held_hdir = 0;
    held_hframes = 0u;

    while (1) {
        puzzle_wait_vbl();
        puzzle_face_tick();
        keys = joypad();
        pressed = (UINT8)(keys & (UINT8)~prev);
        pressed = puzzle_horizontal_repeat(keys, pressed, &held_hdir, &held_hframes);
        prev = keys;

        if (game_over) {
            puzzle_game_over_screen();
            if (pressed & (J_A | J_START)) {
                puzzle_wait_release();
                puzzle_new_game();
                prev = 0u;
                held_hdir = 0;
                held_hframes = 0u;
            }
            continue;
        }

        changed = carrying ? puzzle_handle_carry_input(pressed) : puzzle_handle_normal_input(pressed);

        /* Rising pauses while a chunk is in-hand, avoiding hidden board motion
         * under the player's horizontal slide. */
        if (!carrying && !paused) {
            rise_timer++;
            if (rise_timer >= puzzle_rise_limit()) {
                if (puzzle_rise(1u)) {
                    puzzle_apply_gravity_animated();
                    puzzle_resolve_lines();
                }
                changed = 1u;
            }
        }

        if (game_over) {
            puzzle_draw_board();
            puzzle_draw_hud();
            puzzle_game_over_screen();
        } else {
            if (changed) puzzle_draw_board();
            if ((rise_timer & 31u) == 0u) puzzle_draw_rise_meter();
        }
    }
}
