#pragma bank 60

#include <gb/gb.h>
#include "scenario_interior.h"
#include "field_feature_runtime.h"
#include "messages.h"

BANKREF(scenario_interior_bank)


/* rpg729: virtual interior registry.
 * The maps are unique by AREA ID, while graphics safely reuse existing 16x16
 * town/cave/ruins templates via map_data_runtime.c.
 */

static const UINT8 scenario_village_events[AREA_SCENARIO_VILLAGE_COUNT] = {
    MAP_EVENT_SCENARIO_MAIN_BASE + 0u,   /* 01 アステル村 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 3u,   /* 04 オルム港 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 5u,   /* 06 港町ミナモ */
    MAP_EVENT_SCENARIO_MAIN_BASE + 6u,   /* 07 環状湖の都 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 10u,  /* 11 スピカの町 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 15u,  /* 16 カルデラ港 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 17u,  /* 18 鍛冶町グラン */
    MAP_EVENT_SCENARIO_MAIN_BASE + 20u,  /* 21 西の王都リュミナ */
    MAP_EVENT_SCENARIO_MAIN_BASE + 26u,  /* 27 星舟ドック */
    MAP_EVENT_SCENARIO_MAIN_BASE + 27u,  /* 28 無人の整備都市 */
    MAP_EVENT_SCENARIO_SQ_BASE + 14u,    /* SQ15 通信ノイズの町 */
    MAP_EVENT_SCENARIO_SQ_BASE + 16u,    /* SQ17 鍛冶町グランの炉心職人 */
    MAP_EVENT_SCENARIO_SQ_BASE + 21u,    /* SQ22 王都地下排水路入口 */
    MAP_EVENT_SCENARIO_SQ_BASE + 25u,    /* SQ26 王都の記憶喪失兵 */
    MAP_EVENT_SCENARIO_SQ_BASE + 26u,    /* SQ27 整備都市の自動販売機 */
    MAP_EVENT_SCENARIO_SQ_BASE + 29u     /* SQ30 壊れた案内AI */
};

static const UINT8 scenario_dungeon_events[AREA_SCENARIO_DUNGEON_COUNT] = {
    MAP_EVENT_SCENARIO_MAIN_BASE + 1u,   /* 02 はじまりの森 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 11u,  /* 12 風切り峠 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 12u,  /* 13 風の塔 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 16u,  /* 17 灰の鉱山 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 21u,  /* 22 黒森の迷宮 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 24u,  /* 25 北西の断崖塔 */
    MAP_EVENT_SCENARIO_SQ_BASE + 0u,     /* SQ01 星見の丘の地下室 */
    MAP_EVENT_SCENARIO_SQ_BASE + 5u,     /* SQ06 毒井戸の地下 */
    MAP_EVENT_SCENARIO_SQ_BASE + 6u,     /* SQ07 環状湖の沈んだ街 */
    MAP_EVENT_SCENARIO_SQ_BASE + 13u,    /* SQ14 風の塔の屋上 */
    MAP_EVENT_SCENARIO_SQ_BASE + 15u,    /* SQ16 灰の鉱山の旧作業区 */
    MAP_EVENT_SCENARIO_SQ_BASE + 18u,    /* SQ19 火炉神殿の隠し冷却路 */
    MAP_EVENT_SCENARIO_SQ_BASE + 19u,    /* SQ20 兵器墓場 */
    MAP_EVENT_SCENARIO_SQ_BASE + 22u,    /* SQ23 黒森の迷宮・巨人区画 */
    MAP_EVENT_SCENARIO_SQ_BASE + 23u,    /* SQ24 記憶図書館・禁書区画 */
    MAP_EVENT_SCENARIO_SQ_BASE + 33u     /* SQ34 魔王軍の兵舎 */
};

static const UINT8 scenario_ruins_events[AREA_SCENARIO_RUINS_COUNT] = {
    MAP_EVENT_SCENARIO_MAIN_BASE + 2u,   /* 03 断線の祠 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 4u,   /* 05 星見の丘 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 7u,   /* 08 水の神殿 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 8u,   /* 09 浄化塔跡 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 9u,   /* 10 南東小島の祠 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 13u,  /* 14 双湖の遺跡 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 14u,  /* 15 東の小島ビーコン */
    MAP_EVENT_SCENARIO_MAIN_BASE + 18u,  /* 19 火炉神殿 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 19u,  /* 20 南端の観測所 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 22u,  /* 23 記憶図書館 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 23u,  /* 24 地下星核 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 25u,  /* 26 大湖の祠 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 28u,  /* 29 眠る滑走路 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 29u,  /* 30 星脈制御室 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 30u,  /* 31 第零塔 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 31u,  /* 32 星脈中枢 */
    MAP_EVENT_SCENARIO_MAIN_BASE + 32u,  /* 33 管理者の玉座 */
    MAP_EVENT_SCENARIO_SQ_BASE + 7u,     /* SQ08 浄化塔跡の再調整 */
    MAP_EVENT_SCENARIO_SQ_BASE + 10u,    /* SQ11 双湖の遺跡・通信区画 */
    MAP_EVENT_SCENARIO_SQ_BASE + 27u,    /* SQ28 眠る滑走路の黒い箱 */
    MAP_EVENT_SCENARIO_SQ_BASE + 28u,    /* SQ29 星脈制御室のサブ認証 */
    MAP_EVENT_SCENARIO_SQ_BASE + 30u,    /* SQ31 第零塔の外周防衛網 */
    MAP_EVENT_SCENARIO_SQ_BASE + 37u,    /* SQ38 隠し魔法の祠 */
    MAP_EVENT_SCENARIO_SQ_BASE + 38u     /* SQ39 星舟部品の倉庫 */
};



