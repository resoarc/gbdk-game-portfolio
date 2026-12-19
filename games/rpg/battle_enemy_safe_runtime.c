#pragma bank 31

#include <gb/gb.h>
#include "battle_enemy_safe_runtime.h"
#include "sprites.h"
#include "jpfont.h"
#include "banked_graphics.h"
#include "bank_ids.h"
#include "battle_data.h"
#include "enemy_tower_l_bank.h"

BANKREF(battle_enemy_safe_runtime_bank)
BANKREF_EXTERN(sprite_data_bank)

#ifndef VBK_TILES
#define VBK_TILES 0u
#endif
#ifndef VBK_ATTRIBUTES
#define VBK_ATTRIBUTES 1u
#endif



#define BATTLE_SAFE_ENEMY_ATTR_DEFAULT       BATTLE_BG_PAL_UI
#define BATTLE_SAFE_ENEMY_ATTR_BANK1         0x08u
#define BATTLE_SAFE_ENEMY_ATTR_BIT           BATTLE_BG_PAL_VARIANT1
#define BATTLE_SAFE_ENEMY_ATTR_BABY          BATTLE_BG_PAL_VARIANT4
#define BATTLE_SAFE_ENEMY_ATTR_MIMIC         BATTLE_BG_PAL_VARIANT2
#define BATTLE_SAFE_ENEMY_ATTR_BEAST         BATTLE_BG_PAL_VARIANT2
#define BATTLE_SAFE_ENEMY_ATTR_GOLEM_L       (UINT8)(BATTLE_SAFE_ENEMY_ATTR_BANK1 | BATTLE_BG_PAL_VARIANT1)
#define BATTLE_SAFE_ENEMY_ATTR_DRAGON_RED_L  (UINT8)(BATTLE_SAFE_ENEMY_ATTR_BANK1 | BATTLE_BG_PAL_VARIANT1)
#define BATTLE_SAFE_ENEMY_ATTR_DRAGON_BLUE_L (UINT8)(BATTLE_SAFE_ENEMY_ATTR_BANK1 | BATTLE_BG_PAL_VARIANT2)
#define BATTLE_SAFE_ENEMY_ATTR_WARMACHINE    BATTLE_BG_PAL_VARIANT3

#define PLAYER_SPRITE_BASE 16u
#define BATTLE_CURSOR_SPRITE 30u
#define BATTLE_MSG_X 0u
#define BATTLE_MSG_Y 13u
#define BATTLE_MSG_W 20u
#define BATTLE_MSG_H 5u
#define BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE 31u
#define BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_COUNT 8u
#define BATTLE_SAFE_ENEMY_OVERLAY_TILE_BASE 46u
#define BATTLE_SAFE_PLANT_EYE_OBJ_LEAF 4u
#define BATTLE_SAFE_PLANT_EYE_OBJ_ROOT 3u
#define BATTLE_SAFE_PLANT_GAZE_OBJ_LEAF 2u
#define BATTLE_SAFE_PLANT_GAZE_OBJ_ROOT 5u
#define BATTLE_SAFE_EVIL_EYE_OBJ_LEAF 6u
#define BATTLE_SAFE_EVIL_EYE_OBJ_ROOT 7u

static void battle_enemy_safe_runtime_set_attr_rect(UINT8 x, UINT8 y, UINT8 w, UINT8 h, UINT8 attr) {
    UINT8 row;
    UINT8 i;
    unsigned char attrs[16];

    if (w > 16u) w = 16u;
    for (i = 0u; i < 16u; i++) attrs[i] = attr;

    VBK_REG = VBK_ATTRIBUTES;
    for (row = 0u; row < h; row++) {
        set_bkg_tiles(x, (UINT8)(y + row), w, 1u, attrs);
    }
    VBK_REG = VBK_TILES;
}

void battle_enemy_safe_runtime_draw_obj_2x2(void) BANKED {
    set_banked_sprite_data(BATTLE_ENEMY_OBJ_TILE_BASE, 8u, battle_enemy_tiles, BANK(sprite_data_bank));

    set_sprite_tile(BATTLE_ENEMY_OBJ_SPRITE_BASE, BATTLE_ENEMY_OBJ_TILE_BASE);
    move_sprite(BATTLE_ENEMY_OBJ_SPRITE_BASE, 76u, 56u);

    set_sprite_tile((UINT8)(BATTLE_ENEMY_OBJ_SPRITE_BASE + 1u), (UINT8)(BATTLE_ENEMY_OBJ_TILE_BASE + 2u));
    move_sprite((UINT8)(BATTLE_ENEMY_OBJ_SPRITE_BASE + 1u), 84u, 56u);

    set_sprite_tile((UINT8)(BATTLE_ENEMY_OBJ_SPRITE_BASE + 2u), (UINT8)(BATTLE_ENEMY_OBJ_TILE_BASE + 4u));
    move_sprite((UINT8)(BATTLE_ENEMY_OBJ_SPRITE_BASE + 2u), 76u, 72u);

    set_sprite_tile((UINT8)(BATTLE_ENEMY_OBJ_SPRITE_BASE + 3u), (UINT8)(BATTLE_ENEMY_OBJ_TILE_BASE + 6u));
    move_sprite((UINT8)(BATTLE_ENEMY_OBJ_SPRITE_BASE + 3u), 84u, 72u);
}

void battle_enemy_safe_runtime_bg_probe_1tile(void) BANKED {
    unsigned char t;

    /*
     * rpg554:
     * BG safety probe is now called once after the confirmed-stable OBJ draw.
     * Previous BG tests from sprites.c were unstable, so this stays tiny.
     * The next safe step is to call this isolated Bank31 function once and
     * verify that one already-loaded tile can be written without freezing.
     */
    VBK_REG = VBK_TILES;
    t = (UINT8)(JP_FRAME_BASE + 1u);
    set_bkg_tiles(9u, 7u, 1u, 1u, &t);
    VBK_REG = VBK_TILES;
}

