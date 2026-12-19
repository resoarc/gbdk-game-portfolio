#pragma bank 28

#include <gb/gb.h>
#include "world_map_runtime.h"
#include "field_feature_runtime.h"
#include "map_data.h"
#include "airship_runtime.h"
#include "garakuta_dungeon_runtime.h"

BANKREF(world_map_runtime_bank)

/* rpg675: multi-world reservation.
 * Surface      : 256x256 = 16x16 chunks
 * Underground : 128x128 =  8x8 chunks
 * Moon        :  64x64 =  4x4 chunks
 * Only the active world's chunk dimensions are used for edge wrapping.
 */
UINT8 world_current_id = WORLD_ID_SURFACE;
UINT8 world_chunk_x = 0u;
UINT8 world_chunk_y = 0u;
UINT8 world_chunk_w_public = WORLD_SURFACE_CHUNK_W;
UINT8 world_chunk_h_public = WORLD_SURFACE_CHUNK_H;
UINT8 world_tile_mask_x_public = 255u;
UINT8 world_tile_mask_y_public = 255u;

/* V023 Garakuta movement keeps the Moon/world streamer on absolute coordinates,
 * but delays the legacy local-chunk bookkeeping until a 16px step is complete.
 * This removes the 16x16 sector edge from the movement hot path. */
static UINT8 garakuta_pending_chunk_x;
static UINT8 garakuta_pending_chunk_y;
static UINT8 garakuta_pending_chunk_valid;

static const UINT8 world_surface_chunk_area_map[WORLD_SURFACE_CHUNK_H][WORLD_SURFACE_CHUNK_W] = {
/* rpg673: 256x256 streamed overworld.
     * 16x16 chunks x 16x16 chunks.  Existing AREA_FIELD remains at chunk 0,0.
     * F chunks reuse the proven west field tile set, E chunks reuse the east/rugged field,
     * and S chunks are ocean.  This gives a large FF4-style world without adding
     * 256 unique 16x16 maps yet.
     */
    {AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA},
    {AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA},
    {AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA},
    {AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA},
    {AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA},
    {AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_SEA},
    {AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD_EAST, AREA_FIELD, AREA_SEA},
    {AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD, AREA_SEA},
    {AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD, AREA_FIELD, AREA_SEA},
    {AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA},
    {AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA},
    {AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA},
    {AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA},
    {AREA_SEA, AREA_SEA, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_SEA},
    {AREA_SEA, AREA_FIELD_EAST, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_SEA, AREA_SEA},
    {AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_FIELD, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA, AREA_SEA}
};

static const UINT8 world_underground_chunk_area_map[WORLD_UNDERGROUND_CHUNK_H][WORLD_UNDERGROUND_CHUNK_W] = {
    {AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_SEA, AREA_SEA, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST},
    {AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_SEA},
    {AREA_SEA, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_SEA},
    {AREA_SEA, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_SEA, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST},
    {AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_SEA, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_SEA, AREA_FIELD_EAST},
    {AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST},
    {AREA_SEA, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_SEA, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_SEA},
    {AREA_SEA, AREA_SEA, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_FIELD_EAST, AREA_SEA, AREA_SEA}
};

static const UINT8 world_moon_chunk_area_map[WORLD_MOON_CHUNK_H][WORLD_MOON_CHUNK_W] = {
    {AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_SEA},
    {AREA_FIELD, AREA_FIELD, AREA_FIELD, AREA_FIELD},
    {AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_FIELD},
    {AREA_SEA, AREA_FIELD, AREA_FIELD, AREA_SEA}
};

