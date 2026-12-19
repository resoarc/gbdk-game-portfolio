#pragma bank 17

#include <gb/gb.h>
#include "map_event_runtime.h"
#include "inventory.h"
#include "field_feature_runtime.h"
#include "messages.h"
#include "audio.h"
#include "quest.h"
#include "battle_data.h"
#include "shop_runtime.h"
#include "save_runtime.h"
#include "save_bridge_runtime.h"
#include "event_script_runtime.h"
#include "scenario_events.h"
#include "scenario_interior.h"
#include "scenario_locations.h"
#include "factory_event_runtime.h"

BANKREF(map_event_runtime_bank)

/*
 * rpg221:
 * Normal area transitions are now data-driven in Bank17.
 * This avoids adding one Bank0 wrapper for every future town/dungeon/field.
 *
 * Rule for future expansion:
 * - Add ordinary town/field/dungeon transitions to area_transition_defs[] here.
 * - Do not add new enter_xxx_marker()/leave_xxx_marker() wrappers to main.c.
 * - Keep main.c responsible only for the generic change_area_marker() and
 *   special cases that must redraw the current field state.
 */

#define TRANS_AREA_ANY 0xFFu
#define QUEST_OP_NONE  0u
#define QUEST_OP_START 1u
#define QUEST_OP_ADV   2u

#define DIR_DOWN_U  0u
#define DIR_UP_U    1u
#define DIR_LEFT_U  2u
#define DIR_RIGHT_U 3u

typedef struct AreaTransitionDef {
    UINT8 event_id;
    UINT8 from_area;
    UINT8 before_msg;
    UINT8 to_area;
    UINT8 music;
    UINT8 tx;
    UINT8 ty;
    UINT8 dir;
    UINT8 after_msg;
    UINT8 quest_op;
    UINT8 quest_id;
} AreaTransitionDef;

void change_area_marker(UINT8 before_msg, UINT8 area, UINT8 music, UINT8 tx, UINT8 ty, UINT8 dir, UINT8 after_msg);

void enter_itil_tower_marker(void);
void advance_itil_tower_marker(void);
void leave_itil_tower_marker(void);
void begin_special_battle_marker(UINT8 special_area);
extern UINT8 event_flags[];
extern SaveSnapshot save_snapshot_work;

static UINT8 story_flag_get(UINT8 id) BANKED;
static void story_flag_set(UINT8 id) BANKED;