void battle_enemy_safe_runtime_bg_enemy_1tile(void) BANKED {
    unsigned char t;

    /*
     * rpg555:
     * First real enemy-BG smoke test through the Bank31 gateway.
     * Load only 4 tiles of existing enemy art into the existing enemy BG range,
     * then place exactly one tile on the BG tilemap.
     */
    VBK_REG = VBK_TILES;
    set_banked_bkg_data(BATTLE_ENEMY_BG_TILE_BASE, 4u, battle_enemy_tiles, BANK(sprite_data_bank));
    t = BATTLE_ENEMY_BG_TILE_BASE;
    set_bkg_tiles(9u, 7u, 1u, 1u, &t);
    VBK_REG = VBK_TILES;
}

void battle_enemy_safe_runtime_bg_enemy_2x2(void) BANKED {
    unsigned char tiles[4];

    /*
     * rpg556:
     * Expand the confirmed rpg555 enemy-BG smoke test from 1 tile to 2x2.
     * Still tiny: load 4 enemy BG tiles and place exactly 4 BG cells.
     */
    VBK_REG = VBK_TILES;
    set_banked_bkg_data(BATTLE_ENEMY_BG_TILE_BASE, 4u, battle_enemy_tiles, BANK(sprite_data_bank));

    tiles[0] = BATTLE_ENEMY_BG_TILE_BASE;
    tiles[1] = (UINT8)(BATTLE_ENEMY_BG_TILE_BASE + 1u);
    tiles[2] = (UINT8)(BATTLE_ENEMY_BG_TILE_BASE + 2u);
    tiles[3] = (UINT8)(BATTLE_ENEMY_BG_TILE_BASE + 3u);

    set_bkg_tiles(9u, 7u, 2u, 2u, tiles);
    VBK_REG = VBK_TILES;
}

void battle_enemy_safe_runtime_bg_enemy_4x4(void) BANKED {
    unsigned char tiles[16];
    UINT8 i;

    /*
     * rpg557:
     * Expand the confirmed rpg556 enemy-BG smoke test from 2x2 to 4x4.
     * This is close to an S-size enemy BG block, but still isolated:
     * no formation reads, no old sprites.c enemy renderer, no L-size path.
     */
    VBK_REG = VBK_TILES;
    set_banked_bkg_data(BATTLE_ENEMY_BG_TILE_BASE, 16u, battle_enemy_tiles, BANK(sprite_data_bank));

    for (i = 0u; i < 16u; i++) {
        tiles[i] = (UINT8)(BATTLE_ENEMY_BG_TILE_BASE + i);
    }

    set_bkg_tiles(8u, 5u, 4u, 4u, tiles);
    VBK_REG = VBK_TILES;
}

void battle_enemy_safe_runtime_bg_legacy_m_first(void) BANKED {
    unsigned char tiles[16];
    UINT8 base;

    /*
     * rpg559:
     * Recreate the legacy M-size enemy BG layout safely inside Bank31.
     * The old renderer did not lay 8x16-derived enemy tiles linearly.
     * It used this order:
     *   0,2,4,6
     *   1,3,5,7
     *   8,10,12,14
     *   9,11,13,15
     *
     * This displays the first legacy enemy art block only.
     * No formation reads, no old sprites.c draw path, no L-size path.
     */
    VBK_REG = VBK_TILES;
    set_banked_bkg_data(BATTLE_ENEMY_BG_TILE_BASE, 16u, battle_enemy_tiles, BANK(sprite_data_bank));

    base = BATTLE_ENEMY_BG_TILE_BASE;
    tiles[0u]  = (UINT8)(base + 0u);
    tiles[1u]  = (UINT8)(base + 2u);
    tiles[2u]  = (UINT8)(base + 4u);
    tiles[3u]  = (UINT8)(base + 6u);
    tiles[4u]  = (UINT8)(base + 1u);
    tiles[5u]  = (UINT8)(base + 3u);
    tiles[6u]  = (UINT8)(base + 5u);
    tiles[7u]  = (UINT8)(base + 7u);
    tiles[8u]  = (UINT8)(base + 8u);
    tiles[9u]  = (UINT8)(base + 10u);
    tiles[10u] = (UINT8)(base + 12u);
    tiles[11u] = (UINT8)(base + 14u);
    tiles[12u] = (UINT8)(base + 9u);
    tiles[13u] = (UINT8)(base + 11u);
    tiles[14u] = (UINT8)(base + 13u);
    tiles[15u] = (UINT8)(base + 15u);

    set_bkg_tiles(8u, 5u, 4u, 4u, tiles);
    VBK_REG = VBK_TILES;
}