static void world_apply_public_dims(void) {
    if (world_current_id == WORLD_ID_UNDERGROUND) {
        world_chunk_w_public = WORLD_UNDERGROUND_CHUNK_W;
        world_chunk_h_public = WORLD_UNDERGROUND_CHUNK_H;
        world_tile_mask_x_public = 127u;
        world_tile_mask_y_public = 127u;
    } else if (world_current_id == WORLD_ID_MOON) {
        world_chunk_w_public = WORLD_MOON_CHUNK_W;
        world_chunk_h_public = WORLD_MOON_CHUNK_H;
        world_tile_mask_x_public = 63u;
        world_tile_mask_y_public = 63u;
    } else if (world_current_id == WORLD_ID_GARAKUTA) {
        /* V022: same 4x4 / 64x64 geometry as the real Moon world. */
        world_chunk_w_public = WORLD_GARAKUTA_CHUNK_W;
        world_chunk_h_public = WORLD_GARAKUTA_CHUNK_H;
        world_tile_mask_x_public = 63u;
        world_tile_mask_y_public = 63u;
    } else {
        world_chunk_w_public = WORLD_SURFACE_CHUNK_W;
        world_chunk_h_public = WORLD_SURFACE_CHUNK_H;
        world_tile_mask_x_public = 255u;
        world_tile_mask_y_public = 255u;
    }
}

UINT8 world_map_runtime_is_chunked_area(UINT8 area) BANKED {
    return (UINT8)(area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA ||
                   GARAKUTA_DUNGEON_IS_AREA(area));
}

static UINT8 world_map_chunk_area_at(UINT8 chunk_x, UINT8 chunk_y) {
    if (chunk_x >= world_chunk_w_public || chunk_y >= world_chunk_h_public) return AREA_FIELD;
    if (world_current_id == WORLD_ID_UNDERGROUND) {
        return world_underground_chunk_area_map[chunk_y][chunk_x];
    }
    if (world_current_id == WORLD_ID_MOON) {
        return world_moon_chunk_area_map[chunk_y][chunk_x];
    }
    if (world_current_id == WORLD_ID_GARAKUTA) {
        /* The random dungeon is one gameplay area; chunk coordinates are only
         * storage/stream coordinates, exactly like Moon's 4x4 geometry. */
        return GARAKUTA_DUNGEON_AREA;
    }
    return world_surface_chunk_area_map[chunk_y][chunk_x];
}

void world_map_runtime_reset(void) BANKED {
    world_current_id = WORLD_ID_SURFACE;
    world_apply_public_dims();
    world_chunk_x = 0u;
    world_chunk_y = 0u;
}

void world_map_runtime_set_default_chunk_for_area(UINT8 area) BANKED {
    world_current_id = WORLD_ID_SURFACE;
    world_apply_public_dims();
    if (area == AREA_FIELD_EAST) {
        world_chunk_x = 4u;
        world_chunk_y = 2u;
        return;
    }
    world_chunk_x = 0u;
    world_chunk_y = 0u;
}

void world_map_runtime_set_world(UINT8 world_id) BANKED {
    if (world_id >= WORLD_ID_COUNT) world_id = WORLD_ID_SURFACE;
    world_current_id = world_id;
    world_apply_public_dims();
    if (world_chunk_x >= world_chunk_w_public) world_chunk_x = 0u;
    if (world_chunk_y >= world_chunk_h_public) world_chunk_y = 0u;
}

UINT8 world_map_runtime_get_world(void) BANKED {
    return world_current_id;
}

void world_map_runtime_set_chunk(UINT8 chunk_x, UINT8 chunk_y) BANKED {
    if (chunk_x >= world_chunk_w_public) chunk_x = 0u;
    if (chunk_y >= world_chunk_h_public) chunk_y = 0u;
    world_chunk_x = chunk_x;
    world_chunk_y = chunk_y;
}

UINT8 world_map_runtime_current_area(void) BANKED {
    return world_map_chunk_area_at(world_chunk_x, world_chunk_y);
}

UINT8 world_map_runtime_area_at_world(UINT8 gx, UINT8 gy) BANKED {
    gx = (UINT8)(gx & world_tile_mask_x_public);
    gy = (UINT8)(gy & world_tile_mask_y_public);
    return world_map_chunk_area_at((UINT8)(gx >> 4u), (UINT8)(gy >> 4u));
}