static const AreaTransitionDef area_transition_defs[] = {
    /* 基本: 町/村/ダンジョンからは必ずフィールド系へ戻す。 */
    { MAP_EVENT_TOWN,         AREA_FIELD,     MSG_NONE,          AREA_TOWN,    AUDIO_TRACK_TOWN,    2u, 13u, DIR_DOWN_U,  MSG_ARRIVE_TOWN,           QUEST_OP_NONE,  0u },
    { MAP_EVENT_FIELD_EXIT,   AREA_TOWN,      MSG_BACK_FIELD,    AREA_PORT,    AUDIO_TRACK_TOWN,    2u, 13u, DIR_UP_U,    MSG_ARRIVE_PORT,    QUEST_OP_NONE,  0u },

    { MAP_EVENT_RUINS,        AREA_FIELD,     MSG_NONE,          AREA_RUINS,   AUDIO_TRACK_RUINS,  13u, 13u, DIR_UP_U,    MSG_ARRIVE_RUINS,           QUEST_OP_NONE, 0u },
    { MAP_EVENT_RUINS_EXIT,   AREA_RUINS,     MSG_DUNGEON_EXIT,  AREA_FIELD,   AUDIO_TRACK_FIELD,  14u, 14u, DIR_UP_U,    MSG_NONE,           QUEST_OP_NONE, 0u },

    { MAP_EVENT_BRIDGE_EAST,  AREA_FIELD,     MSG_FOREST_OPEN,   AREA_FIELD_EAST, AUDIO_TRACK_FIELD, 2u, 13u, DIR_DOWN_U, MSG_NONE, QUEST_OP_NONE, 0u },
    { MAP_EVENT_WATER_SOURCE_EXIT, AREA_FIELD_EAST, MSG_BACK_FIELD, AREA_FIELD, AUDIO_TRACK_FIELD, 13u, 12u, DIR_LEFT_U, MSG_LEFT_FIELD, QUEST_OP_NONE, 0u },

    { MAP_EVENT_PORT_TOWN,    AREA_FIELD,     MSG_NONE,          AREA_PORT,    AUDIO_TRACK_TOWN,    2u, 13u, DIR_DOWN_U,  MSG_ARRIVE_PORT,           QUEST_OP_NONE,  0u },
    { MAP_EVENT_PORT_EXIT,    AREA_PORT,      MSG_ENTER_PORT,    AREA_TOWN,    AUDIO_TRACK_TOWN,    2u, 13u, DIR_UP_U,    MSG_ARRIVE_TOWN,    QUEST_OP_NONE,  0u },

    { MAP_EVENT_WATERWAY_ENTER, AREA_FIELD,   MSG_NONE,          AREA_DUNGEON, AUDIO_TRACK_DUNGEON, 2u, 13u, DIR_DOWN_U, MSG_ARRIVE_DUNGEON,           QUEST_OP_NONE, 0u },
    { MAP_EVENT_DUNGEON,      AREA_FIELD,     MSG_NONE,          AREA_DUNGEON, AUDIO_TRACK_DUNGEON, 2u, 13u, DIR_DOWN_U, MSG_ARRIVE_DUNGEON,           QUEST_OP_START, QUEST_LOST_KEY },
    { MAP_EVENT_DUNGEON_EXIT, AREA_DUNGEON,   MSG_DUNGEON_EXIT,  AREA_FIELD,   AUDIO_TRACK_FIELD,   2u, 14u, DIR_UP_U,    MSG_LEFT_FIELD,     QUEST_OP_NONE, 0u },

    { MAP_EVENT_CAVE_DOWN,    AREA_FIELD,     MSG_NONE,          AREA_CAVE_1, AUDIO_TRACK_DUNGEON, 2u, 13u, DIR_DOWN_U,  MSG_ARRIVE_WATER_SOURCE,           QUEST_OP_NONE, 0u },
    { MAP_EVENT_CAVE_UP,      AREA_CAVE_1,    MSG_DUNGEON_EXIT,  AREA_FIELD,  AUDIO_TRACK_FIELD,   2u,  8u, DIR_RIGHT_U, MSG_NONE,           QUEST_OP_NONE, 0u },
    { MAP_EVENT_CAVE_DOWN,    AREA_CAVE_1,    MSG_NONE,          AREA_CAVE_2, AUDIO_TRACK_DUNGEON, 2u, 13u, DIR_DOWN_U,  MSG_NONE,           QUEST_OP_NONE, 0u },
    { MAP_EVENT_CAVE_UP,      AREA_CAVE_2,    MSG_DUNGEON_EXIT,  AREA_FIELD,  AUDIO_TRACK_FIELD,   2u,  8u, DIR_RIGHT_U, MSG_NONE,           QUEST_OP_NONE, 0u },
    { MAP_EVENT_CAVE_DOWN,    AREA_CAVE_2,    MSG_BACK_FIELD,    AREA_DUNGEON, AUDIO_TRACK_DUNGEON, 13u,  2u, DIR_UP_U,  MSG_NONE,           QUEST_OP_NONE, 0u },
    { MAP_EVENT_CAVE_UP,      AREA_CAVE_3,    MSG_DUNGEON_EXIT,  AREA_FIELD,  AUDIO_TRACK_FIELD,   2u, 14u, DIR_RIGHT_U, MSG_NONE,           QUEST_OP_NONE, 0u },
    { MAP_EVENT_CAVE_DOWN,    AREA_CAVE_3,    MSG_NONE,          AREA_CAVE_4, AUDIO_TRACK_DUNGEON, 2u, 13u, DIR_DOWN_U,  MSG_NONE,           QUEST_OP_NONE, 0u },
    { MAP_EVENT_CAVE_UP,      AREA_CAVE_4,    MSG_DUNGEON_EXIT,  AREA_FIELD,  AUDIO_TRACK_FIELD,   2u, 14u, DIR_RIGHT_U, MSG_NONE,           QUEST_OP_NONE, 0u },
    { MAP_EVENT_CAVE_TO_EAST, AREA_CAVE_4,    MSG_DUNGEON_EXIT,  AREA_FIELD,  AUDIO_TRACK_FIELD,   13u, 12u, DIR_RIGHT_U, MSG_NONE,          QUEST_OP_NONE, 0u },

    /* 第2部入口: 北東フィールドを右拡張として使う。 */
    { MAP_EVENT_EAST_TOWN,    AREA_FIELD_EAST, MSG_NONE,         AREA_EAST_TOWN, AUDIO_TRACK_TOWN, 2u, 13u, DIR_DOWN_U, MSG_ARRIVE_MIHARU,          QUEST_OP_NONE, 0u },
    { MAP_EVENT_EAST_TOWN_EXIT, AREA_EAST_TOWN, MSG_BACK_EAST_FIELD, AREA_FIELD_EAST, AUDIO_TRACK_FIELD, 14u, 2u, DIR_RIGHT_U, MSG_NONE, QUEST_OP_NONE, 0u },
    { MAP_EVENT_WATERWAY_ENTER, AREA_FIELD_EAST, MSG_NONE,       AREA_TOWER, AUDIO_TRACK_DUNGEON, 2u, 13u, DIR_DOWN_U, MSG_ARRIVE_WATERWAY2,             QUEST_OP_NONE, 0u },
    { MAP_EVENT_DUNGEON_EXIT, AREA_TOWER, MSG_BACK_EAST_FIELD, AREA_FIELD_EAST, AUDIO_TRACK_FIELD, 14u, 14u, DIR_LEFT_U, MSG_NONE, QUEST_OP_NONE, 0u }
};

