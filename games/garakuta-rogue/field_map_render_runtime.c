#pragma bank 19

#include <gb/gb.h>
#include <gb/hardware.h>
#include <gb/cgb.h>
#include "field_map_render_runtime.h"
#include "world_biome_tiles.h"
#include "field_feature_runtime.h"
#include "map_data.h"
#include "sprites.h"
#include "banked_graphics.h"
#include "field_debug_runtime.h"
#include "world_map_runtime.h"
#include "world_chunk_data.h"
#include "audio.h"
#include "jpfont.h"
#include "scenario_interior.h"
#include "scenario_transition_tiles.h"
#include "garakuta_dungeon_runtime.h"

BANKREF(field_map_render_runtime_bank)

#ifndef FIELD_WORLD_STREAMING
#define FIELD_WORLD_STREAMING 1
#endif

/* rpg641: stream cache priming reads player position without adding Bank0 calls. */
extern UINT8 player_tx;
extern UINT8 player_ty;
/* V018: current_area is owned by main.c (Bank 0).  The banked field renderer
 * only reads it to select the Garakuta fast path; declare the shared state
 * explicitly instead of relying on an implicit identifier. */
extern UINT8 current_area;
BANKREF_EXTERN(sprite_data_bank)
extern UINT8 event_flags[];
extern UINT8 event_editor_flags[];

/*
 * rpg222:
 * The heavy field BG renderer was moved out of Bank 0.
 *
 * Keep in Bank 0:
 * - player/camera/OAM state
 * - main loop
 * - tiny draw_object_map() bridge
 *
 * Move here:
 * - 32x32 BG buffer construction
 * - object-kind -> metatile mapping
 * - area-specific overlay tile loading
 *
 * Future map growth rule:
 * - Add new object kind rendering here or in further banked render tables.
 * - Do not grow main.c draw logic.
 */

#define FIELD_MAP16_W 16u
#define FIELD_MAP16_H 16u
#define MAP16_W FIELD_MAP16_W
#define MAP16_H FIELD_MAP16_H

#define BG_DRAW_W 32u
#define BG_DRAW_H 32u
#define DRAW_MAP16_W MAP16_W
#define DRAW_MAP16_H MAP16_H

#define MAP_TILE_BASE    91u
#define MAP_TILE_FLOOR   (MAP_TILE_BASE + 0u)
#define MAP_TILE_WALL_TL (MAP_TILE_BASE + 1u)
#define MAP_TILE_WALL_TR (MAP_TILE_BASE + 2u)
#define MAP_TILE_WALL_BL (MAP_TILE_BASE + 3u)
#define MAP_TILE_WALL_BR (MAP_TILE_BASE + 4u)
#define MAP_TILE_CAP_TL  (MAP_TILE_BASE + 5u)
#define MAP_TILE_CAP_TR  (MAP_TILE_BASE + 6u)
#define MAP_TILE_CAP_BL  (MAP_TILE_BASE + 7u)
#define MAP_TILE_CAP_BR  (MAP_TILE_BASE + 8u)
#define MAP_TILE_TOWN_TL (MAP_TILE_BASE + 9u)
#define MAP_TILE_TOWN_TR (MAP_TILE_BASE + 10u)
#define MAP_TILE_TOWN_BL (MAP_TILE_BASE + 11u)
#define MAP_TILE_TOWN_BR (MAP_TILE_BASE + 12u)
#define MAP_TILE_FOREST_TL (MAP_TILE_BASE + 13u)
#define MAP_TILE_FOREST_TR (MAP_TILE_BASE + 14u)
#define MAP_TILE_FOREST_BL (MAP_TILE_BASE + 15u)
#define MAP_TILE_FOREST_BR (MAP_TILE_BASE + 16u)
#define MAP_TILE_DUNGEON_WALL_TL (MAP_TILE_BASE + 17u)
#define MAP_TILE_DUNGEON_WALL_TR (MAP_TILE_BASE + 18u)
#define MAP_TILE_DUNGEON_WALL_BL (MAP_TILE_BASE + 19u)
#define MAP_TILE_DUNGEON_WALL_BR (MAP_TILE_BASE + 20u)
#define MAP_TILE_DUNGEON_PIT_TL  (MAP_TILE_BASE + 21u)
#define MAP_TILE_DUNGEON_PIT_TR  (MAP_TILE_BASE + 22u)
#define MAP_TILE_DUNGEON_PIT_BL  (MAP_TILE_BASE + 23u)
#define MAP_TILE_DUNGEON_PIT_BR  (MAP_TILE_BASE + 24u)
#define MAP_TILE_CHEST_TL (MAP_TILE_BASE + 25u)
#define MAP_TILE_CHEST_TR (MAP_TILE_BASE + 26u)
#define MAP_TILE_CHEST_BL (MAP_TILE_BASE + 27u)
#define MAP_TILE_CHEST_BR (MAP_TILE_BASE + 28u)
#define MAP_TILE_CAVE_TL (MAP_TILE_BASE + 29u)
#define MAP_TILE_CAVE_TR (MAP_TILE_BASE + 30u)
#define MAP_TILE_CAVE_BL (MAP_TILE_BASE + 31u)
#define MAP_TILE_CAVE_BR (MAP_TILE_BASE + 32u)
#define MAP_TILE_TOWN_LOWER_TL (MAP_TILE_BASE + 33u)
#define MAP_TILE_TOWN_LOWER_TR (MAP_TILE_BASE + 34u)
#define MAP_TILE_TOWN_LOWER_BL (MAP_TILE_BASE + 35u)
#define MAP_TILE_TOWN_LOWER_BR (MAP_TILE_BASE + 36u)
#define MAP_TILE_SHORE_LEFT_TL (MAP_TILE_BASE + 37u)
#define MAP_TILE_SHORE_LEFT_TR (MAP_TILE_BASE + 38u)
#define MAP_TILE_SHORE_LEFT_BL (MAP_TILE_BASE + 39u)
#define MAP_TILE_SHORE_LEFT_BR (MAP_TILE_BASE + 40u)
#define MAP_TILE_SHORE_TOP_TL (MAP_TILE_BASE + 41u)
#define MAP_TILE_SHORE_TOP_TR (MAP_TILE_BASE + 42u)
#define MAP_TILE_SHORE_TOP_BL (MAP_TILE_BASE + 43u)
#define MAP_TILE_SHORE_TOP_BR (MAP_TILE_BASE + 44u)
#define MAP_TILE_SHORE_BOTTOM_TL (MAP_TILE_BASE + 45u)
#define MAP_TILE_SHORE_BOTTOM_TR (MAP_TILE_BASE + 46u)
#define MAP_TILE_SHORE_BOTTOM_BL (MAP_TILE_BASE + 47u)
#define MAP_TILE_SHORE_BOTTOM_BR (MAP_TILE_BASE + 48u)
#define MAP_TILE_SEA_FULL_TL (MAP_TILE_BASE + 49u)
#define MAP_TILE_SEA_FULL_TR (MAP_TILE_BASE + 50u)
#define MAP_TILE_SEA_FULL_BL (MAP_TILE_BASE + 51u)
#define MAP_TILE_SEA_FULL_BR (MAP_TILE_BASE + 52u)
#define MAP_TILE_VBRIDGE_TL (MAP_TILE_BASE + 53u)
#define MAP_TILE_VBRIDGE_TR (MAP_TILE_BASE + 54u)
#define MAP_TILE_VBRIDGE_BL (MAP_TILE_BASE + 55u)
#define MAP_TILE_VBRIDGE_BR (MAP_TILE_BASE + 56u)
#define MAP_TILE_CORNER_DR_TL (MAP_TILE_BASE + 57u)
#define MAP_TILE_CORNER_DR_TR (MAP_TILE_BASE + 58u)
#define MAP_TILE_CORNER_DR_BL (MAP_TILE_BASE + 59u)
#define MAP_TILE_CORNER_DR_BR (MAP_TILE_BASE + 60u)
#define MAP_TILE_CORNER_DL_TL (MAP_TILE_BASE + 61u)
#define MAP_TILE_CORNER_DL_TR (MAP_TILE_BASE + 62u)
#define MAP_TILE_CORNER_DL_BL (MAP_TILE_BASE + 63u)
#define MAP_TILE_CORNER_DL_BR (MAP_TILE_BASE + 64u)
#define MAP_TILE_CORNER_UR_TL (MAP_TILE_BASE + 65u)
#define MAP_TILE_CORNER_UR_TR (MAP_TILE_BASE + 66u)
#define MAP_TILE_CORNER_UR_BL (MAP_TILE_BASE + 67u)
#define MAP_TILE_CORNER_UR_BR (MAP_TILE_BASE + 68u)
#define MAP_TILE_CORNER_UL_TL (MAP_TILE_BASE + 69u)
#define MAP_TILE_CORNER_UL_TR (MAP_TILE_BASE + 70u)
#define MAP_TILE_CORNER_UL_BL (MAP_TILE_BASE + 71u)
#define MAP_TILE_CORNER_UL_BR (MAP_TILE_BASE + 72u)
#define MAP_TILE_LAND_CORNER_UL_TL (MAP_TILE_BASE + 73u)
#define MAP_TILE_LAND_CORNER_UL_TR (MAP_TILE_BASE + 74u)
#define MAP_TILE_LAND_CORNER_UL_BL (MAP_TILE_BASE + 75u)
#define MAP_TILE_LAND_CORNER_UL_BR (MAP_TILE_BASE + 76u)
#define MAP_TILE_LAND_CORNER_DL_TL (MAP_TILE_BASE + 77u)
#define MAP_TILE_LAND_CORNER_DL_TR (MAP_TILE_BASE + 78u)
#define MAP_TILE_LAND_CORNER_DL_BL (MAP_TILE_BASE + 79u)
#define MAP_TILE_LAND_CORNER_DL_BR (MAP_TILE_BASE + 80u)
#define MAP_TILE_LAND_CORNER_DR_TL (MAP_TILE_BASE + 81u)
#define MAP_TILE_LAND_CORNER_DR_TR (MAP_TILE_BASE + 82u)
#define MAP_TILE_LAND_CORNER_DR_BL (MAP_TILE_BASE + 83u)
#define MAP_TILE_LAND_CORNER_DR_BR (MAP_TILE_BASE + 84u)
#define MAP_TILE_LAND_CORNER_UR_TL (MAP_TILE_BASE + 85u)
#define MAP_TILE_LAND_CORNER_UR_TR (MAP_TILE_BASE + 86u)
#define MAP_TILE_LAND_CORNER_UR_BL (MAP_TILE_BASE + 87u)
#define MAP_TILE_LAND_CORNER_UR_BR (MAP_TILE_BASE + 88u)
#define MAP_TILE_LAST MAP_TILE_LAND_CORNER_UR_BR

/* rpg807: all field patterns stored in BG VRAM bank 0 must stop before the
 * Japanese glyph cache.  Biomes are the only high IDs and live in bank 1. */
#if MAP_TILE_LAST >= JP_TILE_BASE
#error "field BG tile range overlaps JP font cache"
#endif

#define MAP_TILE_OPEN_FIELD_TL MAP_TILE_DUNGEON_WALL_TL
#define MAP_TILE_OPEN_FIELD_TR MAP_TILE_DUNGEON_WALL_TR
#define MAP_TILE_OPEN_FIELD_BL MAP_TILE_DUNGEON_WALL_BL
#define MAP_TILE_OPEN_FIELD_BR MAP_TILE_DUNGEON_WALL_BR
#define MAP_TILE_OPEN_DUNGEON_TL MAP_TILE_TOWN_LOWER_TL
#define MAP_TILE_OPEN_DUNGEON_TR MAP_TILE_TOWN_LOWER_TR
#define MAP_TILE_OPEN_DUNGEON_BL MAP_TILE_TOWN_LOWER_BL
#define MAP_TILE_OPEN_DUNGEON_BR MAP_TILE_TOWN_LOWER_BR


#define FOREST_BG_X 6u
#define FOREST_BG_Y 5u

/* rpg465: object kind meanings are kept explicit so water, cave entrances,
 * bridges, and 32x16 town markers do not accidentally share one display route.
 */
#define FIELD_KIND_FLOOR 0u
#define FIELD_KIND_WALL 1u
#define FIELD_KIND_ROCK 2u
#define FIELD_KIND_TOWN_MARKER 3u
#define FIELD_KIND_CHEST 4u
#define FIELD_KIND_HAZARD 5u
#define FIELD_KIND_WATER 6u
#define FIELD_KIND_FOREST 7u
#define FIELD_KIND_MOUNTAIN 8u
#define FIELD_KIND_CHEST_ALT 9u
#define FIELD_KIND_CAVE_ENTRANCE 10u
#define FIELD_KIND_BRIDGE 11u
#define FIELD_KIND_WATER_LEFT 12u
#define FIELD_KIND_WATER_TOP 13u
#define FIELD_KIND_WATER_BOTTOM 14u
#define FIELD_KIND_WATER_FULL 15u
#define FIELD_KIND_BRIDGE_V 16u
#define FIELD_KIND_WATER_CORNER_DR 17u
#define FIELD_KIND_WATER_CORNER_DL 18u
#define FIELD_KIND_WATER_CORNER_UR 19u
#define FIELD_KIND_WATER_CORNER_UL 20u
#define FIELD_KIND_LAND_CORNER_UL 21u
#define FIELD_KIND_LAND_CORNER_DL 22u
#define FIELD_KIND_LAND_CORNER_DR 23u
#define FIELD_KIND_LAND_CORNER_UR 24u
#define FIELD_KIND_SNOW 25u
#define FIELD_KIND_ICE 26u
#define FIELD_KIND_DESERT 27u
#define FIELD_KIND_WASTELAND 28u
#define FIELD_KIND_LAVA 29u
#define FIELD_KIND_SAVE_POINT 30u
#define FIELD_KIND_KAMINOYAMA_LEFT 31u
#define FIELD_KIND_KAMINOYAMA_RIGHT 32u
#define FIELD_KIND_GARAKUTA_HERB 33u
#define FIELD_KIND_GARAKUTA_POTION 34u
#define FIELD_KIND_GARAKUTA_MANA 35u
#define FIELD_KIND_GARAKUTA_ANTIDOTE 36u

#define KAMINOYAMA_MARKER_WORLD_LEFT_X 121u
#define KAMINOYAMA_MARKER_WORLD_RIGHT_X 122u
#define KAMINOYAMA_MARKER_WORLD_Y 113u
#define KAMINOYAMA_MARKER_CHUNK_X 7u
#define KAMINOYAMA_MARKER_CHUNK_Y 7u
#define KAMINOYAMA_MARKER_LOCAL_LEFT_X 9u
#define KAMINOYAMA_MARKER_LOCAL_RIGHT_X 10u
#define KAMINOYAMA_MARKER_LOCAL_Y 1u


/* rpg264 CGB color pass:
 * Keep all new color work in this already-banked renderer so Bank 0 does not grow.
 * - BG/OBJ palette initialization is performed lazily from bank 19.
 * - BG attribute bytes are written through VRAM bank 1 (VBK_ATTRIBUTES).
 * - Tile pattern data remains in VRAM bank 0 for now.
 */
#ifndef VBK_TILES
#define VBK_TILES 0u
#endif
#ifndef VBK_ATTRIBUTES
#define VBK_ATTRIBUTES 1u
#endif

#define CGB_PAL_AUTOINC 0x80u
#define CGB_RGB5(r, g, b) ((UINT16)((r) | ((UINT16)(g) << 5) | ((UINT16)(b) << 10)))

#define CGB_ATTR_ROAD          0u
#define CGB_ATTR_GRASS         1u
#define CGB_ATTR_WALL          2u
#define CGB_ATTR_WATER         3u
#define CGB_ATTR_TOWN          4u
#define CGB_ATTR_WASTELAND     5u
#define CGB_ATTR_DESERT        6u
#define CGB_ATTR_LAVA          7u
#define CGB_ATTR_FOREST        CGB_ATTR_GRASS
#define CGB_ATTR_CHEST         CGB_ATTR_DESERT
#define CGB_ATTR_DARK          CGB_ATTR_WALL
#define CGB_ATTR_SNOW          CGB_ATTR_ROAD
#define CGB_ATTR_ICE           CGB_ATTR_ROAD

/* rpg439: chest palette variants use existing BG palettes safely.
 * yellow/red = CGB_ATTR_CHEST
 * blue       = CGB_ATTR_WATER
 * green      = CGB_ATTR_FOREST
 * black      = CGB_ATTR_DARK
 */
#define CGB_ATTR_CHEST_YELLOW CGB_ATTR_CHEST
#define CGB_ATTR_CHEST_BLUE   CGB_ATTR_WATER
#define CGB_ATTR_CHEST_GREEN  CGB_ATTR_FOREST
#define CGB_ATTR_CHEST_BLACK  CGB_ATTR_DARK

static UINT8 cgb_field_palette_ready;

static UINT8 renderer_force_field_chest_kind(UINT8 area, UINT8 x, UINT8 y, UINT8 kind);
static UINT8 renderer_force_field_special_kind(UINT8 area, UINT8 x, UINT8 y, UINT8 kind);
static UINT8 renderer_current_chunk_is_legacy_area(UINT8 area);

static UINT8 renderer_kind_is_water(UINT8 kind) {
    return (UINT8)(kind == FIELD_KIND_WATER || kind == FIELD_KIND_WATER_LEFT ||
                    kind == FIELD_KIND_WATER_TOP || kind == FIELD_KIND_WATER_BOTTOM ||
                    kind == FIELD_KIND_WATER_FULL ||
                    kind == FIELD_KIND_WATER_CORNER_DR || kind == FIELD_KIND_WATER_CORNER_DL ||
                    kind == FIELD_KIND_WATER_CORNER_UR || kind == FIELD_KIND_WATER_CORNER_UL);
}

static const UINT16 cgb_bg_palettes[8u * 4u] = {
    CGB_RGB5(31,31,28), CGB_RGB5(23,22,18), CGB_RGB5(13,13,12), CGB_RGB5(2,2,2),
    CGB_RGB5(0,22,2), CGB_RGB5(0,17,0), CGB_RGB5(0,10,0), CGB_RGB5(0,4,0),
    CGB_RGB5(0,22,2), CGB_RGB5(15,15,15), CGB_RGB5(8,8,9), CGB_RGB5(1,1,2),
    CGB_RGB5(31,31,31), CGB_RGB5(14,21,31), CGB_RGB5(2,8,31), CGB_RGB5(0,3,18),
    CGB_RGB5(31,31,31), CGB_RGB5(0,22,2), CGB_RGB5(20,15,0), CGB_RGB5(8,5,0),
    CGB_RGB5(24,18,10), CGB_RGB5(18,11,5), CGB_RGB5(11,6,2), CGB_RGB5(4,2,0),
    CGB_RGB5(31,27,16), CGB_RGB5(26,20,10), CGB_RGB5(18,11,4), CGB_RGB5(7,4,1),
    CGB_RGB5(31,22,2), CGB_RGB5(31,8,0), CGB_RGB5(18,1,0), CGB_RGB5(4,0,0)
};

static const UINT16 cgb_obj_palette0[4u] = {
    CGB_RGB5(31,31,31), CGB_RGB5(23,23,20), CGB_RGB5(11,10,9), CGB_RGB5(0,0,0)
};

