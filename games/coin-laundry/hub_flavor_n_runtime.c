#pragma bank 62

#include <gb/gb.h>
#include "field_feature_runtime.h"
#include "hub_flavor_runtime.h"
#include "hub_flavor_n_runtime.h"

/* N voice profile-inspired original dialogue; never copied from private chats or memories. */
#define HUB_FLAVOR_N_OBJECT_COUNT 27u

static const char hub_n_0_0[] = "あわのなかには\nちいさなそら。"; /* laundry_machine0 */
static const char hub_n_0_1[] = "まわるたびに\nきょうがほどける。"; /* laundry_machine0 */
static const char hub_n_0_2[] = "このこもきっと\nゆめをみてる。"; /* laundry_machine0 */
static const char hub_n_1_0[] = "かたいどあにも\nひみつがあるね。"; /* laundry_machine1 */
static const char hub_n_1_1[] = "なくしたくつした\nどこへいくの？"; /* laundry_machine1 */
static const char hub_n_1_2[] = "ちょっとだけ\nすねてるみたい。"; /* laundry_machine1 */
static const char hub_n_2_0[] = "あたたかさって\nてがみみたい。"; /* laundry_machine2 */
static const char hub_n_2_1[] = "かぜのおとだけ\nきいていたいな。"; /* laundry_machine2 */
static const char hub_n_2_2[] = "ここはふゆの\nちいさなたいよう。"; /* laundry_machine2 */
static const char hub_n_3_0[] = "ごとん、って\nへんじした？"; /* laundry_machine3 */
static const char hub_n_3_1[] = "あのね、むりは\nしなくていいよ。"; /* laundry_machine3 */
static const char hub_n_3_2[] = "おおきなこえの\nやさしさもある。"; /* laundry_machine3 */
static const char hub_n_4_0[] = "きずのかずだけ\nものがたりだね。"; /* laundry_machine4 */
static const char hub_n_4_1[] = "ふるくてもまだ\nすきでいたい。"; /* laundry_machine4 */
static const char hub_n_4_2[] = "だいじょうぶ？\nってききたいな。"; /* laundry_machine4 */
static const char hub_n_5_0[] = "しずかなこほど\nよくみてるの。"; /* laundry_machine5 */
static const char hub_n_5_1[] = "このおとを\nおぼえておこう。"; /* laundry_machine5 */
static const char hub_n_5_2[] = "がんばりすぎも\nちょっとしんぱい。"; /* laundry_machine5 */
static const char hub_n_6_0[] = "このいろ、なぜか\nおちつくんだ。"; /* laundry_poster0 */
static const char hub_n_6_1[] = "かべのむこうも\nきれいかな。"; /* laundry_poster0 */
static const char hub_n_6_2[] = "わたしなら\nちがうそらをかく。"; /* laundry_poster0 */
static const char hub_n_7_0[] = "はしっこのもよう\nすこしすき。"; /* laundry_poster1 */
static const char hub_n_7_1[] = "きづかれないのも\nひとつのよさ。"; /* laundry_poster1 */
static const char hub_n_7_2[] = "ことばのない\nおしらせだね。"; /* laundry_poster1 */
static const char hub_n_8_0[] = "はっぱのさきに\nあさがのってる。"; /* laundry_plant */
static const char hub_n_8_1[] = "おみず、たりてる？\nむりしないでね。"; /* laundry_plant */
static const char hub_n_8_2[] = "このこはきっと\nまどをみてる。"; /* laundry_plant */
static const char hub_n_9_0[] = "すわったあとの\nぬくもりがすき。"; /* laundry_chair */
static const char hub_n_9_1[] = "ここならすこし\nほんねをいえる。"; /* laundry_chair */
static const char hub_n_9_2[] = "だれかをまつのも\nわるくないね。"; /* laundry_chair */
static const char hub_n_10_0[] = "ちいさなきずが\nちずみたい。"; /* laundry_table0 */
static const char hub_n_10_1[] = "ここにおいた\nきもちもあるね。"; /* laundry_table0 */
static const char hub_n_10_2[] = "なにもないひも\nすきかも。"; /* laundry_table0 */
static const char hub_n_11_0[] = "もののならびに\nせいかくがでる。"; /* laundry_table1 */
static const char hub_n_11_1[] = "すみっこだけ\nひみつのせき。"; /* laundry_table1 */
static const char hub_n_11_2[] = "おいていった\nことばがありそう。"; /* laundry_table1 */
static const char hub_n_12_0[] = "あしもとのいろ\nなんだかすき。"; /* laundry_mat */
static const char hub_n_12_1[] = "ここでいっかい\nたちどまろう。"; /* laundry_mat */
static const char hub_n_12_2[] = "おかえりって\nいわれたみたい。"; /* laundry_mat */
static const char hub_n_13_0[] = "むこうのけしき\nまだしらない。"; /* laundry_backdoor */
static const char hub_n_13_1[] = "どあのむこうに\nちがうわたし。"; /* laundry_backdoor */
static const char hub_n_13_2[] = "でるのはちょっと\nこわくてたのし。"; /* laundry_backdoor */
static const char hub_n_14_0[] = "このえのなかで\nあめがふってる。"; /* room_poster0 */
static const char hub_n_14_1[] = "きのうときょうで\nいろがちがう。"; /* room_poster0 */
static const char hub_n_14_2[] = "ここにいると\nゆめがつづくね。"; /* room_poster0 */
static const char hub_n_15_0[] = "だれがえらんだ\nいろなんだろ。"; /* room_poster1 */
static const char hub_n_15_1[] = "まっすぐより\nすこしななめ。"; /* room_poster1 */
static const char hub_n_15_2[] = "このすきはまだ\nかわらないよ。"; /* room_poster1 */
static const char hub_n_16_0[] = "ちいさなみどり\nおはよう。"; /* room_plant */
static const char hub_n_16_1[] = "きょうのひかりは\nやさしいね。"; /* room_plant */
static const char hub_n_16_2[] = "のびるほうを\nじぶんできめて。"; /* room_plant */
static const char hub_n_17_0[] = "ほんのせなかに\nじかんがある。"; /* room_shelf */
static const char hub_n_17_1[] = "よまなかった\nつづきがよんでる。"; /* room_shelf */
static const char hub_n_17_2[] = "ならべかたにも\nきもちがある。"; /* room_shelf */
static const char hub_n_18_0[] = "かがみのわたし\nきげんどう？"; /* room_vanity */
static const char hub_n_18_1[] = "そのかおだって\nわるくないよ。"; /* room_vanity */
static const char hub_n_18_2[] = "えがおのれんしゅう\nみないでね。"; /* room_vanity */
static const char hub_n_19_0[] = "まだかいてない\nてがみがある。"; /* room_desk */
static const char hub_n_19_1[] = "ここからなら\nとおくへいける。"; /* room_desk */
static const char hub_n_19_2[] = "しろいかみには\nひみつのよはく。"; /* room_desk */
static const char hub_n_20_0[] = "おもいだすのは\nすわったひと。"; /* room_chair */
static const char hub_n_20_1[] = "ここでちょっと\nやすもうかな。"; /* room_chair */
static const char hub_n_20_2[] = "いすもだれかを\nまっているの。"; /* room_chair */
static const char hub_n_21_0[] = "ちいさいのに\nいばってみえる。"; /* room_stool */
static const char hub_n_21_1[] = "ここからみると\nせかいがちがう。"; /* room_stool */
static const char hub_n_21_2[] = "ちょっとだけ\nせのびしてみる。"; /* room_stool */
static const char hub_n_22_0[] = "ひきだしには\nひみつがすんでる。"; /* room_dresser */
static const char hub_n_22_1[] = "なくしたものも\nここにあるかな。"; /* room_dresser */
static const char hub_n_22_2[] = "そっとしまって\nおきたいきもち。"; /* room_dresser */
static const char hub_n_23_0[] = "このこはきっと\nないしょをまもる。"; /* room_bear */
static const char hub_n_23_1[] = "ぎゅっとしたら\nおこるかな。"; /* room_bear */
static const char hub_n_23_2[] = "めがあうたびに\nほっとするね。"; /* room_bear */
static const char hub_n_24_0[] = "ゆめのいりぐち\nここにあるの。"; /* room_bed */
static const char hub_n_24_1[] = "ねむるまえだけ\nすなおになれる。"; /* room_bed */
static const char hub_n_24_2[] = "またあしたも\nはなせたらいいな。"; /* room_bed */
static const char hub_n_25_0[] = "あしおとのない\nちいさなうみ。"; /* room_rug */
static const char hub_n_25_1[] = "すわってみると\nおちつくね。"; /* room_rug */
static const char hub_n_25_2[] = "ここだけじかんが\nやわらかい。"; /* room_rug */
static const char hub_n_26_0[] = "あけたらきっと\nあさがくるね。"; /* room_backdoor */
static const char hub_n_26_1[] = "いきたいきもち\nかくせないな。"; /* room_backdoor */
static const char hub_n_26_2[] = "またここに\nかえってくるよ。"; /* room_backdoor */

