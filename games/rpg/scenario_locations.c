#pragma bank 44

#include <gb/gb.h>
#include "scenario_locations.h"
#include "messages.h"

BANKREF(scenario_locations_bank)

typedef struct ScenarioLocationDef {
    UINT8 id;
    UINT8 x;
    UINT8 y;
    UINT8 event_id;
    UINT8 marker_kind;
    UINT8 msg_id;
    UINT8 flag_id;
} ScenarioLocationDef;

static const ScenarioLocationDef kaminoyama_location =
    {34u,121u,113u,MAP_EVENT_KAMINOYAMA,10u,MSG_KAMINOYAMA_NAME,EVENT_EDITOR_FLAG117};

static const ScenarioLocationDef scenario_main_locations[] = {
    {1u,115u,114u,117u,3u,152u,SCENARIO_MAIN_FLAG(1u)}, /* アステル村 */
    {2u,102u,109u,118u,10u,153u,SCENARIO_MAIN_FLAG(2u)}, /* はじまりの森 */
    {3u,112u,127u,119u,10u,154u,SCENARIO_MAIN_FLAG(3u)}, /* 断線の祠 */
    {4u,130u,119u,120u,3u,155u,SCENARIO_MAIN_FLAG(4u)}, /* オルム港 */
    {5u,109u,99u,121u,10u,156u,SCENARIO_MAIN_FLAG(5u)}, /* 星見の丘 */
    {6u,173u,148u,122u,3u,157u,SCENARIO_MAIN_FLAG(6u)}, /* 港町ミナモ */
    {7u,176u,170u,123u,3u,158u,SCENARIO_MAIN_FLAG(7u)}, /* 環状湖の都 */
    {8u,168u,163u,124u,10u,159u,SCENARIO_MAIN_FLAG(8u)}, /* 水の神殿 */
    {9u,186u,158u,125u,10u,160u,SCENARIO_MAIN_FLAG(9u)}, /* 浄化塔跡 */
    {10u,226u,214u,126u,10u,161u,SCENARIO_MAIN_FLAG(10u)}, /* 南東小島の祠 */
    {11u,173u,51u,127u,3u,162u,SCENARIO_MAIN_FLAG(11u)}, /* スピカの町 */
    {12u,186u,71u,128u,10u,163u,SCENARIO_MAIN_FLAG(12u)}, /* 風切り峠 */
    {13u,166u,36u,129u,10u,164u,SCENARIO_MAIN_FLAG(13u)}, /* 風の塔 */
    {14u,191u,46u,130u,10u,165u,SCENARIO_MAIN_FLAG(14u)}, /* 双湖の遺跡 */
    {15u,235u,25u,131u,10u,166u,SCENARIO_MAIN_FLAG(15u)}, /* 東の小島ビーコン */
    {16u,46u,140u,132u,3u,167u,SCENARIO_MAIN_FLAG(16u)}, /* カルデラ港 */
    {17u,46u,160u,133u,10u,168u,SCENARIO_MAIN_FLAG(17u)}, /* 灰の鉱山 */
    {18u,51u,178u,134u,3u,169u,SCENARIO_MAIN_FLAG(18u)}, /* 鍛冶町グラン */
    {19u,41u,199u,135u,10u,170u,SCENARIO_MAIN_FLAG(19u)}, /* 火炉神殿 */
    {20u,46u,219u,136u,10u,171u,SCENARIO_MAIN_FLAG(20u)}, /* 南端の観測所 */
    {21u,41u,51u,137u,3u,172u,SCENARIO_MAIN_FLAG(21u)}, /* 西の王都リュミナ */
    {22u,56u,59u,138u,10u,173u,SCENARIO_MAIN_FLAG(22u)}, /* 黒森の迷宮 */
    {23u,74u,71u,139u,10u,174u,SCENARIO_MAIN_FLAG(23u)}, /* 記憶図書館 */
    {24u,46u,81u,140u,10u,175u,SCENARIO_MAIN_FLAG(24u)}, /* 地下星核 */
    {25u,20u,21u,141u,10u,176u,SCENARIO_MAIN_FLAG(25u)}, /* 北西の断崖塔 */
    {26u,28u,46u,142u,10u,177u,SCENARIO_MAIN_FLAG(26u)}, /* 大湖の祠 */
    {27u,120u,203u,143u,3u,178u,SCENARIO_MAIN_FLAG(27u)}, /* 星舟ドック */
    {28u,125u,183u,144u,3u,179u,SCENARIO_MAIN_FLAG(28u)}, /* 無人の整備都市 */
    {29u,117u,224u,145u,10u,180u,SCENARIO_MAIN_FLAG(29u)}, /* 眠る滑走路 */
    {30u,133u,193u,146u,10u,181u,SCENARIO_MAIN_FLAG(30u)}, /* 星脈制御室 */
    {31u,7u,8u,147u,10u,182u,SCENARIO_MAIN_FLAG(31u)}, /* 第零塔 */
    {32u,11u,13u,148u,10u,183u,SCENARIO_MAIN_FLAG(32u)}, /* 星脈中枢 */
    {33u,14u,18u,149u,10u,184u,SCENARIO_MAIN_FLAG(33u)}, /* 管理者の玉座 */
};

