#pragma bank 5

#include <gb/gb.h>
#include "field_feature_runtime.h"
#include "party_runtime.h"
#include "audio.h"
#include "messages.h"
#include "event_script_runtime.h"
#include "world_map_runtime.h"
#include "scenario_locations.h"
#include "scenario_interior.h"

BANKREF(field_feature_runtime_bank)
extern UINT8 event_flags[];

/* EVENT_EDITOR_PAGE_TABLE_BEGIN */
#define EVENT_EDITOR_PAGE_NO_MATCH 0xFFu
#define EVENT_EDITOR_PAGE_NO_FLAG  0xFFu
typedef struct EventEditorPageDef {
    UINT8 area;
    UINT8 tx;
    UINT8 ty;
    UINT8 flag_id;
    UINT8 flag_value;
    UINT8 event_id;
} EventEditorPageDef;

static const EventEditorPageDef event_editor_page_defs[] = {
    /* Dummy disabled row: no flag condition can match because event is NONE at unused origin. */
    { AREA_FIELD, 0u, 0u, EVENT_EDITOR_PAGE_NO_FLAG, 0u, MAP_EVENT_NONE },
};

static UINT8 event_editor_page_event(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    UINT8 i;
    const EventEditorPageDef *p;
    for (i = 0u; i < (UINT8)(sizeof(event_editor_page_defs) / sizeof(event_editor_page_defs[0])); i++) {
        p = &event_editor_page_defs[i];
        if (p->area == area && p->tx == tx && p->ty == ty) {
            if (p->flag_id == EVENT_EDITOR_PAGE_NO_FLAG ||
                (event_script_flag_get(p->flag_id) == p->flag_value)) {
                return p->event_id;
            }
        }
    }
    return EVENT_EDITOR_PAGE_NO_MATCH;
}
/* EVENT_EDITOR_PAGE_TABLE_END */


