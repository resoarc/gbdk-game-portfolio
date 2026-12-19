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
    "ダメージ！";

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
    "ダメージ！";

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
    "このこだけぴかぴか\n。";
const char msg_custom_talk1_bank[] =
    "まわってるとねむく\nなる。";
const char msg_custom_talk2_bank[] =
    "あわがふわふわ。ち\nょっとすき。";
const char msg_custom_talk3_bank[] =
    "きょうはごきげんそ\nう。";
const char msg_custom_talk4_bank[] =
    "つめすぎるとむっと\nするよ。";
const char msg_custom_talk5_bank[] =
    "ここ、いつもいいに\nおい。";
const char msg_custom_talk6_bank[] =
    "ドアがおもい。うで\nがつかれる。";
const char msg_custom_talk7_bank[] =
    "またくつしたのみこ\nんだ？";

const char msg_custom_talk8_bank[] =
    "このおとはちょっと\nねむい。";
const char msg_custom_talk9_bank[] =
    "ボタンがかたすぎる\n。";
const char msg_custom_talk10_bank[] =
    "がんばるけどこえが\nおおきい。";
const char msg_custom_talk11_bank[] =
    "ふたをしめるとえら\nそう。";
const char msg_custom_talk12_bank[] =
    "あったかいかぜ。ふ\nゆはすき。";
const char msg_custom_talk13_bank[] =
    "なつはここにちかづ\nきたくない。";
const char msg_custom_talk14_bank[] =
    "タオルがふわふわに\nなる。";
const char msg_custom_talk15_bank[] =
    "ぐるぐるみるとじか\nんがとける。";
const char msg_custom_talk16_bank[] =
    "おわるまえのピッが\nすき。";
const char msg_custom_talk17_bank[] =
    "きょうもよくまわる\nね。";
const char msg_custom_talk18_bank[] =
    "くつしたをかくして\nそう。";
const char msg_custom_talk19_bank[] =
    "たまにゴトンってい\nうんだよね。";
const char msg_custom_talk20_bank[] =
    "そのおと、やめてほ\nしい。";
const char msg_custom_talk21_bank[] =
    "ちょっとだけせっか\nち。";
const char msg_custom_talk22_bank[] =
    "あついのにげんきだ\nなあ。";
const char msg_custom_talk23_bank[] =
    "ここだけかぜがつよ\nい。";
const char msg_custom_talk24_bank[] =
    "ちょっとふるい。で\nもたよれる。";
const char msg_custom_talk25_bank[] =
    "きずがまたふえてる\n。";
const char msg_custom_talk26_bank[] =
    "ながいつきあいだね\n。";
const char msg_custom_talk27_bank[] =
    "ボタンのクセ、もう\nわかる。";
const char msg_custom_talk28_bank[] =
    "たまにすねる。ほん\nとに。";
const char msg_custom_talk29_bank[] =
    "まだまだいけるよね\n。";
const char msg_custom_talk30_bank[] =
    "せんざいのにおいが\nつよい。";
const char msg_custom_talk31_bank[] =
    "ここだけあまいにお\nい。";
const char msg_custom_talk32_bank[] =
    "こぼしたの、だれだ\nろ。";
const char msg_custom_talk33_bank[] =
    "ふくがいいにおいに\nなる。";
const char msg_custom_talk34_bank[] =
    "せんざい、いれすぎ\nちゅうい。";
const char msg_custom_talk35_bank[] =
    "きょうはせっけんっ\nぽい。";
const char msg_custom_talk36_bank[] =
    "このポスター、ずっ\nとまがってる。";
const char msg_custom_talk37_bank[] =
    "なおそうかな。..\n.あしたで。";
const char msg_custom_talk38_bank[] =
    "みるたびにちょっと\nずれてる。";
const char msg_custom_talk39_bank[] =
    "こういうの、けっこ\nうすき。";
const char msg_custom_talk40_bank[] =
    "こっちはまじめなか\nんじ。";