void battle_enemy_safe_runtime_bg_legacy_beast_pal(void) BANKED {
    unsigned char tiles[16];
    UINT8 base;
    const unsigned char *src;

    /*
     * rpg561:
     * Show an old visible M-size enemy instead of the first BIT art.
     * Enemy BG tile data must be loaded with set_banked_bkg_data(), because
     * battle_enemy_tiles lives in sprite_data_bank while this function runs in Bank31.
     *
     * rpg559 used the first 16 tiles from battle_enemy_tiles, which is
     * BATTLE_ENEMY_ART_BIT and can look almost black. This test uses
     * BATTLE_ENEMY_ART_BEAST, the old legacy medium enemy at slot 2.
     *
     * Also write CGB BG attributes.  The previous safe route wrote only the
     * tile-number plane, so the palette could remain whatever the battle UI
     * left behind.
     */
    VBK_REG = VBK_TILES;
    src = &battle_enemy_tiles[(UINT16)BATTLE_ENEMY_ART_BEAST * 16u * 16u];
    set_banked_bkg_data(BATTLE_ENEMY_BG_TILE_BASE, 16u, src, BANK(sprite_data_bank));

    base = BATTLE_ENEMY_BG_TILE_BASE;
    tiles[0u]  = (UINT8)(base + 0u);
    tiles[1u]  = (UINT8)(base + 2u);
    tiles[2u]  = (UINT8)(base + 4u);
    tiles[3u]  = (UINT8)(base + 6u);
    tiles[4u]  = (UINT8)(base + 1u);
    tiles[5u]  = (UINT8)(base + 3u);
    tiles[6u]  = (UINT8)(base + 5u);
    tiles[7u]  = (UINT8)(base + 7u);
    tiles[8u]  = (UINT8)(base + 8u);
    tiles[9u]  = (UINT8)(base + 10u);
    tiles[10u] = (UINT8)(base + 12u);
    tiles[11u] = (UINT8)(base + 14u);
    tiles[12u] = (UINT8)(base + 9u);
    tiles[13u] = (UINT8)(base + 11u);
    tiles[14u] = (UINT8)(base + 13u);
    tiles[15u] = (UINT8)(base + 15u);

    set_bkg_tiles(8u, 5u, 4u, 4u, tiles);
    battle_enemy_safe_runtime_set_attr_rect(8u, 5u, 4u, 4u, BATTLE_BG_PAL_VARIANT2);
    VBK_REG = VBK_TILES;
}

/* -------------------------------------------------------------------------
 * rpg562 safe formation renderer
 * -------------------------------------------------------------------------
 * This is the replacement for the old, too-large sprites.c battle enemy path.
 * It keeps Bank0 small and allows future field/town/event additions without
 * pushing battle rendering over the edge.
 */
static unsigned char battle_safe_tiles_row20[20];
static unsigned char battle_safe_attrs_row20[20];
static unsigned char battle_safe_tiles_4x4[16];
static UINT8 battle_safe_kind_slot[14];
static UINT8 battle_safe_unique_kinds[3];

static UINT8 battle_enemy_safe_attr_for(UINT8 sprite_kind, UINT8 size_kind) {
    if (size_kind == BATTLE_ENEMY_SIZE_L) {
        if (sprite_kind == BATTLE_ENEMY_ART_WARMACHINE_L) return BATTLE_SAFE_ENEMY_ATTR_WARMACHINE;
        if (sprite_kind == BATTLE_ENEMY_ART_DRAGON_BLUE) return BATTLE_SAFE_ENEMY_ATTR_DRAGON_BLUE_L;
        if (sprite_kind == BATTLE_ENEMY_ART_DRAGON_RED) return BATTLE_SAFE_ENEMY_ATTR_DRAGON_RED_L;
        if (sprite_kind == BATTLE_ENEMY_ART_TOWER_L) return BATTLE_SAFE_ENEMY_ATTR_GOLEM_L;
        return BATTLE_SAFE_ENEMY_ATTR_GOLEM_L;
    }
    if (sprite_kind == BATTLE_ENEMY_ART_BIT) return BATTLE_SAFE_ENEMY_ATTR_BIT;
    if (sprite_kind == BATTLE_ENEMY_ART_BABY) return BATTLE_SAFE_ENEMY_ATTR_BABY;
    if (sprite_kind == BATTLE_ENEMY_ART_BEAST) return BATTLE_SAFE_ENEMY_ATTR_BEAST;
    if (sprite_kind == BATTLE_ENEMY_ART_MIMIC) return BATTLE_SAFE_ENEMY_ATTR_MIMIC;
    if (sprite_kind == BATTLE_ENEMY_ART_SKELETON) return BATTLE_BG_PAL_VARIANT1;
    if (sprite_kind == BATTLE_ENEMY_ART_PLANT_EYE) return BATTLE_BG_PAL_VARIANT1;
    if (sprite_kind == BATTLE_ENEMY_ART_PLANT_GAZE) return BATTLE_BG_PAL_VARIANT2;
    if (sprite_kind == BATTLE_ENEMY_ART_EVIL_EYE) return BATTLE_BG_PAL_VARIANT3;
    if (sprite_kind == BATTLE_ENEMY_ART_WARMACHINE_M) return BATTLE_SAFE_ENEMY_ATTR_WARMACHINE;
    return BATTLE_SAFE_ENEMY_ATTR_DEFAULT;
}

static const unsigned char *battle_enemy_safe_tile_source(UINT8 kind) {
    if (kind == BATTLE_ENEMY_ART_BIT) return battle_enemy_tiles_bit;
    if (kind == BATTLE_ENEMY_ART_WARMACHINE_M) return battle_enemy_tiles_warmachine;
    if (kind == BATTLE_ENEMY_ART_MIMIC) return battle_enemy_tiles_mimic;
    if (kind == BATTLE_ENEMY_ART_SKELETON) return battle_enemy_tiles_skeleton;
    if (kind == BATTLE_ENEMY_ART_PLANT_EYE) return battle_enemy_tiles_plant_eye;
    if (kind == BATTLE_ENEMY_ART_PLANT_GAZE) return battle_enemy_tiles_plant_gaze;
    if (kind == BATTLE_ENEMY_ART_EVIL_EYE) return battle_enemy_tiles_plant_eye;
    if (kind > BATTLE_ENEMY_ART_BEAST) kind = BATTLE_ENEMY_ART_BIT;
    return &battle_enemy_tiles[(UINT16)kind * 16u * 16u];
}