UINT8 field_feature_map_event(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    /* rpg810: a painted scenario town/cave is always an entrance.  Resolve it
     * before old editor-page notes so the marker cannot be downgraded to a memo. */
    if (area == AREA_FIELD || area == AREA_FIELD_EAST || area == AREA_SEA) {
        UINT8 scenario_event = scenario_locations_event_at(world_chunk_x, world_chunk_y, tx, ty);
        if (scenario_event != MAP_EVENT_NONE) return scenario_event;
    }
    {
        UINT8 _page_event = event_editor_page_event(area, tx, ty);
        if (_page_event != EVENT_EDITOR_PAGE_NO_MATCH) return _page_event;
    }

    if (area >= AREA_KAMINOYAMA && area <= AREA_KAMINOYAMA_LAST) {
        if (tx == 2u && ty == 14u) return MAP_EVENT_CAVE_UP;
        if (area != AREA_KAMINOYAMA_F3 && tx == 14u && ty == 2u) return MAP_EVENT_CAVE_DOWN;
        if (area == AREA_KAMINOYAMA_F3) {
            if (tx == 11u && ty == 13u && !scenario_interior_guard_defeated(area)) return MAP_EVENT_SCENARIO_BOSS;
            if ((ty == 6u && (tx == 8u || tx == 11u || tx == 14u)) || (tx == 8u && ty == 8u)) {
                return MAP_EVENT_KAMINOYAMA_CHEST;
            }
        }
        if (tx == 8u && ty == 8u) return MAP_EVENT_RUIN_LORE;
        return MAP_EVENT_NONE;
    }

    /* rpg729: copied but separate interiors for every scenario town and every
     * 4-floor scenario dungeon/ruin.  These are intentionally generic now:
     * the important part is that every location has its own AREA ID reserved.
     */
    if (scenario_interior_is_village_area(area)) {
        if (tx == 2u && ty == 14u) return MAP_EVENT_FIELD_EXIT;
        /* rpg808: the y=3 counter is solid and acts as the interaction
         * surface. Shopkeepers stand at y=2 behind it. */
        if (ty == 3u && (tx == 3u || tx == 4u || tx == 5u)) return MAP_EVENT_SHOP_INN;
        if (ty == 3u && (tx == 7u || tx == 8u || tx == 9u)) return MAP_EVENT_SHOP_ITEM;
        if (ty == 3u && (tx == 11u || tx == 12u || tx == 13u)) return MAP_EVENT_SHOP_EQUIP;
        if (tx == 8u && ty == 8u) return MAP_EVENT_SAVE_POINT;
        if (tx == 5u && ty == 8u) return MAP_EVENT_TOWN_VILLAGER;
        return MAP_EVENT_NONE;
    }
    if (scenario_interior_is_dungeon_area(area) || scenario_interior_is_ruins_area(area)) {
        if (tx == 2u && ty == 14u) return MAP_EVENT_CAVE_UP;
        if (tx == 14u && ty == 2u && scenario_interior_floor(area) < 3u) return MAP_EVENT_CAVE_DOWN;
        if (scenario_interior_floor(area) == 3u) {
            if (tx == 11u && ty == 13u && !scenario_interior_guard_defeated(area)) return MAP_EVENT_SCENARIO_BOSS;
            if (ty == 6u && (tx == 8u || tx == 11u || tx == 14u)) return MAP_EVENT_CHEST;
        }
        if (tx == 8u && ty == 8u) return MAP_EVENT_RUIN_LORE;
        return MAP_EVENT_NONE;
    }

    /* rpg673: many 256x256 chunks reuse AREA_FIELD / AREA_FIELD_EAST graphics.
     * Keep the legacy story events only on their intended chunks so copied
     * continent chunks do not create duplicate towns, chests, and exits.
     */
    if (area == AREA_FIELD && !(world_chunk_x == 0u && world_chunk_y == 0u)) return MAP_EVENT_NONE;
    if (area == AREA_FIELD_EAST && !(world_chunk_x == 4u && world_chunk_y == 2u)) return MAP_EVENT_NONE;

    if (area == AREA_FIELD) { /* rpg425: フィールドハブ + 右拡張 */
        if ((ty == 2u) && (tx == 13u || tx == 14u)) return MAP_EVENT_TOWN;            /* はじまりのまち (32x16) */
        if ((ty == 6u) && (tx == 7u || tx == 8u)) return MAP_EVENT_TOWN;              /* rpg529: 小島の町 (32x16) */
        if (tx == 14u && ty == 7u) return MAP_EVENT_PORT_TOWN;                         /* rpg529: 東側の町/港マーカー */
        if (tx == 14u && ty == 14u) return MAP_EVENT_RUINS;          /* 古い石碑 */
        if (tx == 14u && ty == 8u) return MAP_EVENT_FOREST_ENTRY;    /* 小さな森道/焼け道 */
        if ((ty == 14u) && (tx == 8u || tx == 9u)) return MAP_EVENT_COAL_VILLAGE;    /* 半壊休み場/すみやき拠点 (32x16) */
        if (tx == 2u && ty == 14u) return MAP_EVENT_NORTH_PASS;      /* 火の門前 */
        if (tx == 2u && ty == 8u) return MAP_EVENT_CAVE_DOWN;        /* 風抜け洞窟B1 */
        if (tx == 13u && ty == 12u) return MAP_EVENT_NE_ROAD;        /* 北東封鎖道 */
        /* rpg467: field heal point removed. */
        if (tx == 5u && ty == 2u) return MAP_EVENT_CHEST;              /* 通常宝箱: 横川追加に伴い移動 */
        if (tx == 8u && ty == 6u) return MAP_EVENT_MIMIC_CHEST;        /* 追加宝箱A: ミミック宝箱戦 */
        if (tx == 11u && ty == 9u) return MAP_EVENT_PLANT_EYE_CHEST;   /* 追加宝箱B: まじゅうとう（Bank17処理） */
        if (tx == 5u && ty == 12u) return MAP_EVENT_RED_DRAGON_CHEST;  /* レッドドラゴン宝箱 */
        if (tx == 10u && ty == 12u) return MAP_EVENT_BLUE_DRAGON_CHEST;/* ブルードラゴン宝箱 */
    } else if (area == AREA_BURNT_FOREST) { /* 北東フィールド/水の門方面 */
        if (tx == 2u && ty == 14u) return MAP_EVENT_FOREST_EXIT;     /* 元フィールドへ戻る */
        if ((ty == 2u) && (tx == 13u || tx == 14u)) return MAP_EVENT_EAST_TOWN;       /* 水車町ミハル (32x16) */
        if (tx == 14u && ty == 14u) return MAP_EVENT_WATERWAY_ENTER; /* 地下水路 */
        if (tx == 8u && ty == 8u) return MAP_EVENT_RUIN_LORE;        /* 水の異変 */
        if (tx == 5u && ty == 3u) return MAP_EVENT_CHEST;
    } else if (area == AREA_TOWN) { /* MC FACTORY: 生産棟 */
        if (tx == 2u && ty == 14u) return MAP_EVENT_FIELD_EXIT; /* 資材・出荷棟へ */
        if (tx == 4u && ty == 3u) return MAP_EVENT_SCRIPT0;  /* 受注・計画端末: v003bから1マス上 */
        if (tx == 8u && ty == 3u) return MAP_EVENT_SCRIPT1;  /* 進捗端末: v003bから1マス上 */
        if (tx == 4u && ty == 11u) return MAP_EVENT_SCRIPT4; /* 組立端末: v003bから1マス上 */
        if (tx == 12u && ty == 11u) return MAP_EVENT_SCRIPT5; /* 検査端末: v003bから1マス上 */
        if (tx == 8u && ty == 13u) return MAP_EVENT_SAVE_POINT;
        if (tx == 14u && ty == 14u) return MAP_EVENT_SCRIPT7; /* 操作案内 */
    } else if (area == AREA_CHARCOAL_VILLAGE) { /* MC FACTORY: 資材・出荷棟 */
        if (tx == 2u && ty == 14u) return MAP_EVENT_PORT_EXIT; /* 生産棟へ */
        if (tx == 4u && ty == 3u) return MAP_EVENT_SCRIPT2;  /* 購買発注端末: v003bから1マス上 */
        if (tx == 8u && ty == 3u) return MAP_EVENT_SCRIPT3;  /* 入荷端末: v003bから1マス上 */
        if (tx == 12u && ty == 3u) return MAP_EVENT_SCRIPT6; /* 出荷端末: v003bから1マス上 */
        if (tx == 8u && ty == 10u) return MAP_EVENT_SCRIPT1; /* 進捗端末: v003bから1マス上 */
        if (tx == 14u && ty == 14u) return MAP_EVENT_SCRIPT7; /* 操作案内 */
    } else if (area == AREA_EAST_TOWN) { /* 水車町ミハル */
        if (tx == 2u && ty == 14u) return MAP_EVENT_EAST_TOWN_EXIT;
        if (tx == 8u && ty == 8u) return MAP_EVENT_SAVE_POINT;
        if ((tx == 8u && ty == 2u) || (ty == 3u && (tx == 7u || tx == 8u || tx == 9u))) return MAP_EVENT_SHOP_ITEM_STRONG;
        if ((tx == 12u && ty == 2u) || (ty == 3u && (tx == 11u || tx == 12u || tx == 13u))) return MAP_EVENT_SHOP_EQUIP_STRONG;
        if ((tx == 4u && ty == 2u) || (ty == 3u && (tx == 3u || tx == 4u || tx == 5u))) return MAP_EVENT_SHOP_INN;
    } else if (area == AREA_TOWER) { /* 地下水路/水源調査 */
        if (tx == 2u && ty == 14u) return MAP_EVENT_DUNGEON_EXIT;    /* 北東フィールドへ戻る */
        if (tx == 8u && ty == 8u) return MAP_EVENT_RUIN_LORE;        /* 水路記録 */
        if (tx == 14u && ty == 2u) return MAP_EVENT_RUIN_LORE;       /* 青い影 */
    } else if (area == AREA_CAVE_1 || area == AREA_CAVE_2 || area == AREA_CAVE_3 || area == AREA_CAVE_4) {
        if (tx == 2u && ty == 14u) return MAP_EVENT_CAVE_UP;
        if (area == AREA_CAVE_1 && tx == 14u && ty == 2u) return MAP_EVENT_CAVE_DOWN;
        if (area == AREA_CAVE_2 && tx == 14u && ty == 2u) return MAP_EVENT_CAVE_DOWN;
        if (area == AREA_CAVE_3 && tx == 14u && ty == 2u) return MAP_EVENT_CAVE_DOWN;
        if (area == AREA_CAVE_2 && ((tx == 8u && ty == 8u) || (tx == 8u && ty == 7u) || (tx == 9u && ty == 8u))) return MAP_EVENT_COLD_STONE;
        if (area == AREA_CAVE_3 && ((tx == 8u && ty == 8u) || (tx == 8u && ty == 7u) || (tx == 9u && ty == 8u))) return MAP_EVENT_FIRE_SWITCH;
        if (area == AREA_CAVE_4 && ((tx == 8u && ty == 6u) || (tx == 8u && ty == 7u) || (tx == 9u && ty == 6u) || (tx == 8u && ty == 8u))) return MAP_EVENT_FIRE_GUARDIAN_BOSS;
        if (area == AREA_CAVE_4 && tx == 14u && ty == 2u) return MAP_EVENT_CAVE_TO_EAST;
        if (tx == 8u && ty == 8u) return MAP_EVENT_CHEST;
        if (area == AREA_CAVE_1 && tx == 11u && ty == 11u) return MAP_EVENT_CHEST;
    } else if (area == AREA_NORTH_PASS) { /* 火の門前/焼け跡の街道 */
        if (tx == 2u && ty == 14u) return MAP_EVENT_DUNGEON_EXIT;    /* フィールドへ戻る */
        if ((tx == 14u && ty == 2u) || (tx == 13u && ty == 2u)) return MAP_EVENT_FIRE_GATE_DOOR;
        if (tx == 12u && ty == 6u) return MAP_EVENT_RUIN_LORE;       /* 火の門の熱 */
        if (tx == 8u && ty == 8u) return MAP_EVENT_CHEST;
        if (tx == 4u && ty == 5u) return MAP_EVENT_RUIN_LORE;        /* 焼け跡メモ */
    } else if (area == AREA_SHRINE_OUTSKIRTS) { /* 古い石碑 */
        if (tx == 13u && ty == 14u) return MAP_EVENT_RUINS_EXIT;
        if (tx == 13u && ty == 2u) return MAP_EVENT_CHEST;
        if (tx == 4u && ty == 10u) return MAP_EVENT_CHEST;
        if (tx == 1u && ty == 2u) return MAP_EVENT_RUIN_LORE;
        if ((tx == 8u && ty == 6u) || (tx == 8u && ty == 5u) || (tx == 7u && ty == 6u)) return MAP_EVENT_RUIN_LORE;
    }
    return MAP_EVENT_NONE;
}