const char msg_custom_talk41_bank[] =
    "よくみるとすこしレ\nトロ。";
const char msg_custom_talk42_bank[] =
    "いろがちょっとかわ\nいい。";
const char msg_custom_talk43_bank[] =
    "はりかえるの、めん\nどうだなあ。";
const char msg_custom_talk44_bank[] =
    "みず、あげたっけ。";
const char msg_custom_talk45_bank[] =
    "このこだけげんきす\nぎる。";
const char msg_custom_talk46_bank[] =
    "はっぱがまたふえて\nる。";
const char msg_custom_talk47_bank[] =
    "げんきだね。えらい\nえらい。";
const char msg_custom_talk48_bank[] =
    "すわるとたちたくな\nい。";
const char msg_custom_talk49_bank[] =
    "このいす、ちょっと\nきしむ。";
const char msg_custom_talk50_bank[] =
    "ひとやすみ...は\n、だめだめ。";
const char msg_custom_talk51_bank[] =
    "ここでぼーっとした\nくなる。";
const char msg_custom_talk52_bank[] =
    "ここでコーヒー、ち\nょっといいな。";
const char msg_custom_talk53_bank[] =
    "またパンくず。だれ\nですかー。";
const char msg_custom_talk54_bank[] =
    "ふくをたたむとすぐ\nいっぱい。";
const char msg_custom_talk55_bank[] =
    "このつくえ、なぜか\nおちつく。";
const char msg_custom_talk56_bank[] =
    "こっちはいつもすい\nてる。";
const char msg_custom_talk57_bank[] =
    "ここだけちょっとひ\nんやり。";
const char msg_custom_talk58_bank[] =
    "おきっぱなしはだめ\nですよー。";
const char msg_custom_talk59_bank[] =
    "つくえふき、あとで\nしよう。";
const char msg_custom_talk60_bank[] =
    "ここ、なぜかふみた\nくなる。";
const char msg_custom_talk61_bank[] =
    "ちょっとだけずれて\nるなあ。";
const char msg_custom_talk62_bank[] =
    "ぼく いつか\n"
    "ききゅうに のって\n"
    "そらを とびたい！";
const char msg_custom_talk63_bank[] =
    "そらの うえにも\n"
    "まちが あるって\n"
    "ほんとうかな？";

const char msg_scenario_00_bank[] =
    "\x1E" " コインランドリー";
const char msg_scenario_01_bank[] =
    "\x1E" "     自分の部屋";
const char msg_scenario_02_bank[] =
    "まんなかにあるとき\nになる。";
const char msg_scenario_03_bank[] =
    "ふみごこち、まあま\nあ。";
const char msg_scenario_04_bank[] =
    "うらはスタッフだけ\n。";
const char msg_scenario_05_bank[] =
    "ここをあけるとしご\nとがふえる。";
const char msg_scenario_06_bank[] =
    "いまはみなかったこ\nとに。";
const char msg_scenario_07_bank[] =
    "うらにいくの、ちょ\nっとめんどう。";
const char msg_scenario_08_bank[] =
    "このポスター、おち\nつくいろ。";
const char msg_scenario_09_bank[] =
    "まっすぐはるの、む\nずかしい。";
const char msg_scenario_10_bank[] =
    "そろそろかえようか\nな。";
const char msg_scenario_11_bank[] =
    "でもまだけっこうす\nき。";
const char msg_scenario_12_bank[] =
    "ハート、ちょっとか\nわいい。";
const char msg_scenario_13_bank[] =
    "かわいすぎ？まあい\nいか。";
const char msg_scenario_14_bank[] =
    "これをみるとちょっ\nとにやける。";
const char msg_scenario_15_bank[] =
    "はずすのももったい\nない。";
const char msg_scenario_16_bank[] =
    "こっちもみず、あげ\nた？";
const char msg_scenario_17_bank[] =
    "はっぱがぴんとして\nる。";