static void area_transition_apply_quest(UINT8 op, UINT8 quest_id) BANKED {
    if (op == QUEST_OP_START) {
        quest_start(quest_id);
    } else if (op == QUEST_OP_ADV) {
        quest_advance(quest_id);
    }
}

static UINT8 area_transition_try_table(UINT8 event_id, UINT8 current_area) BANKED {
    UINT8 i;
    const AreaTransitionDef *def;

    for (i = 0u; i < (UINT8)(sizeof(area_transition_defs) / sizeof(area_transition_defs[0])); i++) {
        def = &area_transition_defs[i];
        if (def->event_id != event_id) continue;
        if (def->from_area != TRANS_AREA_ANY && def->from_area != current_area) continue;

        if (event_id == MAP_EVENT_CAVE_DOWN && current_area == AREA_CAVE_3 && !story_flag_get(FLAG_FIRE_SWITCH)) {
            message_show(MSG_FIRE_GATE_APPROACH);
            return 1u;
        }
        if (event_id == MAP_EVENT_CAVE_TO_EAST && current_area == AREA_CAVE_4 && !story_flag_get(FLAG_FIRE_GUARDIAN_DEFEATED)) {
            message_show(MSG_RED_DRAGON_BATTLE);
            return 1u;
        }

        change_area_marker(def->before_msg, def->to_area, def->music, def->tx, def->ty, def->dir, def->after_msg);
        area_transition_apply_quest(def->quest_op, def->quest_id);
        return 1u;
    }
    return 0u;
}


static UINT8 story_flag_get(UINT8 id) BANKED {
    return (id < 36u && event_flags[id]) ? 1u : 0u;
}

static void story_flag_set(UINT8 id) BANKED {
    if (id < 36u) event_flags[id] = 1u;
}

static UINT8 custom_talk_event_to_msg(UINT8 event_id) BANKED {
    if (event_id >= MAP_EVENT_CUSTOM_TALK0 && event_id <= MAP_EVENT_CUSTOM_TALK7) {
        return (UINT8)(MSG_CUSTOM_TALK0 + (event_id - MAP_EVENT_CUSTOM_TALK0));
    }
    return MSG_NONE;
}