UINT8 field_feature_chest_flag_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    if (area == AREA_FIELD) {
        if (tx == 8u && ty == 6u) return FLAG_MIMIC_CHEST;
        if (tx == 11u && ty == 9u) return FLAG_FIELD_EXTRA_CHEST_B; /* まじゅうとう宝箱 */
        if (tx == 5u && ty == 12u) return FLAG_RED_DRAGON_CHEST;
        if (tx == 10u && ty == 12u) return FLAG_BLUE_DRAGON_CHEST;
        return FLAG_DUNGEON_CHEST;
    }
    if (area == AREA_RUINS && tx == 4u && ty == 10u) return FLAG_RUINS_EXTRA_CHEST;
    if (area == AREA_CAVE_1 && tx == 11u && ty == 11u) return FLAG_CAVE_EXTRA_CHEST;
    if (area == AREA_RUINS || scenario_interior_is_ruins_area(area)) return FLAG_RUINS_CHEST;
    if (area == AREA_TOWN || area == AREA_EAST_TOWN || scenario_interior_is_village_area(area)) return FLAG_TOWN_CHEST;
    if (area == AREA_CAVE_1 || area == AREA_CAVE_2 || area == AREA_CAVE_3 || area == AREA_CAVE_4 || scenario_interior_is_dungeon_area(area)) return FLAG_CAVE_CHEST;
    return FLAG_DUNGEON_CHEST;
}