static const ScenarioLocationDef scenario_side_locations[] = {
    {1u,109u,94u,150u,10u,185u,SCENARIO_SIDE_FLAG(1u)}, /* 星見の丘の地下室 */
    {2u,97u,108u,151u,10u,186u,SCENARIO_SIDE_FLAG(2u)}, /* はじまりの森の奥の銀の木 */
    {3u,112u,134u,152u,10u,187u,SCENARIO_SIDE_FLAG(3u)}, /* 断線の祠の再起動 */
    {4u,138u,122u,153u,3u,188u,SCENARIO_SIDE_FLAG(4u)}, /* オルム港の沈没船 */
    {5u,122u,120u,154u,10u,189u,SCENARIO_SIDE_FLAG(5u)}, /* 魔法病の少女 */
    {6u,175u,147u,155u,10u,190u,SCENARIO_SIDE_FLAG(6u)}, /* 毒井戸の地下 */
    {7u,182u,167u,156u,10u,191u,SCENARIO_SIDE_FLAG(7u)}, /* 環状湖の沈んだ街 */
    {8u,192u,156u,157u,10u,192u,SCENARIO_SIDE_FLAG(8u)}, /* 浄化塔跡の再調整 */
    {9u,225u,213u,158u,10u,193u,SCENARIO_SIDE_FLAG(9u)}, /* 南東小島の漂着者 */
    {10u,165u,166u,159u,10u,194u,SCENARIO_SIDE_FLAG(10u)}, /* 水竜ミラルの残響 */
    {11u,192u,44u,160u,10u,195u,SCENARIO_SIDE_FLAG(11u)}, /* 双湖の遺跡の通信パズル */
    {12u,235u,26u,161u,10u,196u,SCENARIO_SIDE_FLAG(12u)}, /* 東の小島ビーコン */
    {13u,182u,77u,162u,10u,197u,SCENARIO_SIDE_FLAG(13u)}, /* 風切り峠の鳥人伝説 */
    {14u,170u,33u,163u,10u,198u,SCENARIO_SIDE_FLAG(14u)}, /* 風の塔の屋上 */
    {15u,170u,58u,164u,3u,199u,SCENARIO_SIDE_FLAG(15u)}, /* 通信ノイズの町 */
    {16u,51u,159u,165u,10u,200u,SCENARIO_SIDE_FLAG(16u)}, /* 灰の鉱山の旧作業ロボ */
    {17u,56u,181u,166u,3u,201u,SCENARIO_SIDE_FLAG(17u)}, /* 鍛冶町グランの炉心職人 */
    {18u,47u,224u,167u,10u,202u,SCENARIO_SIDE_FLAG(18u)}, /* 南端の観測所 */
    {19u,46u,200u,168u,10u,203u,SCENARIO_SIDE_FLAG(19u)}, /* 火炉神殿の隠し冷却路 */
    {20u,20u,176u,169u,10u,204u,SCENARIO_SIDE_FLAG(20u)}, /* 兵器墓場 */
    {21u,29u,43u,170u,10u,205u,SCENARIO_SIDE_FLAG(21u)}, /* 大湖の祠 */
    {22u,40u,56u,171u,3u,206u,SCENARIO_SIDE_FLAG(22u)}, /* 王都リュミナの地下排水路 */
    {23u,56u,65u,172u,10u,207u,SCENARIO_SIDE_FLAG(23u)}, /* 黒森の迷宮の眠る巨人 */
    {24u,78u,75u,173u,10u,208u,SCENARIO_SIDE_FLAG(24u)}, /* 記憶図書館の禁書区画 */
    {25u,20u,26u,174u,10u,209u,SCENARIO_SIDE_FLAG(25u)}, /* 北西の断崖塔 */
    {26u,34u,51u,175u,3u,210u,SCENARIO_SIDE_FLAG(26u)}, /* 王都の記憶喪失兵 */
    {27u,122u,180u,176u,3u,211u,SCENARIO_SIDE_FLAG(27u)}, /* 無人の整備都市の自動販売機 */
    {28u,114u,226u,177u,10u,212u,SCENARIO_SIDE_FLAG(28u)}, /* 眠る滑走路の黒い箱 */
    {29u,138u,195u,178u,10u,213u,SCENARIO_SIDE_FLAG(29u)}, /* 星脈制御室のサブ認証 */
    {30u,129u,185u,179u,3u,214u,SCENARIO_SIDE_FLAG(30u)}, /* 整備都市の壊れた案内AI */
    {31u,7u,6u,180u,10u,215u,SCENARIO_SIDE_FLAG(31u)}, /* 第零塔の外周防衛網 */
    {32u,10u,9u,181u,10u,216u,SCENARIO_SIDE_FLAG(32u)}, /* 管理者の庭 */
    {33u,12u,13u,182u,10u,217u,SCENARIO_SIDE_FLAG(33u)}, /* 4賢者の声 */
    {34u,14u,15u,183u,10u,218u,SCENARIO_SIDE_FLAG(34u)}, /* 魔王軍の兵舎 */
    {35u,16u,19u,184u,10u,219u,SCENARIO_SIDE_FLAG(35u)}, /* 最後の選択端末 */
    {36u,15u,123u,185u,10u,220u,SCENARIO_SIDE_FLAG(36u)}, /* 左中央小島・漂流者の小屋 */
    {37u,19u,224u,186u,10u,221u,SCENARIO_SIDE_FLAG(37u)}, /* 左下小島・旧文明観測ポッド */
    {38u,243u,154u,187u,10u,222u,SCENARIO_SIDE_FLAG(38u)}, /* 右中央小島・隠し魔法の祠 */
    {39u,112u,234u,188u,10u,223u,SCENARIO_SIDE_FLAG(39u)}, /* 南中央近く小島・星舟部品の倉庫 */
    {40u,133u,65u,189u,10u,224u,SCENARIO_SIDE_FLAG(40u)}, /* 中央上小島・竜賢者の石碑 */
};

