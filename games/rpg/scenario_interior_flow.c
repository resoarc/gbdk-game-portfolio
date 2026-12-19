#pragma bank 45

#include <gb/gb.h>
#include "scenario_interior.h"
#include "scenario_flags.h"
#include "scenario_locations.h"
#include "event_script_runtime.h"
#include "world_map_runtime.h"
#include "inventory.h"
#include "messages.h"
#include "audio.h"
#include "battle_data.h"
#include "actor_runtime.h"

BANKREF(scenario_interior_flow_bank)

#define SCENARIO_RETURN_INVALID 0xFFu
#define DIR_DOWN_U 0u

void change_area_marker(UINT8 before_msg, UINT8 area, UINT8 music, UINT8 tx, UINT8 ty, UINT8 dir, UINT8 after_msg);
void begin_special_battle_marker(UINT8 special_area);

static UINT8 scenario_return_valid = 0u;
static UINT8 scenario_return_area = AREA_FIELD;
static UINT8 scenario_return_chunk_x = 0u;
static UINT8 scenario_return_chunk_y = 0u;
static UINT8 scenario_return_tx = 8u;
static UINT8 scenario_return_ty = 8u;
static UINT8 scenario_return_dir = DIR_DOWN_U;
static UINT8 scenario_boss_pending_flag = SCENARIO_RETURN_INVALID;
static UINT8 scenario_boss_pending_area = SCENARIO_RETURN_INVALID;
static UINT8 scenario_boss_commit_pending = 0u;
static UINT16 scenario_pending_chest_key = 0xFFFFu;
static UINT8 scenario_pending_chest_item = ITEM_NONE;
static UINT8 scenario_chest_open_bits[SCENARIO_CHEST_FLAG_BYTES];

/* rpg836: field dragon chests share the existing battle-result/commit path.
 * map_event_runtime writes these WRAM values directly before starting battle,
 * avoiding another Bank 0 trampoline. */
UINT8 scenario_external_reward_flag = SCENARIO_RETURN_INVALID;
UINT8 scenario_external_reward_item = ITEM_NONE;
UINT8 scenario_external_reward_pending = 0u;

/* event_editor_flags is WRAM owned by event_script_runtime.c.  The scenario
 * completion flags all live in this range.  Writing it directly here avoids
 * the BANK45 -> BANK17 -> BANK60 -> BANK1 -> BANK44 chain that used to run
 * immediately after a guardian battle. */
extern UINT8 event_editor_flags[EVENT_EDITOR_FLAG_COUNT];
extern UINT8 event_flags[];

void scenario_interior_capture_return(UINT8 area, UINT8 chunk_x, UINT8 chunk_y, UINT8 tx, UINT8 ty, UINT8 dir) BANKED {
    scenario_return_area = area;
    scenario_return_chunk_x = chunk_x;
    scenario_return_chunk_y = chunk_y;
    scenario_return_tx = tx;
    scenario_return_ty = ty;
    scenario_return_dir = (UINT8)(dir & 3u);
    scenario_return_valid = 1u;
}

static void scenario_interior_rebuild_return(UINT8 interior_area) BANKED {
    UINT8 event_id;
    UINT8 gx;
    UINT8 gy;
    if (scenario_return_valid) return;
    event_id = scenario_interior_event_for_area(interior_area);
    if (event_id != MAP_EVENT_NONE && scenario_locations_world_pos_for_event(event_id, &gx, &gy)) {
        scenario_return_chunk_x = (UINT8)(gx >> 4u);
        scenario_return_chunk_y = (UINT8)(gy >> 4u);
        scenario_return_tx = (UINT8)(gx & 15u);
        scenario_return_ty = (UINT8)(gy & 15u);
        scenario_return_area = world_map_runtime_area_at_world(gx, gy);
        scenario_return_dir = DIR_DOWN_U;
        scenario_return_valid = 1u;
        return;
    }
    scenario_return_chunk_x = world_chunk_x;
    scenario_return_chunk_y = world_chunk_y;
    scenario_return_tx = 8u;
    scenario_return_ty = 8u;
    scenario_return_area = world_map_runtime_current_area();
    scenario_return_dir = DIR_DOWN_U;
    scenario_return_valid = 1u;
}

void scenario_interior_return_to_world(UINT8 interior_area, UINT8 before_msg) BANKED {
    scenario_interior_rebuild_return(interior_area);
    world_map_runtime_set_chunk(scenario_return_chunk_x, scenario_return_chunk_y);
    change_area_marker(before_msg, scenario_return_area, AUDIO_TRACK_FIELD,
                       scenario_return_tx, scenario_return_ty, scenario_return_dir, MSG_NONE);
    scenario_return_valid = 0u;
}

