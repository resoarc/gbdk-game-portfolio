#pragma bank 2

#include <gb/gb.h>
#include "messages.h"

/*
 * rpg055 banked message data.
 *
 * This file is deliberately placed in ROM bank 2.
 * Keep message strings out of main.c to avoid bank 1 boundary pressure.
 */
BANKREF(messages_bank)

const char msg_common_npc_bank[] =
    "Aで はなしてね。\n"
    "まものの そうだんを\n"
    "しよう。";

const char msg_test_short_bank[] =
    "みちを\n"
    "みてね。";


const char msg_growth_hp_bank[] =
    "ゆうしゃの HPが\n"
    "あがった！";

const char msg_growth_mp_bank[] =
    "ゆうしゃの MPが\n"
    "あがった！";

const char msg_growth_atk_bank[] =
    "ゆうしゃの ちからが\n"
    "あがった！";

const char msg_growth_def_bank[] =
    "ゆうしゃの まもりが\n"
    "あがった！";

const char msg_growth_skill_bank[] =
    "ゆうしゃの とくぎが\n"
    "あがった！";

const char msg_growth_heal_bank[] =
    "ゆうしゃの かいふくが\n"
    "あがった！";

const char msg_growth_agi_bank[] =
    "ゆうしゃの すばやさが\n"
    "あがった！";

const char msg_enemy_still_bank[] =
    "まだ まものは\n"
    "そこに いるよ。";

const char msg_enemy_revived_bank[] =
    "まものが\n"
    "ふっかつした！";

const char msg_leave_as_is_bank[] =
    "そのままに\n"
    "しておこう。";

const char msg_enter_town_bank[] =
    "はじまりのまちへ\n"
    "はいります。";

const char msg_arrive_town_bank[] =
    "\x1E" "     はじまりのまち";

const char msg_back_field_bank[] =
    "フィールドへ\n"
    "もどります。";

const char msg_left_field_bank[] =
    "そとのかぜが\n"
    "ふいている。";

const char msg_later_bank[] =
    "また あとで\n"
    "こよう。";

const char msg_stay_town_bank[] =
    "もうすこし\n"
    "まちにいよう。";

const char msg_dark_cave_bank[] =
    "ひえた石がないと\n"
    "あつくてすすめない。";

const char msg_enemy_defeated_revive_bank[] =
    "まものは たおした。\n"
    "ふっかつ する？";

const char msg_battle_appear_bank[] =
    "まものが\n"
    "あらわれた！";

const char msg_battle_attack_bank[] =
    "ゆうしゃの こうげき！\n"
    "\x1C" "ダメージ！";

const char msg_battle_low_mp_bank[] =
    "Mがたりない";

const char msg_battle_skill_bank[] =
    "とくぎを つかった！\n"
    "ダメージ！";

const char msg_battle_hp_full_bank[] =
    "Hまんたん";

const char msg_battle_heal_done_bank[] =
    "かいふくした！";

const char msg_battle_escape_ok_bank[] =
    "うまく\n"
    "にげだした！";

const char msg_battle_escape_ng_bank[] =
    "にげられない！";

const char msg_battle_enemy_attack_bank[] =
    "まもの の こうげき！\n"
    "\x1C" "ダメージ！";

const char msg_battle_win_bank[] =
    "まものを\n"
    "たおした！";

const char msg_battle_lose_bank[] =
    "ゆうしゃは\n"
    "たおれた…";

const char msg_prompt_revive_bank[] =
    "まものを ふっかつ?\n"
    "A:はい  B:いいえ";

const char msg_prompt_enter_town_bank[] =
    "まちに はいりますか?\n"
    "A:はい  B:いいえ";

const char msg_prompt_exit_town_bank[] =
    "フィールドへ でますか?\n"
    "A:はい  B:いいえ";


const char msg_prompt_enter_port_bank[] =
    "みなとまちへ\n"
    "いきますか?\n"
    "A:はい  B:いいえ";

const char msg_enter_port_bank[] =
    "みなとまちへ\n"
    "むかいます。";

const char msg_arrive_port_bank[] =
    "\x1E" "      すみやき村";

const char msg_prompt_enter_dungeon_bank[] =
    "どうくつへ\n"
    "はいりますか?\n"
    "A:はい  B:いいえ";

