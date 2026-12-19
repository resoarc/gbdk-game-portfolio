#pragma bank 28

#include <gb/gb.h>
#include "world_chunk_data.h"
#include "world_map_runtime.h"
#include "field_feature_runtime.h"
#include "garakuta_dungeon_runtime.h"

BANKREF(world_chunk_runtime_bank)

/* rpg683:
 * Do not manually SWITCH_ROM from this banked runtime.  Switching away from
 * the bank that is currently executing can jump into chunk data and freeze.
 * Each chunk-data bank now owns a tiny BANKED accessor function, so code and
 * data are in the same ROM bank while the tile is read.
 */
UINT8 world_chunk_runtime_object16_at(UINT8 tx, UINT8 ty) BANKED {
    UINT8 chunk_id;
    UINT8 slot;
    UINT8 bank_index;

    if (tx >= WORLD_CHUNK_TILE_W || ty >= WORLD_CHUNK_TILE_H) return 1u;
    /* rpg807: AREA_SEA chunks can contain islands and coast.  Pure ocean is
     * represented by kind 15 in the chunk itself, so never erase land here. */

    if (world_current_id == WORLD_ID_GARAKUTA) {
        return garakuta_dungeon_object_at(GARAKUTA_DUNGEON_AREA, tx, ty);
    }

    if (world_current_id == WORLD_ID_UNDERGROUND) {
        chunk_id = (UINT8)((world_chunk_y << 3u) | (world_chunk_x & 7u));
        slot = (UINT8)(chunk_id & 31u);
        bank_index = (UINT8)(chunk_id >> 5u);
        if (bank_index == 0u) return underworld_chunk_data0_object16_at(slot, tx, ty);
        return underworld_chunk_data1_object16_at(slot, tx, ty);
    }

    if (world_current_id == WORLD_ID_MOON) {
        chunk_id = (UINT8)((world_chunk_y << 2u) | (world_chunk_x & 3u));
        if (chunk_id >= WORLD_MOON_CHUNK_COUNT) chunk_id = 0u;
        return moon_chunk_data0_object16_at(chunk_id, tx, ty);
    }

    chunk_id = (UINT8)((world_chunk_y << 4u) | (world_chunk_x & 0x0Fu));
    slot = (UINT8)(chunk_id & 31u);
    bank_index = (UINT8)(chunk_id >> 5u);

    switch (bank_index) {
        case 0u: return world_chunk_data0_object16_at(slot, tx, ty);
        case 1u: return world_chunk_data1_object16_at(slot, tx, ty);
        case 2u: return world_chunk_data2_object16_at(slot, tx, ty);
        case 3u: return world_chunk_data3_object16_at(slot, tx, ty);
        case 4u: return world_chunk_data4_object16_at(slot, tx, ty);
        case 5u: return world_chunk_data5_object16_at(slot, tx, ty);
        case 6u: return world_chunk_data6_object16_at(slot, tx, ty);
    }
    return world_chunk_data7_object16_at(slot, tx, ty);
}

UINT8 world_chunk_runtime_object16_at_world(UINT8 gx, UINT8 gy) BANKED {
    UINT8 tx;
    UINT8 ty;
    UINT8 chunk_x;
    UINT8 chunk_y;
    UINT8 chunk_id;
    UINT8 slot;
    UINT8 bank_index;

    gx = (UINT8)(gx & world_tile_mask_x_public);
    gy = (UINT8)(gy & world_tile_mask_y_public);
    tx = (UINT8)(gx & 0x0Fu);
    ty = (UINT8)(gy & 0x0Fu);

    if (world_current_id == WORLD_ID_GARAKUTA) {
        return garakuta_dungeon_object_at_world((UINT8)(gx & 63u), (UINT8)(gy & 63u));
    }

    /* rpg711: do not erase object data in AREA_SEA chunks during absolute
     * rendering. Independent 256x256 chunks may contain coast, islands, towns,
     * caves or chests even when the coarse chunk-area table is AREA_SEA.
     * Pure ocean must be encoded as tile 15 in the chunk data itself.
     */
    if (world_current_id == WORLD_ID_UNDERGROUND) {
        gx = (UINT8)(gx & 127u);
        gy = (UINT8)(gy & 127u);
        chunk_x = (UINT8)((gx >> 4u) & 7u);
        chunk_y = (UINT8)((gy >> 4u) & 7u);
        chunk_id = (UINT8)((chunk_y << 3u) | chunk_x);
        slot = (UINT8)(chunk_id & 31u);
        if (chunk_id < 32u) return underworld_chunk_data0_object16_at(slot, tx, ty);
        return underworld_chunk_data1_object16_at(slot, tx, ty);
    }

    if (world_current_id == WORLD_ID_MOON) {
        gx = (UINT8)(gx & 63u);
        gy = (UINT8)(gy & 63u);
        chunk_x = (UINT8)((gx >> 4u) & 3u);
        chunk_y = (UINT8)((gy >> 4u) & 3u);
        chunk_id = (UINT8)((chunk_y << 2u) | chunk_x);
        if (chunk_id >= WORLD_MOON_CHUNK_COUNT) chunk_id = 0u;
        return moon_chunk_data0_object16_at(chunk_id, tx, ty);
    }

    chunk_x = (UINT8)((gx >> 4u) & 0x0Fu);
    chunk_y = (UINT8)((gy >> 4u) & 0x0Fu);
    chunk_id = (UINT8)((chunk_y << 4u) | chunk_x);
    slot = (UINT8)(chunk_id & 31u);
    bank_index = (UINT8)(chunk_id >> 5u);
    switch (bank_index) {
        case 0u: return world_chunk_data0_object16_at(slot, tx, ty);
        case 1u: return world_chunk_data1_object16_at(slot, tx, ty);
        case 2u: return world_chunk_data2_object16_at(slot, tx, ty);
        case 3u: return world_chunk_data3_object16_at(slot, tx, ty);
        case 4u: return world_chunk_data4_object16_at(slot, tx, ty);
        case 5u: return world_chunk_data5_object16_at(slot, tx, ty);
        case 6u: return world_chunk_data6_object16_at(slot, tx, ty);
    }
    return world_chunk_data7_object16_at(slot, tx, ty);
}