/* rpg810: every remaining field marker that previously showed only a memo gets
 * its own single-floor temporary dungeon AREA.  These IDs occupy 224..239 and
 * therefore do not overlap the existing 4-floor interiors. */
static const UINT8 scenario_extra_dungeon_events[AREA_SCENARIO_EXTRA_DUNGEON_COUNT] = {
    MAP_EVENT_SCENARIO_SQ_BASE + 1u,   /* SQ02 */
    MAP_EVENT_SCENARIO_SQ_BASE + 2u,   /* SQ03 */
    MAP_EVENT_SCENARIO_SQ_BASE + 4u,   /* SQ05 */
    MAP_EVENT_SCENARIO_SQ_BASE + 8u,   /* SQ09 */
    MAP_EVENT_SCENARIO_SQ_BASE + 9u,   /* SQ10 */
    MAP_EVENT_SCENARIO_SQ_BASE + 11u,  /* SQ12 */
    MAP_EVENT_SCENARIO_SQ_BASE + 12u,  /* SQ13 */
    MAP_EVENT_SCENARIO_SQ_BASE + 17u,  /* SQ18 */
    MAP_EVENT_SCENARIO_SQ_BASE + 20u,  /* SQ21 */
    MAP_EVENT_SCENARIO_SQ_BASE + 24u,  /* SQ25 */
    MAP_EVENT_SCENARIO_SQ_BASE + 31u,  /* SQ32 */
    MAP_EVENT_SCENARIO_SQ_BASE + 32u,  /* SQ33 */
    MAP_EVENT_SCENARIO_SQ_BASE + 34u,  /* SQ35 */
    MAP_EVENT_SCENARIO_SQ_BASE + 35u,  /* SQ36 */
    MAP_EVENT_SCENARIO_SQ_BASE + 36u,  /* SQ37 */
    MAP_EVENT_SCENARIO_SQ_BASE + 39u   /* SQ40 */
};

#define SCENARIO_EXTRA_VILLAGE_EVENT (MAP_EVENT_SCENARIO_SQ_BASE + 3u)

static UINT8 find_event_index(const UINT8 *items, UINT8 count, UINT8 event_id) BANKED {
    UINT8 i;
    for (i = 0u; i < count; i++) {
        if (items[i] == event_id) return i;
    }
    return 0xFFu;
}

UINT8 scenario_interior_area_for_event(UINT8 event_id) BANKED {
    UINT8 idx;
    if (event_id == MAP_EVENT_KAMINOYAMA) return AREA_KAMINOYAMA;
    idx = find_event_index(scenario_village_events, AREA_SCENARIO_VILLAGE_COUNT, event_id);
    if (idx != 0xFFu) return (UINT8)(AREA_SCENARIO_VILLAGE_BASE + idx);
    idx = find_event_index(scenario_dungeon_events, AREA_SCENARIO_DUNGEON_COUNT, event_id);
    if (idx != 0xFFu) return (UINT8)(AREA_SCENARIO_DUNGEON_BASE + (idx << 2u));
    idx = find_event_index(scenario_ruins_events, AREA_SCENARIO_RUINS_COUNT, event_id);
    if (idx != 0xFFu) return (UINT8)(AREA_SCENARIO_RUINS_BASE + (idx << 2u));
    idx = find_event_index(scenario_extra_dungeon_events, AREA_SCENARIO_EXTRA_DUNGEON_COUNT, event_id);
    if (idx != 0xFFu) return (UINT8)(AREA_SCENARIO_EXTRA_DUNGEON_BASE + idx);
    if (event_id == SCENARIO_EXTRA_VILLAGE_EVENT) return AREA_SCENARIO_EXTRA_VILLAGE;
    return SCENARIO_INTERIOR_NONE;
}

