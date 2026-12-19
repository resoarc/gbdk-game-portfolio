#pragma bank 46
#include <gb/gb.h>
#include "save_bridge_runtime.h"
#include "inventory.h"
#include "party_runtime.h"
#include "actor_runtime.h"
#include "shop_runtime.h"
#include "field_feature_runtime.h"
#include "world_map_runtime.h"
#include "scenario_interior.h"

BANKREF(save_bridge_runtime_bank)

#define SAVE_BRIDGE_MAP16_W 16u
#define SAVE_BRIDGE_MAP16_H 16u
#define SAVE_BRIDGE_TILE16_PX 16u

extern UINT8 event_flags[];
extern UINT8 event_editor_flags[];
extern UINT8 current_area;
extern UINT8 player_tx;
extern UINT8 player_ty;
extern UINT8 spawn_player_tx;
extern UINT8 spawn_player_ty;
extern UINT8 player_px;
extern UINT8 player_py;
extern UINT8 player_target_tx;
extern UINT8 player_target_ty;
extern UINT8 player_target_px;
extern UINT8 player_target_py;
extern UINT8 battle_enemy_rank;
extern UINT8 player_moving;
extern UINT8 move_pixels_remaining;
extern UINT8 player_dir;
extern UINT8 world_chunk_x;
extern UINT8 world_chunk_y;

/* FARM extended species/discovery state. Saved through SaveSnapshot so FARM
 * can grow beyond the legacy 3-bit crop IDs without stealing RPG item bytes. */
UINT8 astro_farm_ext[SAVE_FARM_EXT_COUNT];


void save_bridge_build_snapshot(SaveSnapshot *out) BANKED {
    UINT8 i;

    if (out == 0) return;

    out->area = current_area;
    out->player_tx = player_tx;
    out->player_ty = player_ty;
    out->player_dir = (UINT8)(player_dir & 3u);
    out->world_chunk_x = world_chunk_x;
    out->world_chunk_y = world_chunk_y;
    out->battle_enemy_rank = battle_enemy_rank;
    out->pot_opened = shop_runtime_get_pot_opened();
    out->money = inventory_get_money();

    for (i = 0u; i < SAVE_EVENT_FLAG_COUNT; i++) {
        out->event_flags[i] = event_flags[i];
    }
    for (i = 0u; i < SAVE_EDITOR_FLAG_COUNT; i++) {
        out->editor_flags[i] = event_editor_flags[i];
    }
    scenario_interior_chests_copy_to(out->scenario_chests);

    inventory_copy_to(out->inventory_counts);
    for (i = 0u; i < SAVE_FARM_EXT_COUNT; i++) out->farm_ext[i] = astro_farm_ext[i];
    party_save_copy_to(&out->party);
}

/* rpg818: one shallow bridge keeps the legacy save integration contract
 * while avoiding the old all-in-one restore call chain. */
void save_bridge_restore_scenario_chests(const SaveSnapshot *in) BANKED {
    if (in == 0) return;
    scenario_interior_chests_copy_from(in->scenario_chests);
}

static UINT8 save_bridge_is_world_area_local(UINT8 area) {
    return (UINT8)(area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA);
}

static UINT8 save_bridge_is_scenario_area_local(UINT8 area) {
    if ((area >= AREA_SCENARIO_VILLAGE_BASE &&
         area < (UINT8)(AREA_SCENARIO_VILLAGE_BASE + AREA_SCENARIO_VILLAGE_COUNT)) ||
        area == AREA_SCENARIO_EXTRA_VILLAGE) return 1u;
    if ((area >= AREA_SCENARIO_DUNGEON_BASE &&
         area < (UINT8)(AREA_SCENARIO_DUNGEON_BASE + (AREA_SCENARIO_DUNGEON_COUNT << 2u))) ||
        (area >= AREA_SCENARIO_EXTRA_DUNGEON_BASE &&
         area < (UINT8)(AREA_SCENARIO_EXTRA_DUNGEON_BASE + AREA_SCENARIO_EXTRA_DUNGEON_COUNT)) ||
        (area >= AREA_KAMINOYAMA && area <= AREA_KAMINOYAMA_LAST)) return 1u;
    if (area >= AREA_SCENARIO_RUINS_BASE &&
        area < (UINT8)(AREA_SCENARIO_RUINS_BASE + (AREA_SCENARIO_RUINS_COUNT << 2u))) return 1u;
    return 0u;
}

void save_bridge_apply_snapshot(const SaveSnapshot *in) BANKED {
    UINT8 i;
    UINT8 saved_area;

    if (in == 0) return;

    /* rpg819: preserve the logical interior independently from the overworld
     * chunk kept behind it.  The chunk is needed when the player later exits
     * the village, but it must never replace AREA_SCENARIO_* during continue.
     * AREA_SEA is also a valid world area and must not be sanitized to field. */
    saved_area = in->area;
    if (!save_bridge_is_world_area_local(saved_area) &&
        saved_area != AREA_TOWN && saved_area != AREA_PORT &&
        saved_area != AREA_DUNGEON && saved_area != AREA_RUINS &&
        saved_area != AREA_TOWER &&
        saved_area != AREA_CAVE_1 && saved_area != AREA_CAVE_2 &&
        saved_area != AREA_CAVE_3 && saved_area != AREA_CAVE_4 &&
        saved_area != AREA_EAST_TOWN &&
        !save_bridge_is_scenario_area_local(saved_area)) {
        saved_area = AREA_FIELD;
    }

    /* All currently reachable save points belong to the surface world. Reset
     * the dimension table before accepting the saved chunk coordinates. */
    world_map_runtime_set_world(WORLD_ID_SURFACE);
    world_map_runtime_set_chunk(in->world_chunk_x, in->world_chunk_y);

    if (save_bridge_is_world_area_local(saved_area)) {
        current_area = world_map_runtime_current_area();
    } else {
        /* Re-assert the saved interior after restoring its return chunk. */
        current_area = saved_area;
    }

    player_tx = in->player_tx;
    player_ty = in->player_ty;
    if (player_tx >= SAVE_BRIDGE_MAP16_W) player_tx = 1u;
    if (player_ty >= SAVE_BRIDGE_MAP16_H) player_ty = 2u;
    spawn_player_tx = player_tx;
    spawn_player_ty = player_ty;
    player_px = (UINT8)(player_tx * SAVE_BRIDGE_TILE16_PX);
    player_py = (UINT8)(player_ty * SAVE_BRIDGE_TILE16_PX);
    player_target_tx = player_tx;
    player_target_ty = player_ty;
    player_target_px = player_px;
    player_target_py = player_py;
    player_dir = (UINT8)(in->player_dir & 3u);
    battle_enemy_rank = in->battle_enemy_rank;
    if (battle_enemy_rank == 0u) battle_enemy_rank = 1u;

    for (i = 0u; i < SAVE_EVENT_FLAG_COUNT; i++) event_flags[i] = in->event_flags[i];
    for (i = 0u; i < SAVE_EDITOR_FLAG_COUNT; i++) event_editor_flags[i] = in->editor_flags[i];
    for (i = 0u; i < SAVE_FARM_EXT_COUNT; i++) astro_farm_ext[i] = in->farm_ext[i];

    player_moving = 0u;
    move_pixels_remaining = 0u;
}