static void fire_guardian_exit_marker(void) {
    story_flag_set(FLAG_NE_ROAD_OPEN);
    story_flag_set(FLAG_GATE_CALMED);
    change_area_marker(MSG_FIRE_GATE_CALM, AREA_FIELD, AUDIO_TRACK_FIELD, 13u, 12u, DIR_RIGHT_U, MSG_NONE);
}


/* EVENT_EDITOR_CHEST_TABLE_BEGIN */
typedef struct EventEditorChestDef {
    UINT8 area;
    UINT8 tx;
    UINT8 ty;
    UINT8 flag_id;
    UINT8 item_id;
    UINT8 amount;
    UINT8 found_msg;
    UINT8 empty_msg;
} EventEditorChestDef;

static const EventEditorChestDef event_editor_chest_defs[] = {
    { AREA_FIELD, 0u, 0u, EVENT_EDITOR_FLAG0, ITEM_NONE, 0u, MSG_NONE, MSG_NONE },
};
/* EVENT_EDITOR_CHEST_TABLE_END */

static UINT8 event_editor_chest_apply(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    UINT8 i;
    const EventEditorChestDef *c;
    for (i = 0u; i < (UINT8)(sizeof(event_editor_chest_defs) / sizeof(event_editor_chest_defs[0])); i++) {
        c = &event_editor_chest_defs[i];
        if (c->area == area && c->tx == tx && c->ty == ty && c->found_msg != MSG_NONE) {
            if (event_script_flag_get(c->flag_id)) {
                message_show((c->empty_msg != MSG_NONE) ? c->empty_msg : MSG_TREASURE_EMPTY);
                return MAP_EVENT_ACTION_HANDLED;
            }
            event_script_flag_set(c->flag_id, 1u);
            if (c->item_id != ITEM_NONE && c->amount != 0u) inventory_add(c->item_id, c->amount);
            if (c->found_msg == MSG_TREASURE_FOUND && c->item_id != ITEM_NONE) {
                message_show_treasure_item(c->item_id);
            } else {
                message_show(c->found_msg);
            }
            return MAP_EVENT_ACTION_TILE_REFRESH;
        }
    }
    return MAP_EVENT_ACTION_NONE;
}

static UINT8 map_event_chest_reward_item(UINT8 area, UINT8 tx, UINT8 ty, UINT8 flag_id) BANKED {
    /* rpg816: legacy dungeon floors also receive distinct reward categories. */
    if (area == AREA_FIELD) {
        if (tx == 5u && ty == 12u) return ITEM_DRAGON_SWORD;
        if (tx == 11u && ty == 9u) return ITEM_KISEKI_TOOL;
        if (tx == 8u && ty == 6u) return ITEM_KONGO_SEED;
        return ITEM_MEDICINE;
    }
    if (flag_id == FLAG_RUINS_EXTRA_CHEST) return ITEM_TSUKIKAGE_ROBE;
    if (flag_id == FLAG_CAVE_EXTRA_CHEST) return ITEM_NIJI_MEDICINE;
    if (area == AREA_DUNGEON) return ITEM_STEEL_SWORD;
    if (area == AREA_CAVE_1) return ITEM_MANA_BOTTLE;
    if (area == AREA_CAVE_2) return ITEM_POWER_SEED;
    if (area == AREA_CAVE_3) return ITEM_STEEL_ARMOR;
    if (area == AREA_CAVE_4) return ITEM_REVIVE_STONE;
    if (flag_id == FLAG_RUINS_CHEST) return ITEM_HOSHI_SEED;
    if (flag_id == FLAG_TOWN_CHEST) return ITEM_MANA_CRYSTAL;
    return ITEM_HIKARI_DROP;
}


