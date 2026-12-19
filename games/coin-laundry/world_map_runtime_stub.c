#pragma bank 28

#include <gb/gb.h>
#include "world_map_runtime.h"
#include "field_feature_runtime.h"

BANKREF(world_map_runtime_bank)

/* Optional-module OFF stub.
 * Keep the historical ABI and globals so legacy field/save code can link.
 * V011 fixed-village profile: collapse the streamed multi-world into Astel
 * village (scenario village index 0) and normalize the inherited world spawn
 * to a known walkable village floor tile.  This avoids touching lineage-
 * sensitive main.c while making FEATURE_WORLD_MAP=0 immediately playable.
 */

/* main.c owns these as non-static WRAM globals.  Only the World Map OFF stub
 * rewrites them, once during init_game()->world_map_runtime_current_area(). */
extern UINT8 spawn_player_tx;
extern UINT8 spawn_player_ty;
extern UINT8 player_tx;
extern UINT8 player_ty;
extern UINT8 player_px;
extern UINT8 player_py;
extern UINT8 player_target_tx;
extern UINT8 player_target_ty;
extern UINT8 player_target_px;
extern UINT8 player_target_py;

#define FIXED_VILLAGE_AREA ((UINT8)AREA_SCENARIO_VILLAGE_BASE)
#define FIXED_VILLAGE_SPAWN_TX 8u
#define FIXED_VILLAGE_SPAWN_TY 12u
#define FIXED_VILLAGE_TILE_PX 16u

static void fixed_village_apply_spawn(void) BANKED {
    spawn_player_tx = FIXED_VILLAGE_SPAWN_TX;
    spawn_player_ty = FIXED_VILLAGE_SPAWN_TY;
    player_tx = FIXED_VILLAGE_SPAWN_TX;
    player_ty = FIXED_VILLAGE_SPAWN_TY;
    player_px = (UINT8)(FIXED_VILLAGE_SPAWN_TX * FIXED_VILLAGE_TILE_PX);
    player_py = (UINT8)(FIXED_VILLAGE_SPAWN_TY * FIXED_VILLAGE_TILE_PX);
    player_target_tx = player_tx;
    player_target_ty = player_ty;
    player_target_px = player_px;
    player_target_py = player_py;
}

UINT8 world_current_id = WORLD_ID_SURFACE;
UINT8 world_chunk_x = 0u;
UINT8 world_chunk_y = 0u;
UINT8 world_chunk_w_public = 1u;
UINT8 world_chunk_h_public = 1u;
UINT8 world_tile_mask_x_public = 15u;
UINT8 world_tile_mask_y_public = 15u;

UINT8 world_map_runtime_is_chunked_area(UINT8 area) BANKED { (void)area; return 0u; }
void world_map_runtime_reset(void) BANKED {
    world_current_id = WORLD_ID_SURFACE;
    world_chunk_x = 0u; world_chunk_y = 0u;
    world_chunk_w_public = 1u; world_chunk_h_public = 1u;
    world_tile_mask_x_public = 15u; world_tile_mask_y_public = 15u;
}
void world_map_runtime_set_default_chunk_for_area(UINT8 area) BANKED { (void)area; world_chunk_x = 0u; world_chunk_y = 0u; }
void world_map_runtime_set_world(UINT8 world_id) BANKED { world_current_id = world_id; world_chunk_x = 0u; world_chunk_y = 0u; }
UINT8 world_map_runtime_get_world(void) BANKED { return world_current_id; }
void world_map_runtime_set_chunk(UINT8 chunk_x, UINT8 chunk_y) BANKED { (void)chunk_x; (void)chunk_y; world_chunk_x = 0u; world_chunk_y = 0u; }
UINT8 world_map_runtime_current_area(void) BANKED { fixed_village_apply_spawn(); return FIXED_VILLAGE_AREA; }
UINT8 world_map_runtime_area_at_world(UINT8 gx, UINT8 gy) BANKED { (void)gx; (void)gy; return FIXED_VILLAGE_AREA; }
UINT8 world_map_runtime_try_edge_move(UINT8 current_area, UINT8 tx, UINT8 ty, UINT8 dir,
                                     UINT8 *out_area, UINT8 *out_tx, UINT8 *out_ty) BANKED {
    (void)current_area; (void)tx; (void)ty; (void)dir; (void)out_area; (void)out_tx; (void)out_ty;
    return WORLD_EDGE_NONE;
}
UINT8 world_map_runtime_try_cross_edge(UINT8 current_area, UINT8 tx, UINT8 ty, UINT8 dir,
                                       UINT8 *out_area, UINT8 *out_tx, UINT8 *out_ty) BANKED {
    (void)current_area; (void)tx; (void)ty; (void)dir; (void)out_area; (void)out_tx; (void)out_ty;
    return 0u;
}
UINT8 world_map_runtime_world_tx(UINT8 local_tx) BANKED { return (UINT8)(local_tx & 15u); }
UINT8 world_map_runtime_world_ty(UINT8 local_ty) BANKED { return (UINT8)(local_ty & 15u); }