static const UINT16 cgb_kaminoyama_palette[4u] = {
    CGB_RGB5(30,31,27), CGB_RGB5(20,29,17), CGB_RGB5(10,20,8), CGB_RGB5(2,7,2)
};

static void cgb_field_init_palettes_for_area(UINT8 area) {
    UINT8 i;
    UINT16 c;

    /* Battle/prologue/menu screens overwrite CGB palettes.  The old "once"
     * guard kept the field palette from being restored after the first battle,
     * so redraw the palette every time the field map is rebuilt.  Keep the
     * CPU speed switch guarded, because that only needs to happen once.
     */
    if (cgb_field_palette_ready == 0u) {
        cgb_field_palette_ready = 1u;
        cpu_fast();
    }

    BCPS_REG = CGB_PAL_AUTOINC;
    for (i = 0u; i < (UINT8)(8u * 4u); i++) {
        c = cgb_bg_palettes[i];
        BCPD_REG = (UINT8)c;
        BCPD_REG = (UINT8)(c >> 8);
    }

    if (area >= AREA_KAMINOYAMA && area <= AREA_KAMINOYAMA_LAST) {
        BCPS_REG = (UINT8)(CGB_PAL_AUTOINC | (UINT8)(CGB_ATTR_DARK << 3u));
        for (i = 0u; i < 4u; i++) {
            c = cgb_kaminoyama_palette[i];
            BCPD_REG = (UINT8)c;
            BCPD_REG = (UINT8)(c >> 8);
        }
    }

    OCPS_REG = CGB_PAL_AUTOINC;
    for (i = 0u; i < 4u; i++) {
        c = cgb_obj_palette0[i];
        OCPD_REG = (UINT8)c;
        OCPD_REG = (UINT8)(c >> 8);
    }
}

/* rpg437:
 * Pot and field tree overlay tiles are local to the banked field renderer.
 *
 * rpg426/rpg427 stored these in sprites.c (sprite/battle bank 3).  Battle still
 * froze even after rolling back dynamic chest code and main.c trims, so this
 * version removes the new field-only BG tile data from the battle/sprite bank.
 *
 * Towns load the pot art into MAP_TILE_FOREST_*.
 * Fields/ports load the tree art into MAP_TILE_FOREST_*.
 */
static const unsigned char field_pot_metatiles[4u * 16u] = {
    /* 0: pot TL */
    0x0F,0x0F, 0x30,0x30, 0x47,0x47, 0x4F,0x4F,
    0x47,0x47, 0x20,0x20, 0x10,0x18, 0x20,0x3F,
    /* 1: pot TR */
    0xE0,0xE0, 0x18,0x18, 0xC4,0xC4, 0xE4,0xE4,
    0xC4,0xC4, 0x08,0x08, 0x10,0x30, 0x08,0xF8,
    /* 2: pot BL */
    0x48,0x70, 0x90,0xE0, 0xA0,0xC0, 0xA0,0xC0,
    0x90,0xE0, 0x48,0x70, 0x27,0x38, 0x1F,0x1F,
    /* 3: pot BR */
    0x24,0x1C, 0x12,0x0E, 0x0A,0x06, 0x0A,0x06,
    0x12,0x0E, 0x24,0x1C, 0xC8,0x38, 0xF0,0xF0
};

static const unsigned char field_tree_metatiles[4u * 16u] = {
    /* rpg452: forest/tree tiles.  Keep this slot green. */
    /* 0: tree TL */
    0x00,0x00, 0x03,0x03, 0x07,0x04, 0x0B,0x0C,
    0x1F,0x14, 0x16,0x19, 0x1F,0x19, 0x2F,0x30,
    /* 1: tree TR */
    0x00,0x00, 0x80,0x80, 0xC0,0x40, 0xE0,0x20,
    0xA0,0x60, 0x70,0xD0, 0xD0,0xB0, 0xB8,0x78,
    /* 2: tree BL */
    0x37,0x38, 0x3A,0x2D, 0x1F,0x11, 0x1E,0x1B,
    0x06,0x07, 0x02,0x03, 0x02,0x03, 0x00,0x00,
    /* 3: tree BR */
    0xE8,0x58, 0x58,0xB8, 0xF8,0xA8, 0xF0,0xB0,
    0xC0,0xC0, 0x80,0x80, 0x80,0x80, 0x00,0x00
};

static const unsigned char field_low_mountain_metatiles[4u * 16u] = {
    /* rpg469: passable/low mountain visual.  Uses MAP_TILE_WALL_* slot outdoors. */
    0x00, 0x4E, 0x00, 0x27, 0x00, 0xB4, 0x00, 0x4D,
    0x00, 0x7A, 0x1C, 0x5E, 0x22, 0xBF, 0x23, 0x7F,
    0x00, 0x94, 0x00, 0x2A, 0x00, 0x53, 0x00, 0x80,
    0x00, 0x6D, 0x70, 0xF1, 0x98, 0xFC, 0x1C, 0xFE,
    0x46, 0x7F, 0x46, 0x7F, 0x54, 0x7F, 0xBC, 0xFF,
    0xFC, 0xFF, 0x79, 0x7F, 0x1F, 0xBF, 0x03, 0x8B,
    0x0E, 0xFF, 0x1E, 0xFE, 0x5B, 0xFF, 0x5F, 0xFF,
    0xDF, 0xFF, 0xFE, 0xFF, 0xF8, 0xFC, 0xC0, 0xD9,
};

static const unsigned char field_mountain_metatiles[4u * 16u] = {
    /* rpg469: tall/blocked mountain from supplied 16x16 image. */
    0x00, 0x00, 0x00, 0x00, 0x08, 0x08, 0x14, 0x1C, 0x15, 0x1D, 0x33, 0x2E, 0x00, 0x3F, 0x00, 0x3F, 0x00, 0x00, 0x20, 0x20, 0x70, 0x50, 0x70, 0x50, 0xE8, 0x98, 0xE8, 0x98, 0x00, 0xFC, 0x00, 0xFC, 0x00, 0x7F, 0x00, 0x7F, 0x7F, 0x7F, 0xFF, 0xFF, 0xFF, 0xFF, 0x7F, 0x7F, 0x1F, 0x1F, 0x03, 0x03, 0x00, 0xFE, 0x00, 0xFE, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0xFE, 0xF8, 0xF8, 0xC0, 0xC0
};



/* rpg817: visible 16x16 save crystal used at the center of every town.
 * The four 8x8 tiles are ordered TL, TR, BL, BR and are loaded only for town
 * interiors, reusing the otherwise-hidden town-marker tile slot. */
static const unsigned char town_save_point_metatiles[4u * 16u] = {
    0x10,0x00, 0x38,0x00, 0x11,0x01, 0x03,0x02,
    0x07,0x04, 0x0F,0x08, 0x0E,0x09, 0x0C,0x0B,
    0x00,0x00, 0x00,0x00, 0x80,0x80, 0xC0,0x40,
    0x20,0xE0, 0x10,0xF0, 0x10,0xF0, 0x30,0xF0,
    0x04,0x07, 0x02,0x03, 0x01,0x01, 0x07,0x07,
    0x08,0x0F, 0x1F,0x1F, 0x00,0x0F, 0x1F,0x1F,
    0x60,0xE0, 0xC0,0xC0, 0x80,0x80, 0xE0,0xE0,
    0x10,0xF0, 0xF8,0xF8, 0x00,0xF0, 0xF8,0xF8
};

/* Keep the legacy stair art for old tower/cave areas. */
static const unsigned char tower_stairs_down_metatiles[4u * 16u] = {
    0x9F,0xFF, 0x7F,0x80, 0xFF,0x80, 0x7F,0x80,
    0xBF,0xC0, 0x5F,0x60, 0xAF,0xB0, 0x57,0x58,
    0xF9,0xFF, 0xFE,0x01, 0xFF,0x01, 0xFE,0x01,
    0xFD,0x03, 0xFA,0x06, 0xF5,0x0D, 0xEA,0x1A,
    0x2B,0x2C, 0x15,0x16, 0x0A,0x0B, 0x05,0x05,
    0x02,0x02, 0x01,0x01, 0x00,0x00, 0x00,0x00,
    0xD4,0x34, 0xA8,0x68, 0x50,0xD0, 0xA0,0xA0,
    0x40,0x40, 0x80,0x80, 0x00,0x00, 0x00,0x00
};
static const unsigned char tower_stairs_up_metatiles[4u * 16u] = {
    0x00,0x00, 0x01,0x01, 0x03,0x03, 0x07,0x04,
    0x0F,0x08, 0x1F,0x10, 0x3F,0x20, 0x7F,0x40,
    0x00,0x00, 0x80,0x80, 0xC0,0xC0, 0xE0,0x20,
    0xF0,0x10, 0xF8,0x08, 0xFC,0x04, 0xFE,0x02,
    0xFF,0x80, 0x7F,0x80, 0x3F,0x40, 0x1F,0x20,
    0x0F,0x10, 0x07,0x08, 0x03,0x04, 0x01,0x01,
    0xFF,0x01, 0xFE,0x01, 0xFC,0x02, 0xF8,0x04,
    0xF0,0x08, 0xE0,0x10, 0xC0,0x20, 0x80,0x80
};

static void town_load_save_point_overlay_tiles(void) {
    set_bkg_data(MAP_TILE_TOWN_TL, 4u, town_save_point_metatiles);
}

static void tower_load_stair_overlay_tiles(void) {
    set_bkg_data(MAP_TILE_TOWN_TL, 4u, tower_stairs_down_metatiles);
    set_bkg_data(MAP_TILE_CHEST_TL, 4u, tower_stairs_up_metatiles);
}

static void field_load_pot_overlay_tiles(void) {
    set_bkg_data(MAP_TILE_FOREST_TL, 4u, field_pot_metatiles);
}

static void field_load_tree_overlay_tiles(void) {
    set_bkg_data(MAP_TILE_FOREST_TL, 4u, field_tree_metatiles);
}

static void field_load_low_mountain_overlay_tiles(void) {
    /* rpg469: passable/low mountain uses a different tile slot from tall mountain. */
    set_bkg_data(MAP_TILE_WALL_TL, 4u, field_low_mountain_metatiles);
}

static void field_load_mountain_overlay_tiles(void) {
    /* rpg469: tall/blocked mountain uses the supplied dark mountain sprite. */
    set_bkg_data(MAP_TILE_CAP_TL, 4u, field_mountain_metatiles);
}


/* V011: passable dungeon pickup graphics.  These overwrite field-only overlay
 * slots only while inside the Garakuta dungeon, so no new BG tile IDs are
 * consumed below JP_TILE_BASE. */
static const unsigned char garakuta_herb_metatiles[4u * 16u] = {
    0x00u,0x00u,0x00u,0x00u,0x01u,0x01u,0x03u,0x03u,0x07u,0x07u,0x06u,0x06u,0x04u,0x04u,0x04u,0x04u,
    0x00u,0x00u,0x00u,0x00u,0x80u,0x80u,0xC0u,0xC0u,0xE0u,0xE0u,0x60u,0x60u,0x20u,0x20u,0x20u,0x20u,
    0x04u,0x04u,0x06u,0x06u,0x03u,0x03u,0x01u,0x01u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,
    0x20u,0x20u,0x60u,0x60u,0xC0u,0xC0u,0x80u,0x80u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u
};
static const unsigned char garakuta_potion_metatiles[4u * 16u] = {
    0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x01u,0x01u,0x03u,0x03u,0x03u,0x03u,0x07u,0x07u,0x04u,0x04u,
    0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x80u,0x80u,0xC0u,0xC0u,0xC0u,0xC0u,0xE0u,0xE0u,0x20u,0x20u,
    0x04u,0x04u,0x07u,0x07u,0x07u,0x07u,0x03u,0x03u,0x01u,0x01u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,
    0x20u,0x20u,0xE0u,0xE0u,0xE0u,0xE0u,0xC0u,0xC0u,0x80u,0x80u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u
};
static const unsigned char garakuta_mana_metatiles[4u * 16u] = {
    0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x01u,0x01u,0x03u,0x03u,0x07u,0x07u,0x03u,0x03u,0x01u,0x01u,
    0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x80u,0x80u,0xC0u,0xC0u,0xE0u,0xE0u,0xC0u,0xC0u,0x80u,0x80u,
    0x01u,0x01u,0x03u,0x03u,0x07u,0x07u,0x03u,0x03u,0x01u,0x01u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,
    0x80u,0x80u,0xC0u,0xC0u,0xE0u,0xE0u,0xC0u,0xC0u,0x80u,0x80u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u
};
static const unsigned char garakuta_antidote_metatiles[4u * 16u] = {
    0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x01u,0x01u,0x01u,0x01u,0x07u,0x07u,0x07u,0x07u,0x01u,0x01u,
    0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x80u,0x80u,0x80u,0x80u,0xE0u,0xE0u,0xE0u,0xE0u,0x80u,0x80u,
    0x01u,0x01u,0x01u,0x01u,0x01u,0x01u,0x01u,0x01u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,
    0x80u,0x80u,0x80u,0x80u,0x80u,0x80u,0x80u,0x80u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u,0x00u
};

static void garakuta_load_pickup_overlay_tiles(void) {
    set_bkg_data(MAP_TILE_CHEST_TL, 4u, garakuta_herb_metatiles);
    set_bkg_data(MAP_TILE_FOREST_TL, 4u, garakuta_potion_metatiles);
    set_bkg_data(MAP_TILE_CAP_TL, 4u, garakuta_mana_metatiles);
    set_bkg_data(MAP_TILE_CAVE_TL, 4u, garakuta_antidote_metatiles);
}

/* rpg438:
 * Safe chest restore.
 * rpg440: keep chest helpers below MAP_TILE/CGB_ATTR defines.
 *
 * rpg428 first introduced custom open/close chest graphics.  Battle freezes
 * turned out to be caused by field-only graphic data living in sprite/battle
 * banks, not by the chest idea itself.  In rpg437, pot/tree data was moved out
 * of sprites.c and battle stabilized.  This restores chest visuals safely by
 * keeping the chest tile data local to the banked field renderer as well.
 *
 * Important safety rules:
 * - never place these chest tiles back into sprites.c / battle banks
 * - only overwrite MAP_TILE_CHEST_* in real chest maps
 * - do not touch towns/field/port, because those areas reuse chest slots for
 *   signs/other field decorations
 */
static const unsigned char field_chest_closed_metatiles[4u * 16u] = {
    /* TL */ 0x00,0x00, 0x3F,0x3F, 0x58,0x67, 0x58,0x67, 0x58,0x67, 0x58,0x67, 0x58,0x67, 0x7F,0x67,
    /* TR */ 0x00,0x00, 0xFC,0xFC, 0x1A,0xE6, 0x1A,0xE6, 0x1A,0xE6, 0x1A,0xE6, 0x1A,0xE6, 0xFE,0xE6,
    /* BL */ 0x7F,0x5B, 0x7F,0x67, 0x7F,0x7E, 0x7F,0x67, 0x7F,0x67, 0x7F,0x67, 0x7F,0x7F, 0x00,0x00,
    /* BR */ 0xFE,0xDA, 0xFE,0xE6, 0xFE,0x7E, 0xFE,0xE6, 0xFE,0xE6, 0xFE,0xE6, 0xFE,0xFE, 0x00,0x00
};

static const unsigned char field_chest_open_metatiles[4u * 16u] = {
    /* TL */ 0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00, 0x7F,0x7F, 0x40,0x40, 0x5F,0x5F, 0x5F,0x5F,
    /* TR */ 0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00, 0xFE,0xFE, 0x02,0x02, 0xFA,0xFA, 0xFA,0xFA,
    /* BL */ 0x5F,0x5F, 0x40,0x40, 0x7F,0x7F, 0x7F,0x67, 0x7F,0x67, 0x7F,0x67, 0x7F,0x7F, 0x00,0x00,
    /* BR */ 0xFA,0xFA, 0x02,0x02, 0xFE,0xFE, 0xFE,0xE6, 0xFE,0xE6, 0xFE,0xE6, 0xFE,0xFE, 0x00,0x00
};

/* rpg818: this renderer is already banked. Calling the BANKED scenario-area
 * predicates from its 32x32 tile loops caused thousands of nested ROM-bank
 * switches during a town reload. Keep equivalent range tests local so one
 * full field rebuild stays bounded and cannot look like a hard freeze. */
static UINT8 renderer_is_scenario_village_area(UINT8 area) {
    return (UINT8)((area >= AREA_SCENARIO_VILLAGE_BASE &&
                    area < (UINT8)(AREA_SCENARIO_VILLAGE_BASE + AREA_SCENARIO_VILLAGE_COUNT)) ||
                   area == AREA_SCENARIO_EXTRA_VILLAGE);
}

static UINT8 renderer_is_scenario_dungeon_area(UINT8 area) {
    return (UINT8)((area >= AREA_KAMINOYAMA && area <= AREA_KAMINOYAMA_LAST) ||
                   (area >= AREA_SCENARIO_DUNGEON_BASE &&
                    area < (UINT8)(AREA_SCENARIO_DUNGEON_BASE + (AREA_SCENARIO_DUNGEON_COUNT << 2u))) ||
                   (area >= AREA_SCENARIO_EXTRA_DUNGEON_BASE &&
                    area < (UINT8)(AREA_SCENARIO_EXTRA_DUNGEON_BASE + AREA_SCENARIO_EXTRA_DUNGEON_COUNT)));
}

static UINT8 renderer_is_scenario_ruins_area(UINT8 area) {
    return (UINT8)(area >= AREA_SCENARIO_RUINS_BASE &&
                   area < (UINT8)(AREA_SCENARIO_RUINS_BASE + (AREA_SCENARIO_RUINS_COUNT << 2u)));
}

static UINT8 field_is_real_chest_area(UINT8 area) {
    return (UINT8)(area == AREA_DUNGEON || area == AREA_RUINS ||
            area == AREA_CAVE_1 || area == AREA_CAVE_2 ||
            area == AREA_CAVE_3 || area == AREA_CAVE_4 ||
            renderer_is_scenario_dungeon_area(area) || renderer_is_scenario_ruins_area(area));
}

static UINT8 field_chest_opened_at(UINT8 area, UINT8 x, UINT8 y, UINT8 kind) {
    if (!(kind == 4u || kind == 9u)) return 0u;
    if (area == AREA_KAMINOYAMA_F3) {
        if (x == 8u && y == 6u) return event_editor_flags[113u];
        if (x == 11u && y == 6u) return event_editor_flags[114u];
        if (x == 14u && y == 6u) return event_editor_flags[115u];
        if (x == 8u && y == 8u) return event_editor_flags[116u];
        return 0u;
    }
    if (renderer_is_scenario_dungeon_area(area) || renderer_is_scenario_ruins_area(area)) {
        return scenario_interior_chest_opened_at(area, x, y);
    }
    if (!renderer_current_chunk_is_legacy_area(area)) return 0u;

    /* rpg443:
     * Do not call BANKED flag helpers from this BANKED renderer.
     * Directly reading event_flags[] is a WRAM access, not a bank switch.
     * This keeps the rpg441 freeze fix while avoiding rpg442 Bank0 growth.
     */
    if (area == AREA_FIELD) {
        if (x == 5u && y == 3u) return event_flags[FLAG_DUNGEON_CHEST];
        if (x == 8u && y == 6u) return event_flags[FLAG_FIELD_EXTRA_CHEST_A];
        if (x == 11u && y == 9u) return event_flags[FLAG_FIELD_EXTRA_CHEST_B];
        if (x == 5u && y == 12u) return event_flags[FLAG_RED_DRAGON_CHEST];
        if (x == 10u && y == 12u) return event_flags[FLAG_BLUE_DRAGON_CHEST];
        return 0u;
    }

    if (area == AREA_RUINS) {
        if (x == 4u && y == 10u) return event_flags[FLAG_RUINS_EXTRA_CHEST];
        return event_flags[FLAG_RUINS_CHEST];
    }
    if (area == AREA_DUNGEON) return event_flags[FLAG_DUNGEON_CHEST];
    if (area == AREA_CAVE_1 || area == AREA_CAVE_2 || area == AREA_CAVE_3 || area == AREA_CAVE_4) {
        if (area == AREA_CAVE_1 && x == 11u && y == 11u) return event_flags[FLAG_CAVE_EXTRA_CHEST];
        return event_flags[FLAG_CAVE_CHEST];
    }

    return 0u;
}