const char msg_enter_dungeon_bank[] =
    "くらい どうくつへ\n"
    "はいります。";

const char msg_arrive_dungeon_bank[] =
    "\x1E" "       火の門前";

const char msg_dungeon_exit_bank[] =
    "どうくつを\n"
    "でました。";

const char msg_prompt_enter_ruins_bank[] =
    "ほこらへ\n"
    "はいりますか?\n"
    "A:はい B:いいえ";

const char msg_enter_ruins_bank[] =
    "ほこらへ\n"
    "むかいます。";

const char msg_arrive_ruins_bank[] =
    "\x1E" "      古い石しるべ";

const char msg_treasure_found_bank[] =
    "たからばこから\n"
    "\x1D" "を えた！";

const char msg_treasure_empty_bank[] =
    "からっぽだ。";

const char msg_trap_damage_bank[] =
    "あしもとから\n"
    "どくのけむり！";

const char msg_ruin_lore_bank[] =
    "ひのもんには\n"
    "ひえた石がいる。";

const char msg_dungeon_npc_guide_bank[] =
    "この どうくつは\n"
    "あしもとに きをつけろ。";

const char msg_dungeon_npc_wounded_bank[] =
    "おくで ひかるものを\n"
    "みたが けむりが ひどい。";

const char msg_ruins_npc_scholar_bank[] =
    "ほこらのいしに\n"
    "あかいあとがある。";

const char msg_ruins_npc_spirit_bank[] =
    "きたひがしの道が\n"
    "ひらいた。";

const char msg_heal_spring_bank[] =
    "いずみの ひかりで\n"
    "みんな かいふくした！";

const char msg_pot_found_bank[] =
    "つぼの なかから\n"
    "やくそうを みつけた！";


const char msg_town_villager_bank[] =
    "いどのみずが\n"
    "ぬるいんだ。";


const char msg_berna_mayor_bank[] =
    "いどがぬるい。\n"
    "ほこらをみてくれ。";
const char msg_berna_bell_bank[] =
    "朝の水が灰くさいの。\n"
    "こんなの初めて。";
const char msg_berna_childhood_bank[] =
    "北へ行くなら\n"
    "ちゃんと戻ってこいよ。";
const char msg_bridge_closed_bank[] =
    "石碑を読めば\n"
    "もりへ行けそうだ。";

const char msg_bridge_open_bank[] =
    "もりの道へ\n"
    "すすみます。";

const char msg_enter_mizuha_bank[] =
    "すみやきむらへ\n"
    "はいります。";
const char msg_arrive_mizuha_bank[] =
    "黒土と焦げ木が\n"
    "道をふさいでいる。";
const char msg_enter_waterway_bank[] =
    "ひのもん前へ\n"
    "むかいます。";

const char msg_arrive_waterway_bank[] =
    "やけた道に\n"
    "つきました。";

const char msg_enter_water_source_bank[] =
    "ひのもんへ\n"
    "はいります。";

const char msg_arrive_water_source_bank[] =
    "\x1E" "      風ぬけ洞窟";

const char msg_back_mizuha_bank[] =
    "フィールドへ\n"
    "もどります。";
const char msg_mizuha_chief_bank[] =
    "ひをこわがるな。\n"
    "でもむりはするな。";
const char msg_mizuha_daughter_bank[] =
    "ひはね、\n"
    "うたう日もあるの。";
const char msg_mizuha_oldman_bank[] =
    "橋が焼け落ちた。\n"
    "板なら持っていけ。";
const char msg_ruins_boss_seal_bank[] =
    "ドラゴンのすみかから\n"
    "くろいかげが うごいた!";
const char msg_ruins_after_boss_bank[] =
    "煙が細くなった。\n"
    "古い斧を拾った。";
const char msg_waterway_log_bank[] =
    "石スイッチを\n"
    "おした。";

const char msg_waterway_clear_bank[] =
    "ひのもんは\n"
    "しずまった。";

const char msg_waterway_boss_seal_bank[] =
    "ドラゴンが\n"
    "あらわれた!";

const char msg_forest_hunter_bank[] =
    "大きな爪あとが\n"
    "北へ続いている。";