UINT8 map_event_runtime_apply_special_event(UINT8 event_id, UINT8 current_area) BANKED {
    UINT8 custom_msg;
    UINT8 script_action;
    if (scenario_events_handle(event_id, current_area)) return 1u;
    script_action = event_script_runtime_run(event_id, current_area);
    if (script_action != MAP_EVENT_ACTION_NONE) return 1u;
    if (event_id == MAP_EVENT_SCENARIO_BOSS && scenario_interior_is_any_area(current_area)) {
        return scenario_interior_handle_boss(current_area);
    }
    custom_msg = custom_talk_event_to_msg(event_id);
    if (custom_msg != MSG_NONE) {
        message_show(custom_msg);
        return 1u;
    }

    if (event_id == MAP_EVENT_RUIN_LORE && current_area == AREA_SHRINE_OUTSKIRTS) {
        story_flag_set(FLAG_STONE_HINT_READ);
        message_show(MSG_RUIN_LORE);
        return 1u;
    }

    if (event_id == MAP_EVENT_COLD_STONE) {
        if (story_flag_get(FLAG_COLD_STONE)) {
            message_show(MSG_TREASURE_EMPTY);
        } else {
            story_flag_set(FLAG_COLD_STONE);
            message_show(MSG_COAL_ITEMS);
        }
        return 1u;
    }

    if (event_id == MAP_EVENT_FIRE_GATE_DOOR) {
        if (!story_flag_get(FLAG_COLD_STONE)) {
            message_show(MSG_DARK_CAVE);
        } else {
            story_flag_set(FLAG_FIRE_GATE_OPEN);
            change_area_marker(MSG_ENTER_FIRE_GATE, AREA_CAVE_3, AUDIO_TRACK_DUNGEON, 2u, 13u, DIR_DOWN_U, MSG_ARRIVE_WATER_SOURCE);
        }
        return 1u;
    }

    if (event_id == MAP_EVENT_FIRE_SWITCH) {
        if (story_flag_get(FLAG_FIRE_SWITCH)) {
            message_show(MSG_FIRE_GATE_APPROACH);
        } else {
            story_flag_set(FLAG_FIRE_SWITCH);
            message_show(MSG_FIRE_GATE_APPROACH);
        }
        return 1u;
    }

    if (event_id == MAP_EVENT_NE_ROAD) {
        if (story_flag_get(FLAG_NE_ROAD_OPEN)) {
            change_area_marker(MSG_BLUE_GATE_HINT, AREA_FIELD_EAST, AUDIO_TRACK_FIELD, 2u, 14u, DIR_RIGHT_U, MSG_EAST_FIELD_HINT);
        } else {
            message_show(MSG_DARK_CAVE);
        }
        return 1u;
    }

    if (current_area == AREA_CAVE_4 && story_flag_get(FLAG_FIRE_GUARDIAN_DEFEATED) &&
        (event_id == MAP_EVENT_CHEST || event_id == MAP_EVENT_CAVE_BOSS || event_id == MAP_EVENT_CAVE_TO_EAST)) {
        fire_guardian_exit_marker();
        return 1u;
    }

    if (event_id == MAP_EVENT_RUIN_LORE) {
        if (current_area == AREA_SHRINE_OUTSKIRTS) {
            message_show(MSG_SHRINE_TABLET);
        } else if (current_area == AREA_BURNT_FOREST) {
            message_show(MSG_EAST_FIELD_HINT);
        } else if (current_area == AREA_TOWER) {
            message_show(MSG_WATERWAY_NOTE2);
        } else if (current_area == AREA_NORTH_PASS) {
            if (story_flag_get(FLAG_RED_DRAGON_DEFEATED)) {
                story_flag_set(FLAG_FOUND_BLUE_GATE);
                message_show(MSG_BLUE_GATE_HINT);
            } else {
                message_show(MSG_FIRE_GATE_APPROACH);
            }
        } else {
            message_show(MSG_RUIN_LORE);
        }
        return 1u;
    }

    if (event_id == MAP_EVENT_BRIDGE_EAST) {
        if (story_flag_get(FLAG_STORY_RUINS_BOSS)) {
            change_area_marker(MSG_FOREST_OPEN, AREA_FIELD_EAST, AUDIO_TRACK_FIELD, 2u, 13u, DIR_DOWN_U, MSG_NONE);
        } else {
            message_show(MSG_FOREST_BLOCKED);
        }
        return 1u;
    }

    if (event_id == MAP_EVENT_RUINS_BOSS) {
        if (story_flag_get(FLAG_STORY_RUINS_BOSS)) {
            message_show(MSG_RUINS_AFTER_BOSS);
        } else {
            message_show(MSG_RUINS_BOSS_SEAL);
            story_flag_set(FLAG_STORY_RUINS_BOSS);
            begin_special_battle_marker(BATTLE_AREA_SPECIAL_KUROKI_KEMURI);
        }
        return 1u;
    }

    if (event_id == MAP_EVENT_WATERWAY_BOSS) {
        if (story_flag_get(FLAG_RED_DRAGON_DEFEATED)) {
            story_flag_set(FLAG_FIRE_GATE_CALMED);
            message_show(MSG_FIRE_GATE_CALM);
        } else {
            message_show(MSG_RED_DRAGON_BATTLE);
            story_flag_set(FLAG_RED_DRAGON_DEFEATED);
            begin_special_battle_marker(BATTLE_AREA_SPECIAL_RED_DRAGON);
        }
        return 1u;
    }

    if (event_id == MAP_EVENT_MIZUHA_WELL) {
        story_flag_set(FLAG_COAL_ITEMS);
        message_show(MSG_COAL_ITEMS);
        return 1u;
    }

    if (event_id == MAP_EVENT_POT) {
        if (story_flag_get(FLAG_TOWN_POT)) {
            message_show(MSG_TREASURE_EMPTY);
        } else {
            story_flag_set(FLAG_TOWN_POT);
            inventory_add(ITEM_HERB, 1u);
            message_show(MSG_POT_FOUND);
        }
        return 1u;
    }

    if (event_id == MAP_EVENT_MIMIC_CHEST) {
        if (story_flag_get(FLAG_MIMIC_CHEST)) {
            message_show(MSG_TREASURE_EMPTY);
        } else {
            story_flag_set(FLAG_MIMIC_CHEST);
            begin_special_battle_marker(BATTLE_AREA_SPECIAL_MIMIC);
        }
        return 1u;
    }

    if (event_id == MAP_EVENT_RED_DRAGON_CHEST) {
        if (story_flag_get(FLAG_RED_DRAGON_CHEST)) {
            message_show(MSG_TREASURE_EMPTY);
        } else {
            scenario_external_reward_flag = FLAG_RED_DRAGON_CHEST;
            scenario_external_reward_item = ITEM_DRAGON_SWORD;
            scenario_external_reward_pending = 1u;
            begin_special_battle_marker(BATTLE_AREA_SPECIAL_RED_DRAGON);
        }
        return 1u;
    }

    if (event_id == MAP_EVENT_BLUE_DRAGON_CHEST) {
        if (story_flag_get(FLAG_BLUE_DRAGON_CHEST)) {
            message_show(MSG_TREASURE_EMPTY);
        } else {
            scenario_external_reward_flag = FLAG_BLUE_DRAGON_CHEST;
            scenario_external_reward_item = ITEM_MOON_STAFF;
            scenario_external_reward_pending = 1u;
            begin_special_battle_marker(BATTLE_AREA_SPECIAL_BLUE_DRAGON);
        }
        return 1u;
    }

    if (event_id == MAP_EVENT_PLANT_EYE_CHEST) {
        /* rpg507: reuse this previously-unused event id for the field tower-lord chest.
         * Keep the flag in Bank17 so main.c/Bank0 does not grow.
         */
        if (story_flag_get(FLAG_FIELD_EXTRA_CHEST_B)) {
            message_show(MSG_TREASURE_EMPTY);
        } else {
            story_flag_set(FLAG_FIELD_EXTRA_CHEST_B);
            begin_special_battle_marker(BATTLE_AREA_SPECIAL_TOWER_LORD);
        }
        return 1u;
    }

    if (event_id == MAP_EVENT_CAVE_BOSS || event_id == MAP_EVENT_FIRE_GUARDIAN_BOSS) {
        if (story_flag_get(FLAG_FIRE_GUARDIAN_DEFEATED)) {
            fire_guardian_exit_marker();
        } else {
            message_show(MSG_RED_DRAGON_BATTLE);
            begin_special_battle_marker(BATTLE_AREA_SPECIAL_CAVE_BOSS);
        }
        return 1u;
    }

    return 0u;
}