static const ScenarioLocationDef *scenario_find(UINT8 event_id) BANKED {
    UINT8 i;
    if (event_id == MAP_EVENT_KAMINOYAMA) return &kaminoyama_location;
    for (i = 0u; i < SCENARIO_MAIN_COUNT; i++) {
        if (scenario_main_locations[i].event_id == event_id) return &scenario_main_locations[i];
    }
    for (i = 0u; i < SCENARIO_SIDEQUEST_COUNT; i++) {
        if (scenario_side_locations[i].event_id == event_id) return &scenario_side_locations[i];
    }
    return 0;
}

static UINT8 scenario_location_entrance_match(const ScenarioLocationDef *d, UINT8 gx, UINT8 gy) BANKED {
    /* rpg810: events exist only on the painted facility cells.  The former
     * expanded test area created entrances on surrounding snow and road tiles. */
    if (d->marker_kind == 3u) {
        return (UINT8)(gy == d->y && (gx == d->x || gx == (UINT8)(d->x + 1u)));
    }
    return (UINT8)(gx == d->x && gy == d->y);
}

UINT8 scenario_locations_event_at(UINT8 chunk_x, UINT8 chunk_y, UINT8 tx, UINT8 ty) BANKED {
    UINT8 gx;
    UINT8 gy;
    UINT8 i;
    gx = (UINT8)((chunk_x << 4u) | (tx & 15u));
    gy = (UINT8)((chunk_y << 4u) | (ty & 15u));

    /* Exact coordinates win when two test footprints are close. */
    if (kaminoyama_location.x == gx && kaminoyama_location.y == gy) return kaminoyama_location.event_id;
    for (i = 0u; i < SCENARIO_MAIN_COUNT; i++) {
        if (scenario_main_locations[i].x == gx && scenario_main_locations[i].y == gy) return scenario_main_locations[i].event_id;
    }
    for (i = 0u; i < SCENARIO_SIDEQUEST_COUNT; i++) {
        if (scenario_side_locations[i].x == gx && scenario_side_locations[i].y == gy) return scenario_side_locations[i].event_id;
    }
    for (i = 0u; i < SCENARIO_MAIN_COUNT; i++) {
        if (scenario_location_entrance_match(&scenario_main_locations[i], gx, gy)) return scenario_main_locations[i].event_id;
    }
    for (i = 0u; i < SCENARIO_SIDEQUEST_COUNT; i++) {
        if (scenario_location_entrance_match(&scenario_side_locations[i], gx, gy)) return scenario_side_locations[i].event_id;
    }
    return MAP_EVENT_NONE;
}