UINT8 scenario_interior_is_village_area(UINT8 area) BANKED {
    return (UINT8)((area >= AREA_SCENARIO_VILLAGE_BASE && area < (UINT8)(AREA_SCENARIO_VILLAGE_BASE + AREA_SCENARIO_VILLAGE_COUNT)) ||
                   area == AREA_SCENARIO_EXTRA_VILLAGE);
}
UINT8 scenario_interior_is_dungeon_area(UINT8 area) BANKED {
    return (UINT8)((area >= AREA_KAMINOYAMA && area <= AREA_KAMINOYAMA_LAST) ||
                   (area >= AREA_SCENARIO_DUNGEON_BASE && area < (UINT8)(AREA_SCENARIO_DUNGEON_BASE + (AREA_SCENARIO_DUNGEON_COUNT << 2u))) ||
                   (area >= AREA_SCENARIO_EXTRA_DUNGEON_BASE && area < (UINT8)(AREA_SCENARIO_EXTRA_DUNGEON_BASE + AREA_SCENARIO_EXTRA_DUNGEON_COUNT)));
}
UINT8 scenario_interior_is_ruins_area(UINT8 area) BANKED {
    return (UINT8)(area >= AREA_SCENARIO_RUINS_BASE && area < (UINT8)(AREA_SCENARIO_RUINS_BASE + (AREA_SCENARIO_RUINS_COUNT << 2u)));
}
UINT8 scenario_interior_is_any_area(UINT8 area) BANKED {
    return (UINT8)(scenario_interior_is_village_area(area) || scenario_interior_is_dungeon_area(area) || scenario_interior_is_ruins_area(area));
}
UINT8 scenario_interior_is_single_floor_area(UINT8 area) BANKED {
    return (UINT8)(area >= AREA_SCENARIO_EXTRA_DUNGEON_BASE &&
                   area < (UINT8)(AREA_SCENARIO_EXTRA_DUNGEON_BASE + AREA_SCENARIO_EXTRA_DUNGEON_COUNT));
}
UINT8 scenario_interior_floor(UINT8 area) BANKED {
    if (area == AREA_KAMINOYAMA_F1) return 0u;
    if (area == AREA_KAMINOYAMA_F2) return 1u;
    if (area == AREA_KAMINOYAMA_F3) return 3u;
    if (scenario_interior_is_single_floor_area(area)) return 3u;
    if (area >= AREA_SCENARIO_DUNGEON_BASE && area < (UINT8)(AREA_SCENARIO_DUNGEON_BASE + (AREA_SCENARIO_DUNGEON_COUNT << 2u))) return (UINT8)((area - AREA_SCENARIO_DUNGEON_BASE) & 3u);
    if (scenario_interior_is_ruins_area(area)) return (UINT8)((area - AREA_SCENARIO_RUINS_BASE) & 3u);
    return 0u;
}
UINT8 scenario_interior_next_floor_area(UINT8 area) BANKED {
    if ((scenario_interior_is_dungeon_area(area) || scenario_interior_is_ruins_area(area)) && scenario_interior_floor(area) < 3u) return (UINT8)(area + 1u);
    return area;
}
UINT8 scenario_interior_prev_floor_area(UINT8 area) BANKED {
    if ((scenario_interior_is_dungeon_area(area) || scenario_interior_is_ruins_area(area)) && scenario_interior_floor(area) > 0u) return (UINT8)(area - 1u);
    return area;
}


UINT8 scenario_interior_event_for_area(UINT8 area) BANKED {
    UINT8 idx;
    if (area >= AREA_KAMINOYAMA && area <= AREA_KAMINOYAMA_LAST) return MAP_EVENT_KAMINOYAMA;
    /* rpg810: test extra areas before the broad village/dungeon predicates.
     * Otherwise AREA 224..240 is interpreted as an index into the normal
     * 16-entry tables and reads beyond ROM data. */
    if (area == AREA_SCENARIO_EXTRA_VILLAGE) return SCENARIO_EXTRA_VILLAGE_EVENT;
    if (scenario_interior_is_single_floor_area(area)) {
        idx = (UINT8)(area - AREA_SCENARIO_EXTRA_DUNGEON_BASE);
        return scenario_extra_dungeon_events[idx];
    }
    if (area >= AREA_SCENARIO_VILLAGE_BASE &&
        area < (UINT8)(AREA_SCENARIO_VILLAGE_BASE + AREA_SCENARIO_VILLAGE_COUNT)) {
        idx = (UINT8)(area - AREA_SCENARIO_VILLAGE_BASE);
        return scenario_village_events[idx];
    }
    if (area >= AREA_SCENARIO_DUNGEON_BASE &&
        area < (UINT8)(AREA_SCENARIO_DUNGEON_BASE + (AREA_SCENARIO_DUNGEON_COUNT << 2u))) {
        idx = (UINT8)((area - AREA_SCENARIO_DUNGEON_BASE) >> 2u);
        return scenario_dungeon_events[idx];
    }
    if (scenario_interior_is_ruins_area(area)) {
        idx = (UINT8)((area - AREA_SCENARIO_RUINS_BASE) >> 2u);
        return scenario_ruins_events[idx];
    }
    return MAP_EVENT_NONE;
}


UINT8 scenario_interior_village_name_message(UINT8 area) BANKED {
    if (!scenario_interior_is_village_area(area)) return MSG_TOWN_VILLAGER;
    if (area == AREA_SCENARIO_EXTRA_VILLAGE) return (UINT8)(MSG_SCENARIO_VILLAGE_NAME_BASE + 1u); /* オルム港 */
    return (UINT8)(MSG_SCENARIO_VILLAGE_NAME_BASE + (area - AREA_SCENARIO_VILLAGE_BASE));
}