static UINT8 garakuta_resolve_absolute_step(UINT8 current_area, UINT8 tx, UINT8 ty,
                                            INT8 dx, INT8 dy,
                                            UINT8 *out_area, UINT8 *out_tx, UINT8 *out_ty) BANKED {
    INT16 gx;
    INT16 gy;
    UINT8 next_chunk_x;
    UINT8 next_chunk_y;

    if (world_current_id != WORLD_ID_GARAKUTA || !GARAKUTA_DUNGEON_IS_AREA(current_area)) {
        return WORLD_EDGE_BLOCKED;
    }

    gx = (INT16)(((UINT16)world_chunk_x << 4u) + (UINT16)(tx & 15u)) + dx;
    gy = (INT16)(((UINT16)world_chunk_y << 4u) + (UINT16)(ty & 15u)) + dy;
    if (gx < 0 || gy < 0 || gx >= 64 || gy >= 64) return WORLD_EDGE_BLOCKED;
    if (!airship_boarded_public && garakuta_dungeon_collision_at_world((UINT8)gx, (UINT8)gy)) {
        return WORLD_EDGE_BLOCKED;
    }

    next_chunk_x = (UINT8)(((UINT16)gx >> 4u) & 3u);
    next_chunk_y = (UINT8)(((UINT16)gy >> 4u) & 3u);
    garakuta_pending_chunk_x = next_chunk_x;
    garakuta_pending_chunk_y = next_chunk_y;
    garakuta_pending_chunk_valid = 1u;

    *out_area = GARAKUTA_DUNGEON_AREA;
    *out_tx = (UINT8)((UINT16)gx & 15u);
    *out_ty = (UINT8)((UINT16)gy & 15u);
    return WORLD_EDGE_CROSSED;
}

UINT8 world_map_runtime_try_edge_move(UINT8 current_area, UINT8 tx, UINT8 ty, UINT8 dir,
                                     UINT8 *out_area, UINT8 *out_tx, UINT8 *out_ty) BANKED {
    UINT8 from_chunk_x;
    UINT8 from_chunk_y;
    INT8 dx;
    INT8 dy;

    if (!world_map_runtime_is_chunked_area(current_area)) return WORLD_EDGE_NONE;

    /* V023: Garakuta never has a special "edge" step. Resolve every cardinal
     * move in the 64x64 absolute coordinate space, exactly the same space used
     * by player_world_px/player_world_py and the Moon streamer. */
    if (world_current_id == WORLD_ID_GARAKUTA) {
        dx = 0;
        dy = 0;
        if (dir == 0u) dy = 1;
        else if (dir == 1u) dy = -1;
        else if (dir == 2u) dx = -1;
        else if (dir == 3u) dx = 1;
        else return WORLD_EDGE_NONE;
        return garakuta_resolve_absolute_step(current_area, tx, ty, dx, dy,
                                              out_area, out_tx, out_ty);
    }

    if (dir == 1u && ty != 0u) return WORLD_EDGE_NONE;
    if (dir == 0u && ty < (WORLD_CHUNK_TILE_H - 1u)) return WORLD_EDGE_NONE;
    if (dir == 2u && tx != 0u) return WORLD_EDGE_NONE;
    if (dir == 3u && tx < (WORLD_CHUNK_TILE_W - 1u)) return WORLD_EDGE_NONE;

    from_chunk_x = world_chunk_x;
    from_chunk_y = world_chunk_y;

    if (!world_map_runtime_try_cross_edge(current_area, tx, ty, dir, out_area, out_tx, out_ty)) {
        return WORLD_EDGE_BLOCKED;
    }

    if (!airship_boarded_public && map_data_collision16_at(*out_area, *out_tx, *out_ty)) {
        world_map_runtime_set_chunk(from_chunk_x, from_chunk_y);
        return WORLD_EDGE_BLOCKED;
    }

    return WORLD_EDGE_CROSSED;
}