const char msg_forest_woodcutter_bank[] =
    "もりのおくから\n"
    "けむりがあがる。";
const char msg_mizuha_well_bank[] =
    "ひえた石を\n"
    "てにいれた。";

const char msg_enter_miharu_bank[] =
    "すいしゃまち\n"
    "ミハルへ。";

const char msg_arrive_miharu_bank[] =
    "\x1E" "      水車町ミハル";

const char msg_back_east_field_bank[] =
    "きたひがしの\n"
    "フィールドへ。";

const char msg_east_field_hint_bank[] =
    "川の水があかい。\n"
    "東に町がみえる。";

const char msg_enter_waterway2_bank[] =
    "地下水路へ\n"
    "おります。";

const char msg_arrive_waterway2_bank[] =
    "\x1E" "       地下水路";

const char msg_miharu_chief_bank[] =
    "水車がとまった。\n"
    "水源をみてくれ。";

const char msg_miharu_child_bank[] =
    "井戸の水が\n"
    "あかくなったよ。";

const char msg_waterway_note2_bank[] =
    "水があつい。\n"
    "おくへ行くな。";

const char msg_blue_dragon_rumor2_bank[] =
    "青い影が\n"
    "水底でゆれた。";


const char msg_custom_talk0_bank[] =
    "ここには\n"
    "まだ何もない。";
const char msg_custom_talk1_bank[] =
    "風が\n"
    "しずかに流れる。";
const char msg_custom_talk2_bank[] =
    "足元に\n"
    "古い印がある。";
const char msg_custom_talk3_bank[] =
    "だれかの\n"
    "気配がする。";
const char msg_custom_talk4_bank[] =
    "海の向こうに\n"
    "道が見える。";
const char msg_custom_talk5_bank[] =
    "小さな声が\n"
    "聞こえた。";
const char msg_custom_talk6_bank[] =
    "ここは\n"
    "編集できる会話。";
const char msg_custom_talk7_bank[] =
    "新しいイベントを\n"
    "ここに置ける。";

const char msg_custom_talk8_bank[] =
    "イベント編集用\n"
    "メッセージ8。";
const char msg_custom_talk9_bank[] =
    "イベント編集用\n"
    "メッセージ9。";
const char msg_custom_talk10_bank[] =
    "イベント編集用\n"
    "メッセージ10。";
const char msg_custom_talk11_bank[] =
    "イベント編集用\n"
    "メッセージ11。";
const char msg_custom_talk12_bank[] =
    "イベント編集用\n"
    "メッセージ12。";
const char msg_custom_talk13_bank[] =
    "イベント編集用\n"
    "メッセージ13。";
const char msg_custom_talk14_bank[] =
    "イベント編集用\n"
    "メッセージ14。";
const char msg_custom_talk15_bank[] =
    "イベント編集用\n"
    "メッセージ15。";
const char msg_custom_talk16_bank[] =
    "イベント編集用\n"
    "メッセージ16。";
const char msg_custom_talk17_bank[] =
    "イベント編集用\n"
    "メッセージ17。";
const char msg_custom_talk18_bank[] =
    "イベント編集用\n"
    "メッセージ18。";
const char msg_custom_talk19_bank[] =
    "イベント編集用\n"
    "メッセージ19。";
const char msg_custom_talk20_bank[] =
    "イベント編集用\n"
    "メッセージ20。";
const char msg_custom_talk21_bank[] =
    "イベント編集用\n"
    "メッセージ21。";
const char msg_custom_talk22_bank[] =
    "イベント編集用\n"
    "メッセージ22。";
const char msg_custom_talk23_bank[] =
    "イベント編集用\n"
    "メッセージ23。";
const char msg_custom_talk24_bank[] =
    "イベント編集用\n"
    "メッセージ24。";
const char msg_custom_talk25_bank[] =
    "イベント編集用\n"
    "メッセージ25。";
const char msg_custom_talk26_bank[] =
    "イベント編集用\n"
    "メッセージ26。";
const char msg_custom_talk27_bank[] =
    "イベント編集用\n"
    "メッセージ27。";
const char msg_custom_talk28_bank[] =
    "イベント編集用\n"
    "メッセージ28。";