/* rpg717:
 * The absolute world streamer can draw cells from a legacy event chunk while
 * the gameplay current chunk is already a neighbor.  The normal chest helper
 * intentionally checks world_chunk_x/y to avoid duplicating legacy events in
 * copied chunks, but that is wrong for rendering an absolute gx/gy cell.
 * This variant uses the resolved absolute cell context only.
 */
static UINT8 field_chest_opened_at_stream_legacy(UINT8 area, UINT8 x, UINT8 y, UINT8 kind) {
    if (!(kind == 4u || kind == 9u)) return 0u;

    if (area == AREA_FIELD) {
        if (x == 5u && y == 3u) return event_flags[FLAG_DUNGEON_CHEST];
        if (x == 8u && y == 6u) return event_flags[FLAG_FIELD_EXTRA_CHEST_A];
        if (x == 11u && y == 9u) return event_flags[FLAG_FIELD_EXTRA_CHEST_B];
        if (x == 5u && y == 12u) return event_flags[FLAG_RED_DRAGON_CHEST];
        if (x == 10u && y == 12u) return event_flags[FLAG_BLUE_DRAGON_CHEST];
        return 0u;
    }

    if (area == AREA_RUINS) {
        if (x == 4u && y == 10u) return event_flags[FLAG_RUINS_EXTRA_CHEST];
        return event_flags[FLAG_RUINS_CHEST];
    }
    if (area == AREA_DUNGEON) return event_flags[FLAG_DUNGEON_CHEST];
    if (area == AREA_CAVE_1 || area == AREA_CAVE_2 || area == AREA_CAVE_3 || area == AREA_CAVE_4) {
        if (area == AREA_CAVE_1 && x == 11u && y == 11u) return event_flags[FLAG_CAVE_EXTRA_CHEST];
        return event_flags[FLAG_CAVE_CHEST];
    }

    return 0u;
}

static UINT8 field_chest_attr_for_area(UINT8 area) {
    /* Default treasure chest: yellow/red.
     * Ruins: green.
     * Cave chain: blue.
     * Tower/future dark dungeon: black.
     */
    if (area == AREA_RUINS) return CGB_ATTR_CHEST_GREEN;
    if (area == AREA_CAVE_1 || area == AREA_CAVE_2 || area == AREA_CAVE_3 || area == AREA_CAVE_4 || (area >= AREA_KAMINOYAMA && area <= AREA_KAMINOYAMA_LAST)) return CGB_ATTR_CHEST_BLUE;
    /* rpg815: every guardian room is floor 3.  Its three post-dragon reward
     * chests use the blue palette, including one-floor extra dungeons. */
    if ((area >= AREA_SCENARIO_DUNGEON_BASE &&
         area < (UINT8)(AREA_SCENARIO_DUNGEON_BASE + (AREA_SCENARIO_DUNGEON_COUNT << 2u)) &&
         ((area - AREA_SCENARIO_DUNGEON_BASE) & 3u) == 3u) ||
        (area >= AREA_SCENARIO_RUINS_BASE &&
         area < (UINT8)(AREA_SCENARIO_RUINS_BASE + (AREA_SCENARIO_RUINS_COUNT << 2u)) &&
         ((area - AREA_SCENARIO_RUINS_BASE) & 3u) == 3u) ||
        (area >= AREA_SCENARIO_EXTRA_DUNGEON_BASE &&
         area < (UINT8)(AREA_SCENARIO_EXTRA_DUNGEON_BASE + AREA_SCENARIO_EXTRA_DUNGEON_COUNT))) {
        return CGB_ATTR_CHEST_BLUE;
    }
    if (area == AREA_TOWER) return CGB_ATTR_CHEST_BLACK;
    return CGB_ATTR_CHEST_YELLOW;
}

static void renderer_apply_open_chest_tiles(UINT8 area, UINT8 *tl, UINT8 *tr, UINT8 *bl, UINT8 *br) {
    if (area == AREA_FIELD) {
        /* rpg467: The old field-open-chest slot shared the bridge tile range,
         * making the water crossing show an opened chest.  On the field, an
         * opened chest now disappears into floor, keeping bridge art intact.
         */
        *tl = MAP_TILE_FLOOR;
        *tr = MAP_TILE_FLOOR;
        *bl = MAP_TILE_FLOOR;
        *br = MAP_TILE_FLOOR;
    } else {
        *tl = MAP_TILE_OPEN_DUNGEON_TL;
        *tr = MAP_TILE_OPEN_DUNGEON_TR;
        *bl = MAP_TILE_OPEN_DUNGEON_BL;
        *br = MAP_TILE_OPEN_DUNGEON_BR;
    }
}

static void field_load_chest_overlay_tiles(UINT8 area) {
    set_bkg_data(MAP_TILE_CHEST_TL, 4u, field_chest_closed_metatiles);

    if (area != AREA_FIELD) {
        set_bkg_data(MAP_TILE_OPEN_DUNGEON_TL, 4u, field_chest_open_metatiles);
    }
}

static UINT8 renderer_area_dangerous(UINT8 area);

static UINT8 cgb_attr_for_tile(UINT8 area, UINT8 tile) {
    if (tile == WORLD_KAMINOYAMA_TILE_LEFT_TL || tile == WORLD_KAMINOYAMA_TILE_LEFT_TR ||
        tile == WORLD_KAMINOYAMA_TILE_RIGHT_TL || tile == WORLD_KAMINOYAMA_TILE_RIGHT_TR) {
        return (UINT8)(CGB_ATTR_TOWN | WORLD_BIOME_BG_ATTR_BANK);
    }
    if (tile == WORLD_KAMINOYAMA_TILE_LEFT_BL || tile == WORLD_KAMINOYAMA_TILE_LEFT_BR ||
        tile == WORLD_KAMINOYAMA_TILE_RIGHT_BL || tile == WORLD_KAMINOYAMA_TILE_RIGHT_BR) {
        return (UINT8)(CGB_ATTR_GRASS | WORLD_BIOME_BG_ATTR_BANK);
    }
    if (tile >= WORLD_BIOME_TILE_SNOW_TL && tile <= WORLD_BIOME_TILE_SNOW_BR) return (UINT8)(CGB_ATTR_SNOW | WORLD_BIOME_BG_ATTR_BANK);
    if (tile >= WORLD_BIOME_TILE_ICE_TL && tile <= WORLD_BIOME_TILE_ICE_BR) return (UINT8)(CGB_ATTR_ICE | WORLD_BIOME_BG_ATTR_BANK);
    if (tile >= WORLD_BIOME_TILE_DESERT_TL && tile <= WORLD_BIOME_TILE_DESERT_BR) return (UINT8)(CGB_ATTR_DESERT | WORLD_BIOME_BG_ATTR_BANK);
    if (tile >= WORLD_BIOME_TILE_WASTELAND_TL && tile <= WORLD_BIOME_TILE_WASTELAND_BR) return (UINT8)(CGB_ATTR_WASTELAND | WORLD_BIOME_BG_ATTR_BANK);
    if (tile >= WORLD_BIOME_TILE_LAVA_TL && tile <= WORLD_BIOME_TILE_LAVA_BR) return (UINT8)(CGB_ATTR_LAVA | WORLD_BIOME_BG_ATTR_BANK);
    if (tile >= MAP_TILE_FOREST_TL && tile <= MAP_TILE_FOREST_BR) {
        /* Forest stays green; town pots reuse this slot and stay brown. */
        if (area == AREA_TOWN || area == AREA_EAST_TOWN) return CGB_ATTR_CHEST;
        return CGB_ATTR_FOREST;
    }
    if ((area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA || area == AREA_PORT) &&
        tile >= MAP_TILE_CAP_TL && tile <= MAP_TILE_CAP_BR) {
        /* rpg470: tall mountains use outdoor gray palette with grass-colored color0. */
        return CGB_ATTR_WALL;
    }
    if ((area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA) && tile >= MAP_TILE_DUNGEON_WALL_TL && tile <= MAP_TILE_DUNGEON_WALL_BR) return CGB_ATTR_TOWN;
    if ((area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA || area == AREA_PORT) && tile >= MAP_TILE_CHEST_TL && tile <= MAP_TILE_CHEST_BR) return CGB_ATTR_TOWN;
    if (tile >= MAP_TILE_CAVE_TL && tile <= MAP_TILE_CAVE_BR) {
        /* rpg809: outdoor caves blend into grass; scenario dungeon entrance
         * art uses the dark interior palette. */
        return renderer_area_dangerous(area) ? CGB_ATTR_DARK : CGB_ATTR_FOREST;
    }
    if (field_is_real_chest_area(area) && tile >= MAP_TILE_OPEN_DUNGEON_TL && tile <= MAP_TILE_OPEN_DUNGEON_BR) return field_chest_attr_for_area(area);
    if (tile >= MAP_TILE_CHEST_TL && tile <= MAP_TILE_CHEST_BR) return (field_is_real_chest_area(area) || area == AREA_FIELD) ? field_chest_attr_for_area(area) : CGB_ATTR_CHEST_YELLOW;
    if (area >= AREA_KAMINOYAMA && area <= AREA_KAMINOYAMA_LAST) return CGB_ATTR_DARK;
    if ((renderer_is_scenario_dungeon_area(area) || renderer_is_scenario_ruins_area(area)) &&
        tile >= MAP_TILE_TOWN_TL && tile <= MAP_TILE_TOWN_BR) return CGB_ATTR_DARK;
    if ((area == AREA_TOWN || area == AREA_PORT || area == AREA_EAST_TOWN || renderer_is_scenario_village_area(area)) &&
        tile >= MAP_TILE_TOWN_TL && tile <= MAP_TILE_TOWN_BR) return CGB_ATTR_CHEST_BLUE;
    if (tile >= MAP_TILE_TOWN_TL && tile <= MAP_TILE_TOWN_LOWER_BR) return CGB_ATTR_TOWN;
    if (tile >= MAP_TILE_DUNGEON_PIT_TL && tile <= MAP_TILE_DUNGEON_PIT_BR) return CGB_ATTR_WATER;
    if (tile >= MAP_TILE_SHORE_LEFT_TL && tile <= MAP_TILE_SHORE_LEFT_BR) return CGB_ATTR_TOWN;
    if (tile >= MAP_TILE_SHORE_TOP_TL && tile <= MAP_TILE_SHORE_TOP_BR) return CGB_ATTR_TOWN;
    if (tile >= MAP_TILE_SHORE_BOTTOM_TL && tile <= MAP_TILE_SHORE_BOTTOM_BR) return CGB_ATTR_WATER;
    if (tile >= MAP_TILE_SEA_FULL_TL && tile <= MAP_TILE_SEA_FULL_BR) return CGB_ATTR_WATER;
    if (tile >= MAP_TILE_VBRIDGE_TL && tile <= MAP_TILE_VBRIDGE_BR) return CGB_ATTR_TOWN;
    if (tile >= MAP_TILE_CORNER_DR_TL && tile <= MAP_TILE_CORNER_DR_BR) return CGB_ATTR_WATER;
    if (tile >= MAP_TILE_CORNER_DL_TL && tile <= MAP_TILE_CORNER_DL_BR) return CGB_ATTR_WATER;
    if (tile >= MAP_TILE_CORNER_UR_TL && tile <= MAP_TILE_CORNER_UR_BR) return CGB_ATTR_WATER;
    if (tile >= MAP_TILE_CORNER_UL_TL && tile <= MAP_TILE_CORNER_UL_BR) return CGB_ATTR_WATER;
    if (tile >= MAP_TILE_LAND_CORNER_UL_TL && tile <= MAP_TILE_LAND_CORNER_UL_BR) return CGB_ATTR_TOWN;
    if (tile >= MAP_TILE_LAND_CORNER_DL_TL && tile <= MAP_TILE_LAND_CORNER_DL_BR) return CGB_ATTR_TOWN;
    if (tile >= MAP_TILE_LAND_CORNER_DR_TL && tile <= MAP_TILE_LAND_CORNER_DR_BR) return CGB_ATTR_TOWN;
    if (tile >= MAP_TILE_LAND_CORNER_UR_TL && tile <= MAP_TILE_LAND_CORNER_UR_BR) return CGB_ATTR_TOWN;
    if (tile >= MAP_TILE_DUNGEON_WALL_TL && tile <= MAP_TILE_DUNGEON_WALL_BR) return CGB_ATTR_DARK;
    if (tile >= MAP_TILE_WALL_TL && tile <= MAP_TILE_WALL_BR) return CGB_ATTR_WALL;
    if (tile >= MAP_TILE_CAP_TL && tile <= MAP_TILE_CAP_BR) return CGB_ATTR_WALL;

    if (area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA || area == AREA_PORT) return CGB_ATTR_GRASS;
    if (area == AREA_DUNGEON || area == AREA_RUINS || area == AREA_TOWER || area == AREA_CAVE_1 || area == AREA_CAVE_2 || area == AREA_CAVE_3 || area == AREA_CAVE_4) return CGB_ATTR_DARK;
    return CGB_ATTR_ROAD;
}

static UINT8 cgb_field_chest_attr_for_cell(UINT8 area, UINT8 mx, UINT8 my) {
    if (area != AREA_FIELD || !renderer_current_chunk_is_legacy_area(area)) return 0xFFu;

    /* Coordinate-specific field chest colors. */
    if (mx == 5u && my == 3u) return CGB_ATTR_CHEST_YELLOW;
    if (mx == 8u && my == 6u) return CGB_ATTR_CHEST_YELLOW;
    if (mx == 11u && my == 9u) return CGB_ATTR_CHEST_YELLOW;
    if (mx == 5u && my == 12u) return CGB_ATTR_CHEST_YELLOW;
    if (mx == 10u && my == 12u) return CGB_ATTR_CHEST_BLUE;
    return 0xFFu;
}

static UINT8 renderer_effective_kind_at(UINT8 area, UINT8 x, UINT8 y) {
    UINT8 kind;

    /* rpg862: chunk (7,7) is classified as AREA_SEA even though these cells
     * are a land island. Match the surface-world coordinates and place the two
     * supplied halves left/right at (121,113) and (122,113). Gameplay, collision
     * and the entrance event remain on the left cell only. */
    if (world_current_id == WORLD_ID_SURFACE &&
        world_chunk_x == KAMINOYAMA_MARKER_CHUNK_X &&
        world_chunk_y == KAMINOYAMA_MARKER_CHUNK_Y &&
        y == KAMINOYAMA_MARKER_LOCAL_Y) {
        if (x == KAMINOYAMA_MARKER_LOCAL_LEFT_X) return FIELD_KIND_KAMINOYAMA_LEFT;
        if (x == KAMINOYAMA_MARKER_LOCAL_RIGHT_X) return FIELD_KIND_KAMINOYAMA_RIGHT;
    }

    kind = map_data_object16_at(area, x, y);
    kind = renderer_force_field_chest_kind(area, x, y, kind);
    kind = renderer_force_field_special_kind(area, x, y, kind);
    return kind;
}

#define WORLD_WATER_MODE_NORMAL 0u
#define WORLD_WATER_MODE_FLIP   1u
#define WORLD_WATER_MODE_FULL   2u

static UINT8 renderer_world_water_mode(UINT8 area, UINT8 x, UINT8 y) {
    UINT8 left_water = 0u;
    UINT8 right_water = 0u;
    if (!(area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA || area == AREA_PORT)) return WORLD_WATER_MODE_NORMAL;
    if (renderer_effective_kind_at(area, x, y) != FIELD_KIND_WATER) return WORLD_WATER_MODE_NORMAL;
    if (x > 0u) left_water = renderer_kind_is_water(renderer_effective_kind_at(area, (UINT8)(x - 1u), y));
    if ((UINT8)(x + 1u) < DRAW_MAP16_W) right_water = renderer_kind_is_water(renderer_effective_kind_at(area, (UINT8)(x + 1u), y));
    if (left_water && right_water) return WORLD_WATER_MODE_FULL;
    if (right_water && !left_water) return WORLD_WATER_MODE_FLIP;
    return WORLD_WATER_MODE_NORMAL;
}