UINT8 field_feature_encounter_rate(UINT8 area, UINT8 field_rate) BANKED {
    if (party_debug_no_encounter_accessory_equipped()) return 0u;
    if (area == AREA_TOWER) return 0u;
    if (area == AREA_CAVE_1 || area == AREA_CAVE_2 || area == AREA_CAVE_3 || area == AREA_CAVE_4 || scenario_interior_is_dungeon_area(area)) return 42u;
    if (area == AREA_DUNGEON) return 34u;
    if (area == AREA_RUINS || scenario_interior_is_ruins_area(area)) return 28u;
    if (area == AREA_FIELD) return field_rate;
    return 0u;
}




void field_feature_activate_heal_spring_runtime(void) BANKED {
    party_heal_all_active();
    message_show(MSG_HEAL_SPRING);
}

UINT8 field_feature_music_track(UINT8 area) BANKED {
    if (area == AREA_TOWN || area == AREA_PORT || area == AREA_EAST_TOWN || scenario_interior_is_village_area(area)) return AUDIO_TRACK_TOWN;
    if (area == AREA_DUNGEON || area == AREA_TOWER || area == AREA_CAVE_1 || area == AREA_CAVE_2 || area == AREA_CAVE_3 || area == AREA_CAVE_4 || scenario_interior_is_dungeon_area(area)) return AUDIO_TRACK_DUNGEON;
    if (area == AREA_RUINS || scenario_interior_is_ruins_area(area)) return AUDIO_TRACK_RUINS;
    return AUDIO_TRACK_FIELD;
}