const char msg_custom_talk29_bank[] =
    "イベント編集用\n"
    "メッセージ29。";
const char msg_custom_talk30_bank[] =
    "イベント編集用\n"
    "メッセージ30。";
const char msg_custom_talk31_bank[] =
    "イベント編集用\n"
    "メッセージ31。";
const char msg_custom_talk32_bank[] =
    "イベント編集用\n"
    "メッセージ32。";
const char msg_custom_talk33_bank[] =
    "イベント編集用\n"
    "メッセージ33。";
const char msg_custom_talk34_bank[] =
    "イベント編集用\n"
    "メッセージ34。";
const char msg_custom_talk35_bank[] =
    "イベント編集用\n"
    "メッセージ35。";
const char msg_custom_talk36_bank[] =
    "イベント編集用\n"
    "メッセージ36。";
const char msg_custom_talk37_bank[] =
    "イベント編集用\n"
    "メッセージ37。";
const char msg_custom_talk38_bank[] =
    "イベント編集用\n"
    "メッセージ38。";
const char msg_custom_talk39_bank[] =
    "イベント編集用\n"
    "メッセージ39。";
const char msg_custom_talk40_bank[] =
    "イベント編集用\n"
    "メッセージ40。";
const char msg_custom_talk41_bank[] =
    "イベント編集用\n"
    "メッセージ41。";
const char msg_custom_talk42_bank[] =
    "イベント編集用\n"
    "メッセージ42。";
const char msg_custom_talk43_bank[] =
    "イベント編集用\n"
    "メッセージ43。";
const char msg_custom_talk44_bank[] =
    "イベント編集用\n"
    "メッセージ44。";
const char msg_custom_talk45_bank[] =
    "イベント編集用\n"
    "メッセージ45。";
const char msg_custom_talk46_bank[] =
    "イベント編集用\n"
    "メッセージ46。";
const char msg_custom_talk47_bank[] =
    "イベント編集用\n"
    "メッセージ47。";
const char msg_custom_talk48_bank[] =
    "イベント編集用\n"
    "メッセージ48。";
const char msg_custom_talk49_bank[] =
    "イベント編集用\n"
    "メッセージ49。";
const char msg_custom_talk50_bank[] =
    "イベント編集用\n"
    "メッセージ50。";
const char msg_custom_talk51_bank[] =
    "イベント編集用\n"
    "メッセージ51。";
const char msg_custom_talk52_bank[] =
    "イベント編集用\n"
    "メッセージ52。";
const char msg_custom_talk53_bank[] =
    "イベント編集用\n"
    "メッセージ53。";
const char msg_custom_talk54_bank[] =
    "イベント編集用\n"
    "メッセージ54。";
const char msg_custom_talk55_bank[] =
    "イベント編集用\n"
    "メッセージ55。";
const char msg_custom_talk56_bank[] =
    "イベント編集用\n"
    "メッセージ56。";
const char msg_custom_talk57_bank[] =
    "イベント編集用\n"
    "メッセージ57。";
const char msg_custom_talk58_bank[] =
    "イベント編集用\n"
    "メッセージ58。";
const char msg_custom_talk59_bank[] =
    "イベント編集用\n"
    "メッセージ59。";
const char msg_custom_talk60_bank[] =
    "イベント編集用\n"
    "メッセージ60。";
const char msg_custom_talk61_bank[] =
    "イベント編集用\n"
    "メッセージ61。";
const char msg_custom_talk62_bank[] =
    "イベント編集用\n"
    "メッセージ62。";
const char msg_custom_talk63_bank[] =
    "イベント編集用\n"
    "メッセージ63。";

const char msg_scenario_00_bank[] =
    "\x1E" "      アステル村";
const char msg_scenario_01_bank[] =
    "\x1E" "      はじまりの森";
const char msg_scenario_02_bank[] =
    "\x1E" "       断線の祠";
const char msg_scenario_03_bank[] =
    "\x1E" "       オルム港";
const char msg_scenario_04_bank[] =
    "\x1E" "       星見の丘";
const char msg_scenario_05_bank[] =
    "\x1E" "      港町ミナモ";
const char msg_scenario_06_bank[] =
    "\x1E" "       湖上都市";