UINT8 world_map_runtime_try_cross_edge(UINT8 current_area, UINT8 tx, UINT8 ty, UINT8 dir,
                                       UINT8 *out_area, UINT8 *out_tx, UINT8 *out_ty) BANKED {
    UINT8 next_chunk_x;
    UINT8 next_chunk_y;

    if (world_current_id == WORLD_ID_GARAKUTA) {
        INT8 dx;
        INT8 dy;
        dx = 0;
        dy = 0;
        if (dir == 0u) dy = 1;
        else if (dir == 1u) dy = -1;
        else if (dir == 2u) dx = -1;
        else if (dir == 3u) dx = 1;
        else return 0u;
        return (UINT8)(garakuta_resolve_absolute_step(current_area, tx, ty, dx, dy,
                                                      out_area, out_tx, out_ty) == WORLD_EDGE_CROSSED);
    }

    if (!world_map_runtime_is_chunked_area(current_area)) return 0u;

    next_chunk_x = world_chunk_x;
    next_chunk_y = world_chunk_y;
    *out_tx = tx;
    *out_ty = ty;

    switch (dir) {
        case 0u:
            next_chunk_y = (UINT8)(next_chunk_y + 1u);
            if (next_chunk_y >= world_chunk_h_public) next_chunk_y = 0u;
            *out_ty = 0u;
            break;
        case 1u:
            next_chunk_y = (next_chunk_y == 0u) ? (UINT8)(world_chunk_h_public - 1u) : (UINT8)(next_chunk_y - 1u);
            *out_ty = (WORLD_CHUNK_TILE_H - 1u);
            break;
        case 2u:
            next_chunk_x = (next_chunk_x == 0u) ? (UINT8)(world_chunk_w_public - 1u) : (UINT8)(next_chunk_x - 1u);
            *out_tx = (WORLD_CHUNK_TILE_W - 1u);
            break;
        case 3u:
            next_chunk_x = (UINT8)(next_chunk_x + 1u);
            if (next_chunk_x >= world_chunk_w_public) next_chunk_x = 0u;
            *out_tx = 0u;
            break;
        default:
            return 0u;
    }

    world_chunk_x = next_chunk_x;
    world_chunk_y = next_chunk_y;
    *out_area = world_map_chunk_area_at(world_chunk_x, world_chunk_y);
    return 1u;
}

void world_map_runtime_commit_garakuta_pending_chunk(void) BANKED {
    if (world_current_id != WORLD_ID_GARAKUTA || !garakuta_pending_chunk_valid) return;
    world_chunk_x = garakuta_pending_chunk_x;
    world_chunk_y = garakuta_pending_chunk_y;
    garakuta_pending_chunk_valid = 0u;
}

void world_map_runtime_cancel_garakuta_pending_chunk(void) BANKED {
    garakuta_pending_chunk_valid = 0u;
}

UINT8 world_map_runtime_world_tx(UINT8 local_tx) BANKED {
    return (UINT8)(((world_chunk_x << 4u) + (local_tx & 0x0Fu)) & world_tile_mask_x_public);
}

UINT8 world_map_runtime_world_ty(UINT8 local_ty) BANKED {
    return (UINT8)(((world_chunk_y << 4u) + (local_ty & 0x0Fu)) & world_tile_mask_y_public);
}

/* V022: diagonal motion uses the same absolute 64x64 geometry as the Moon
 * path, but is enabled only for the Garakuta world.  Cardinal movement remains
 * the original RPG chunk-crossing implementation above. */
UINT8 world_map_runtime_try_diagonal_step(UINT8 current_area, UINT8 tx, UINT8 ty, INT8 dx, INT8 dy,
                                         UINT8 *out_area, UINT8 *out_tx, UINT8 *out_ty) BANKED {
    if (world_current_id != WORLD_ID_GARAKUTA || !GARAKUTA_DUNGEON_IS_AREA(current_area)) {
        return WORLD_EDGE_BLOCKED;
    }
    return garakuta_resolve_absolute_step(current_area, tx, ty, dx, dy,
                                          out_area, out_tx, out_ty);
}