const char msg_scenario_18_bank[] =
    "わたしよりげんきか\nも。";
const char msg_scenario_19_bank[] =
    "おおきくなった？き\nのせい？";
const char msg_scenario_20_bank[] =
    "ほん、またふえたな\nあ。";
const char msg_scenario_21_bank[] =
    "よむよりつんでるほ\nうがおおい。";
const char msg_scenario_22_bank[] =
    "このへんはおきにい\nり。";
const char msg_scenario_23_bank[] =
    "しまうばしょ、もう\nないよ。";
const char msg_scenario_24_bank[] =
    "まえがみ、きょうは\nまあまあ。";
const char msg_scenario_25_bank[] =
    "メガネよし。かみ.\n..よし。";
const char msg_scenario_26_bank[] =
    "ねぐせ、まだいる。";
const char msg_scenario_27_bank[] =
    "みなかったことにし\nようかな。";
const char msg_scenario_28_bank[] =
    "あとでやる。ほんと\nにあとで。";
const char msg_scenario_29_bank[] =
    "つくえはひろい。で\nもちらかる。";
const char msg_scenario_30_bank[] =
    "ここにすわるとじか\nんがとける。";
const char msg_scenario_31_bank[] =
    "メモだけはいっぱい\nある。";
const char msg_scenario_32_bank[] =
    "このいすがいちばん\nおちつく。";
const char msg_scenario_33_bank[] =
    "すわったらおわりな\nきがする。";
const char msg_scenario_34_bank[] =
    "ちょっとだけ...\nいや、だめ。";
const char msg_scenario_35_bank[] =
    "きょうもよくがんば\nった。";
const char msg_scenario_36_bank[] =
    "まるい。なんかかわ\nいい。";
const char msg_scenario_37_bank[] =
    "ちいさいけどべんり\n。";
const char msg_scenario_38_bank[] =
    "たまにけりそうにな\nる。";
const char msg_scenario_39_bank[] =
    "ここにあるとちょう\nどいい。";
const char msg_scenario_40_bank[] =
    "ひきだし、もうしま\nらない。";
const char msg_scenario_41_bank[] =
    "ふくがふえた？きの\nせい。";
const char msg_scenario_42_bank[] =
    "せいりはまたこんど\n。";
const char msg_scenario_43_bank[] =
    "いちばんしたはみな\nいで。";
const char msg_scenario_44_bank[] =
    "このこはなんでもし\nってる。";
const char msg_scenario_45_bank[] =
    "くまにだけはぐちっ\nていい。";
const char msg_scenario_46_bank[] =
    "きょうもきいてくれ\nる？";
const char msg_scenario_47_bank[] =
    "なんかちょっとえら\nそうなかお。";
const char msg_scenario_48_bank[] =
    "ベッドがよんでる。";
const char msg_scenario_49_bank[] =
    "あと5ふんだけ..\n.があぶない。";
const char msg_scenario_50_bank[] =
    "ふとん、さいこう。";
const char msg_scenario_51_bank[] =
    "いまねたらたぶんお\nわる。";
const char msg_scenario_52_bank[] =
    "ここ、はだしである\nくのすき。";
const char msg_scenario_53_bank[] =
    "ふわふわ。ちょっと\nしあわせ。";
const char msg_scenario_54_bank[] =
    "ねころびたい。でも\nせまい。";
const char msg_scenario_55_bank[] =
    "このいろ、やっぱり\nすき。";
const char msg_scenario_56_bank[] =
    "ここはあけなくてい\nい。";
const char msg_scenario_57_bank[] =
    "むこうはいまはいい\nかな。";
const char msg_scenario_58_bank[] =
    "ドアってなんかおち\nつく。";
const char msg_scenario_59_bank[] =
    "しめたかいつもきに\nなる。";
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
const char msg_village_name_00_bank[] = "ここは\nコインランドリーです。";
const char msg_village_name_01_bank[] = "ここは\n自分の部屋です。";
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