static void battle_enemy_safe_set_attr_rect20(UINT8 x, UINT8 y, UINT8 w, UINT8 h, UINT8 attr) {
    UINT8 i;
    UINT8 row;
    if (w > 20u) w = 20u;
    for (i = 0u; i < 20u; i++) battle_safe_attrs_row20[i] = attr;
    VBK_REG = VBK_ATTRIBUTES;
    for (row = 0u; row < h; row++) {
        set_bkg_tiles(x, (UINT8)(y + row), w, 1u, battle_safe_attrs_row20);
    }
    VBK_REG = VBK_TILES;
}

static void battle_enemy_safe_clear_rect(UINT8 x, UINT8 y, UINT8 w, UINT8 h) {
    UINT8 i;
    UINT8 row;
    UINT8 blank;
    if (w > 20u) w = 20u;
    blank = (UINT8)(JP_FRAME_BASE + 0u);
    for (i = 0u; i < 20u; i++) {
        battle_safe_tiles_row20[i] = blank;
        battle_safe_attrs_row20[i] = BATTLE_SAFE_ENEMY_ATTR_DEFAULT;
    }
    VBK_REG = VBK_TILES;
    for (row = 0u; row < h; row++) {
        set_bkg_tiles(x, (UINT8)(y + row), w, 1u, battle_safe_tiles_row20);
    }
    VBK_REG = VBK_ATTRIBUTES;
    for (row = 0u; row < h; row++) {
        set_bkg_tiles(x, (UINT8)(y + row), w, 1u, battle_safe_attrs_row20);
    }
    VBK_REG = VBK_TILES;
}

static void battle_enemy_safe_hide_overlay_objs(void) {
    UINT8 i;
    for (i = 0u; i < BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_COUNT; i++) {
        move_sprite((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + i), 0u, 0u);
    }
}

static void battle_enemy_safe_origin_for_slot(UINT8 count, UINT8 slot, UINT8 size_kind, UINT8 *x, UINT8 *y) {
    if (size_kind == BATTLE_ENEMY_SIZE_S) {
        *x = (UINT8)(2u + (UINT8)(slot % 3u) * 6u);
        *y = (slot < 3u) ? BATTLE_ENEMY_BG_Y : (UINT8)(BATTLE_ENEMY_BG_Y + 3u);
        return;
    }
    if (size_kind == BATTLE_ENEMY_SIZE_L) {
        *x = 1u;
        *y = BATTLE_ENEMY_BG_Y;
        return;
    }
    if (count <= 1u) *x = 8u;
    else if (count == 2u) *x = (slot == 0u) ? 4u : 12u;
    else {
        if (slot == 0u) *x = 1u;
        else if (slot == 1u) *x = 8u;
        else *x = 15u;
    }
    *y = BATTLE_ENEMY_BG_Y;
}

static UINT8 battle_enemy_safe_find_or_add_kind(UINT8 kind, UINT8 *unique_count) {
    UINT8 i;
    for (i = 0u; i < *unique_count; i++) {
        if (battle_safe_unique_kinds[i] == kind) return i;
    }
    if (*unique_count >= 3u) return 0u;
    battle_safe_unique_kinds[*unique_count] = kind;
    *unique_count = (UINT8)(*unique_count + 1u);
    return (UINT8)(*unique_count - 1u);
}

static void battle_enemy_safe_load_sm_tiles(UINT8 count, const UINT8 *sprite_kinds, const UINT8 *size_kinds, const UINT8 *alive_flags) {
    UINT8 i;
    UINT8 slot;
    UINT8 unique_count;
    UINT8 kind;
    for (i = 0u; i < 14u; i++) battle_safe_kind_slot[i] = 0u;
    battle_safe_unique_kinds[0u] = 0u;
    battle_safe_unique_kinds[1u] = 0u;
    battle_safe_unique_kinds[2u] = 0u;
    unique_count = 0u;

    for (i = 0u; i < count; i++) {
        if (!alive_flags[i]) continue;
        if (size_kinds[i] == BATTLE_ENEMY_SIZE_L) continue;
        kind = sprite_kinds[i];
        if (kind >= BATTLE_ENEMY_ART_DRAGON_FIRST) kind = BATTLE_ENEMY_ART_BEAST;
        slot = battle_enemy_safe_find_or_add_kind(kind, &unique_count);
        if (kind < 14u) battle_safe_kind_slot[kind] = slot;
    }

    for (i = 0u; i < unique_count; i++) {
        set_banked_bkg_data((UINT8)(BATTLE_ENEMY_BG_TILE_BASE + (UINT8)(i << 4)),
                            16u,
                            battle_enemy_safe_tile_source(battle_safe_unique_kinds[i]),
                            BANK(sprite_data_bank));
    }
}

static void battle_enemy_safe_fill_m_tiles(UINT8 base) {
    battle_safe_tiles_4x4[0u]  = (UINT8)(base + 0u);
    battle_safe_tiles_4x4[1u]  = (UINT8)(base + 2u);
    battle_safe_tiles_4x4[2u]  = (UINT8)(base + 4u);
    battle_safe_tiles_4x4[3u]  = (UINT8)(base + 6u);
    battle_safe_tiles_4x4[4u]  = (UINT8)(base + 1u);
    battle_safe_tiles_4x4[5u]  = (UINT8)(base + 3u);
    battle_safe_tiles_4x4[6u]  = (UINT8)(base + 5u);
    battle_safe_tiles_4x4[7u]  = (UINT8)(base + 7u);
    battle_safe_tiles_4x4[8u]  = (UINT8)(base + 8u);
    battle_safe_tiles_4x4[9u]  = (UINT8)(base + 10u);
    battle_safe_tiles_4x4[10u] = (UINT8)(base + 12u);
    battle_safe_tiles_4x4[11u] = (UINT8)(base + 14u);
    battle_safe_tiles_4x4[12u] = (UINT8)(base + 9u);
    battle_safe_tiles_4x4[13u] = (UINT8)(base + 11u);
    battle_safe_tiles_4x4[14u] = (UINT8)(base + 13u);
    battle_safe_tiles_4x4[15u] = (UINT8)(base + 15u);
}