const char msg_scenario_07_bank[] =
    "\x1E" "       水の神殿";
const char msg_scenario_08_bank[] =
    "\x1E" "       浄化塔跡";
const char msg_scenario_09_bank[] =
    "\x1E" "      南東小島の祠";
const char msg_scenario_10_bank[] =
    "\x1E" "      スピカの町";
const char msg_scenario_11_bank[] =
    "\x1E" "       風切り峠";
const char msg_scenario_12_bank[] =
    "\x1E" "       風の塔";
const char msg_scenario_13_bank[] =
    "\x1E" "      双湖の遺跡";
const char msg_scenario_14_bank[] =
    "\x1E" "     東の小島ビーコン";
const char msg_scenario_15_bank[] =
    "\x1E" "      カルデラ港";
const char msg_scenario_16_bank[] =
    "\x1E" "       灰の鉱山";
const char msg_scenario_17_bank[] =
    "\x1E" "      鍛冶町グラン";
const char msg_scenario_18_bank[] =
    "\x1E" "       火炉神殿";
const char msg_scenario_19_bank[] =
    "\x1E" "      南端の観測所";
const char msg_scenario_20_bank[] =
    "\x1E" "     西王都リュミナ";
const char msg_scenario_21_bank[] =
    "\x1E" "      黒森の迷宮";
const char msg_scenario_22_bank[] =
    "\x1E" "      記憶図書館";
const char msg_scenario_23_bank[] =
    "\x1E" "       地下星核";
const char msg_scenario_24_bank[] =
    "\x1E" "      北西の断崖塔";
const char msg_scenario_25_bank[] =
    "\x1E" "       大湖の祠";
const char msg_scenario_26_bank[] =
    "\x1E" "       星船基地";
const char msg_scenario_27_bank[] =
    "\x1E" "      無人整備都市";
const char msg_scenario_28_bank[] =
    "\x1E" "      眠る滑走路";
const char msg_scenario_29_bank[] =
    "\x1E" "      星脈制御室";
const char msg_scenario_30_bank[] =
    "\x1E" "       第零塔";
const char msg_scenario_31_bank[] =
    "\x1E" "       星脈中枢";
const char msg_scenario_32_bank[] =
    "\x1E" "      管理者の玉座";
const char msg_scenario_33_bank[] =
    "\x1E" "     星見の丘の地下室";
const char msg_scenario_34_bank[] =
    "\x1E" "   はじまりの森の奥の銀の木";
const char msg_scenario_35_bank[] =
    "\x1E" "     断線の祠の再起動";
const char msg_scenario_36_bank[] =
    "\x1E" "     オルム港の沈没船";
const char msg_scenario_37_bank[] =
    "\x1E" "      魔法病の少女";
const char msg_scenario_38_bank[] =
    "\x1E" "      毒井戸の地下";
const char msg_scenario_39_bank[] =
    "\x1E" "     環状湖の沈んだ街";
const char msg_scenario_40_bank[] =
    "\x1E" "     浄化塔跡の再調整";
const char msg_scenario_41_bank[] =
    "\x1E" "     南東小島の漂着者";
const char msg_scenario_42_bank[] =
    "\x1E" "     水竜ミラルの残響";
const char msg_scenario_43_bank[] =
    "\x1E" "   双湖の遺跡の通信パズル";
const char msg_scenario_44_bank[] =
    "\x1E" "     東の小島ビーコン";
const char msg_scenario_45_bank[] =
    "\x1E" "    風切り峠の鳥人伝説";
const char msg_scenario_46_bank[] =
    "\x1E" "      風の塔の屋上";
const char msg_scenario_47_bank[] =
    "\x1E" "     通信ノイズの町";
const char msg_scenario_48_bank[] =
    "\x1E" "    灰の鉱山の旧作業ロボ";
const char msg_scenario_49_bank[] =
    "\x1E" "   鍛冶町グランの炉心職人";
const char msg_scenario_50_bank[] =
    "\x1E" "      南端の観測所";
const char msg_scenario_51_bank[] =
    "\x1E" "    火炉神殿の隠し冷却路";
const char msg_scenario_52_bank[] =
    "\x1E" "       兵器墓場";