static UINT8 scenario_interior_site_index(UINT8 area) BANKED {
    if (area >= AREA_KAMINOYAMA && area <= AREA_KAMINOYAMA_LAST) return 55u;
    /* The broad dungeon predicate includes the 16 temporary one-floor areas,
     * so they must be resolved first or four areas share one chest key. */
    if (scenario_interior_is_single_floor_area(area)) {
        return (UINT8)(AREA_SCENARIO_DUNGEON_COUNT + AREA_SCENARIO_RUINS_COUNT +
                       (area - AREA_SCENARIO_EXTRA_DUNGEON_BASE));
    }
    if (area >= AREA_SCENARIO_DUNGEON_BASE &&
        area < (UINT8)(AREA_SCENARIO_DUNGEON_BASE + (AREA_SCENARIO_DUNGEON_COUNT << 2u))) {
        return (UINT8)((area - AREA_SCENARIO_DUNGEON_BASE) >> 2u);
    }
    if (scenario_interior_is_ruins_area(area)) {
        return (UINT8)(AREA_SCENARIO_DUNGEON_COUNT + ((area - AREA_SCENARIO_RUINS_BASE) >> 2u));
    }
    return SCENARIO_RETURN_INVALID;
}

static void scenario_interior_clear_transient_rewards(void) BANKED {
    scenario_pending_chest_key = 0xFFFFu;
    scenario_pending_chest_item = ITEM_NONE;
    scenario_external_reward_flag = SCENARIO_RETURN_INVALID;
    scenario_external_reward_item = ITEM_NONE;
    scenario_external_reward_pending = 0u;
}

void scenario_interior_chests_clear(void) BANKED {
    UINT8 i;
    for (i = 0u; i < SCENARIO_CHEST_FLAG_BYTES; i++) scenario_chest_open_bits[i] = 0u;
    scenario_interior_clear_transient_rewards();
}

void scenario_interior_chests_copy_to(UINT8 *dst) BANKED {
    UINT8 i;
    if (dst == 0) return;
    for (i = 0u; i < SCENARIO_CHEST_FLAG_BYTES; i++) dst[i] = scenario_chest_open_bits[i];
}

void scenario_interior_chests_copy_from(const UINT8 *src) BANKED {
    UINT8 i;
    if (src == 0) { scenario_interior_chests_clear(); return; }
    for (i = 0u; i < SCENARIO_CHEST_FLAG_BYTES; i++) scenario_chest_open_bits[i] = src[i];
    scenario_interior_clear_transient_rewards();
}

static UINT16 scenario_interior_chest_key(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    UINT8 site;
    UINT8 floor;
    UINT8 slot;
    site = scenario_interior_site_index(area);
    if (site == SCENARIO_RETURN_INVALID) return 0xFFFFu;
    floor = scenario_interior_floor(area);
    if (floor == 3u && ty == 6u) {
        if (tx == 8u) slot = 0u;
        else if (tx == 11u) slot = 1u;
        else slot = 2u;
    } else if (tx == 11u && ty == 11u) slot = 0u;
    else slot = 1u;
    return (UINT16)(((UINT16)site * 4u + floor) * SCENARIO_CHEST_SLOTS_PER_FLOOR + slot);
}

UINT8 scenario_interior_chest_opened_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    UINT16 key;
    key = scenario_interior_chest_key(area, tx, ty);
    if (key == 0xFFFFu) return 0u;
    return (UINT8)((scenario_chest_open_bits[key >> 3u] >> (key & 7u)) & 1u);
}

static void scenario_interior_set_chest_opened_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    UINT16 key;
    key = scenario_interior_chest_key(area, tx, ty);
    if (key == 0xFFFFu) return;
    scenario_chest_open_bits[key >> 3u] |= (UINT8)(1u << (key & 7u));
}

static UINT8 scenario_interior_boss_flag(UINT8 area) BANKED {
    UINT8 event_id;
    event_id = scenario_interior_event_for_area(area);
    if (event_id == MAP_EVENT_NONE) return SCENARIO_RETURN_INVALID;
    return scenario_locations_flag_for_event(event_id);
}

static UINT8 scenario_interior_boss_battle_area(UINT8 area) BANKED {
    UINT8 site;
    site = scenario_interior_site_index(area);
    return (site & 1u) ? BATTLE_AREA_SPECIAL_BLUE_DRAGON : BATTLE_AREA_SPECIAL_RED_DRAGON;
}