static UINT8 kaminoyama_chest_flag_at(UINT8 tx, UINT8 ty) {
    if (tx == 8u && ty == 6u) return EVENT_EDITOR_FLAG113;
    if (tx == 11u && ty == 6u) return EVENT_EDITOR_FLAG114;
    if (tx == 14u && ty == 6u) return EVENT_EDITOR_FLAG115;
    if (tx == 8u && ty == 8u) return EVENT_EDITOR_FLAG116;
    return 0xFFu;
}

static UINT8 kaminoyama_chest_item_at(UINT8 tx, UINT8 ty) {
    if (tx == 8u && ty == 6u) return ITEM_SILVER_SWORD;
    if (tx == 11u && ty == 6u) return ITEM_POWER_RING;
    if (tx == 14u && ty == 6u) return ITEM_REVIVE_STONE;
    if (tx == 8u && ty == 8u) return ITEM_SHIZUKU_STONE;
    return ITEM_NONE;
}

UINT8 map_event_runtime_apply_interact_event(UINT8 event_id, UINT8 current_area, UINT8 tx, UINT8 ty, UINT8 player_tx, UINT8 player_ty, UINT8 object_kind) BANKED {
    UINT8 flag_id;
    UINT8 item_id;
    UINT8 script_action;
    UINT8 chest_action;
    (void)object_kind;

    script_action = factory_event_runtime_handle(event_id, current_area);
    if (script_action != MAP_EVENT_ACTION_NONE) return script_action;

    if (event_id == MAP_EVENT_KAMINOYAMA_CHEST && current_area == AREA_KAMINOYAMA_F3) {
        flag_id = kaminoyama_chest_flag_at(tx, ty);
        item_id = kaminoyama_chest_item_at(tx, ty);
        if (flag_id == 0xFFu || item_id == ITEM_NONE) return MAP_EVENT_ACTION_NONE;
        if (event_script_flag_get(flag_id)) {
            message_show(MSG_TREASURE_EMPTY);
            return MAP_EVENT_ACTION_HANDLED;
        }
        event_script_flag_set(flag_id, 1u);
        inventory_add(item_id, 1u);
        message_show_treasure_item(item_id);
        return MAP_EVENT_ACTION_TILE_REFRESH;
    }

    /* rpg810: location markers are real entrances now.  Handle them before
     * historical editor scripts that only displayed a note at the same ID. */
    if (scenario_locations_is_scenario_event(event_id) && scenario_events_handle(event_id, current_area)) {
        return MAP_EVENT_ACTION_HANDLED;
    }
    script_action = event_script_runtime_run(event_id, current_area);
    if (script_action != MAP_EVENT_ACTION_NONE) return script_action;

    if (map_event_runtime_apply_transition(event_id, current_area)) return MAP_EVENT_ACTION_HANDLED;
    if (map_event_runtime_apply_special_event(event_id, current_area)) return MAP_EVENT_ACTION_HANDLED;

    if (event_id == MAP_EVENT_CHEST) {
        if (scenario_interior_is_dungeon_area(current_area) || scenario_interior_is_ruins_area(current_area)) {
            if (scenario_interior_handle_chest(current_area, tx, ty)) {
                if (scenario_interior_battle_pending()) return MAP_EVENT_ACTION_HANDLED;
                return MAP_EVENT_ACTION_TILE_REFRESH;
            }
        }
        chest_action = event_editor_chest_apply(current_area, tx, ty);
        if (chest_action != MAP_EVENT_ACTION_NONE) return chest_action;
        flag_id = field_feature_chest_flag_at(current_area, tx, ty);
        if (story_flag_get(flag_id)) {
            message_show(MSG_TREASURE_EMPTY);
        } else {
            if (flag_id == FLAG_BLUE_DRAGON_CHEST) {
                scenario_external_reward_flag = FLAG_BLUE_DRAGON_CHEST;
                scenario_external_reward_item = ITEM_MOON_STAFF;
                scenario_external_reward_pending = 1u;
                begin_special_battle_marker(BATTLE_AREA_SPECIAL_BLUE_DRAGON);
                return MAP_EVENT_ACTION_HANDLED;
            }
            story_flag_set(flag_id);
            item_id = map_event_chest_reward_item(current_area, tx, ty, flag_id);
            inventory_add(item_id, 1u);
            message_show_treasure_item(item_id);
            return MAP_EVENT_ACTION_TILE_REFRESH;
        }
        return MAP_EVENT_ACTION_HANDLED;
    }
    if (event_id == MAP_EVENT_RUIN_LORE) { message_show(MSG_RUIN_LORE); return MAP_EVENT_ACTION_HANDLED; }
    if (event_id == MAP_EVENT_HEAL_SPRING) { field_feature_activate_heal_spring_runtime(); return MAP_EVENT_ACTION_FIELD_REFRESH; }
    if (event_id == MAP_EVENT_SAVE_POINT) { save_bridge_build_snapshot(&save_snapshot_work); save_runtime_save_select(&save_snapshot_work); return MAP_EVENT_ACTION_RESTORE_FIELD; }
    if (event_id == MAP_EVENT_TOWN_VILLAGER) { message_show(scenario_interior_village_name_message(current_area)); return MAP_EVENT_ACTION_HANDLED; }
    if (event_id == MAP_EVENT_ITIL_TOWER_NPC) return MAP_EVENT_ACTION_ITIL_NPC;
    if (shop_runtime_handle_event(event_id)) return MAP_EVENT_ACTION_RESTORE_FIELD;
    if (object_kind == 4u) {
        flag_id = field_feature_chest_flag_at(current_area, player_tx, player_ty);
        if (story_flag_get(flag_id)) message_show(MSG_TREASURE_EMPTY);
        else {
            story_flag_set(flag_id);
            item_id = map_event_chest_reward_item(current_area, tx, ty, flag_id);
            inventory_add(item_id, 1u);
            message_show_treasure_item(item_id);
            return MAP_EVENT_ACTION_TILE_REFRESH;
        }
        return MAP_EVENT_ACTION_HANDLED;
    }
    return MAP_EVENT_ACTION_NONE;
}