const char msg_scenario_53_bank[] =
    "\x1E" "       大湖の祠";
const char msg_scenario_54_bank[] =
    "\x1E" "   王都リュミナの地下排水路";
const char msg_scenario_55_bank[] =
    "\x1E" "    黒森の迷宮の眠る巨人";
const char msg_scenario_56_bank[] =
    "\x1E" "    記憶図書館の禁書区画";
const char msg_scenario_57_bank[] =
    "\x1E" "      北西の断崖塔";
const char msg_scenario_58_bank[] =
    "\x1E" "     王都の記憶喪失兵";
const char msg_scenario_59_bank[] =
    "\x1E" "   無人整備都市の自動販売機";
const char msg_scenario_60_bank[] =
    "\x1E" "    眠る滑走路の黒い箱";
const char msg_scenario_61_bank[] =
    "\x1E" "    星脈制御室のサブ認証";
const char msg_scenario_62_bank[] =
    "\x1E" "   整備都市の壊れた案内AI";
const char msg_scenario_63_bank[] =
    "\x1E" "    第零塔の外周防衛網";
const char msg_scenario_64_bank[] =
    "\x1E" "      管理者の庭";
const char msg_scenario_65_bank[] =
    "\x1E" "      4賢者の声";
const char msg_scenario_66_bank[] =
    "\x1E" "      魔王軍の兵舎";
const char msg_scenario_67_bank[] =
    "\x1E" "     最後の選択端末";
const char msg_scenario_68_bank[] =
    "\x1E" "   左中央小島・漂流者の小屋";
const char msg_scenario_69_bank[] =
    "\x1E" "  左下小島・旧文明観測ポッド";
const char msg_scenario_70_bank[] =
    "\x1E" "   右中央小島・隠し魔法の祠";
const char msg_scenario_71_bank[] =
    "\x1E" " 南中央近く小島・星舟部品の倉庫";
const char msg_scenario_72_bank[] =
    "\x1E" "   中央上小島・竜賢者の石碑";
const char msg_scenario_locked_bank[] =
    "まだ 星脈が\n"
    "ひらいていない。";


/* rpg805: per-village guide NPC introductions. */
const char msg_village_name_00_bank[] = "ここは\nアステル村です。";
const char msg_village_name_01_bank[] = "ここは\nオルム港です。";
const char msg_village_name_02_bank[] = "ここは\n港町ミナモです。";
const char msg_village_name_03_bank[] = "ここは\n湖上都市です。";
const char msg_village_name_04_bank[] = "ここは\nスピカの町です。";
const char msg_village_name_05_bank[] = "ここは\nカルデラ港です。";
const char msg_village_name_06_bank[] = "ここは\n鍛冶町グランです。";
const char msg_village_name_07_bank[] = "ここは\n西王都リュミナです。";
const char msg_village_name_08_bank[] = "ここは\n星船基地です。";
const char msg_village_name_09_bank[] = "ここは\n無人整備都市です。";
const char msg_village_name_10_bank[] = "ここは\n通信の町です。";
const char msg_village_name_11_bank[] = "ここは\nグランの店です。";
const char msg_village_name_12_bank[] = "ここは\n王都入口です。";
const char msg_village_name_13_bank[] = "ここは\n王都広場です。";
const char msg_village_name_14_bank[] = "ここは\n整備都市です。";
const char msg_village_name_15_bank[] = "ここは\n案内都市です。";
const char msg_kaminoyama_name_bank[] =
    "\x1E" "      かみのやま";