static void battle_enemy_safe_draw_sm_slot(UINT8 count, UINT8 slot, UINT8 sprite_kind, UINT8 size_kind) {
    UINT8 x;
    UINT8 y;
    UINT8 mapped;
    UINT8 base;
    UINT8 attr;
    if (slot >= 6u) return;
    if (sprite_kind >= BATTLE_ENEMY_ART_DRAGON_FIRST) sprite_kind = BATTLE_ENEMY_ART_BEAST;
    mapped = (sprite_kind < 14u) ? battle_safe_kind_slot[sprite_kind] : 0u;
    base = (UINT8)(BATTLE_ENEMY_BG_TILE_BASE + (UINT8)(mapped << 4));
    attr = battle_enemy_safe_attr_for(sprite_kind, size_kind);
    battle_enemy_safe_origin_for_slot(count, slot, size_kind, &x, &y);

    if (size_kind == BATTLE_ENEMY_SIZE_S) {
        battle_safe_tiles_4x4[0u] = (UINT8)(base + 0u);
        battle_safe_tiles_4x4[1u] = (UINT8)(base + 2u);
        battle_safe_tiles_4x4[2u] = (UINT8)(base + 1u);
        battle_safe_tiles_4x4[3u] = (UINT8)(base + 3u);
        VBK_REG = VBK_TILES;
        set_bkg_tiles(x, y, 2u, 2u, battle_safe_tiles_4x4);
        battle_enemy_safe_set_attr_rect20(x, y, 2u, 2u, attr);
        return;
    }

    battle_enemy_safe_fill_m_tiles(base);
    VBK_REG = VBK_TILES;
    set_bkg_tiles(x, y, 4u, 4u, battle_safe_tiles_4x4);
    battle_enemy_safe_set_attr_rect20(x, y, 4u, 4u, attr);
}

static void battle_enemy_safe_draw_tile_rows(UINT8 x, UINT8 y, UINT8 cols, UINT8 rows, UINT8 attr) {
    UINT8 row;
    UINT8 col;
    UINT8 idx;
    idx = 0u;
    if (cols > 20u) cols = 20u;
    for (row = 0u; row < rows; row++) {
        for (col = 0u; col < cols; col++, idx++) {
            battle_safe_tiles_row20[col] = (UINT8)(BATTLE_ENEMY_BG_TILE_BASE + idx);
            battle_safe_attrs_row20[col] = attr;
        }
        VBK_REG = VBK_TILES;
        set_bkg_tiles(x, (UINT8)(y + row), cols, 1u, battle_safe_tiles_row20);
        VBK_REG = VBK_ATTRIBUTES;
        set_bkg_tiles(x, (UINT8)(y + row), cols, 1u, battle_safe_attrs_row20);
        VBK_REG = VBK_TILES;
    }
}

static void battle_enemy_safe_draw_l(UINT8 sprite_kind) {
    if (sprite_kind == BATTLE_ENEMY_ART_TOWER_L) {
        battle_enemy_tower_l_load_tiles_bank1(BATTLE_ENEMY_BG_TILE_BASE);
        battle_enemy_tower_l_draw_masked(4u, 0u, BATTLE_ENEMY_BG_TILE_BASE, BATTLE_SAFE_ENEMY_ATTR_GOLEM_L);
        return;
    }

    if (sprite_kind == BATTLE_ENEMY_ART_WARMACHINE_L) {
        VBK_REG = VBK_TILES;
        set_banked_bkg_data(BATTLE_ENEMY_BG_TILE_BASE, 48u, battle_enemy_tiles_warmachine_l, BANK(sprite_data_bank));
        battle_enemy_safe_draw_tile_rows(4u, BATTLE_ENEMY_BG_Y, 12u, 4u, BATTLE_SAFE_ENEMY_ATTR_WARMACHINE);
        return;
    }

    if (sprite_kind >= BATTLE_ENEMY_ART_DRAGON_FIRST && sprite_kind <= BATTLE_ENEMY_ART_DRAGON_LAST) {
        VBK_REG = 1u;
        set_banked_bkg_data(BATTLE_ENEMY_BG_TILE_BASE, 108u, battle_enemy_tiles_dragon_l, BANK(sprite_data_bank));
        VBK_REG = VBK_TILES;
        battle_enemy_safe_draw_tile_rows(1u, BATTLE_ENEMY_BG_Y, 18u, 6u, battle_enemy_safe_attr_for(sprite_kind, BATTLE_ENEMY_SIZE_L));
        return;
    }

    VBK_REG = 1u;
    set_banked_bkg_data(BATTLE_ENEMY_BG_TILE_BASE, 90u, battle_enemy_tiles_golem_l, BANK(sprite_data_bank));
    VBK_REG = VBK_TILES;
    battle_enemy_safe_draw_tile_rows(1u, BATTLE_ENEMY_BG_Y, 18u, 5u, BATTLE_SAFE_ENEMY_ATTR_GOLEM_L);
}


/* -------------------------------------------------------------------------
 * rpg563 safe overlay OBJ restore
 * -------------------------------------------------------------------------
 * The old overlay OBJ path in sprites.c is not called from battle render
 * anymore.  This Bank31 copy restores the visible overlay behavior while
 * keeping Bank0 as a dispatcher and loading OBJ tile data from sprite_data_bank
 * with set_banked_sprite_data().
 */