static const char * const hub_n_texts[HUB_FLAVOR_N_OBJECT_COUNT][HUB_FLAVOR_N_VARIANTS] = {
    { hub_n_0_0, hub_n_0_1, hub_n_0_2 },
    { hub_n_1_0, hub_n_1_1, hub_n_1_2 },
    { hub_n_2_0, hub_n_2_1, hub_n_2_2 },
    { hub_n_3_0, hub_n_3_1, hub_n_3_2 },
    { hub_n_4_0, hub_n_4_1, hub_n_4_2 },
    { hub_n_5_0, hub_n_5_1, hub_n_5_2 },
    { hub_n_6_0, hub_n_6_1, hub_n_6_2 },
    { hub_n_7_0, hub_n_7_1, hub_n_7_2 },
    { hub_n_8_0, hub_n_8_1, hub_n_8_2 },
    { hub_n_9_0, hub_n_9_1, hub_n_9_2 },
    { hub_n_10_0, hub_n_10_1, hub_n_10_2 },
    { hub_n_11_0, hub_n_11_1, hub_n_11_2 },
    { hub_n_12_0, hub_n_12_1, hub_n_12_2 },
    { hub_n_13_0, hub_n_13_1, hub_n_13_2 },
    { hub_n_14_0, hub_n_14_1, hub_n_14_2 },
    { hub_n_15_0, hub_n_15_1, hub_n_15_2 },
    { hub_n_16_0, hub_n_16_1, hub_n_16_2 },
    { hub_n_17_0, hub_n_17_1, hub_n_17_2 },
    { hub_n_18_0, hub_n_18_1, hub_n_18_2 },
    { hub_n_19_0, hub_n_19_1, hub_n_19_2 },
    { hub_n_20_0, hub_n_20_1, hub_n_20_2 },
    { hub_n_21_0, hub_n_21_1, hub_n_21_2 },
    { hub_n_22_0, hub_n_22_1, hub_n_22_2 },
    { hub_n_23_0, hub_n_23_1, hub_n_23_2 },
    { hub_n_24_0, hub_n_24_1, hub_n_24_2 },
    { hub_n_25_0, hub_n_25_1, hub_n_25_2 },
    { hub_n_26_0, hub_n_26_1, hub_n_26_2 },
};