UINT8 scenario_interior_guard_defeated(UINT8 area) BANKED {
    UINT8 flag_id;
    flag_id = scenario_interior_boss_flag(area);
    if (flag_id == SCENARIO_RETURN_INVALID) return 1u;
    return event_script_flag_get(flag_id);
}

UINT8 scenario_interior_guard_palette(UINT8 area) BANKED {
    static const UINT8 palettes[4u] = {1u, 2u, 4u, 6u};
    UINT8 site;
    site = scenario_interior_site_index(area);
    if (site == SCENARIO_RETURN_INVALID) return 1u;
    return palettes[site & 3u];
}


UINT8 scenario_interior_handle_boss(UINT8 area) BANKED {
    UINT8 flag_id;
    flag_id = scenario_interior_boss_flag(area);
    if (flag_id == SCENARIO_RETURN_INVALID) return 0u;
    if (event_script_flag_get(flag_id)) {
        message_show(MSG_RUINS_AFTER_BOSS);
        return 1u;
    }
    scenario_pending_chest_key = 0xFFFFu;
    scenario_pending_chest_item = ITEM_NONE;
    scenario_boss_pending_flag = flag_id;
    scenario_boss_pending_area = area;
    scenario_boss_commit_pending = 0u;
    if (scenario_interior_is_ruins_area(area)) message_show(MSG_RUINS_BOSS_SEAL);
    else message_show(MSG_RED_DRAGON_BATTLE);
    begin_special_battle_marker(scenario_interior_boss_battle_area(area));
    return 1u;
}

UINT8 scenario_interior_handle_chest(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    /* rpg816: each progression tier deliberately mixes weapons, armor,
     * recovery, status items, stat seeds and utility items. */
    static const UINT8 reward_ids[4u][8u] = {
        { ITEM_IRON_SWORD, ITEM_LEATHER_ARMOR, ITEM_MANA_HERB, ITEM_ANTIDOTE,
          ITEM_WILLOW_STAFF, ITEM_LONG_BOW, ITEM_CHARM, ITEM_SMOKE_BOMB },
        { ITEM_COPPER_SWORD, ITEM_IRON_ARMOR, ITEM_HIGH_POTION, ITEM_POWER_RING,
          ITEM_BRONZE_SPEAR, ITEM_MAGE_ROBE, ITEM_POWER_SEED, ITEM_RETURN_FEATHER },
        { ITEM_STEEL_SWORD, ITEM_STEEL_ARMOR, ITEM_SAGE_STAFF, ITEM_REVIVE_STONE,
          ITEM_HUNTER_BOW, ITEM_BATTLE_AXE, ITEM_SPEED_SEED, ITEM_PANACEA },
        { ITEM_SILVER_SWORD, ITEM_DRAGON_ARMOR, ITEM_DRAGON_SPEAR, ITEM_ELIXIR,
          ITEM_FLAME_SWORD, ITEM_STAR_BOW, ITEM_DRAGON_SCALE, ITEM_MOON_STAFF }
    };
    static const UINT8 guardian_equipment[10u] = {
        ITEM_AKATSUKI_SWORD, ITEM_SEIREI_STAFF, ITEM_TENKU_BOW,
        ITEM_RYUSEI_SPEAR, ITEM_GUREN_AXE, ITEM_KONGO_GLOVES,
        ITEM_KISEKI_TOOL, ITEM_SEITEN_ARMOR, ITEM_TSUKIKAGE_ROBE,
        ITEM_NIJI_MEDAL
    };
    static const UINT8 high_item_rewards[10u] = {
        ITEM_HIKARI_DROP, ITEM_MANA_CRYSTAL, ITEM_SEKAIJU_LEAF,
        ITEM_NIJI_MEDICINE, ITEM_KONGO_SEED, ITEM_GEKIRIN_SEED,
        ITEM_HOSHI_SEED, ITEM_INORI_SEED, ITEM_HAYATE_SEED,
        ITEM_INOCHI_SEED
    };
    UINT8 site;
    UINT8 floor;
    UINT8 slot;
    UINT8 tier;
    UINT8 item_id;
    site = scenario_interior_site_index(area);
    if (site == SCENARIO_RETURN_INVALID) return 0u;
    floor = scenario_interior_floor(area);
    if (floor == 3u && ty == 6u) {
        if (tx == 8u) slot = 0u;
        else if (tx == 11u) slot = 1u;
        else slot = 2u;
    } else {
        slot = (tx == 11u && ty == 11u) ? 0u : 1u;
    }
    if (scenario_interior_chest_opened_at(area, tx, ty)) {
        message_show(MSG_TREASURE_EMPTY);
        return 1u;
    }
    tier = (UINT8)(site / 14u);
    if (tier > 3u) tier = 3u;
    if (floor == 3u) {
        item_id = guardian_equipment[(UINT8)(((site * 3u) + slot) % 10u)];
    } else if (tier >= 2u) {
        item_id = high_item_rewards[(UINT8)((site + (floor * 3u) + slot) % 10u)];
    } else {
        item_id = reward_ids[tier][(UINT8)((site + (floor * 3u) + (slot * 5u)) & 7u)];
    }
    if (floor == 3u && !scenario_interior_guard_defeated(area)) {
        UINT8 flag_id;
        UINT16 chest_key;
        flag_id = scenario_interior_boss_flag(area);
        chest_key = scenario_interior_chest_key(area, tx, ty);
        if (flag_id == SCENARIO_RETURN_INVALID || chest_key == 0xFFFFu) return 1u;
        scenario_pending_chest_key = chest_key;
        scenario_pending_chest_item = item_id;
        scenario_boss_pending_flag = flag_id;
        scenario_boss_pending_area = area;
        scenario_boss_commit_pending = 0u;
        message_show(MSG_RED_DRAGON_BATTLE);
        begin_special_battle_marker(scenario_interior_boss_battle_area(area));
        return 1u;
    }
    scenario_interior_set_chest_opened_at(area, tx, ty);
    inventory_add(item_id, 1u);
    message_show_treasure_item(item_id);
    return 1u;
}