static const UINT8 battle_safe_overlay_skeleton_props[8u] = {0u,0u,0u,0u,0u,0u,1u,1u};
static const UINT8 battle_safe_overlay_mimic_props[8u] = {
    BATTLE_SAFE_ENEMY_ATTR_MIMIC, BATTLE_SAFE_ENEMY_ATTR_MIMIC, BATTLE_SAFE_ENEMY_ATTR_MIMIC, BATTLE_SAFE_ENEMY_ATTR_MIMIC,
    1u, 1u, 1u, BATTLE_BG_PAL_EXTRA2
};
static const UINT8 battle_safe_overlay_plant_eye_props[8u] = {
    BATTLE_SAFE_PLANT_EYE_OBJ_LEAF, BATTLE_SAFE_PLANT_EYE_OBJ_LEAF, BATTLE_SAFE_PLANT_EYE_OBJ_LEAF, BATTLE_SAFE_PLANT_EYE_OBJ_LEAF,
    BATTLE_SAFE_PLANT_EYE_OBJ_LEAF, BATTLE_SAFE_PLANT_EYE_OBJ_ROOT, BATTLE_SAFE_PLANT_EYE_OBJ_ROOT, BATTLE_SAFE_PLANT_EYE_OBJ_ROOT
};
static const UINT8 battle_safe_overlay_plant_gaze_props[8u] = {
    BATTLE_SAFE_PLANT_GAZE_OBJ_LEAF, BATTLE_SAFE_PLANT_GAZE_OBJ_LEAF, BATTLE_SAFE_PLANT_GAZE_OBJ_LEAF, BATTLE_SAFE_PLANT_GAZE_OBJ_LEAF,
    BATTLE_SAFE_PLANT_GAZE_OBJ_LEAF, BATTLE_SAFE_PLANT_GAZE_OBJ_ROOT, BATTLE_SAFE_PLANT_GAZE_OBJ_ROOT, BATTLE_SAFE_PLANT_GAZE_OBJ_ROOT
};
static const UINT8 battle_safe_overlay_evil_eye_props[8u] = {
    BATTLE_SAFE_EVIL_EYE_OBJ_LEAF, BATTLE_SAFE_EVIL_EYE_OBJ_LEAF, BATTLE_SAFE_EVIL_EYE_OBJ_LEAF, BATTLE_SAFE_EVIL_EYE_OBJ_LEAF,
    BATTLE_SAFE_EVIL_EYE_OBJ_LEAF, BATTLE_SAFE_EVIL_EYE_OBJ_ROOT, BATTLE_SAFE_EVIL_EYE_OBJ_ROOT, BATTLE_SAFE_EVIL_EYE_OBJ_ROOT
};

static void battle_enemy_safe_overlay_load_tiles_for_formation(UINT8 count, const UINT8 *sprite_kinds, const UINT8 *size_kinds) {
    UINT8 i;
    UINT8 overlay_kind;
    const unsigned char *src;
    const UINT8 *props;

    overlay_kind = 0xFFu;
    src = 0;
    props = battle_safe_overlay_skeleton_props;

    for (i = 0u; i < count; i++) {
        if (size_kinds[i] == BATTLE_ENEMY_SIZE_L &&
            sprite_kinds[i] >= BATTLE_ENEMY_ART_DRAGON_FIRST &&
            sprite_kinds[i] <= BATTLE_ENEMY_ART_DRAGON_LAST) {
            overlay_kind = BATTLE_ENEMY_ART_DRAGON_RED;
            break;
        }
        if (size_kinds[i] != BATTLE_ENEMY_SIZE_M) continue;
        if (sprite_kinds[i] == BATTLE_ENEMY_ART_MIMIC) { overlay_kind = BATTLE_ENEMY_ART_MIMIC; break; }
        if (sprite_kinds[i] == BATTLE_ENEMY_ART_SKELETON) { overlay_kind = BATTLE_ENEMY_ART_SKELETON; break; }
        if (sprite_kinds[i] == BATTLE_ENEMY_ART_PLANT_EYE) { overlay_kind = BATTLE_ENEMY_ART_PLANT_EYE; break; }
        if (sprite_kinds[i] == BATTLE_ENEMY_ART_PLANT_GAZE) { overlay_kind = BATTLE_ENEMY_ART_PLANT_GAZE; break; }
        if (sprite_kinds[i] == BATTLE_ENEMY_ART_EVIL_EYE) { overlay_kind = BATTLE_ENEMY_ART_EVIL_EYE; break; }
    }

    if (overlay_kind == BATTLE_ENEMY_ART_MIMIC) {
        src = battle_enemy_overlay_tiles_mimic;
        props = battle_safe_overlay_mimic_props;
    } else if (overlay_kind == BATTLE_ENEMY_ART_SKELETON) {
        src = battle_enemy_overlay_tiles_skeleton;
        props = battle_safe_overlay_skeleton_props;
    } else if (overlay_kind == BATTLE_ENEMY_ART_PLANT_EYE) {
        src = battle_enemy_overlay_tiles_plant_eye;
        props = battle_safe_overlay_plant_eye_props;
    } else if (overlay_kind == BATTLE_ENEMY_ART_PLANT_GAZE) {
        src = battle_enemy_overlay_tiles_plant_gaze;
        props = battle_safe_overlay_plant_gaze_props;
    } else if (overlay_kind == BATTLE_ENEMY_ART_EVIL_EYE) {
        src = battle_enemy_overlay_tiles_plant_eye;
        props = battle_safe_overlay_evil_eye_props;
    } else if (overlay_kind == BATTLE_ENEMY_ART_DRAGON_RED) {
        src = battle_enemy_overlay_tiles_dragon_flame;
        props = battle_safe_overlay_evil_eye_props;
    }

    if (src) {
        set_banked_sprite_data(BATTLE_SAFE_ENEMY_OVERLAY_TILE_BASE, 16u, src, BANK(sprite_data_bank));
    }

    for (i = 0u; i < BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_COUNT; i++) {
        set_sprite_prop((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + i), props[i]);
        set_sprite_tile((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + i),
                        (UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_TILE_BASE + (UINT8)(i << 1)));
    }
    battle_enemy_safe_hide_overlay_objs();
}