static UINT8 cgb_world_water_attr(UINT8 area, UINT8 mx, UINT8 my, UINT8 subx, UINT8 suby) {
    UINT8 mode;
    UINT8 kind;
    if (!(area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA || area == AREA_PORT)) return 0xFFu;
    kind = renderer_effective_kind_at(area, mx, my);
    if (kind == FIELD_KIND_LAND_CORNER_UL) return (UINT8)((subx == 1u && suby == 1u) ? CGB_ATTR_WATER : CGB_ATTR_TOWN);
    if (kind == FIELD_KIND_LAND_CORNER_DL) return (UINT8)((subx == 1u && suby == 0u) ? CGB_ATTR_WATER : CGB_ATTR_TOWN);
    if (kind == FIELD_KIND_LAND_CORNER_DR) return (UINT8)((subx == 0u && suby == 0u) ? CGB_ATTR_WATER : CGB_ATTR_TOWN);
    if (kind == FIELD_KIND_LAND_CORNER_UR) return (UINT8)((subx == 0u && suby == 1u) ? CGB_ATTR_WATER : CGB_ATTR_TOWN);
    if (!renderer_kind_is_water(kind)) return 0xFFu;
    if (kind == FIELD_KIND_WATER_LEFT) return (UINT8)((subx == 0u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER);
    if (kind == FIELD_KIND_WATER_TOP) return (UINT8)((suby == 0u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER);
    if (kind == FIELD_KIND_WATER_BOTTOM) return (UINT8)((suby == 0u) ? CGB_ATTR_WATER : CGB_ATTR_TOWN);
    if (kind == FIELD_KIND_WATER_FULL) return CGB_ATTR_WATER;
    if (kind == FIELD_KIND_WATER_CORNER_DR) return (UINT8)((subx == 1u && suby == 1u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER);
    if (kind == FIELD_KIND_WATER_CORNER_DL) return (UINT8)((subx == 0u && suby == 1u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER);
    if (kind == FIELD_KIND_WATER_CORNER_UR) return (UINT8)((subx == 1u && suby == 0u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER);
    if (kind == FIELD_KIND_WATER_CORNER_UL) return (UINT8)((subx == 0u && suby == 0u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER);
    mode = renderer_world_water_mode(area, mx, my);
    if (mode == WORLD_WATER_MODE_FULL) return CGB_ATTR_WATER;
    if (mode == WORLD_WATER_MODE_FLIP) {
        return (UINT8)(((subx == 0u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER) | 0x20u);
    }
    return (UINT8)((subx == 0u) ? CGB_ATTR_WATER : CGB_ATTR_TOWN);
}


static void cgb_apply_bg_attributes(UINT8 area, const UINT8 *bg) {
    UINT8 x;
    UINT8 y;
    UINT8 mx;
    UINT8 my;
    UINT8 tile;
    UINT8 special_attr;
    static UINT8 attr_row[BG_DRAW_W];

    VBK_REG = VBK_ATTRIBUTES;
    for (y = 0u; y < BG_DRAW_H; y++) {
        my = (UINT8)(y >> 1u);
        for (x = 0u; x < BG_DRAW_W; x++) {
            mx = (UINT8)(x >> 1u);
            tile = bg[((UINT16)y * (UINT16)BG_DRAW_W) + x];
            special_attr = cgb_world_water_attr(area, mx, my, (UINT8)(x & 1u), (UINT8)(y & 1u));
            if (special_attr != 0xFFu &&
                ((tile >= MAP_TILE_DUNGEON_PIT_TL && tile <= MAP_TILE_DUNGEON_PIT_BR) ||
                 (tile >= MAP_TILE_SHORE_LEFT_TL && tile <= MAP_TILE_SHORE_LEFT_BR) ||
                 (tile >= MAP_TILE_SHORE_TOP_TL && tile <= MAP_TILE_SHORE_TOP_BR) ||
                 (tile >= MAP_TILE_SHORE_BOTTOM_TL && tile <= MAP_TILE_SHORE_BOTTOM_BR) ||
                 (tile >= MAP_TILE_SEA_FULL_TL && tile <= MAP_TILE_SEA_FULL_BR) ||
                 (tile >= MAP_TILE_CORNER_DR_TL && tile <= MAP_TILE_CORNER_DR_BR) ||
                 (tile >= MAP_TILE_CORNER_DL_TL && tile <= MAP_TILE_CORNER_DL_BR) ||
                 (tile >= MAP_TILE_CORNER_UR_TL && tile <= MAP_TILE_CORNER_UR_BR) ||
                 (tile >= MAP_TILE_CORNER_UL_TL && tile <= MAP_TILE_CORNER_UL_BR) ||
                 (tile >= MAP_TILE_LAND_CORNER_UL_TL && tile <= MAP_TILE_LAND_CORNER_UL_BR) ||
                 (tile >= MAP_TILE_LAND_CORNER_DL_TL && tile <= MAP_TILE_LAND_CORNER_DL_BR) ||
                 (tile >= MAP_TILE_LAND_CORNER_DR_TL && tile <= MAP_TILE_LAND_CORNER_DR_BR) ||
                 (tile >= MAP_TILE_LAND_CORNER_UR_TL && tile <= MAP_TILE_LAND_CORNER_UR_BR))) {
                attr_row[x] = special_attr;
            } else {
                special_attr = cgb_field_chest_attr_for_cell(area, mx, my);
                if (special_attr != 0xFFu &&
                    ((tile >= MAP_TILE_CHEST_TL && tile <= MAP_TILE_CHEST_BR) ||
                     (tile >= MAP_TILE_OPEN_FIELD_TL && tile <= MAP_TILE_OPEN_FIELD_BR))) {
                    attr_row[x] = special_attr;
                } else {
                    attr_row[x] = cgb_attr_for_tile(area, tile);
                }
            }
        }
        set_bkg_tiles(0u, y, BG_DRAW_W, 1u, attr_row);
    }
    VBK_REG = VBK_TILES;
}

static UINT8 renderer_area_world_field(UINT8 area) {
    return (UINT8)(area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA || GARAKUTA_DUNGEON_IS_AREA(area));
}

static UINT8 renderer_area_dangerous(UINT8 area) {
    return (UINT8)(area == AREA_DUNGEON || area == AREA_RUINS || area == AREA_TOWER ||
                   area == AREA_CAVE_1 || area == AREA_CAVE_2 || area == AREA_CAVE_3 || area == AREA_CAVE_4 ||
                   renderer_is_scenario_dungeon_area(area) || renderer_is_scenario_ruins_area(area));
}

static UINT8 renderer_should_expand_town_marker(UINT8 area, UINT8 kind) {
    return (UINT8)(renderer_area_world_field(area) && kind == FIELD_KIND_TOWN_MARKER);
}

static UINT8 renderer_is_interior_exit_marker(UINT8 area, UINT8 kind) {
    return (UINT8)((area == AREA_TOWN || area == AREA_PORT || area == AREA_EAST_TOWN) && kind == FIELD_KIND_TOWN_MARKER);
}

static UINT8 renderer_current_chunk_is_legacy_area(UINT8 area) {
    if (area == AREA_FIELD) return (UINT8)(world_chunk_x == 0u && world_chunk_y == 0u);
    if (area == AREA_FIELD_EAST) return (UINT8)(world_chunk_x == 4u && world_chunk_y == 2u);
    return 1u;
}

static UINT8 renderer_force_field_chest_kind(UINT8 area, UINT8 x, UINT8 y, UINT8 kind) {
    if (!renderer_current_chunk_is_legacy_area(area)) return kind;
    if (area == AREA_FIELD) {
        /* Force visible chest graphics at event coordinates. */
        if (x == 5u && y == 3u) return FIELD_KIND_CHEST;
        if (x == 8u && y == 6u) return FIELD_KIND_CHEST;
        if (x == 11u && y == 9u) return FIELD_KIND_CHEST;
        if (x == 5u && y == 12u) return FIELD_KIND_CHEST;  /* red dragon chest */
        if (x == 10u && y == 12u) return FIELD_KIND_CHEST; /* blue dragon chest */
    } else if (area == AREA_RUINS) {
        if (x == 13u && y == 2u) return FIELD_KIND_CHEST;
        if (x == 4u && y == 10u) return FIELD_KIND_CHEST;
    } else if (area == AREA_CAVE_1) {
        if (x == 8u && y == 8u) return FIELD_KIND_CHEST;
        if (x == 11u && y == 11u) return FIELD_KIND_CHEST;
    }
    return kind;
}

static UINT8 renderer_force_field_special_kind(UINT8 area, UINT8 x, UINT8 y, UINT8 kind) {
    if (!renderer_current_chunk_is_legacy_area(area)) return kind;
    /* rpg465/rpg467:
     * Do not reuse water kind 6 as an entrance.  Known crossings become bridge
     * kinds, known field cave entrances become cave kinds, and dungeon exits
     * become stair markers.
     */
    if (area == AREA_FIELD) {
        if ((x == 14u && y == 14u) || (x == 2u && y == 8u)) return FIELD_KIND_CAVE_ENTRANCE;
    } else if (area == AREA_FIELD_EAST) {
        if (x == 8u && y == 8u) return FIELD_KIND_BRIDGE;
        if (x == 14u && y == 14u) return FIELD_KIND_CAVE_ENTRANCE;
    } else if (area == AREA_DUNGEON || area == AREA_TOWER ||
               area == AREA_CAVE_1 || area == AREA_CAVE_2 ||
               area == AREA_CAVE_3 || area == AREA_CAVE_4) {
        if (x == 2u && y == 14u) return FIELD_KIND_TOWN_MARKER; /* stair */
    } else if (area == AREA_RUINS) {
        if ((x == 13u || x == 14u) && y == 14u) return FIELD_KIND_TOWN_MARKER; /* stair */
    }
    return kind;
}


/* rpg717:
 * Stream rendering must not ask renderer_current_chunk_is_legacy_area(),
 * because the player/gameplay chunk can be different from the absolute cell
 * being drawn.  These raw helpers apply the old hand-authored field feature
 * overlays only after the caller has verified the absolute chunk coordinate.
 */
static UINT8 renderer_force_field_chest_kind_raw(UINT8 area, UINT8 x, UINT8 y, UINT8 kind) {
    if (area == AREA_FIELD) {
        if (x == 5u && y == 3u) return FIELD_KIND_CHEST;
        if (x == 8u && y == 6u) return FIELD_KIND_CHEST;
        if (x == 11u && y == 9u) return FIELD_KIND_CHEST;
        if (x == 5u && y == 12u) return FIELD_KIND_CHEST;
        if (x == 10u && y == 12u) return FIELD_KIND_CHEST;
    } else if (area == AREA_RUINS) {
        if (x == 13u && y == 2u) return FIELD_KIND_CHEST;
        if (x == 4u && y == 10u) return FIELD_KIND_CHEST;
    } else if (area == AREA_CAVE_1) {
        if (x == 8u && y == 8u) return FIELD_KIND_CHEST;
        if (x == 11u && y == 11u) return FIELD_KIND_CHEST;
    }
    return kind;
}

static UINT8 renderer_force_field_special_kind_raw(UINT8 area, UINT8 x, UINT8 y, UINT8 kind) {
    if (area == AREA_FIELD) {
        if ((x == 14u && y == 14u) || (x == 2u && y == 8u)) return FIELD_KIND_CAVE_ENTRANCE;
    } else if (area == AREA_FIELD_EAST) {
        if (x == 8u && y == 8u) return FIELD_KIND_BRIDGE;
        if (x == 14u && y == 14u) return FIELD_KIND_CAVE_ENTRANCE;
    } else if (area == AREA_DUNGEON || area == AREA_TOWER ||
               area == AREA_CAVE_1 || area == AREA_CAVE_2 ||
               area == AREA_CAVE_3 || area == AREA_CAVE_4) {
        if (x == 2u && y == 14u) return FIELD_KIND_TOWN_MARKER;
    } else if (area == AREA_RUINS) {
        if ((x == 13u || x == 14u) && y == 14u) return FIELD_KIND_TOWN_MARKER;
    }
    return kind;
}

static UINT8 renderer_stream_cell_is_legacy_event_chunk(UINT8 area, UINT8 gx, UINT8 gy) {
    UINT8 cx;
    UINT8 cy;

    cx = (UINT8)(gx >> 4u);
    cy = (UINT8)(gy >> 4u);
    if (area == AREA_FIELD) return (UINT8)(cx == 0u && cy == 0u);
    if (area == AREA_FIELD_EAST) return (UINT8)(cx == 4u && cy == 2u);
    return 0u;
}

static void renderer_select_metatile(UINT8 area, UINT8 kind, UINT8 *tl, UINT8 *tr, UINT8 *bl, UINT8 *br) {
    UINT8 area_dangerous;

    area_dangerous = renderer_area_dangerous(area);

    if (kind == FIELD_KIND_WALL) {
        if (area_dangerous) {
            *tl = MAP_TILE_DUNGEON_WALL_TL;
            *tr = MAP_TILE_DUNGEON_WALL_TR;
            *bl = MAP_TILE_DUNGEON_WALL_BL;
            *br = MAP_TILE_DUNGEON_WALL_BR;
        } else {
            *tl = MAP_TILE_WALL_TL;
            *tr = MAP_TILE_WALL_TR;
            *bl = MAP_TILE_WALL_BL;
            *br = MAP_TILE_WALL_BR;
        }
    } else if (kind == FIELD_KIND_ROCK) {
        if (area == AREA_PORT || area_dangerous) {
            *tl = MAP_TILE_DUNGEON_PIT_TL;
            *tr = MAP_TILE_DUNGEON_PIT_TR;
            *bl = MAP_TILE_DUNGEON_PIT_BL;
            *br = MAP_TILE_DUNGEON_PIT_BR;
        } else {
            /* rpg469: kind 2 is the low/passable mountain visual outdoors. */
            *tl = MAP_TILE_WALL_TL;
            *tr = MAP_TILE_WALL_TR;
            *bl = MAP_TILE_WALL_BL;
            *br = MAP_TILE_WALL_BR;
        }
    } else if (kind == FIELD_KIND_HAZARD) {
        if (area == AREA_TOWN || area_dangerous) {
            *tl = MAP_TILE_DUNGEON_PIT_TL;
            *tr = MAP_TILE_DUNGEON_PIT_TR;
            *bl = MAP_TILE_DUNGEON_PIT_BL;
            *br = MAP_TILE_DUNGEON_PIT_BR;
        } else {
            *tl = MAP_TILE_CAP_TL;
            *tr = MAP_TILE_CAP_TR;
            *bl = MAP_TILE_CAP_BL;
            *br = MAP_TILE_CAP_BR;
        }
    } else if (kind == FIELD_KIND_SAVE_POINT) {
        *tl = MAP_TILE_TOWN_TL;
        *tr = MAP_TILE_TOWN_TR;
        *bl = MAP_TILE_TOWN_BL;
        *br = MAP_TILE_TOWN_BR;
    } else if (kind == FIELD_KIND_TOWN_MARKER) {
        if (renderer_area_world_field(area) || area_dangerous) {
            /* World: town marker. Dangerous maps: stair/entrance tile loaded into this slot. */
            *tl = MAP_TILE_TOWN_TL;
            *tr = MAP_TILE_TOWN_TR;
            *bl = MAP_TILE_TOWN_BL;
            *br = MAP_TILE_TOWN_BR;
        } else {
            /* Town/port exits are logical only; no visible exit marker. */
            *tl = MAP_TILE_FLOOR;
            *tr = MAP_TILE_FLOOR;
            *bl = MAP_TILE_FLOOR;
            *br = MAP_TILE_FLOOR;
        }
    } else if (kind == FIELD_KIND_CHEST) {
        *tl = MAP_TILE_CHEST_TL;
        *tr = MAP_TILE_CHEST_TR;
        *bl = MAP_TILE_CHEST_BL;
        *br = MAP_TILE_CHEST_BR;
    } else if (kind == FIELD_KIND_GARAKUTA_HERB) {
        *tl = MAP_TILE_CHEST_TL; *tr = MAP_TILE_CHEST_TR;
        *bl = MAP_TILE_CHEST_BL; *br = MAP_TILE_CHEST_BR;
    } else if (kind == FIELD_KIND_GARAKUTA_POTION) {
        *tl = MAP_TILE_FOREST_TL; *tr = MAP_TILE_FOREST_TR;
        *bl = MAP_TILE_FOREST_BL; *br = MAP_TILE_FOREST_BR;
    } else if (kind == FIELD_KIND_GARAKUTA_MANA) {
        *tl = MAP_TILE_CAP_TL; *tr = MAP_TILE_CAP_TR;
        *bl = MAP_TILE_CAP_BL; *br = MAP_TILE_CAP_BR;
    } else if (kind == FIELD_KIND_GARAKUTA_ANTIDOTE) {
        *tl = MAP_TILE_CAVE_TL; *tr = MAP_TILE_CAVE_TR;
        *bl = MAP_TILE_CAVE_BL; *br = MAP_TILE_CAVE_BR;
    } else if (kind == FIELD_KIND_WATER) {
        *tl = MAP_TILE_DUNGEON_PIT_TL;
        *tr = MAP_TILE_DUNGEON_PIT_TR;
        *bl = MAP_TILE_DUNGEON_PIT_BL;
        *br = MAP_TILE_DUNGEON_PIT_BR;
    } else if (kind == FIELD_KIND_WATER_LEFT) {
        *tl = MAP_TILE_SHORE_LEFT_TL;
        *tr = MAP_TILE_SHORE_LEFT_TR;
        *bl = MAP_TILE_SHORE_LEFT_BL;
        *br = MAP_TILE_SHORE_LEFT_BR;
    } else if (kind == FIELD_KIND_WATER_TOP) {
        *tl = MAP_TILE_SHORE_TOP_TL;
        *tr = MAP_TILE_SHORE_TOP_TR;
        *bl = MAP_TILE_SHORE_TOP_BL;
        *br = MAP_TILE_SHORE_TOP_BR;
    } else if (kind == FIELD_KIND_WATER_BOTTOM) {
        *tl = MAP_TILE_SHORE_BOTTOM_TL;
        *tr = MAP_TILE_SHORE_BOTTOM_TR;
        *bl = MAP_TILE_SHORE_BOTTOM_BL;
        *br = MAP_TILE_SHORE_BOTTOM_BR;
    } else if (kind == FIELD_KIND_WATER_FULL) {
        *tl = MAP_TILE_SEA_FULL_TL;
        *tr = MAP_TILE_SEA_FULL_TR;
        *bl = MAP_TILE_SEA_FULL_BL;
        *br = MAP_TILE_SEA_FULL_BR;
    } else if (kind == FIELD_KIND_WATER_CORNER_DR) {
        *tl = MAP_TILE_CORNER_DR_TL;
        *tr = MAP_TILE_CORNER_DR_TR;
        *bl = MAP_TILE_CORNER_DR_BL;
        *br = MAP_TILE_CORNER_DR_BR;
    } else if (kind == FIELD_KIND_WATER_CORNER_DL) {
        *tl = MAP_TILE_CORNER_DL_TL;
        *tr = MAP_TILE_CORNER_DL_TR;
        *bl = MAP_TILE_CORNER_DL_BL;
        *br = MAP_TILE_CORNER_DL_BR;
    } else if (kind == FIELD_KIND_WATER_CORNER_UR) {
        *tl = MAP_TILE_CORNER_UR_TL;
        *tr = MAP_TILE_CORNER_UR_TR;
        *bl = MAP_TILE_CORNER_UR_BL;
        *br = MAP_TILE_CORNER_UR_BR;
    } else if (kind == FIELD_KIND_WATER_CORNER_UL) {
        *tl = MAP_TILE_CORNER_UL_TL;
        *tr = MAP_TILE_CORNER_UL_TR;
        *bl = MAP_TILE_CORNER_UL_BL;
        *br = MAP_TILE_CORNER_UL_BR;
    } else if (kind == FIELD_KIND_LAND_CORNER_UL) {
        *tl = MAP_TILE_LAND_CORNER_UL_TL;
        *tr = MAP_TILE_LAND_CORNER_UL_TR;
        *bl = MAP_TILE_LAND_CORNER_UL_BL;
        *br = MAP_TILE_LAND_CORNER_UL_BR;
    } else if (kind == FIELD_KIND_LAND_CORNER_DL) {
        *tl = MAP_TILE_LAND_CORNER_DL_TL;
        *tr = MAP_TILE_LAND_CORNER_DL_TR;
        *bl = MAP_TILE_LAND_CORNER_DL_BL;
        *br = MAP_TILE_LAND_CORNER_DL_BR;
    } else if (kind == FIELD_KIND_LAND_CORNER_DR) {
        *tl = MAP_TILE_LAND_CORNER_DR_TL;
        *tr = MAP_TILE_LAND_CORNER_DR_TR;
        *bl = MAP_TILE_LAND_CORNER_DR_BL;
        *br = MAP_TILE_LAND_CORNER_DR_BR;
    } else if (kind == FIELD_KIND_LAND_CORNER_UR) {
        *tl = MAP_TILE_LAND_CORNER_UR_TL;
        *tr = MAP_TILE_LAND_CORNER_UR_TR;
        *bl = MAP_TILE_LAND_CORNER_UR_BL;
        *br = MAP_TILE_LAND_CORNER_UR_BR;
    } else if (kind == FIELD_KIND_SNOW) {
        *tl = WORLD_BIOME_TILE_SNOW_TL; *tr = WORLD_BIOME_TILE_SNOW_TR;
        *bl = WORLD_BIOME_TILE_SNOW_BL; *br = WORLD_BIOME_TILE_SNOW_BR;
    } else if (kind == FIELD_KIND_ICE) {
        *tl = WORLD_BIOME_TILE_ICE_TL; *tr = WORLD_BIOME_TILE_ICE_TR;
        *bl = WORLD_BIOME_TILE_ICE_BL; *br = WORLD_BIOME_TILE_ICE_BR;
    } else if (kind == FIELD_KIND_DESERT) {
        *tl = WORLD_BIOME_TILE_DESERT_TL; *tr = WORLD_BIOME_TILE_DESERT_TR;
        *bl = WORLD_BIOME_TILE_DESERT_BL; *br = WORLD_BIOME_TILE_DESERT_BR;
    } else if (kind == FIELD_KIND_WASTELAND) {
        *tl = WORLD_BIOME_TILE_WASTELAND_TL; *tr = WORLD_BIOME_TILE_WASTELAND_TR;
        *bl = WORLD_BIOME_TILE_WASTELAND_BL; *br = WORLD_BIOME_TILE_WASTELAND_BR;
    } else if (kind == FIELD_KIND_LAVA) {
        *tl = WORLD_BIOME_TILE_LAVA_TL; *tr = WORLD_BIOME_TILE_LAVA_TR;
        *bl = WORLD_BIOME_TILE_LAVA_BL; *br = WORLD_BIOME_TILE_LAVA_BR;
    } else if (kind == FIELD_KIND_KAMINOYAMA_LEFT) {
        *tl = WORLD_KAMINOYAMA_TILE_LEFT_TL;
        *tr = WORLD_KAMINOYAMA_TILE_LEFT_TR;
        *bl = WORLD_KAMINOYAMA_TILE_LEFT_BL;
        *br = WORLD_KAMINOYAMA_TILE_LEFT_BR;
    } else if (kind == FIELD_KIND_KAMINOYAMA_RIGHT) {
        *tl = WORLD_KAMINOYAMA_TILE_RIGHT_TL;
        *tr = WORLD_KAMINOYAMA_TILE_RIGHT_TR;
        *bl = WORLD_KAMINOYAMA_TILE_RIGHT_BL;
        *br = WORLD_KAMINOYAMA_TILE_RIGHT_BR;
    } else if (kind == FIELD_KIND_CAVE_ENTRANCE) {
        *tl = MAP_TILE_CAVE_TL;
        *tr = MAP_TILE_CAVE_TR;
        *bl = MAP_TILE_CAVE_BL;
        *br = MAP_TILE_CAVE_BR;
    } else if (kind == FIELD_KIND_BRIDGE) {
        *tl = MAP_TILE_DUNGEON_WALL_TL;
        *tr = MAP_TILE_DUNGEON_WALL_TR;
        *bl = MAP_TILE_DUNGEON_WALL_BL;
        *br = MAP_TILE_DUNGEON_WALL_BR;
    } else if (kind == FIELD_KIND_BRIDGE_V) {
        *tl = MAP_TILE_VBRIDGE_TL;
        *tr = MAP_TILE_VBRIDGE_TR;
        *bl = MAP_TILE_VBRIDGE_BL;
        *br = MAP_TILE_VBRIDGE_BR;
    } else if (kind == FIELD_KIND_FOREST) {
        *tl = MAP_TILE_FOREST_TL;
        *tr = MAP_TILE_FOREST_TR;
        *bl = MAP_TILE_FOREST_BL;
        *br = MAP_TILE_FOREST_BR;
    } else if (kind == FIELD_KIND_MOUNTAIN) {
        /* rpg452: pointed/blocked mountain, yellow-toned. */
        *tl = MAP_TILE_CAP_TL;
        *tr = MAP_TILE_CAP_TR;
        *bl = MAP_TILE_CAP_BL;
        *br = MAP_TILE_CAP_BR;
    } else if (kind == FIELD_KIND_CHEST_ALT) {
        *tl = MAP_TILE_CHEST_TL;
        *tr = MAP_TILE_CHEST_TR;
        *bl = MAP_TILE_CHEST_BL;
        *br = MAP_TILE_CHEST_BR;
    } else {
        *tl = MAP_TILE_FLOOR;
        *tr = MAP_TILE_FLOOR;
        *bl = MAP_TILE_FLOOR;
        *br = MAP_TILE_FLOOR;
    }
}


/* rpg633:
 * First safe step toward seamless world scrolling.
 *
 * Do NOT scroll beyond the current 16x16 map yet.  Instead, when the player is
 * about to cross an edge, preload only the hidden wrap seam of the 32x32 BG
 * map with the destination chunk's edge tiles.
 *
 * This keeps rpg632's proven edge-transition behaviour while testing the one
 * part needed for future seamless scrolling: writing the incoming map columns
 * or rows through the existing metatile renderer, without rebuilding the whole
 * BG and without touching BG tile pattern data.
 */
static void renderer_prefetch_metatile(UINT8 area, UINT8 mx, UINT8 my, UINT8 *tl, UINT8 *tr, UINT8 *bl, UINT8 *br) {
    UINT8 kind;
    UINT8 water_mode;

    kind = map_data_object16_at(area, mx, my);
    kind = renderer_force_field_chest_kind(area, mx, my, kind);
    kind = renderer_force_field_special_kind(area, mx, my, kind);

    renderer_select_metatile(area, kind, tl, tr, bl, br);
    if (kind == FIELD_KIND_WATER && (area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA || area == AREA_PORT)) {
        water_mode = renderer_world_water_mode(area, mx, my);
        if (water_mode == WORLD_WATER_MODE_FULL) {
            *tr = *tl;
            *br = *bl;
        } else if (water_mode == WORLD_WATER_MODE_FLIP) {
            UINT8 t;
            t = *tl; *tl = *tr; *tr = t;
            t = *bl; *bl = *br; *br = t;
        }
    }
    if (field_chest_opened_at(area, mx, my, kind)) {
        renderer_apply_open_chest_tiles(area, tl, tr, bl, br);
    }
}

static UINT8 renderer_attr_for_context_tile(UINT8 area, UINT8 mx, UINT8 my, UINT8 subx, UINT8 suby, UINT8 tile) {
    UINT8 special_attr;

    special_attr = cgb_world_water_attr(area, mx, my, subx, suby);
    if (special_attr != 0xFFu &&
        ((tile >= MAP_TILE_DUNGEON_PIT_TL && tile <= MAP_TILE_DUNGEON_PIT_BR) ||
         (tile >= MAP_TILE_SHORE_LEFT_TL && tile <= MAP_TILE_SHORE_LEFT_BR) ||
         (tile >= MAP_TILE_SHORE_TOP_TL && tile <= MAP_TILE_SHORE_TOP_BR) ||
         (tile >= MAP_TILE_SHORE_BOTTOM_TL && tile <= MAP_TILE_SHORE_BOTTOM_BR) ||
         (tile >= MAP_TILE_SEA_FULL_TL && tile <= MAP_TILE_SEA_FULL_BR) ||
         (tile >= MAP_TILE_CORNER_DR_TL && tile <= MAP_TILE_CORNER_DR_BR) ||
         (tile >= MAP_TILE_CORNER_DL_TL && tile <= MAP_TILE_CORNER_DL_BR) ||
         (tile >= MAP_TILE_CORNER_UR_TL && tile <= MAP_TILE_CORNER_UR_BR) ||
         (tile >= MAP_TILE_CORNER_UL_TL && tile <= MAP_TILE_CORNER_UL_BR) ||
         (tile >= MAP_TILE_LAND_CORNER_UL_TL && tile <= MAP_TILE_LAND_CORNER_UL_BR) ||
         (tile >= MAP_TILE_LAND_CORNER_DL_TL && tile <= MAP_TILE_LAND_CORNER_DL_BR) ||
         (tile >= MAP_TILE_LAND_CORNER_DR_TL && tile <= MAP_TILE_LAND_CORNER_DR_BR) ||
         (tile >= MAP_TILE_LAND_CORNER_UR_TL && tile <= MAP_TILE_LAND_CORNER_UR_BR))) {
        return special_attr;
    }

    special_attr = cgb_field_chest_attr_for_cell(area, mx, my);
    if (special_attr != 0xFFu &&
        ((tile >= MAP_TILE_CHEST_TL && tile <= MAP_TILE_CHEST_BR) ||
         (tile >= MAP_TILE_OPEN_FIELD_TL && tile <= MAP_TILE_OPEN_FIELD_BR))) {
        return special_attr;
    }

    return cgb_attr_for_tile(area, tile);
}

static void renderer_write_2x2_with_attrs(UINT8 area, UINT8 mx, UINT8 my, UINT8 bg_x, UINT8 bg_y, UINT8 tl, UINT8 tr, UINT8 bl, UINT8 br) {
    UINT8 row[2u];

    VBK_REG = VBK_TILES;
    row[0u] = tl; row[1u] = tr;
    set_bkg_tiles(bg_x, bg_y, 2u, 1u, row);
    row[0u] = bl; row[1u] = br;
    set_bkg_tiles(bg_x, (UINT8)(bg_y + 1u), 2u, 1u, row);

    VBK_REG = VBK_ATTRIBUTES;
    row[0u] = renderer_attr_for_context_tile(area, mx, my, 0u, 0u, tl);
    row[1u] = renderer_attr_for_context_tile(area, mx, my, 1u, 0u, tr);
    set_bkg_tiles(bg_x, bg_y, 2u, 1u, row);
    row[0u] = renderer_attr_for_context_tile(area, mx, my, 0u, 1u, bl);
    row[1u] = renderer_attr_for_context_tile(area, mx, my, 1u, 1u, br);
    set_bkg_tiles(bg_x, (UINT8)(bg_y + 1u), 2u, 1u, row);
    VBK_REG = VBK_TILES;
}

/* rpg708:
 * Streamed absolute-coordinate tiles must also carry absolute-coordinate
 * palette attributes.  The legacy attr path re-read the map from area/local
 * coordinates and could therefore pull the player's current chunk palette at
 * sea/land seams.  This helper derives water/land attrs from the resolved kind.
 */
static UINT8 renderer_stream_attr_for_kind_tile(UINT8 area, UINT8 kind, UINT8 subx, UINT8 suby, UINT8 tile) {
    if (kind == FIELD_KIND_KAMINOYAMA_LEFT || kind == FIELD_KIND_KAMINOYAMA_RIGHT) {
        return (UINT8)(((suby == 0u) ? CGB_ATTR_TOWN : CGB_ATTR_GRASS) | WORLD_BIOME_BG_ATTR_BANK);
    }
    if (area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA || area == AREA_PORT) {
        if (kind == FIELD_KIND_LAND_CORNER_UL) return (UINT8)((subx == 1u && suby == 1u) ? CGB_ATTR_WATER : CGB_ATTR_TOWN);
        if (kind == FIELD_KIND_LAND_CORNER_DL) return (UINT8)((subx == 1u && suby == 0u) ? CGB_ATTR_WATER : CGB_ATTR_TOWN);
        if (kind == FIELD_KIND_LAND_CORNER_DR) return (UINT8)((subx == 0u && suby == 0u) ? CGB_ATTR_WATER : CGB_ATTR_TOWN);
        if (kind == FIELD_KIND_LAND_CORNER_UR) return (UINT8)((subx == 0u && suby == 1u) ? CGB_ATTR_WATER : CGB_ATTR_TOWN);
        if (kind == FIELD_KIND_WATER_LEFT) return (UINT8)((subx == 0u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER);
        if (kind == FIELD_KIND_WATER_TOP) return (UINT8)((suby == 0u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER);
        if (kind == FIELD_KIND_WATER_BOTTOM) return (UINT8)((suby == 0u) ? CGB_ATTR_WATER : CGB_ATTR_TOWN);
        if (kind == FIELD_KIND_WATER_FULL) return CGB_ATTR_WATER;
        if (kind == FIELD_KIND_WATER_CORNER_DR) return (UINT8)((subx == 1u && suby == 1u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER);
        if (kind == FIELD_KIND_WATER_CORNER_DL) return (UINT8)((subx == 0u && suby == 1u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER);
        if (kind == FIELD_KIND_WATER_CORNER_UR) return (UINT8)((subx == 1u && suby == 0u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER);
        if (kind == FIELD_KIND_WATER_CORNER_UL) return (UINT8)((subx == 0u && suby == 0u) ? CGB_ATTR_TOWN : CGB_ATTR_WATER);
        if (kind == FIELD_KIND_WATER) return (UINT8)((subx == 0u) ? CGB_ATTR_WATER : CGB_ATTR_TOWN);
        if (kind == FIELD_KIND_SNOW) return (UINT8)(CGB_ATTR_SNOW | WORLD_BIOME_BG_ATTR_BANK);
        if (kind == FIELD_KIND_ICE) return (UINT8)(CGB_ATTR_ICE | WORLD_BIOME_BG_ATTR_BANK);
        if (kind == FIELD_KIND_DESERT) return (UINT8)(CGB_ATTR_DESERT | WORLD_BIOME_BG_ATTR_BANK);
        if (kind == FIELD_KIND_WASTELAND) return (UINT8)(CGB_ATTR_WASTELAND | WORLD_BIOME_BG_ATTR_BANK);
        if (kind == FIELD_KIND_LAVA) return (UINT8)(CGB_ATTR_LAVA | WORLD_BIOME_BG_ATTR_BANK);
        if (kind == FIELD_KIND_BRIDGE || kind == FIELD_KIND_BRIDGE_V) return CGB_ATTR_TOWN;
        if (kind == FIELD_KIND_FOREST) return CGB_ATTR_FOREST;
        if (kind == FIELD_KIND_ROCK || kind == FIELD_KIND_MOUNTAIN || kind == FIELD_KIND_HAZARD) return CGB_ATTR_WALL;
        if (kind == FIELD_KIND_TOWN_MARKER || kind == FIELD_KIND_CHEST || kind == FIELD_KIND_CHEST_ALT) return CGB_ATTR_TOWN;
    }
    return cgb_attr_for_tile(area, tile);
}

static void renderer_write_2x2_with_stream_attrs(UINT8 area, UINT8 kind, UINT8 bg_x, UINT8 bg_y, UINT8 tl, UINT8 tr, UINT8 bl, UINT8 br) {
    UINT8 row[2u];
    VBK_REG = VBK_TILES;
    row[0u] = tl; row[1u] = tr;
    set_bkg_tiles(bg_x, bg_y, 2u, 1u, row);
    row[0u] = bl; row[1u] = br;
    set_bkg_tiles(bg_x, (UINT8)(bg_y + 1u), 2u, 1u, row);

    VBK_REG = VBK_ATTRIBUTES;
    row[0u] = renderer_stream_attr_for_kind_tile(area, kind, 0u, 0u, tl);
    row[1u] = renderer_stream_attr_for_kind_tile(area, kind, 1u, 0u, tr);
    set_bkg_tiles(bg_x, bg_y, 2u, 1u, row);
    row[0u] = renderer_stream_attr_for_kind_tile(area, kind, 0u, 1u, bl);
    row[1u] = renderer_stream_attr_for_kind_tile(area, kind, 1u, 1u, br);
    set_bkg_tiles(bg_x, (UINT8)(bg_y + 1u), 2u, 1u, row);
    VBK_REG = VBK_TILES;
}


/* rpg644: old edge-only seam prefetch was removed.
 * The current streamer uses renderer_stream_write_world_metatile() only,
 * so no legacy local-chunk seam writer can fight with rolling updates.
 */

/* rpg704: 16-bit absolute-world-coordinate renderer.
 *
 * The old streamer still derived visible tiles from world_chunk_x/y plus local
 * player_tx/ty.  world_chunk_x/y is gameplay state and changes when the
 * player center crosses a chunk edge, while the camera can already be several
 * tiles inside a neighbor chunk.  That made sea/land seams flip late, then all
 * at once.
 *
 * Rendering now uses player_world_px/player_world_py as the only source of
 * truth.  Each BG metatile is resolved from an absolute world tile coordinate:
 *   camera_left = (player_world_px - center_x) / 16
 *   gx = camera_left + column
 *   chunk = gx / 16, local = gx % 16
 * This naturally displays 2-4 chunks at once without RAM-caching them.
 */
#if FIELD_WORLD_STREAMING
#define STREAM_VISIBLE_W 10u
#define STREAM_VISIBLE_H 9u
#define STREAM_CACHE_W 16u
#define STREAM_CACHE_H 16u
#define STREAM_DIR_DOWN 0u
#define STREAM_DIR_UP 1u
#define STREAM_DIR_LEFT 2u
#define STREAM_DIR_RIGHT 3u
#define STREAM_DIR_NONE 0xFFu
#define STREAM_CAMERA_CENTER_X 72u
#define STREAM_CAMERA_CENTER_Y 64u
#define STREAM_WORLD_TILE_W 256u
#define STREAM_WORLD_TILE_H 256u
/* rpg889: keep walking work distributed at four cells per frame and use
 * eight cells for flight.  LEFT enters against a vertically tile-aligned
 * 144px viewport, so exactly nine metatiles are visible; UP crosses the
 * half-tile horizontal camera phase and needs eleven.  Do not speculatively
 * start another band after camera sync: an abandoned partial band can wrap to
 * the opposite edge after a turn. */
#define STREAM_WALK_PUMP_BUDGET 4u
#define STREAM_DIAG_PUMP_BUDGET 8u
#define STREAM_FAST_PUMP_BUDGET 8u
#define STREAM_LEFT_VISIBLE_PREFILL STREAM_VISIBLE_H
#define STREAM_UP_VISIBLE_PREFILL (STREAM_VISIBLE_W + 1u)
#define STREAM_FLUSH_BUDGET 2u
#define STREAM_RING_REUSE_DELAY 1u
#define STREAM_PENDING_NONE 0u
#define STREAM_PENDING_COLUMN 1u
#define STREAM_PENDING_ROW 2u


extern UINT16 player_world_px;
extern UINT16 player_world_py;
extern UINT8 player_px;
extern UINT8 player_py;
extern UINT8 airship_boarded_public;

void field_map_render_runtime_sync_player_world(void) BANKED {
    player_world_px = (UINT16)(((UINT16)world_chunk_x << 8u) + (UINT16)player_px);
    player_world_py = (UINT16)(((UINT16)world_chunk_y << 8u) + (UINT16)player_py);
}

void field_map_render_runtime_advance_player_world(INT8 vx, INT8 vy) BANKED {
    UINT16 mask_x;
    UINT16 mask_y;
    mask_x = (UINT16)(((UINT16)world_chunk_w_public << 8u) - 1u);
    mask_y = (UINT16)(((UINT16)world_chunk_h_public << 8u) - 1u);
    if (vx > 0) player_world_px = (UINT16)((player_world_px + 1u) & mask_x);
    else if (vx < 0) player_world_px = (UINT16)((player_world_px - 1u) & mask_x);
    if (vy > 0) player_world_py = (UINT16)((player_world_py + 1u) & mask_y);
    else if (vy < 0) player_world_py = (UINT16)((player_world_py - 1u) & mask_y);
}

static UINT8 renderer_stream_pending;
static UINT8 renderer_stream_pending_area;
static UINT8 renderer_stream_pending_mode;
static UINT8 renderer_stream_pending_dir;
static UINT8 renderer_stream_pending_gx;
static UINT8 renderer_stream_pending_gy;
static UINT8 renderer_stream_pending_left;
static UINT8 renderer_stream_pending_top;
static UINT8 renderer_stream_pending_index;
static UINT8 renderer_stream_pending_limit;
static UINT8 renderer_stream_prefetch_valid;
static UINT8 renderer_stream_prefetch_dir;
static UINT8 renderer_stream_prefetch_left;
static UINT8 renderer_stream_prefetch_top;
static UINT8 renderer_stream_queued_valid;
static UINT8 renderer_stream_queued_area;
static UINT8 renderer_stream_queued_dir;
static UINT8 renderer_stream_last_valid;
static UINT8 renderer_stream_last_left_gx;
static UINT8 renderer_stream_last_top_gy;
/* rpg878: last camera edge actually committed to SCX/SCY at VBlank. */
static UINT8 renderer_stream_committed_valid;
static UINT8 renderer_stream_committed_left_gx;
static UINT8 renderer_stream_committed_top_gy;

/* V015: diagonal dungeon movement owns two independent hidden-edge jobs.
 * The legacy streamer had one pending descriptor, so a diagonal step only
 * prefetched the facing axis and synchronously rebuilt the other axis later. */
static UINT8 renderer_stream_diag_active;
static UINT8 renderer_stream_diag_x_dir;
static UINT8 renderer_stream_diag_y_dir;
static UINT8 renderer_stream_diag_left;
static UINT8 renderer_stream_diag_top;
static UINT8 renderer_stream_diag_x_gx;
static UINT8 renderer_stream_diag_x_index;
static UINT8 renderer_stream_diag_x_consumed;
static UINT8 renderer_stream_diag_y_gy;
static UINT8 renderer_stream_diag_y_index;
static UINT8 renderer_stream_diag_y_consumed;
static UINT8 renderer_stream_diag_axis_toggle;

UINT8 field_stream_trace_head = 0u;
UINT8 field_stream_trace_count = 0u;
UINT8 field_stream_trace_data[FIELD_STREAM_TRACE_CAPACITY][FIELD_STREAM_TRACE_WIDTH];

static void renderer_stream_trace_record(UINT8 op, UINT8 dir, UINT8 gx, UINT8 gy, UINT8 index) {
    UINT8 *r;
    UINT8 slot;
    /* V016: trace logging is a diagnostics feature.  Writing eleven bytes for
     * every streamed cell is expensive on the 64x64 rogue dungeon and is not
     * needed during normal play.  Keep the RPG/world trace unchanged. */
    if (GARAKUTA_DUNGEON_IS_AREA(current_area)) return;
    slot = field_stream_trace_head;
    r = field_stream_trace_data[slot];
    r[0] = op;
    r[1] = dir;
    r[2] = gx;
    r[3] = gy;
    r[4] = (UINT8)((gx << 1u) & 31u);
    r[5] = (UINT8)((gy << 1u) & 31u);
    r[6] = renderer_stream_committed_valid ? renderer_stream_committed_left_gx : 0xFFu;
    r[7] = renderer_stream_committed_valid ? renderer_stream_committed_top_gy : 0xFFu;
    r[8] = SCX_REG;
    r[9] = SCY_REG;
    r[10] = index;
    field_stream_trace_head = (UINT8)((slot + 1u) & (FIELD_STREAM_TRACE_CAPACITY - 1u));
    if (field_stream_trace_count < FIELD_STREAM_TRACE_CAPACITY) field_stream_trace_count++;
}

static UINT8 renderer_stream_is_world_area(UINT8 area) {
    return (UINT8)(area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA || GARAKUTA_DUNGEON_IS_AREA(area));
}

static UINT8 renderer_stream_area_for_world_tile(UINT8 gx, UINT8 gy) {
    return world_map_runtime_area_at_world(gx, gy);
}

static UINT8 renderer_stream_camera_left_world_tile(void) {
    UINT16 px;
    px = (UINT16)(player_world_px - (UINT16)STREAM_CAMERA_CENTER_X);
    return (UINT8)((px >> 4u) & (UINT16)world_tile_mask_x_public);
}

static UINT8 renderer_stream_camera_top_world_tile(void) {
    UINT16 py;
    py = (UINT16)(player_world_py - (UINT16)STREAM_CAMERA_CENTER_Y);
    return (UINT8)((py >> 4u) & (UINT16)world_tile_mask_y_public);
}

static void renderer_stream_diagonal_clear(void);

void field_map_render_runtime_commit_camera_view(UINT8 area) BANKED {
    if (!renderer_stream_is_world_area(area)) {
        renderer_stream_committed_valid = 0u;
        renderer_stream_diagonal_clear();
        return;
    }
    renderer_stream_committed_left_gx = renderer_stream_camera_left_world_tile();
    renderer_stream_committed_top_gy = renderer_stream_camera_top_world_tile();
    renderer_stream_committed_valid = 1u;
}

static INT16 renderer_stream_signed_delta(UINT8 current, UINT8 previous) {
    INT16 d;
    d = (INT16)current - (INT16)previous;
    if (d > 127) d = (INT16)(d - 256);
    if (d < -128) d = (INT16)(d + 256);
    return d;
}

static UINT8 renderer_stream_effective_kind_at_world(UINT8 gx, UINT8 gy, UINT8 *out_area, UINT8 *out_lx, UINT8 *out_ly) {
    UINT8 area;
    UINT8 lx;
    UINT8 ly;
    UINT8 kind;

    gx = (UINT8)(gx & world_tile_mask_x_public);
    gy = (UINT8)(gy & world_tile_mask_y_public);
    area = renderer_stream_area_for_world_tile(gx, gy);
    lx = (UINT8)(gx & 0x0Fu);
    ly = (UINT8)(gy & 0x0Fu);

    if (area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA || GARAKUTA_DUNGEON_IS_AREA(area)) {
        kind = world_chunk_runtime_object16_at_world(gx, gy);
    } else {
        kind = map_data_object16_at(area, lx, ly);
    }

    if (renderer_stream_cell_is_legacy_event_chunk(area, gx, gy)) {
        kind = renderer_force_field_chest_kind_raw(area, lx, ly, kind);
        kind = renderer_force_field_special_kind_raw(area, lx, ly, kind);
    }

    if (world_current_id == WORLD_ID_SURFACE && gy == KAMINOYAMA_MARKER_WORLD_Y) {
        if (gx == KAMINOYAMA_MARKER_WORLD_LEFT_X) kind = FIELD_KIND_KAMINOYAMA_LEFT;
        else if (gx == KAMINOYAMA_MARKER_WORLD_RIGHT_X) kind = FIELD_KIND_KAMINOYAMA_RIGHT;
    }

    if (out_area) *out_area = area;
    if (out_lx) *out_lx = lx;
    if (out_ly) *out_ly = ly;
    return kind;
}

static void renderer_stream_write_town_right_half(UINT8 gx, UINT8 gy) {
    UINT8 area;
    UINT8 lx;
    UINT8 ly;
    UINT8 bg_x;
    UINT8 bg_y;

    gx = (UINT8)(gx & world_tile_mask_x_public);
    gy = (UINT8)(gy & world_tile_mask_y_public);
    area = renderer_stream_area_for_world_tile(gx, gy);
    lx = (UINT8)(gx & 0x0Fu);
    ly = (UINT8)(gy & 0x0Fu);

    bg_x = (UINT8)((gx << 1u) & 31u);
    bg_y = (UINT8)((gy << 1u) & 31u);
    renderer_write_2x2_with_stream_attrs(area, FIELD_KIND_TOWN_MARKER, bg_x, bg_y,
                                         MAP_TILE_TOWN_LOWER_TL, MAP_TILE_TOWN_LOWER_TR,
                                         MAP_TILE_TOWN_LOWER_BL, MAP_TILE_TOWN_LOWER_BR);
}

static void renderer_stream_write_world_metatile(UINT8 gx, UINT8 gy) {
    UINT8 area;
    UINT8 lx;
    UINT8 ly;
    UINT8 bg_x;
    UINT8 bg_y;
    UINT8 tl;
    UINT8 tr;
    UINT8 bl;
    UINT8 br;
    UINT8 kind;
    UINT8 prev_area;
    UINT8 prev_lx;
    UINT8 prev_ly;
    UINT8 prev_kind;

    gx = (UINT8)(gx & world_tile_mask_x_public);
    gy = (UINT8)(gy & world_tile_mask_y_public);

    /* V022: Garakuta now follows the same world-chunk lookup path as Moon. */
    kind = renderer_stream_effective_kind_at_world(gx, gy, &area, &lx, &ly);

    prev_kind = renderer_stream_effective_kind_at_world((UINT8)(gx + world_tile_mask_x_public), gy,
                                                       &prev_area, &prev_lx, &prev_ly);
    if (renderer_should_expand_town_marker(prev_area, prev_kind)) {
        bg_x = (UINT8)((gx << 1u) & 31u);
        bg_y = (UINT8)((gy << 1u) & 31u);
        renderer_write_2x2_with_stream_attrs(prev_area, prev_kind, bg_x, bg_y,
                                             MAP_TILE_TOWN_LOWER_TL, MAP_TILE_TOWN_LOWER_TR,
                                             MAP_TILE_TOWN_LOWER_BL, MAP_TILE_TOWN_LOWER_BR);
        return;
    }

    bg_x = (UINT8)((gx << 1u) & 31u);
    bg_y = (UINT8)((gy << 1u) & 31u);

    /* rpg707:
     * The absolute-coordinate streamer had already resolved the correct tile
     * kind from gx/gy, but then called renderer_prefetch_metatile(area,lx,ly),
     * which re-read map_data_object16_at() from the current/gameplay chunk.
     * That pulled the old local chunk back into the BG ring, so left/up/down
     * seams still looped land or flipped to sea at the player's chunk edge.
     *
     * Use the absolute kind directly.  Area/lx/ly are kept only for palette,
     * chest state and special attr context.
     */
    renderer_select_metatile(area, kind, &tl, &tr, &bl, &br);
    if (renderer_stream_cell_is_legacy_event_chunk(area, gx, gy)) {
        if (field_chest_opened_at_stream_legacy(area, lx, ly, kind)) {
            renderer_apply_open_chest_tiles(area, &tl, &tr, &bl, &br);
        }
    } else if (field_chest_opened_at(area, lx, ly, kind)) {
        renderer_apply_open_chest_tiles(area, &tl, &tr, &bl, &br);
    }
    renderer_write_2x2_with_stream_attrs(area, kind, bg_x, bg_y, tl, tr, bl, br);

    if (renderer_should_expand_town_marker(area, kind)) {
        renderer_stream_write_town_right_half((UINT8)(gx + 1u), gy);
    }
}

static void renderer_stream_sync_column(UINT8 gx, UINT8 top) {
    UINT8 i;
    UINT8 gy;
    gx = (UINT8)(gx & world_tile_mask_x_public);
    for (i = 0u; i < STREAM_CACHE_H; i++) {
        gy = (UINT8)((top + i) & world_tile_mask_y_public);
        renderer_stream_trace_record(1u, STREAM_DIR_NONE, gx, gy, i);
        renderer_stream_write_world_metatile(gx, gy);
        if ((i & 3u) == 3u) audio_update();
    }
}

static void renderer_stream_sync_row(UINT8 gy, UINT8 left) {
    UINT8 i;
    UINT8 gx;
    gy = (UINT8)(gy & world_tile_mask_y_public);
    for (i = 0u; i < STREAM_CACHE_W; i++) {
        gx = (UINT8)((left + i) & world_tile_mask_x_public);
        renderer_stream_trace_record(2u, STREAM_DIR_NONE, gx, gy, i);
        renderer_stream_write_world_metatile(gx, gy);
        if ((i & 3u) == 3u) audio_update();
    }
}

/* rpg713:
 * Cave/town/chest feature tiles can sit exactly on a chunk edge.  When the
 * player walks left-to-right, the feature may first become visible in the
 * partially exposed 11th metatile column, not in the 10 fully visible columns.
 * rpg712 checked only one visible edge column, so a cave on the left edge of
 * the next chunk could be skipped until a later cache refresh.
 *
 * Scan a tiny front-porch band around the entering edge and rewrite only the
 * feature cells found there.  This keeps normal scrolling light while making
 * edge features deterministic regardless of approach direction.
 */
static UINT8 renderer_stream_kind_is_feature(UINT8 kind) {
    return (UINT8)(kind == FIELD_KIND_CAVE_ENTRANCE ||
                   kind == FIELD_KIND_TOWN_MARKER ||
                   kind == FIELD_KIND_CHEST ||
                   kind == FIELD_KIND_CHEST_ALT);
}

static void renderer_stream_sync_feature_cell_if_needed(UINT8 gx, UINT8 gy) {
    UINT8 area;
    UINT8 lx;
    UINT8 ly;
    UINT8 kind;

    gx = (UINT8)(gx & world_tile_mask_x_public);
    gy = (UINT8)(gy & world_tile_mask_y_public);
    kind = renderer_stream_effective_kind_at_world(gx, gy, &area, &lx, &ly);
    if (renderer_stream_kind_is_feature(kind)) {
        renderer_stream_write_world_metatile(gx, gy);
    }
}

static void renderer_stream_sync_feature_column(UINT8 gx, UINT8 top) {
    UINT8 i;
    UINT8 gy;

    gx = (UINT8)(gx & world_tile_mask_x_public);
    for (i = 0u; i < (UINT8)(STREAM_VISIBLE_H + 1u); i++) {
        gy = (UINT8)((top + i) & world_tile_mask_y_public);
        renderer_stream_sync_feature_cell_if_needed(gx, gy);
    }
}

static void renderer_stream_sync_feature_row(UINT8 gy, UINT8 left) {
    UINT8 i;
    UINT8 gx;

    gy = (UINT8)(gy & world_tile_mask_y_public);
    for (i = 0u; i < (UINT8)(STREAM_VISIBLE_W + 1u); i++) {
        gx = (UINT8)((left + i) & world_tile_mask_x_public);
        renderer_stream_sync_feature_cell_if_needed(gx, gy);
    }
}

static UINT8 renderer_stream_near_chunk_edge_x(UINT8 left, INT8 dir) {
    UINT8 local;
    local = (dir > 0) ? (UINT8)((left + STREAM_VISIBLE_W) & 0x0Fu) : (UINT8)(left & 0x0Fu);
    return (UINT8)(local <= 1u || local >= 14u);
}

static UINT8 renderer_stream_near_chunk_edge_y(UINT8 top, INT8 dir) {
    UINT8 local;
    local = (dir > 0) ? (UINT8)((top + STREAM_VISIBLE_H) & 0x0Fu) : (UINT8)(top & 0x0Fu);
    return (UINT8)(local <= 1u || local >= 14u);
}

static void renderer_stream_sync_entering_feature_columns(UINT8 left, UINT8 top, INT8 dir) {
    if (dir > 0) {
        renderer_stream_sync_feature_column((UINT8)(left + (STREAM_VISIBLE_W - 1u)), top);
        renderer_stream_sync_feature_column((UINT8)(left + STREAM_VISIBLE_W), top);
        renderer_stream_sync_feature_column((UINT8)(left + STREAM_VISIBLE_W + 1u), top);
    } else {
        renderer_stream_sync_feature_column(left, top);
        renderer_stream_sync_feature_column((UINT8)(left + world_tile_mask_x_public), top);
    }
}

static void renderer_stream_sync_entering_feature_rows(UINT8 left, UINT8 top, INT8 dir) {
    if (dir > 0) {
        renderer_stream_sync_feature_row((UINT8)(top + (STREAM_VISIBLE_H - 1u)), left);
        renderer_stream_sync_feature_row((UINT8)(top + STREAM_VISIBLE_H), left);
        renderer_stream_sync_feature_row((UINT8)(top + STREAM_VISIBLE_H + 1u), left);
    } else {
        renderer_stream_sync_feature_row(top, left);
        renderer_stream_sync_feature_row((UINT8)(top + world_tile_mask_y_public), left);
    }
}

static void renderer_stream_refresh_full_bg_from_camera(void) {
    UINT8 dx;
    UINT8 dy;
    UINT8 left;
    UINT8 top;
    UINT8 gx;
    UINT8 gy;

    left = renderer_stream_camera_left_world_tile();
    top = renderer_stream_camera_top_world_tile();

    for (dy = 0u; dy < STREAM_CACHE_H; dy++) {
        gy = (UINT8)((top + dy) & world_tile_mask_y_public);
        for (dx = 0u; dx < STREAM_CACHE_W; dx++) {
            gx = (UINT8)((left + dx) & world_tile_mask_x_public);
            renderer_stream_write_world_metatile(gx, gy);
        }
    }

    renderer_stream_last_left_gx = left;
    renderer_stream_last_top_gy = top;
    renderer_stream_last_valid = 1u;
    renderer_stream_prefetch_valid = 0u;
}

static void renderer_stream_pump_pending_budget(UINT8 budget);

static UINT8 renderer_stream_prefetch_matches(UINT8 dir, UINT8 left, UINT8 top) {
    if (!renderer_stream_prefetch_valid) return 0u;
    if (renderer_stream_prefetch_dir != dir) return 0u;

    /* rpg887: a completed row/column covers all 16 cross-axis ring slots, so
     * matching must depend only on the streamed axis.  Requiring the old
     * cross-axis origin caused a false miss after a turn and triggered a late
     * synchronous rewrite after the strip was already visible. */
    if (dir == STREAM_DIR_RIGHT &&
        renderer_stream_signed_delta(left, renderer_stream_prefetch_left) == 1) return 1u;
    if (dir == STREAM_DIR_LEFT &&
        renderer_stream_signed_delta(left, renderer_stream_prefetch_left) == -1) return 1u;
    if (dir == STREAM_DIR_DOWN &&
        renderer_stream_signed_delta(top, renderer_stream_prefetch_top) == 1) return 1u;
    if (dir == STREAM_DIR_UP &&
        renderer_stream_signed_delta(top, renderer_stream_prefetch_top) == -1) return 1u;
    return 0u;
}

/* rpg710:
 * Up and right can expose a new BG row/column before the queued prefetch has
 * finished, because the camera center is fractional horizontally and exactly
 * tile-aligned vertically.  rpg709 treated an in-progress prefetch as a miss
 * and synchronously drew a whole row/column, causing the visible hitch.
 * If the pending job is for the row/column that is entering the screen, keep
 * streaming it in small budgets instead of doing a blocking full sync.
 */
static UINT8 renderer_stream_pending_matches(UINT8 dir, UINT8 left, UINT8 top) {
    if (!renderer_stream_pending) return 0u;
    if (renderer_stream_pending_dir != dir) return 0u;
    if (dir == STREAM_DIR_RIGHT &&
        renderer_stream_signed_delta(left, renderer_stream_pending_left) == 1) return 1u;
    if (dir == STREAM_DIR_LEFT &&
        renderer_stream_signed_delta(left, renderer_stream_pending_left) == -1) return 1u;
    if (dir == STREAM_DIR_DOWN &&
        renderer_stream_signed_delta(top, renderer_stream_pending_top) == 1) return 1u;
    if (dir == STREAM_DIR_UP &&
        renderer_stream_signed_delta(top, renderer_stream_pending_top) == -1) return 1u;
    return 0u;
}

static UINT8 renderer_stream_prefetch_or_pending_matches(UINT8 dir, UINT8 left, UINT8 top) {
    UINT8 remaining;
    if (renderer_stream_prefetch_matches(dir, left, top)) return 1u;
    if (renderer_stream_pending_matches(dir, left, top)) {
        /* V019 Garakuta: the 16x16 BG ring is wider/taller than the visible
         * 10x9-metatile viewport.  RIGHT/DOWN therefore introduce a far-edge
         * cache band that stays offscreen for several whole player steps.
         * Do not finish all remaining cells synchronously when the camera
         * advances one tile.  Keep the band alive and let the normal per-frame
         * pump retire it over subsequent frames.  LEFT/UP are already filled
         * before exposure, so this also safely accepts their completed/active
         * job without a blocking tail flush. */
        if (GARAKUTA_DUNGEON_IS_AREA(current_area)) return 1u;

        /* RPG overworld keeps the conservative legacy behavior. */
        remaining = (UINT8)(renderer_stream_pending_limit - renderer_stream_pending_index);
        renderer_stream_pump_pending_budget(remaining);
        if (renderer_stream_pending) return 0u;
        return renderer_stream_prefetch_matches(dir, left, top);
    }
    return 0u;
}

static void renderer_stream_current_origin(UINT8 *left, UINT8 *top) {
    if (renderer_stream_committed_valid) {
        *left = renderer_stream_committed_left_gx;
        *top = renderer_stream_committed_top_gy;
    } else {
        *left = renderer_stream_camera_left_world_tile();
        *top = renderer_stream_camera_top_world_tile();
    }
}

static void renderer_stream_diagonal_clear(void) {
    renderer_stream_diag_active = 0u;
    renderer_stream_diag_x_index = 0u;
    renderer_stream_diag_y_index = 0u;
    renderer_stream_diag_x_consumed = 0u;
    renderer_stream_diag_y_consumed = 0u;
    renderer_stream_diag_axis_toggle = 0u;
}

static UINT8 renderer_stream_diagonal_x_safe(void) {
    UINT8 left;
    if (!renderer_stream_diag_active || renderer_stream_diag_x_index >= STREAM_CACHE_H) return 0u;
    if (renderer_stream_diag_x_dir == STREAM_DIR_LEFT) return 1u;
    if (!renderer_stream_committed_valid) return 0u;
    left = renderer_stream_committed_left_gx;
    return (UINT8)(renderer_stream_signed_delta(left, renderer_stream_diag_left) >= 1);
}

static UINT8 renderer_stream_diagonal_y_safe(void) {
    UINT8 top;
    if (!renderer_stream_diag_active || renderer_stream_diag_y_index >= STREAM_CACHE_W) return 0u;
    if (renderer_stream_diag_y_dir == STREAM_DIR_UP) return 1u;
    if (!renderer_stream_committed_valid) return 0u;
    top = renderer_stream_committed_top_gy;
    return (UINT8)(renderer_stream_signed_delta(top, renderer_stream_diag_top) >= 1);
}

static void renderer_stream_diagonal_finish_if_retired(void) {
    if (!renderer_stream_diag_active) return;
    if (renderer_stream_diag_x_index < STREAM_CACHE_H) return;
    if (renderer_stream_diag_y_index < STREAM_CACHE_W) return;
    if (!renderer_stream_diag_x_consumed || !renderer_stream_diag_y_consumed) return;
    renderer_stream_diagonal_clear();
}

static void renderer_stream_diagonal_pump(UINT8 budget) {
    UINT8 n;
    UINT8 use_x;
    UINT8 gy;
    UINT8 gx;

    if (!renderer_stream_diag_active) return;
    for (n = 0u; n < budget; n++) {
        use_x = renderer_stream_diag_axis_toggle;
        renderer_stream_diag_axis_toggle ^= 1u;

        if (use_x) {
            if (!renderer_stream_diagonal_x_safe()) {
                if (!renderer_stream_diagonal_y_safe()) continue;
                use_x = 0u;
            }
        } else {
            if (!renderer_stream_diagonal_y_safe()) {
                if (!renderer_stream_diagonal_x_safe()) continue;
                use_x = 1u;
            }
        }

        if (use_x) {
            gy = (UINT8)((renderer_stream_diag_top + renderer_stream_diag_x_index) & world_tile_mask_y_public);
            renderer_stream_trace_record(5u, renderer_stream_diag_x_dir,
                                         renderer_stream_diag_x_gx, gy,
                                         renderer_stream_diag_x_index);
            renderer_stream_write_world_metatile(renderer_stream_diag_x_gx, gy);
            renderer_stream_diag_x_index++;
        } else {
            gx = (UINT8)((renderer_stream_diag_left + renderer_stream_diag_y_index) & world_tile_mask_x_public);
            renderer_stream_trace_record(6u, renderer_stream_diag_y_dir,
                                         gx, renderer_stream_diag_y_gy,
                                         renderer_stream_diag_y_index);
            renderer_stream_write_world_metatile(gx, renderer_stream_diag_y_gy);
            renderer_stream_diag_y_index++;
        }
        if ((n & 1u) == 1u) audio_update();
    }
    renderer_stream_diagonal_finish_if_retired();
}

static UINT8 renderer_stream_diagonal_covers(UINT8 dir, UINT8 left, UINT8 top) {
    INT16 delta;
    if (!renderer_stream_diag_active) return 0u;

    if (dir == renderer_stream_diag_x_dir) {
        delta = renderer_stream_signed_delta(left, renderer_stream_diag_left);
        if ((dir == STREAM_DIR_RIGHT && delta != 1) ||
            (dir == STREAM_DIR_LEFT && delta != -1)) return 0u;
        /* LEFT enters immediately on the visible edge.  Require the visible
         * vertical span to be ready before suppressing the synchronous fallback. */
        if (dir == STREAM_DIR_LEFT && renderer_stream_diag_x_index < STREAM_LEFT_VISIBLE_PREFILL) return 0u;
        return 1u;
    }

    if (dir == renderer_stream_diag_y_dir) {
        delta = renderer_stream_signed_delta(top, renderer_stream_diag_top);
        if ((dir == STREAM_DIR_DOWN && delta != 1) ||
            (dir == STREAM_DIR_UP && delta != -1)) return 0u;
        /* UP likewise exposes a visible row immediately. */
        if (dir == STREAM_DIR_UP && renderer_stream_diag_y_index < STREAM_UP_VISIBLE_PREFILL) return 0u;
        return 1u;
    }
    return 0u;
}

static void renderer_stream_diagonal_consume(UINT8 dir, UINT8 left, UINT8 top) {
    if (!renderer_stream_diag_active) return;
    if (dir == renderer_stream_diag_x_dir && renderer_stream_diagonal_covers(dir, left, top)) {
        renderer_stream_diag_x_consumed = 1u;
    }
    if (dir == renderer_stream_diag_y_dir && renderer_stream_diagonal_covers(dir, left, top)) {
        renderer_stream_diag_y_consumed = 1u;
    }
    renderer_stream_diagonal_finish_if_retired();
}

static void renderer_stream_begin_diagonal_prefetch(UINT8 area, UINT8 x_dir, UINT8 y_dir) {
    UINT8 left;
    UINT8 top;

    if (!renderer_stream_is_world_area(area)) {
        renderer_stream_diagonal_clear();
        return;
    }
    if (!renderer_stream_last_valid) renderer_stream_refresh_full_bg_from_camera();
    renderer_stream_current_origin(&left, &top);

    /* Diagonal mode replaces the one-deep cardinal queue for this step. */
    renderer_stream_pending = 0u;
    renderer_stream_pending_mode = STREAM_PENDING_NONE;
    renderer_stream_prefetch_valid = 0u;
    renderer_stream_queued_valid = 0u;

    renderer_stream_diag_active = 1u;
    renderer_stream_diag_x_dir = x_dir;
    renderer_stream_diag_y_dir = y_dir;
    renderer_stream_diag_left = left;
    renderer_stream_diag_top = top;
    renderer_stream_diag_x_gx = (x_dir == STREAM_DIR_RIGHT) ?
        (UINT8)((left + STREAM_CACHE_W) & world_tile_mask_x_public) :
        (UINT8)((left + world_tile_mask_x_public) & world_tile_mask_x_public);
    renderer_stream_diag_y_gy = (y_dir == STREAM_DIR_DOWN) ?
        (UINT8)((top + STREAM_CACHE_H) & world_tile_mask_y_public) :
        (UINT8)((top + world_tile_mask_y_public) & world_tile_mask_y_public);
    renderer_stream_diag_x_index = 0u;
    renderer_stream_diag_y_index = 0u;
    renderer_stream_diag_x_consumed = 0u;
    renderer_stream_diag_y_consumed = 0u;
    renderer_stream_diag_axis_toggle = 0u;
    renderer_stream_pending_area = area;
}

static void renderer_stream_begin_prefetch(UINT8 area, UINT8 dir) {
    UINT8 left;
    UINT8 top;

    if (!renderer_stream_is_world_area(area)) {
        renderer_stream_pending = 0u;
        renderer_stream_pending_mode = STREAM_PENDING_NONE;
        renderer_stream_prefetch_valid = 0u;
        return;
    }

    if (!renderer_stream_last_valid) {
        renderer_stream_refresh_full_bg_from_camera();
    }

    renderer_stream_current_origin(&left, &top);

    renderer_stream_pending = 1u;
    renderer_stream_pending_area = area;
    renderer_stream_pending_dir = dir;
    renderer_stream_pending_left = left;
    renderer_stream_pending_top = top;
    renderer_stream_pending_index = 0u;

    if (dir == STREAM_DIR_RIGHT) {
        renderer_stream_pending_mode = STREAM_PENDING_COLUMN;
        renderer_stream_pending_gx = (UINT8)((left + STREAM_CACHE_W) & world_tile_mask_x_public);
        renderer_stream_pending_gy = top;
        renderer_stream_pending_limit = STREAM_CACHE_H;
    } else if (dir == STREAM_DIR_LEFT) {
        renderer_stream_pending_mode = STREAM_PENDING_COLUMN;
        renderer_stream_pending_gx = (UINT8)((left + world_tile_mask_x_public) & world_tile_mask_x_public);
        renderer_stream_pending_gy = top;
        renderer_stream_pending_limit = STREAM_CACHE_H;
    } else if (dir == STREAM_DIR_DOWN) {
        renderer_stream_pending_mode = STREAM_PENDING_ROW;
        renderer_stream_pending_gx = left;
        renderer_stream_pending_gy = (UINT8)((top + STREAM_CACHE_H) & world_tile_mask_y_public);
        renderer_stream_pending_limit = STREAM_CACHE_W;
    } else if (dir == STREAM_DIR_UP) {
        renderer_stream_pending_mode = STREAM_PENDING_ROW;
        renderer_stream_pending_gx = left;
        renderer_stream_pending_gy = (UINT8)((top + world_tile_mask_y_public) & world_tile_mask_y_public);
        renderer_stream_pending_limit = STREAM_CACHE_W;
    } else {
        renderer_stream_pending = 0u;
        renderer_stream_pending_mode = STREAM_PENDING_NONE;
    }
}

static void renderer_stream_schedule_prefetch(UINT8 area, UINT8 dir) {
    UINT8 remaining;

    if (renderer_stream_diag_active) {
        /* A turn immediately after a diagonal step is rare. Finish any hidden
         * diagonal strip before reusing its ring slots for a cardinal job. */
        renderer_stream_diagonal_pump((UINT8)(STREAM_CACHE_W + STREAM_CACHE_H));
        renderer_stream_diagonal_clear();
    }

    if (!renderer_stream_is_world_area(area)) {
        renderer_stream_pending = 0u;
        renderer_stream_pending_mode = STREAM_PENDING_NONE;
        renderer_stream_prefetch_valid = 0u;
        renderer_stream_queued_valid = 0u;
        return;
    }

    /* rpg889: preserve the band that belongs to the camera movement committed
     * on the previous VBlank.  If the next held step is already requested,
     * queue only its direction; camera_sync consumes the completed descriptor
     * first and then starts the queued band from the new committed origin. */
    if (renderer_stream_pending) {
        if (renderer_stream_pending_dir != dir) {
            /* Direction changes are rare.  If the old hidden-edge job wrote any
             * cells, finish its 16-cell band before replacing it so no mixed
             * ring slot can later wrap into view.  An unsafe RIGHT/DOWN job has
             * index zero and can be discarded without touching VRAM. */
            if (renderer_stream_pending_index != 0u) {
                remaining = (UINT8)(renderer_stream_pending_limit - renderer_stream_pending_index);
                renderer_stream_pump_pending_budget(remaining);
            }
            renderer_stream_pending = 0u;
            renderer_stream_pending_mode = STREAM_PENDING_NONE;
            renderer_stream_prefetch_valid = 0u;
            renderer_stream_queued_valid = 0u;
            renderer_stream_begin_prefetch(area, dir);
            return;
        }
        renderer_stream_queued_valid = 1u;
        renderer_stream_queued_area = area;
        renderer_stream_queued_dir = dir;
        return;
    }

    if (renderer_stream_prefetch_valid) {
        renderer_stream_queued_valid = 1u;
        renderer_stream_queued_area = area;
        renderer_stream_queued_dir = dir;
        return;
    }

    renderer_stream_begin_prefetch(area, dir);
}

static void renderer_stream_mark_prefetch_done(void) {
    renderer_stream_prefetch_valid = 1u;
    renderer_stream_prefetch_dir = renderer_stream_pending_dir;
    renderer_stream_prefetch_left = renderer_stream_pending_left;
    renderer_stream_prefetch_top = renderer_stream_pending_top;
}

static UINT8 renderer_stream_pending_safe_to_pump(void) {
    UINT8 left;
    UINT8 top;

    if (!renderer_stream_pending) return 0u;

    /* rpg714:
     * RIGHT and DOWN prefetch columns/rows are the far edge of the 16-metatile
     * BG cache.  Their BG slots are the same slots as the current left/top
     * edge.  Pumping them at movement-start overwrites still-visible cells,
     * which erased caves/chests a few tiles after a chunk boundary when coming
     * from left to right.
     *
     * Wait until the camera-left/top metatile has actually advanced before
     * drawing those wrapped slots.  LEFT/UP use the opposite hidden edge and
     * remain safe to pump immediately.
     */
    if (renderer_stream_pending_dir == STREAM_DIR_RIGHT) {
        if (!renderer_stream_committed_valid) return 0u;
        left = renderer_stream_committed_left_gx;
        return (UINT8)(renderer_stream_signed_delta(left, renderer_stream_pending_left) >= 1);
    }
    if (renderer_stream_pending_dir == STREAM_DIR_DOWN) {
        if (!renderer_stream_committed_valid) return 0u;
        top = renderer_stream_committed_top_gy;
        return (UINT8)(renderer_stream_signed_delta(top, renderer_stream_pending_top) >= 1);
    }
    return 1u;
}

static UINT8 renderer_stream_frame_pump_budget(UINT8 base_budget) {
    if (!renderer_stream_pending || renderer_stream_pending_index != 0u) {
        return base_budget;
    }

    /* pending_gy/pending_gx are aligned to the committed camera origin.  The
     * first cells therefore cover the exact visible span, unlike rpg886 where
     * a stale cross-axis origin could leave one wrapped half-cell unprepared. */
    if (renderer_stream_pending_dir == STREAM_DIR_LEFT) {
        return (UINT8)STREAM_LEFT_VISIBLE_PREFILL;
    }
    if (renderer_stream_pending_dir == STREAM_DIR_UP) {
        return (UINT8)STREAM_UP_VISIBLE_PREFILL;
    }

    return base_budget;
}

static void renderer_stream_pump_pending_budget(UINT8 budget) {
    UINT8 n;
    UINT8 gx;
    UINT8 gy;

    if (!renderer_stream_pending) return;
    if (!renderer_stream_pending_safe_to_pump()) return;

    for (n = 0u; n < budget && renderer_stream_pending_index < renderer_stream_pending_limit; n++) {
        if (renderer_stream_pending_mode == STREAM_PENDING_COLUMN) {
            gy = (UINT8)((renderer_stream_pending_gy + renderer_stream_pending_index) & world_tile_mask_y_public);
            renderer_stream_trace_record(3u, renderer_stream_pending_dir, renderer_stream_pending_gx, gy, renderer_stream_pending_index);
            renderer_stream_write_world_metatile(renderer_stream_pending_gx, gy);
        } else if (renderer_stream_pending_mode == STREAM_PENDING_ROW) {
            gx = (UINT8)((renderer_stream_pending_gx + renderer_stream_pending_index) & world_tile_mask_x_public);
            renderer_stream_trace_record(4u, renderer_stream_pending_dir, gx, renderer_stream_pending_gy, renderer_stream_pending_index);
            renderer_stream_write_world_metatile(gx, renderer_stream_pending_gy);
        }
        renderer_stream_pending_index++;
        if ((n & 1u) == 1u) audio_update();
    }

    if (renderer_stream_pending_index >= renderer_stream_pending_limit) {
        renderer_stream_mark_prefetch_done();
        renderer_stream_pending = 0u;
        renderer_stream_pending_mode = STREAM_PENDING_NONE;
        /* Keep the next job queued until this completed prefetch is consumed
         * by camera_sync.  Starting it immediately can overwrite the single
         * completed-prefetch descriptor during fast LEFT/UP movement. */
    }
}

void field_map_render_runtime_stream_camera_sync(UINT8 area) BANKED {
    UINT8 left;
    UINT8 top;
    INT16 dx;
    INT16 dy;

    if (!renderer_stream_is_world_area(area)) {
        renderer_stream_last_valid = 0u;
        renderer_stream_pending = 0u;
        renderer_stream_pending_mode = STREAM_PENDING_NONE;
        renderer_stream_prefetch_valid = 0u;
        renderer_stream_queued_valid = 0u;
        renderer_stream_committed_valid = 0u;
        renderer_stream_diagonal_clear();
        return;
    }

    /* rpg878: process ring reuse only from the camera edge already committed
     * to SCX/SCY.  The logical player/camera can be 8px ahead during fast
     * movement, but those future coordinates must not recycle the still-visible
     * left/top ring slots. */
    if (!renderer_stream_committed_valid) return;
    left = renderer_stream_committed_left_gx;
    top = renderer_stream_committed_top_gy;

    if (!renderer_stream_last_valid) {
        renderer_stream_refresh_full_bg_from_camera();
        return;
    }

    dx = renderer_stream_signed_delta(left, renderer_stream_last_left_gx);
    dy = renderer_stream_signed_delta(top, renderer_stream_last_top_gy);

    if (dx > 1 || dx < -1 || dy > 1 || dy < -1) {
        renderer_stream_refresh_full_bg_from_camera();
        renderer_stream_prefetch_valid = 0u;
        renderer_stream_pending = 0u;
        renderer_stream_queued_valid = 0u;
        renderer_stream_diagonal_clear();
        return;
    }

    if (dx > 0) {
        if (!renderer_stream_prefetch_or_pending_matches(STREAM_DIR_RIGHT, left, top) &&
            !renderer_stream_diagonal_covers(STREAM_DIR_RIGHT, left, top)) {
            renderer_stream_sync_column((UINT8)(left + (STREAM_CACHE_W - 1u)), top);
        }
        renderer_stream_diagonal_consume(STREAM_DIR_RIGHT, left, top);
        /* rpg783: the expensive front-porch feature scan is only required
         * near a 16x16 chunk seam.  Normal tile boundaries are already kept
         * correct by the rolling cache/prefetch job. */
        if (!GARAKUTA_DUNGEON_IS_AREA(area) && renderer_stream_near_chunk_edge_x(left, 1)) {
            renderer_stream_sync_entering_feature_columns(left, top, 1);
        }
        renderer_stream_prefetch_valid = 0u;
    } else if (dx < 0) {
        if (!renderer_stream_prefetch_or_pending_matches(STREAM_DIR_LEFT, left, top) &&
            !renderer_stream_diagonal_covers(STREAM_DIR_LEFT, left, top)) {
            renderer_stream_sync_column(left, top);
        }
        renderer_stream_diagonal_consume(STREAM_DIR_LEFT, left, top);
        if (!GARAKUTA_DUNGEON_IS_AREA(area) && renderer_stream_near_chunk_edge_x(left, -1)) {
            renderer_stream_sync_entering_feature_columns(left, top, -1);
        }
        renderer_stream_prefetch_valid = 0u;
    }

    if (dy > 0) {
        if (!renderer_stream_prefetch_or_pending_matches(STREAM_DIR_DOWN, left, top) &&
            !renderer_stream_diagonal_covers(STREAM_DIR_DOWN, left, top)) {
            renderer_stream_sync_row((UINT8)(top + (STREAM_CACHE_H - 1u)), left);
        }
        renderer_stream_diagonal_consume(STREAM_DIR_DOWN, left, top);
        if (!GARAKUTA_DUNGEON_IS_AREA(area) && renderer_stream_near_chunk_edge_y(top, 1)) {
            renderer_stream_sync_entering_feature_rows(left, top, 1);
        }
        renderer_stream_prefetch_valid = 0u;
    } else if (dy < 0) {
        if (!renderer_stream_prefetch_or_pending_matches(STREAM_DIR_UP, left, top) &&
            !renderer_stream_diagonal_covers(STREAM_DIR_UP, left, top)) {
            renderer_stream_sync_row(top, left);
        }
        renderer_stream_diagonal_consume(STREAM_DIR_UP, left, top);
        if (!GARAKUTA_DUNGEON_IS_AREA(area) && renderer_stream_near_chunk_edge_y(top, -1)) {
            renderer_stream_sync_entering_feature_rows(left, top, -1);
        }
        renderer_stream_prefetch_valid = 0u;
    }

    renderer_stream_last_left_gx = left;
    renderer_stream_last_top_gy = top;

    if (!renderer_stream_prefetch_valid && !renderer_stream_pending && renderer_stream_queued_valid) {
        UINT8 queued_area;
        UINT8 queued_dir;
        queued_area = renderer_stream_queued_area;
        queued_dir = renderer_stream_queued_dir;
        renderer_stream_queued_valid = 0u;
        renderer_stream_begin_prefetch(queued_area, queued_dir);
    }

}

#else /* FIELD_WORLD_STREAMING */

UINT8 field_stream_trace_head = 0u;
UINT8 field_stream_trace_count = 0u;
UINT8 field_stream_trace_data[FIELD_STREAM_TRACE_CAPACITY][FIELD_STREAM_TRACE_WIDTH];

void field_map_render_runtime_sync_player_world(void) BANKED { }
void field_map_render_runtime_advance_player_world(INT8 vx, INT8 vy) BANKED { (void)vx; (void)vy; }
void field_map_render_runtime_commit_camera_view(UINT8 area) BANKED { (void)area; }
void field_map_render_runtime_stream_camera_sync(UINT8 area) BANKED { (void)area; }
void field_map_render_runtime_stream_band_slice(UINT8 area, UINT8 tx, UINT8 ty, UINT8 dir, UINT8 start_index, UINT8 count) BANKED { (void)area; (void)tx; (void)ty; (void)dir; (void)start_index; (void)count; }
void field_map_render_runtime_stream_band(UINT8 area, UINT8 tx, UINT8 ty, UINT8 dir) BANKED { (void)area; (void)tx; (void)ty; (void)dir; }
void field_map_render_runtime_stream_band_queue(UINT8 area, UINT8 tx, UINT8 ty, UINT8 dir) BANKED { (void)area; (void)tx; (void)ty; (void)dir; }
void field_map_render_runtime_stream_band_cancel(void) BANKED { }
void field_map_render_runtime_stream_band_pump(void) BANKED { }
void field_map_render_runtime_stream_band_flush(void) BANKED { }

#endif /* FIELD_WORLD_STREAMING */

void field_map_render_runtime_refresh_metatile(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    UINT8 tl;
    UINT8 tr;
    UINT8 bl;
    UINT8 br;
    UINT8 bg_x;
    UINT8 bg_y;

    if (tx >= DRAW_MAP16_W || ty >= DRAW_MAP16_H) return;

#if FIELD_WORLD_STREAMING
    /* V014 pickup refresh: streamed dungeons use absolute ring coordinates.
     * Repaint only the one 16x16 cell that changed; never blank/rebuild BG. */
    if (GARAKUTA_DUNGEON_IS_AREA(area)) {
        UINT8 gx;
        UINT8 gy;
        gx = (UINT8)((world_chunk_x << 4u) + tx);
        gy = (UINT8)((world_chunk_y << 4u) + ty);
        audio_wait_vbl();
        renderer_stream_write_world_metatile(gx, gy);
        return;
    }
#endif

    /* rpg808: chest open/close changes only one 16x16 metatile.  Preserve the
     * field, OAM, camera and already-loaded tile data instead of rebuilding the
     * entire 32x32 BG map. */
    renderer_prefetch_metatile(area, tx, ty, &tl, &tr, &bl, &br);
    bg_x = (UINT8)((tx << 1u) & 31u);
    bg_y = (UINT8)((ty << 1u) & 31u);
    audio_wait_vbl();
    renderer_write_2x2_with_attrs(area, tx, ty, bg_x, bg_y, tl, tr, bl, br);
}

#if FIELD_WORLD_STREAMING
void field_map_render_runtime_stream_band_slice(UINT8 area, UINT8 tx, UINT8 ty, UINT8 dir, UINT8 start_index, UINT8 count) BANKED {
    (void)tx; (void)ty; (void)start_index; (void)count;
    renderer_stream_schedule_prefetch(area, dir);
    renderer_stream_pump_pending_budget(renderer_stream_frame_pump_budget(STREAM_WALK_PUMP_BUDGET));
}

void field_map_render_runtime_stream_band(UINT8 area, UINT8 tx, UINT8 ty, UINT8 dir) BANKED {
    (void)tx; (void)ty;
    renderer_stream_schedule_prefetch(area, dir);
    renderer_stream_pump_pending_budget(renderer_stream_frame_pump_budget(STREAM_WALK_PUMP_BUDGET));
}

void field_map_render_runtime_stream_band_queue(UINT8 area, UINT8 tx, UINT8 ty, UINT8 dir) BANKED {
    UINT8 current_gx;
    UINT8 current_gy;
    UINT8 target_gx;
    UINT8 target_gy;
    INT16 dx;
    INT16 dy;
    UINT8 x_dir;
    UINT8 y_dir;

    if (GARAKUTA_DUNGEON_IS_AREA(area)) {
        current_gx = (UINT8)((player_world_px >> 4u) & world_tile_mask_x_public);
        current_gy = (UINT8)((player_world_py >> 4u) & world_tile_mask_y_public);
        target_gx = current_gx;
        target_gy = current_gy;
        if (dir == STREAM_DIR_RIGHT || dir == 5u || dir == 7u) target_gx = (UINT8)((current_gx + 1u) & world_tile_mask_x_public);
        else if (dir == STREAM_DIR_LEFT || dir == 4u || dir == 6u) target_gx = (UINT8)((current_gx + world_tile_mask_x_public) & world_tile_mask_x_public);
        if (dir == STREAM_DIR_DOWN || dir == 4u || dir == 5u) target_gy = (UINT8)((current_gy + 1u) & world_tile_mask_y_public);
        else if (dir == STREAM_DIR_UP || dir == 6u || dir == 7u) target_gy = (UINT8)((current_gy + world_tile_mask_y_public) & world_tile_mask_y_public);
        dx = renderer_stream_signed_delta(target_gx, current_gx);
        dy = renderer_stream_signed_delta(target_gy, current_gy);
        if (dx != 0 && dy != 0) {
            x_dir = (dx > 0) ? STREAM_DIR_RIGHT : STREAM_DIR_LEFT;
            y_dir = (dy > 0) ? STREAM_DIR_DOWN : STREAM_DIR_UP;
            renderer_stream_begin_diagonal_prefetch(area, x_dir, y_dir);
            return;
        }
    }
    renderer_stream_schedule_prefetch(area, dir);
}

void field_map_render_runtime_stream_band_cancel(void) BANKED {
    renderer_stream_diagonal_clear();
    renderer_stream_pending = 0u;
    renderer_stream_pending_mode = STREAM_PENDING_NONE;
    renderer_stream_prefetch_valid = 0u;
    renderer_stream_queued_valid = 0u;
    /* rpg819: flush() used to retain the last overworld area after cancel.
     * The first completed step inside a loaded village then called camera_sync
     * with AREA_FIELD and repainted the interior with overworld metatiles. */
    renderer_stream_pending_area = 0xFFu;
}

void field_map_render_runtime_stream_band_pump(void) BANKED {
    UINT8 budget;
    budget = airship_boarded_public ? STREAM_FAST_PUMP_BUDGET : STREAM_WALK_PUMP_BUDGET;

    /* V015: diagonal dungeon steps prepare both the hidden row and column over
     * the walking frames.  Pump before camera retirement so LEFT/UP strips are
     * already ready when they become visible. RIGHT/DOWN automatically wait
     * until their wrapped ring slots are safe to reuse. */
    if (renderer_stream_diag_active) renderer_stream_diagonal_pump(STREAM_DIAG_PUMP_BUDGET);

    /* rpg890: retire the camera edge committed on the previous VBlank before
     * pumping the ring band.  This replaces the separate Bank-0 call added in
     * rpg889 and preserves the same update order without the 7-byte overflow. */
    field_map_render_runtime_stream_camera_sync(renderer_stream_pending_area);
    if (renderer_stream_pending) {
        renderer_stream_pump_pending_budget(renderer_stream_frame_pump_budget(budget));
    }
}

void field_map_render_runtime_stream_band_flush(void) BANKED {
    if (renderer_stream_diag_active) renderer_stream_diagonal_pump(STREAM_FLUSH_BUDGET);
    /* rpg783: never stall at every 16-pixel step boundary.  Spend only a tiny
     * fixed budget here; unfinished cache work continues during subsequent
     * movement/idle frames and the one-deep queue preserves held movement. */
    if (renderer_stream_pending) {
        renderer_stream_pump_pending_budget(STREAM_FLUSH_BUDGET);
    }
    field_map_render_runtime_stream_camera_sync(renderer_stream_pending_area);
}

#endif /* FIELD_WORLD_STREAMING */

void field_map_render_runtime_draw(UINT8 area) BANKED {
    UINT8 x;
    UINT8 y;
    static UINT8 bg[BG_DRAW_W * BG_DRAW_H];
    UINT8 sx;
    UINT8 sy;
    UINT8 kind;
    UINT8 prev_kind;
    UINT8 tl;
    UINT8 tr;
    UINT8 bl;
    UINT8 br;
    UINT16 bg_i;
    UINT16 top_left_i;

    for (y = 0u; y < BG_DRAW_H; y++) {
        for (x = 0u; x < BG_DRAW_W; x++) {
            bg_i = (UINT16)y * (UINT16)BG_DRAW_W + (UINT16)x;
            bg[bg_i] = MAP_TILE_FLOOR;
        }
    }

    for (y = 0u; y < DRAW_MAP16_H; y++) {
        for (x = 0u; x < DRAW_MAP16_W; x++) {
            kind = renderer_effective_kind_at(area, x, y);

            /* rpg456: town/village markers are now 32x16 horizontal.
             * Skip the cell immediately to the right of a town marker so the
             * second 16x16 half is not overwritten.
             */
            if (x > 0u) {
                prev_kind = renderer_effective_kind_at(area, (UINT8)(x - 1u), y);
                if (renderer_should_expand_town_marker(area, prev_kind)) {
                    continue;
                }
            }

            sx = (UINT8)(x * 2u);
            sy = (UINT8)(y * 2u);

            renderer_select_metatile(area, kind, &tl, &tr, &bl, &br);
            if (kind == FIELD_KIND_WATER && (area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA || area == AREA_PORT)) {
                UINT8 water_mode;
                water_mode = renderer_world_water_mode(area, x, y);
                if (water_mode == WORLD_WATER_MODE_FULL) {
                    tr = tl;
                    br = bl;
                } else if (water_mode == WORLD_WATER_MODE_FLIP) {
                    UINT8 t;
                    t = tl; tl = tr; tr = t;
                    t = bl; bl = br; br = t;
                }
            }
            if (field_chest_opened_at(area, x, y, kind)) {
                renderer_apply_open_chest_tiles(area, &tl, &tr, &bl, &br);
            }

            top_left_i = (UINT16)sy * (UINT16)BG_DRAW_W + (UINT16)sx;
            bg[top_left_i] = tl;
            bg[top_left_i + 1u] = tr;
            bg[top_left_i + (UINT16)BG_DRAW_W] = bl;
            bg[top_left_i + (UINT16)BG_DRAW_W + 1u] = br;

            if (renderer_should_expand_town_marker(area, kind) && (UINT8)(x + 1u) < DRAW_MAP16_W) {
                UINT16 right_i = top_left_i + 2u;
                bg[right_i] = MAP_TILE_TOWN_LOWER_TL;
                bg[right_i + 1u] = MAP_TILE_TOWN_LOWER_TR;
                bg[right_i + (UINT16)BG_DRAW_W] = MAP_TILE_TOWN_LOWER_BL;
                bg[right_i + (UINT16)BG_DRAW_W + 1u] = MAP_TILE_TOWN_LOWER_BR;
            }
        }
    }

    if (area == AREA_FIELD) {
        sx = (UINT8)(FOREST_BG_X * 2u);
        sy = (UINT8)(FOREST_BG_Y * 2u);
        top_left_i = (UINT16)sy * (UINT16)BG_DRAW_W + (UINT16)sx;
        bg[top_left_i] = MAP_TILE_FOREST_TL;
        bg[top_left_i + 1u] = MAP_TILE_FOREST_TR;
        bg[top_left_i + (UINT16)BG_DRAW_W] = MAP_TILE_FOREST_BL;
        bg[top_left_i + (UINT16)BG_DRAW_W + 1u] = MAP_TILE_FOREST_BR;
    }
    /* rpg807: every ordinary field/overlay pattern belongs to BG VRAM bank 0. */
    VBK_REG = VBK_TILES;
    set_banked_bkg_data(MAP_TILE_BASE, MAP_GFX_TILE_COUNT, map_gfx_tiles, BANK(sprite_data_bank));
    world_biome_load_tiles();
    VBK_REG = VBK_TILES;

    if (GARAKUTA_DUNGEON_IS_AREA(area)) {
        garakuta_load_pickup_overlay_tiles();
    }

    if (area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA) {
        /* rpg469: field crossings use the horizontal bridge art.  Load it into
         * the DUNGEON_WALL slot so field chests can keep their own tile range.
         */
        map_load_port_overlay_tiles(MAP_TILE_DUNGEON_PIT_TL, MAP_TILE_SHORE_LEFT_TL, MAP_TILE_SHORE_TOP_TL, MAP_TILE_SHORE_BOTTOM_TL, MAP_TILE_SEA_FULL_TL, MAP_TILE_CORNER_DR_TL, MAP_TILE_CORNER_DL_TL, MAP_TILE_CORNER_UR_TL, MAP_TILE_CORNER_UL_TL, MAP_TILE_LAND_CORNER_UL_TL, MAP_TILE_LAND_CORNER_DL_TL, MAP_TILE_LAND_CORNER_DR_TL, MAP_TILE_LAND_CORNER_UR_TL, MAP_TILE_VBRIDGE_TL, MAP_TILE_DUNGEON_WALL_TL);
        field_load_tree_overlay_tiles();
        field_load_low_mountain_overlay_tiles();
        field_load_mountain_overlay_tiles();
        /* rpg711: absolute world streaming can display land features while the
         * player's gameplay area is AREA_SEA. Load outdoor feature tiles
         * unconditionally for all world areas so towns/caves/chests do not
         * disappear when approaching from ocean chunks.
         */
        field_load_chest_overlay_tiles(AREA_FIELD);
    } else if (area == AREA_PORT) {
        map_load_port_overlay_tiles(MAP_TILE_DUNGEON_PIT_TL, MAP_TILE_SHORE_LEFT_TL, MAP_TILE_SHORE_TOP_TL, MAP_TILE_SHORE_BOTTOM_TL, MAP_TILE_SEA_FULL_TL, MAP_TILE_CORNER_DR_TL, MAP_TILE_CORNER_DL_TL, MAP_TILE_CORNER_UR_TL, MAP_TILE_CORNER_UL_TL, MAP_TILE_LAND_CORNER_UL_TL, MAP_TILE_LAND_CORNER_DL_TL, MAP_TILE_LAND_CORNER_DR_TL, MAP_TILE_LAND_CORNER_UR_TL, MAP_TILE_VBRIDGE_TL, MAP_TILE_CHEST_TL);
        field_load_tree_overlay_tiles();
        field_load_low_mountain_overlay_tiles();
        field_load_mountain_overlay_tiles();
        town_load_save_point_overlay_tiles();
    } else if (area == AREA_TOWN || area == AREA_EAST_TOWN) {
        map_load_town_sign_overlay_tiles(MAP_TILE_CHEST_TL, MAP_TILE_DUNGEON_PIT_TL);
        map_load_town_inn_sign_overlay_tiles(MAP_TILE_DUNGEON_WALL_TL);
        field_load_pot_overlay_tiles();
        town_load_save_point_overlay_tiles();
    } else if (renderer_is_scenario_village_area(area)) {
        town_load_save_point_overlay_tiles();
    } else if (renderer_is_scenario_dungeon_area(area) || renderer_is_scenario_ruins_area(area)) {
        scenario_transition_tiles_load(MAP_TILE_CAVE_TL, MAP_TILE_TOWN_TL);
    } else if (area == AREA_TOWER || renderer_area_dangerous(area)) {
        tower_load_stair_overlay_tiles();
    }

    if (field_is_real_chest_area(area) || area == AREA_FIELD) {
        /* rpg442:
         * Load closed and open chest tile patterns.  The open/closed decision
         * uses chest_state passed by the caller, so there are no nested banked
         * flag reads while entering dungeons.
         */
        field_load_chest_overlay_tiles(area);
    }
    cgb_field_init_palettes_for_area(area);
    set_bkg_tiles(0u, 0u, BG_DRAW_W, BG_DRAW_H, bg);
    cgb_apply_bg_attributes(area, bg);

    /* rpg704: after the normal tile data/palettes are loaded, overwrite the
     * visible rolling BG cache from absolute world coordinates.  This initial
     * fill can show up to four chunks at once, so left/up edges no longer loop
     * the player's current chunk.
     */
#if FIELD_WORLD_STREAMING
    if (area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA || GARAKUTA_DUNGEON_IS_AREA(area)) {
        renderer_stream_last_valid = 0u;
        renderer_stream_refresh_full_bg_from_camera();
    }
#endif

    /* rpg476: field-visible debug without any Bank0 calls. */
    field_debug_stage = 0x01u;
    field_debug_runtime_show_global();
}