UINT8 scenario_interior_battle_pending(void) BANKED {
    return (UINT8)(scenario_boss_pending_flag != SCENARIO_RETURN_INVALID);
}

void scenario_interior_battle_result(UINT8 won) BANKED {
    /* This runs while the battle renderer is still active.  Only latch the
     * result here.  Bank 0 later publishes WRAM flags before field restore. */
    if (scenario_boss_pending_flag != SCENARIO_RETURN_INVALID) {
        if (won) {
            scenario_boss_commit_pending = 1u;
        } else {
            scenario_boss_commit_pending = 0u;
            scenario_boss_pending_flag = SCENARIO_RETURN_INVALID;
            scenario_boss_pending_area = SCENARIO_RETURN_INVALID;
            scenario_pending_chest_key = 0xFFFFu;
            scenario_pending_chest_item = ITEM_NONE;
        }
    }
    if (scenario_external_reward_pending && !won) {
        scenario_external_reward_flag = SCENARIO_RETURN_INVALID;
        scenario_external_reward_item = ITEM_NONE;
        scenario_external_reward_pending = 0u;
    }
}

UINT8 scenario_interior_battle_commit(void) BANKED {
    UINT8 committed_area;
    UINT8 committed_flag;
    UINT8 flag_index;
    UINT8 reward_item;

    committed_area = SCENARIO_RETURN_INVALID;
    reward_item = ITEM_NONE;

    if (scenario_boss_commit_pending &&
        scenario_boss_pending_flag != SCENARIO_RETURN_INVALID &&
        scenario_boss_pending_area != SCENARIO_RETURN_INVALID) {
        committed_area = scenario_boss_pending_area;
        committed_flag = scenario_boss_pending_flag;

        scenario_boss_commit_pending = 0u;
        scenario_boss_pending_flag = SCENARIO_RETURN_INVALID;
        scenario_boss_pending_area = SCENARIO_RETURN_INVALID;

        if (committed_flag >= EVENT_EDITOR_FLAG_BASE) {
            flag_index = (UINT8)(committed_flag - EVENT_EDITOR_FLAG_BASE);
            if (flag_index < EVENT_EDITOR_FLAG_COUNT) event_editor_flags[flag_index] = 1u;
        }
        if (scenario_pending_chest_key != 0xFFFFu &&
            scenario_pending_chest_item != ITEM_NONE) {
            scenario_chest_open_bits[scenario_pending_chest_key >> 3u] |=
                (UINT8)(1u << (scenario_pending_chest_key & 7u));
            reward_item = scenario_pending_chest_item;
        }
        scenario_pending_chest_key = 0xFFFFu;
        scenario_pending_chest_item = ITEM_NONE;
    }

    if (scenario_external_reward_pending) {
        if (scenario_external_reward_flag < 36u) {
            event_flags[scenario_external_reward_flag] = 1u;
        }
        if (scenario_external_reward_item != ITEM_NONE) {
            reward_item = scenario_external_reward_item;
        }
        scenario_external_reward_flag = SCENARIO_RETURN_INVALID;
        scenario_external_reward_item = ITEM_NONE;
        scenario_external_reward_pending = 0u;
    }

    if (reward_item != ITEM_NONE) inventory_add(reward_item, 1u);
    return committed_area;
}