static void battle_enemy_safe_overlay_draw_mimic_fullsize(UINT8 x, UINT8 y) {
    static const INT8 off_x[8u] = {0, 8, 16, 24, -8, 32, -8, 32};
    static const INT8 off_y[8u] = {-8, -8, -8, -8, 8, 8, 24, 24};
    UINT8 i;
    UINT8 px;
    UINT8 py;
    px = (UINT8)(x << 3);
    py = (UINT8)(y << 3);
    for (i = 0u; i < 8u; i++) {
        move_sprite((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + i),
                    (UINT8)(px + off_x[i] + 8),
                    (UINT8)(py + off_y[i] + 16));
    }
}

static void battle_enemy_safe_overlay_draw_skeleton(UINT8 x, UINT8 y) {
    static const UINT8 block_x[8u] = {0u, 8u, 16u, 24u, 32u, 32u, 0u, 8u};
    static const UINT8 block_y[8u] = {0u, 0u, 0u, 0u, 0u, 16u, 8u, 8u};
    UINT8 i;
    UINT8 px;
    UINT8 py;
    px = (UINT8)(x << 3);
    py = (UINT8)(y << 3);
    for (i = 0u; i < 8u; i++) {
        move_sprite((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + i),
                    (UINT8)(px + block_x[i] + 8u),
                    (UINT8)(py + block_y[i] + 13u));
    }
}

static void battle_enemy_safe_overlay_draw_plant_eye(UINT8 x, UINT8 y) {
    static const INT8 off_x[8u] = {-8, 0, 8, 16, 32, 8, 16, 24};
    static const INT8 off_y[8u] = {-7, -7, -7, -7, -7, 25, 25, 25};
    UINT8 i;
    UINT8 px;
    UINT8 py;
    px = (UINT8)(x << 3);
    py = (UINT8)(y << 3);
    for (i = 0u; i < 8u; i++) {
        move_sprite((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + i),
                    (UINT8)(px + off_x[i] + 8),
                    (UINT8)(py + off_y[i] + 16));
    }
}

static const UINT8 *battle_enemy_safe_overlay_props_for_eye(UINT8 kind) {
    if (kind == BATTLE_ENEMY_ART_PLANT_GAZE) return battle_safe_overlay_plant_gaze_props;
    if (kind == BATTLE_ENEMY_ART_EVIL_EYE) return battle_safe_overlay_evil_eye_props;
    return battle_safe_overlay_plant_eye_props;
}

static void battle_enemy_safe_overlay_draw_plant_pair_one(UINT8 oam_base, UINT8 kind, UINT8 x, UINT8 y) {
    static const UINT8 block_id[4u] = {0u, 4u, 5u, 7u};
    static const INT8 off_x4[4u] = {-8, 32, 8, 24};
    static const INT8 off_y4[4u] = {-7, -7, 25, 25};
    UINT8 i;
    UINT8 px;
    UINT8 py;
    const UINT8 *props;
    props = battle_enemy_safe_overlay_props_for_eye(kind);
    px = (UINT8)(x << 3);
    py = (UINT8)(y << 3);

    for (i = 0u; i < 4u; i++) {
        set_sprite_prop((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + oam_base + i), props[block_id[i]]);
        set_sprite_tile((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + oam_base + i),
                        (UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_TILE_BASE + (UINT8)(block_id[i] << 1)));
        move_sprite((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + oam_base + i),
                    (UINT8)(px + off_x4[i] + 8),
                    (UINT8)(py + off_y4[i] + 16));
    }
}

static void battle_enemy_safe_overlay_draw_dragon(void) {
    UINT8 i;
    static const UINT8 dragon_ov_x[8u] = {56u, 64u, 72u, 16u, 24u, 32u, 40u, 64u};
    static const UINT8 dragon_ov_y[8u] = {16u, 16u, 16u, 32u, 32u, 32u, 32u, 32u};
    for (i = 0u; i < 8u; i++) {
        move_sprite((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + i),
                    (UINT8)(dragon_ov_x[i] + 16u),
                    (UINT8)(dragon_ov_y[i] + 64u));
    }
}