UINT8 field_feature_random_encounter_should_start_runtime(UINT8 area, UINT8 can_check, UINT8 tx, UINT8 ty, UINT8 *grace_steps, UINT8 *rand_seed_ptr, UINT8 field_rate) BANKED {
    UINT8 roll;

    if (area != AREA_FIELD && area != AREA_FIELD_EAST && area != AREA_DUNGEON && area != AREA_RUINS && area != AREA_TOWER && area != AREA_CAVE_1 && area != AREA_CAVE_2 && area != AREA_CAVE_3 && area != AREA_CAVE_4 && !scenario_interior_is_dungeon_area(area) && !scenario_interior_is_ruins_area(area)) return 0u;
    if (!can_check) return 0u;
    if (field_feature_map_event(area, tx, ty) != MAP_EVENT_NONE) return 0u;

    if (*grace_steps > 0u) {
        (*grace_steps)--;
        return 0u;
    }

    *rand_seed_ptr ^= DIV_REG;
    *rand_seed_ptr = (UINT8)((*rand_seed_ptr) * 17u + 29u);
    roll = *rand_seed_ptr;

    return (UINT8)(roll < field_feature_encounter_rate(area, field_rate));
}

UINT8 field_feature_chest_flag(UINT8 area) BANKED {
    if (area == AREA_FIELD) return FLAG_DUNGEON_CHEST;
    if (area == AREA_RUINS || scenario_interior_is_ruins_area(area)) return FLAG_RUINS_CHEST;
    if (area == AREA_TOWN || area == AREA_EAST_TOWN || scenario_interior_is_village_area(area)) return FLAG_TOWN_CHEST;
    if (area == AREA_CAVE_1 || area == AREA_CAVE_2 || area == AREA_CAVE_3 || area == AREA_CAVE_4 || scenario_interior_is_dungeon_area(area)) return FLAG_CAVE_CHEST;
    return FLAG_DUNGEON_CHEST;
}