const char * const message_table[MSG_COUNT] = {
    msg_common_npc_bank,
    msg_test_short_bank,
    msg_growth_hp_bank,
    msg_growth_mp_bank,
    msg_growth_atk_bank,
    msg_growth_def_bank,
    msg_growth_skill_bank,
    msg_growth_heal_bank,
    msg_growth_agi_bank,
    msg_enemy_still_bank,
    msg_enemy_revived_bank,
    msg_leave_as_is_bank,
    msg_enter_town_bank,
    msg_arrive_town_bank,
    msg_back_field_bank,
    msg_left_field_bank,
    msg_later_bank,
    msg_stay_town_bank,
    msg_dark_cave_bank,
    msg_enemy_defeated_revive_bank,
    msg_battle_appear_bank,
    msg_battle_attack_bank,
    msg_battle_low_mp_bank,
    msg_battle_skill_bank,
    msg_battle_hp_full_bank,
    msg_battle_heal_done_bank,
    msg_battle_escape_ok_bank,
    msg_battle_escape_ng_bank,
    msg_battle_enemy_attack_bank,
    msg_battle_win_bank,
    msg_battle_lose_bank,
    msg_prompt_revive_bank,
    msg_prompt_enter_town_bank,
    msg_prompt_exit_town_bank,
    msg_prompt_enter_port_bank,
    msg_enter_port_bank,
    msg_arrive_port_bank,
    msg_prompt_enter_dungeon_bank,
    msg_enter_dungeon_bank,
    msg_arrive_dungeon_bank,
    msg_dungeon_exit_bank,
    msg_prompt_enter_ruins_bank,
    msg_enter_ruins_bank,
    msg_arrive_ruins_bank,
    msg_treasure_found_bank,
    msg_treasure_empty_bank,
    msg_trap_damage_bank,
    msg_ruin_lore_bank,
    msg_dungeon_npc_guide_bank,
    msg_dungeon_npc_wounded_bank,
    msg_ruins_npc_scholar_bank,
    msg_ruins_npc_spirit_bank,
    msg_heal_spring_bank,
    msg_pot_found_bank,
    msg_town_villager_bank,
    msg_berna_mayor_bank,
    msg_berna_bell_bank,
    msg_berna_childhood_bank,
    msg_bridge_closed_bank,
    msg_bridge_open_bank,
    msg_enter_mizuha_bank,
    msg_arrive_mizuha_bank,
    msg_enter_waterway_bank,
    msg_arrive_waterway_bank,
    msg_enter_water_source_bank,
    msg_arrive_water_source_bank,
    msg_back_mizuha_bank,
    msg_mizuha_chief_bank,
    msg_mizuha_daughter_bank,
    msg_mizuha_oldman_bank,
    msg_ruins_boss_seal_bank,
    msg_ruins_after_boss_bank,
    msg_waterway_log_bank,
    msg_waterway_clear_bank,
    msg_waterway_boss_seal_bank,
    msg_forest_hunter_bank,
    msg_forest_woodcutter_bank,
    msg_mizuha_well_bank,
    msg_enter_miharu_bank,
    msg_arrive_miharu_bank,
    msg_back_east_field_bank,
    msg_east_field_hint_bank,
    msg_enter_waterway2_bank,
    msg_arrive_waterway2_bank,
    msg_miharu_chief_bank,
    msg_miharu_child_bank,
    msg_waterway_note2_bank,
    msg_blue_dragon_rumor2_bank,    msg_custom_talk0_bank,
    msg_custom_talk1_bank,
    msg_custom_talk2_bank,
    msg_custom_talk3_bank,
    msg_custom_talk4_bank,
    msg_custom_talk5_bank,
    msg_custom_talk6_bank,
    msg_custom_talk7_bank,
    msg_custom_talk8_bank,
    msg_custom_talk9_bank,
    msg_custom_talk10_bank,
    msg_custom_talk11_bank,
    msg_custom_talk12_bank,
    msg_custom_talk13_bank,
    msg_custom_talk14_bank,
    msg_custom_talk15_bank,
    msg_custom_talk16_bank,
    msg_custom_talk17_bank,
    msg_custom_talk18_bank,
    msg_custom_talk19_bank,
    msg_custom_talk20_bank,
    msg_custom_talk21_bank,
    msg_custom_talk22_bank,
    msg_custom_talk23_bank,
    msg_custom_talk24_bank,
    msg_custom_talk25_bank,
    msg_custom_talk26_bank,
    msg_custom_talk27_bank,
    msg_custom_talk28_bank,
    msg_custom_talk29_bank,
    msg_custom_talk30_bank,
    msg_custom_talk31_bank,
    msg_custom_talk32_bank,
    msg_custom_talk33_bank,
    msg_custom_talk34_bank,
    msg_custom_talk35_bank,
    msg_custom_talk36_bank,
    msg_custom_talk37_bank,
    msg_custom_talk38_bank,
    msg_custom_talk39_bank,
    msg_custom_talk40_bank,
    msg_custom_talk41_bank,
    msg_custom_talk42_bank,
    msg_custom_talk43_bank,
    msg_custom_talk44_bank,
    msg_custom_talk45_bank,
    msg_custom_talk46_bank,
    msg_custom_talk47_bank,
    msg_custom_talk48_bank,
    msg_custom_talk49_bank,
    msg_custom_talk50_bank,
    msg_custom_talk51_bank,
    msg_custom_talk52_bank,
    msg_custom_talk53_bank,
    msg_custom_talk54_bank,
    msg_custom_talk55_bank,
    msg_custom_talk56_bank,
    msg_custom_talk57_bank,
    msg_custom_talk58_bank,
    msg_custom_talk59_bank,
    msg_custom_talk60_bank,
    msg_custom_talk61_bank,
    msg_custom_talk62_bank,
    msg_custom_talk63_bank,
    msg_scenario_00_bank,
    msg_scenario_01_bank,
    msg_scenario_02_bank,
    msg_scenario_03_bank,
    msg_scenario_04_bank,
    msg_scenario_05_bank,
    msg_scenario_06_bank,
    msg_scenario_07_bank,
    msg_scenario_08_bank,
    msg_scenario_09_bank,
    msg_scenario_10_bank,
    msg_scenario_11_bank,
    msg_scenario_12_bank,
    msg_scenario_13_bank,
    msg_scenario_14_bank,
    msg_scenario_15_bank,
    msg_scenario_16_bank,
    msg_scenario_17_bank,
    msg_scenario_18_bank,
    msg_scenario_19_bank,
    msg_scenario_20_bank,
    msg_scenario_21_bank,
    msg_scenario_22_bank,
    msg_scenario_23_bank,
    msg_scenario_24_bank,
    msg_scenario_25_bank,
    msg_scenario_26_bank,
    msg_scenario_27_bank,
    msg_scenario_28_bank,
    msg_scenario_29_bank,
    msg_scenario_30_bank,
    msg_scenario_31_bank,
    msg_scenario_32_bank,
    msg_scenario_33_bank,
    msg_scenario_34_bank,
    msg_scenario_35_bank,
    msg_scenario_36_bank,
    msg_scenario_37_bank,
    msg_scenario_38_bank,
    msg_scenario_39_bank,
    msg_scenario_40_bank,
    msg_scenario_41_bank,
    msg_scenario_42_bank,
    msg_scenario_43_bank,
    msg_scenario_44_bank,
    msg_scenario_45_bank,
    msg_scenario_46_bank,
    msg_scenario_47_bank,
    msg_scenario_48_bank,
    msg_scenario_49_bank,
    msg_scenario_50_bank,
    msg_scenario_51_bank,
    msg_scenario_52_bank,
    msg_scenario_53_bank,
    msg_scenario_54_bank,
    msg_scenario_55_bank,
    msg_scenario_56_bank,
    msg_scenario_57_bank,
    msg_scenario_58_bank,
    msg_scenario_59_bank,
    msg_scenario_60_bank,
    msg_scenario_61_bank,
    msg_scenario_62_bank,
    msg_scenario_63_bank,
    msg_scenario_64_bank,
    msg_scenario_65_bank,
    msg_scenario_66_bank,
    msg_scenario_67_bank,
    msg_scenario_68_bank,
    msg_scenario_69_bank,
    msg_scenario_70_bank,
    msg_scenario_71_bank,
    msg_scenario_72_bank,
    msg_scenario_locked_bank,
    msg_village_name_00_bank,
    msg_village_name_01_bank,
    msg_village_name_02_bank,
    msg_village_name_03_bank,
    msg_village_name_04_bank,
    msg_village_name_05_bank,
    msg_village_name_06_bank,
    msg_village_name_07_bank,
    msg_village_name_08_bank,
    msg_village_name_09_bank,
    msg_village_name_10_bank,
    msg_village_name_11_bank,
    msg_village_name_12_bank,
    msg_village_name_13_bank,
    msg_village_name_14_bank,
    msg_village_name_15_bank,
    msg_kaminoyama_name_bank,
};