static const UINT8 hub_n_emotions[HUB_FLAVOR_N_OBJECT_COUNT][HUB_FLAVOR_N_VARIANTS] = {
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_SLEEPY },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_ANNOYED },
    { HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_SURPRISED, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_UNEASY },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_UNEASY },
    { HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_CHEERFUL },
    { HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_CURIOUS },
    { HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_CURIOUS },
    { HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_SAD },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_CURIOUS },
    { HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_UNEASY },
    { HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_CHEERFUL, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_CURIOUS },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_CURIOUS },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_EMBARRASSED },
    { HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_CHEERFUL, HUB_FLAVOR_EMOTION_CURIOUS },
    { HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_CURIOUS },
    { HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_CHEERFUL },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_EMBARRASSED },
    { HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_HAPPY },
};

static UINT8 hub_n_object_index(UINT8 event_id) {
    if (event_id < MAP_EVENT_LAUNDRY_MACHINE0 || event_id > MAP_EVENT_ROOM_BACKDOOR) return 0xFFu;
    return (UINT8)(event_id - MAP_EVENT_LAUNDRY_MACHINE0);
}

UINT8 hub_flavor_n_count(UINT8 event_id) BANKED {
    return (hub_n_object_index(event_id) == 0xFFu) ? 0u : HUB_FLAVOR_N_VARIANTS;
}

void hub_flavor_n_copy(UINT8 event_id, UINT8 index, char *out, UINT8 max_len) BANKED {
    UINT8 obj; UINT8 i; const char *src;
    if (out == 0 || max_len == 0u) return;
    out[0] = '\0';
    obj = hub_n_object_index(event_id);
    if (obj == 0xFFu || index >= HUB_FLAVOR_N_VARIANTS) return;
    src = hub_n_texts[obj][index];
    i = 0u;
    while (src[i] != '\0' && i < (UINT8)(max_len - 1u)) { out[i] = src[i]; i++; }
    out[i] = '\0';
}

UINT8 hub_flavor_n_emotion(UINT8 event_id, UINT8 index) BANKED {
    UINT8 obj = hub_n_object_index(event_id);
    if (obj == 0xFFu || index >= HUB_FLAVOR_N_VARIANTS) return HUB_FLAVOR_EMOTION_NEUTRAL;
    return hub_n_emotions[obj][index];
}