UINT8 scenario_locations_is_scenario_event(UINT8 event_id) BANKED {
    return (UINT8)(scenario_find(event_id) != 0);
}
UINT8 scenario_locations_is_main_event(UINT8 event_id) BANKED {
    return (UINT8)(event_id >= MAP_EVENT_SCENARIO_MAIN_BASE && event_id <= MAP_EVENT_SCENARIO_MAIN_LAST);
}
UINT8 scenario_locations_is_side_event(UINT8 event_id) BANKED {
    return (UINT8)(event_id >= MAP_EVENT_SCENARIO_SQ_BASE && event_id <= MAP_EVENT_SCENARIO_SQ_LAST);
}
UINT8 scenario_locations_flag_for_event(UINT8 event_id) BANKED {
    const ScenarioLocationDef *d = scenario_find(event_id);
    return d ? d->flag_id : 0u;
}
UINT8 scenario_locations_msg_for_event(UINT8 event_id) BANKED {
    const ScenarioLocationDef *d = scenario_find(event_id);
    return d ? d->msg_id : SCENARIO_MSG_LOCKED;
}
UINT8 scenario_locations_main_id_for_event(UINT8 event_id) BANKED {
    if (event_id >= MAP_EVENT_SCENARIO_MAIN_BASE && event_id <= MAP_EVENT_SCENARIO_MAIN_LAST) return (UINT8)(event_id - MAP_EVENT_SCENARIO_MAIN_BASE + 1u);
    return 0u;
}
UINT8 scenario_locations_side_id_for_event(UINT8 event_id) BANKED {
    if (event_id >= MAP_EVENT_SCENARIO_SQ_BASE && event_id <= MAP_EVENT_SCENARIO_SQ_LAST) return (UINT8)(event_id - MAP_EVENT_SCENARIO_SQ_BASE + 1u);
    return 0u;
}

UINT8 scenario_locations_world_pos_for_event(UINT8 event_id, UINT8 *out_x, UINT8 *out_y) BANKED {
    const ScenarioLocationDef *d = scenario_find(event_id);
    if (!d) return 0u;
    if (out_x) *out_x = d->x;
    if (out_y) *out_y = d->y;
    return 1u;
}

UINT8 scenario_locations_prev_route_flag_for_event(UINT8 event_id) BANKED {
    UINT8 id = scenario_locations_main_id_for_event(event_id);
    switch (id) {
        case 2u: return SCENARIO_MAIN_FLAG(1u);
        case 3u: return SCENARIO_MAIN_FLAG(2u);
        case 4u: return SCENARIO_MAIN_FLAG(3u);
        case 6u: return SCENARIO_MAIN_FLAG(4u);
        case 7u: return SCENARIO_MAIN_FLAG(6u);
        case 8u: return SCENARIO_MAIN_FLAG(7u);
        case 11u: return SCENARIO_MAIN_FLAG(8u);
        case 12u: return SCENARIO_MAIN_FLAG(11u);
        case 13u: return SCENARIO_MAIN_FLAG(12u);
        case 16u: return SCENARIO_MAIN_FLAG(13u);
        case 17u: return SCENARIO_MAIN_FLAG(16u);
        case 18u: return SCENARIO_MAIN_FLAG(17u);
        case 19u: return SCENARIO_MAIN_FLAG(18u);
        case 21u: return SCENARIO_MAIN_FLAG(19u);
        case 22u: return SCENARIO_MAIN_FLAG(21u);
        case 23u: return SCENARIO_MAIN_FLAG(22u);
        case 24u: return SCENARIO_MAIN_FLAG(23u);
        case 28u: return SCENARIO_MAIN_FLAG(24u);
        case 30u: return SCENARIO_MAIN_FLAG(28u);
        case 27u: return SCENARIO_MAIN_FLAG(30u);
        case 29u: return SCENARIO_MAIN_FLAG(27u);
        case 31u: return SCENARIO_MAIN_FLAG(29u);
        case 32u: return SCENARIO_MAIN_FLAG(31u);
        case 33u: return SCENARIO_MAIN_FLAG(32u);
        default: return 0u;
    }
}
