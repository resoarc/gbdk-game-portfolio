#ifndef WORLD_MAP_RUNTIME_H
#define WORLD_MAP_RUNTIME_H

#include <gb/gb.h>

#define WORLD_ID_SURFACE 0u
#define WORLD_ID_UNDERGROUND 1u
#define WORLD_ID_MOON 2u
#define WORLD_ID_GARAKUTA 3u
#define WORLD_ID_COUNT 4u

#define WORLD_CHUNK_W 16u
#define WORLD_CHUNK_H 16u
#define WORLD_CHUNK_TILE_W 16u
#define WORLD_CHUNK_TILE_H 16u

#define WORLD_SURFACE_CHUNK_W 16u
#define WORLD_SURFACE_CHUNK_H 16u
#define WORLD_UNDERGROUND_CHUNK_W 8u
#define WORLD_UNDERGROUND_CHUNK_H 8u
#define WORLD_MOON_CHUNK_W 4u
#define WORLD_MOON_CHUNK_H 4u
#define WORLD_GARAKUTA_CHUNK_W 4u
#define WORLD_GARAKUTA_CHUNK_H 4u

#define WORLD_TILE_W16 ((UINT16)WORLD_CHUNK_W * (UINT16)WORLD_CHUNK_TILE_W)
#define WORLD_TILE_H16 ((UINT16)WORLD_CHUNK_H * (UINT16)WORLD_CHUNK_TILE_H)
#define WORLD_UNDERGROUND_TILE_W16 ((UINT16)WORLD_UNDERGROUND_CHUNK_W * (UINT16)WORLD_CHUNK_TILE_W)
#define WORLD_UNDERGROUND_TILE_H16 ((UINT16)WORLD_UNDERGROUND_CHUNK_H * (UINT16)WORLD_CHUNK_TILE_H)
#define WORLD_MOON_TILE_W16 ((UINT16)WORLD_MOON_CHUNK_W * (UINT16)WORLD_CHUNK_TILE_W)
#define WORLD_MOON_TILE_H16 ((UINT16)WORLD_MOON_CHUNK_H * (UINT16)WORLD_CHUNK_TILE_H)
#define WORLD_GARAKUTA_TILE_W16 ((UINT16)WORLD_GARAKUTA_CHUNK_W * (UINT16)WORLD_CHUNK_TILE_W)
#define WORLD_GARAKUTA_TILE_H16 ((UINT16)WORLD_GARAKUTA_CHUNK_H * (UINT16)WORLD_CHUNK_TILE_H)

#define WORLD_EDGE_NONE 0u
#define WORLD_EDGE_BLOCKED 1u
#define WORLD_EDGE_CROSSED 2u

BANKREF_EXTERN(world_map_runtime_bank)

extern UINT8 world_current_id;
extern UINT8 world_chunk_x;
extern UINT8 world_chunk_y;
extern UINT8 world_chunk_w_public;
extern UINT8 world_chunk_h_public;
extern UINT8 world_tile_mask_x_public;
extern UINT8 world_tile_mask_y_public;

UINT8 world_map_runtime_is_chunked_area(UINT8 area) BANKED;
void world_map_runtime_reset(void) BANKED;
void world_map_runtime_set_default_chunk_for_area(UINT8 area) BANKED;
void world_map_runtime_set_world(UINT8 world_id) BANKED;
UINT8 world_map_runtime_get_world(void) BANKED;
void world_map_runtime_set_chunk(UINT8 chunk_x, UINT8 chunk_y) BANKED;
UINT8 world_map_runtime_current_area(void) BANKED;
UINT8 world_map_runtime_area_at_world(UINT8 gx, UINT8 gy) BANKED;
UINT8 world_map_runtime_try_edge_move(UINT8 current_area, UINT8 tx, UINT8 ty, UINT8 dir,
                                     UINT8 *out_area, UINT8 *out_tx, UINT8 *out_ty) BANKED;
UINT8 world_map_runtime_try_cross_edge(UINT8 current_area, UINT8 tx, UINT8 ty, UINT8 dir,
                                       UINT8 *out_area, UINT8 *out_tx, UINT8 *out_ty) BANKED;
UINT8 world_map_runtime_try_diagonal_step(UINT8 current_area, UINT8 tx, UINT8 ty, INT8 dx, INT8 dy,
                                             UINT8 *out_area, UINT8 *out_tx, UINT8 *out_ty) BANKED;
UINT8 world_map_runtime_world_tx(UINT8 local_tx) BANKED;
UINT8 world_map_runtime_world_ty(UINT8 local_ty) BANKED;
void world_map_runtime_commit_garakuta_pending_chunk(void) BANKED;
void world_map_runtime_cancel_garakuta_pending_chunk(void) BANKED;

#endif