UINT8 map_event_runtime_apply_transition(UINT8 event_id, UINT8 current_area) BANKED {
    /* rpg729: generic exits/stairs for virtual scenario interiors. */
    if (scenario_interior_is_village_area(current_area) && event_id == MAP_EVENT_FIELD_EXIT) {
        scenario_interior_return_to_world(current_area, MSG_BACK_FIELD);
        return 1u;
    }
    if ((scenario_interior_is_dungeon_area(current_area) || scenario_interior_is_ruins_area(current_area)) && event_id == MAP_EVENT_CAVE_UP) {
        if (scenario_interior_floor(current_area) == 0u || scenario_interior_is_single_floor_area(current_area)) {
            scenario_interior_return_to_world(current_area, MSG_DUNGEON_EXIT);
        } else {
            change_area_marker(MSG_NONE, scenario_interior_prev_floor_area(current_area), field_feature_music_track(current_area), 14u, 2u, DIR_UP_U, MSG_NONE);
        }
        return 1u;
    }
    if ((scenario_interior_is_dungeon_area(current_area) || scenario_interior_is_ruins_area(current_area)) && event_id == MAP_EVENT_CAVE_DOWN) {
        change_area_marker(MSG_NONE, scenario_interior_next_floor_area(current_area), field_feature_music_track(current_area), 2u, 14u, DIR_DOWN_U, MSG_NONE);
        return 1u;
    }

    if (event_id == MAP_EVENT_ITIL_TOWER) {
        enter_itil_tower_marker();
        return 1u;
    }

    if (event_id == MAP_EVENT_ITIL_TOWER_NEXT) {
        advance_itil_tower_marker();
        return 1u;
    }

    if (event_id == MAP_EVENT_DUNGEON_EXIT && current_area == AREA_TOWER) {
        change_area_marker(MSG_BACK_EAST_FIELD, AREA_FIELD_EAST, AUDIO_TRACK_FIELD, 14u, 14u, DIR_LEFT_U, MSG_NONE);
        return 1u;
    }

    return area_transition_try_table(event_id, current_area);
}