static void battle_enemy_safe_overlay_draw_all_sized(UINT8 count, const UINT8 *sprite_kinds, const UINT8 *size_kinds, const UINT8 *alive_flags) {
    UINT8 i;
    UINT8 first_plant;
    UINT8 second_plant;
    UINT8 third_plant;
    UINT8 x;
    UINT8 y;

    for (i = 0u; i < count; i++) {
        if (alive_flags[i] &&
            size_kinds[i] == BATTLE_ENEMY_SIZE_L &&
            sprite_kinds[i] >= BATTLE_ENEMY_ART_DRAGON_FIRST &&
            sprite_kinds[i] <= BATTLE_ENEMY_ART_DRAGON_LAST) {
            battle_enemy_safe_hide_overlay_objs();
            battle_enemy_safe_overlay_draw_dragon();
            return;
        }
    }

    battle_enemy_safe_hide_overlay_objs();

    first_plant = 0xFFu;
    second_plant = 0xFFu;
    third_plant = 0xFFu;

    for (i = 0u; i < count; i++) {
        if (!alive_flags[i]) continue;
        if (size_kinds[i] != BATTLE_ENEMY_SIZE_M) continue;
        if (sprite_kinds[i] != BATTLE_ENEMY_ART_PLANT_EYE &&
            sprite_kinds[i] != BATTLE_ENEMY_ART_PLANT_GAZE &&
            sprite_kinds[i] != BATTLE_ENEMY_ART_EVIL_EYE) continue;
        if (first_plant == 0xFFu) first_plant = i;
        else if (second_plant == 0xFFu) second_plant = i;
        else { third_plant = i; break; }
    }

    if (second_plant != 0xFFu) {
        if (third_plant != 0xFFu) {
            static const UINT8 trio_block_id[3u][2u] = {
                {0u, 5u},
                {0u, 4u},
                {4u, 7u}
            };
            static const INT8 trio_off_x[8u] = {-8, 8, -8, 32, 32, 24, 0, 0};
            static const INT8 trio_off_y[8u] = {-5, 24, -5, -5, -5, 24, 0, 0};
            UINT8 slot_idx;
            UINT8 plant_slots[3u];
            UINT8 base_oam;
            UINT8 block;
            const UINT8 *props_local;
            UINT8 px;
            UINT8 py;

            plant_slots[0u] = first_plant;
            plant_slots[1u] = second_plant;
            plant_slots[2u] = third_plant;

            for (slot_idx = 0u; slot_idx < 3u; slot_idx++) {
                props_local = battle_enemy_safe_overlay_props_for_eye(sprite_kinds[plant_slots[slot_idx]]);
                battle_enemy_safe_origin_for_slot(count, plant_slots[slot_idx], size_kinds[plant_slots[slot_idx]], &x, &y);
                px = (UINT8)(x << 3);
                py = (UINT8)(y << 3);
                base_oam = (UINT8)(slot_idx << 1);
                for (i = 0u; i < 2u; i++) {
                    block = trio_block_id[slot_idx][i];
                    set_sprite_prop((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + base_oam + i), props_local[block]);
                    set_sprite_tile((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + base_oam + i),
                                    (UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_TILE_BASE + (UINT8)(block << 1)));
                    move_sprite((UINT8)(BATTLE_SAFE_ENEMY_OVERLAY_SPRITE_BASE + base_oam + i),
                                (UINT8)(px + trio_off_x[(slot_idx << 1) + i] + 8),
                                (UINT8)(py + trio_off_y[(slot_idx << 1) + i] + 16));
                }
            }
            return;
        }

        battle_enemy_safe_origin_for_slot(count, first_plant, size_kinds[first_plant], &x, &y);
        battle_enemy_safe_overlay_draw_plant_pair_one(0u, sprite_kinds[first_plant], x, y);
        battle_enemy_safe_origin_for_slot(count, second_plant, size_kinds[second_plant], &x, &y);
        battle_enemy_safe_overlay_draw_plant_pair_one(4u, sprite_kinds[second_plant], x, y);
        return;
    }

    for (i = 0u; i < count; i++) {
        if (!alive_flags[i]) continue;
        if (size_kinds[i] != BATTLE_ENEMY_SIZE_M) continue;

        if (sprite_kinds[i] == BATTLE_ENEMY_ART_MIMIC) {
            battle_enemy_safe_origin_for_slot(count, i, size_kinds[i], &x, &y);
            battle_enemy_safe_overlay_draw_mimic_fullsize(x, y);
            return;
        }
        if (sprite_kinds[i] == BATTLE_ENEMY_ART_SKELETON) {
            battle_enemy_safe_origin_for_slot(count, i, size_kinds[i], &x, &y);
            battle_enemy_safe_overlay_draw_skeleton(x, y);
            return;
        }
        if (sprite_kinds[i] == BATTLE_ENEMY_ART_PLANT_EYE ||
            sprite_kinds[i] == BATTLE_ENEMY_ART_PLANT_GAZE ||
            sprite_kinds[i] == BATTLE_ENEMY_ART_EVIL_EYE) {
            battle_enemy_safe_origin_for_slot(count, i, size_kinds[i], &x, &y);
            battle_enemy_safe_overlay_draw_plant_eye(x, y);
            return;
        }
    }
}


void battle_enemy_safe_runtime_draw_formation(UINT8 count, const UINT8 *sprite_kinds, const UINT8 *size_kinds, const UINT8 *alive_flags) BANKED {
    UINT8 i;

    if (count > 6u) count = 6u;
    battle_enemy_safe_hide_overlay_objs();
    battle_enemy_safe_clear_rect(0u, 5u, 20u, 8u);
    if (count == 0u) return;

    battle_enemy_safe_overlay_load_tiles_for_formation(count, sprite_kinds, size_kinds);

    for (i = 0u; i < count; i++) {
        if (alive_flags[i] && size_kinds[i] == BATTLE_ENEMY_SIZE_L) {
            battle_enemy_safe_draw_l(sprite_kinds[i]);
            battle_enemy_safe_overlay_draw_all_sized(count, sprite_kinds, size_kinds, alive_flags);
            return;
        }
    }

    battle_enemy_safe_load_sm_tiles(count, sprite_kinds, size_kinds, alive_flags);
    for (i = 0u; i < count; i++) {
        if (!alive_flags[i]) continue;
        battle_enemy_safe_draw_sm_slot(count, i, sprite_kinds[i], size_kinds[i]);
    }
    battle_enemy_safe_overlay_draw_all_sized(count, sprite_kinds, size_kinds, alive_flags);
}

/* rpg616: keep Bank31 limited to enemy art formation drawing.
 *
 * rpg615 restored the previous BG enemy art, but this file still contained
 * experimental UI/state helpers from rpg584/rpg599/rpg601/rpg603/rpg604.
 * Those helpers referenced main.c battle globals which are intentionally
 * static, so ASlink reported undefined symbols such as _enemy_battles and
 * _battle_message_text.
 *
 * For the safe enemy restore branch, main.c continues to own battle names,
 * message area, cursor origin, and window reset. Bank31 only receives the
 * current formation arrays through battle_enemy_safe_runtime_draw_formation().
 */
