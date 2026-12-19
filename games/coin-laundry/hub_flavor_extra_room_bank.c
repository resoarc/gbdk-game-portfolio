#pragma bank 57

#include "hub_flavor_runtime.h"
#include <gb/gb.h>
#include "field_feature_runtime.h"
#include "event_parameter_runtime.h"

#define HUB_ROOM_EXTRA_VARIANT_COUNT 16u
#define HUB_ROOM_OBJECT_COUNT 13u

static const char hub_extra_14_0[] = "これをみるとむかし\nをおもう。";
static const char hub_extra_14_1[] = "まだすき。それでい\nい。";
static const char hub_extra_14_2[] = "おちつくいろ。まだ\nすき。";
static const char hub_extra_14_3[] = "そろそろかえようか\nな。";
static const char hub_extra_14_4[] = "まっすぐはるのむず\nかしい。";
static const char hub_extra_14_5[] = "みるとちょっとほっ\nとする。";
static const char hub_extra_14_6[] = "みてるだけできもち\nがととのう。";
static const char hub_extra_14_7[] = "すきなものってすき\nでいいよね。";
static const char hub_extra_14_8[] = "このえをみるとへや\nってかんじ。";
static const char hub_extra_14_9[] = "ずっとみてるからみ\nなれすぎた。";
static const char hub_extra_14_10[] = "すきなものくらいそ\nのままでいい。";
static const char hub_extra_14_11[] = "すこしななめでもな\nおさなくていい。";
static const char hub_extra_14_12[] = "これみるとちょっと\nもどれる。";
static const char hub_extra_14_13[] = "むかしのわたしもす\nき。";
static const char hub_extra_14_14[] = "はずすのまだやめと\nく。";
static const char hub_extra_14_15[] = "このいろずっとおち\nつく。";
static const char hub_extra_15_0[] = "かわいいものはかわ\nいい。";
static const char hub_extra_15_1[] = "だれかにもみせたい\nな。";
static const char hub_extra_15_2[] = "ハート、ちょっとか\nわいい。";
static const char hub_extra_15_3[] = "かわいすぎ？まあい\nいか。";
static const char hub_extra_15_4[] = "はずすのももったい\nない。";
static const char hub_extra_15_5[] = "みるとちょっとにや\nける。";
static const char hub_extra_15_6[] = "かわいいってたいせ\nつなこと。";
static const char hub_extra_15_7[] = "ちいさいハートにす\nくわれる。";
static const char hub_extra_15_8[] = "かわいいものはへら\nせない。";
static const char hub_extra_15_9[] = "これだけはずっとこ\nこにいてほしい。";
static const char hub_extra_15_10[] = "ちいさいけどきぶん\nがあがる。";
static const char hub_extra_15_11[] = "ちょっとあまい。で\nもそれがいい。";
static const char hub_extra_15_12[] = "かわいい。それだけ\nでいい。";
static const char hub_extra_15_13[] = "ハートはちょっとず\nるい。";
static const char hub_extra_15_14[] = "みるたびすこしにや\nける。";
static const char hub_extra_15_15[] = "だれかにみせたい。\nいつか。";
static const char hub_extra_16_0[] = "みずをあげる。わす\nれない。";
static const char hub_extra_16_1[] = "はっぱがこっちむい\nた？";
static const char hub_extra_16_2[] = "はっぱがぴんとして\nる。";
static const char hub_extra_16_3[] = "わたしよりげんきか\nも。";
static const char hub_extra_16_4[] = "おおきくなった？き\nのせい？";
static const char hub_extra_16_5[] = "みどりってやっぱり\nいい。";
static const char hub_extra_16_6[] = "はっぱのいろでげん\nきがわかる。";
static const char hub_extra_16_7[] = "おみずのことだけは\nわすれたくない。";
static const char hub_extra_16_8[] = "はっぱのかずをつい\nかぞえる。";
static const char hub_extra_16_9[] = "おみずをあげるとわ\nたしもすっきり。";
static const char hub_extra_16_10[] = "まどのほうへちゃん\nとのびてる。";
static const char hub_extra_16_11[] = "げんきなみどりにち\nょっとまける。";
static const char hub_extra_16_12[] = "おみずをあげたらぴ\nん。";
static const char hub_extra_16_13[] = "はっぱがこっちをみ\nてる。";
static const char hub_extra_16_14[] = "このこはちゃんとそ\nだつ。";
static const char hub_extra_16_15[] = "わたしもみならう？\nうーん。";
static const char hub_extra_17_0[] = "このほん、よんだっ\nけ？";
static const char hub_extra_17_1[] = "しらないほんがいっ\nさつある。";
static const char hub_extra_17_2[] = "ほん、またふえたな\nあ。";
static const char hub_extra_17_3[] = "よむよりつんでる。";
static const char hub_extra_17_4[] = "このへんはおきにい\nり。";
static const char hub_extra_17_5[] = "しまうばしょ、もう\nないよ。";
static const char hub_extra_17_6[] = "よみかけがいつもふ\nえていく。";
static const char hub_extra_17_7[] = "このへんのほん、わ\nたしっぽい。";
static const char hub_extra_17_8[] = "よみたいほんほどし\nたにつまれる。";
static const char hub_extra_17_9[] = "このほんだけなんど\nもひらく。";
static const char hub_extra_17_10[] = "ほんだなはもうぎゅ\nうぎゅう。";
static const char hub_extra_17_11[] = "つんだほんにもいい\nわけはある。";
static const char hub_extra_17_12[] = "よみかけまたふえた\n。";
static const char hub_extra_17_13[] = "このほんいつかった\n？";
static const char hub_extra_17_14[] = "つむだけであんしん\nする。";
static const char hub_extra_17_15[] = "ほんだなもうぎゅう\nぎゅう。";
static const char hub_extra_18_0[] = "メガネのわたし、け\nっこうすき。";
static const char hub_extra_18_1[] = "かがみのなか、おく\nれてうごいた？";
static const char hub_extra_18_2[] = "まえがみ、きょうは\nまあまあ。";
static const char hub_extra_18_3[] = "メガネよし。かみ.\n..よし。";
static const char hub_extra_18_4[] = "ねぐせ、まだいる。";
static const char hub_extra_18_5[] = "みなかったことにし\nようかな。";
static const char hub_extra_18_6[] = "きょうのかお、まあ\nまあやれる。";
static const char hub_extra_18_7[] = "メガネがあるとわた\nしってかんじ。";
static const char hub_extra_18_8[] = "まえがみだけいうこ\nときかない。";
static const char hub_extra_18_9[] = "メガネをなおすとち\nょっとしゃきっと。";
static const char hub_extra_18_10[] = "きょうのわたしにま\nあごうかく。";
static const char hub_extra_18_11[] = "かがみはいつもへん\nじがはやい。";
static const char hub_extra_18_12[] = "きょうのわたし、ま\nあよし。";
static const char hub_extra_18_13[] = "メガネまっすぐ。よ\nし。";
static const char hub_extra_18_14[] = "ねぐせがまだいる。";
static const char hub_extra_18_15[] = "かがみのわたし、わ\nらった？";
static const char hub_extra_19_0[] = "あとでやる。...\nほんとに。";
static const char hub_extra_19_1[] = "まずひとつだけかた\nづけよう。";
static const char hub_extra_19_2[] = "メモだけはいっぱい\nある。";
static const char hub_extra_19_3[] = "ここにすわるとじか\nんがとける。";
static const char hub_extra_19_4[] = "つくえはひろい。で\nもちらかる。";
static const char hub_extra_19_5[] = "あしたのわたし、た\nのんだ。";
static const char hub_extra_19_6[] = "つくえのうえにきょ\nうがたまる。";
static const char hub_extra_19_7[] = "かたづけたい。でも\nまだむり。";
static const char hub_extra_19_8[] = "メモがあるだけでや\nったきになる。";
static const char hub_extra_19_9[] = "つくえのすみからか\nたづけよう。";
static const char hub_extra_19_10[] = "やることよりかみが\nふえてる。";
static const char hub_extra_19_11[] = "きょうのぶんはきょ\nうにおわらない。";
static const char hub_extra_19_12[] = "メモだけどんどんふ\nえる。";
static const char hub_extra_19_13[] = "ひとつだけやればえ\nらい。";
static const char hub_extra_19_14[] = "あしたのわたしにお\nまかせ。";
static const char hub_extra_19_15[] = "つくえってすぐちら\nかる。";
static const char hub_extra_20_0[] = "ここはわたしのせき\n。";
static const char hub_extra_20_1[] = "すわるとほっとする\n。";
static const char hub_extra_20_2[] = "このいすがいちばん\nおちつく。";
static const char hub_extra_20_3[] = "すわったらおわりな\nきがする。";
static const char hub_extra_20_4[] = "ちょっとだけ...\nいや、だめ。";
static const char hub_extra_20_5[] = "きょうもよくがんば\nった。";
static const char hub_extra_20_6[] = "いすまでおつかれっ\nていう。";
static const char hub_extra_20_7[] = "ちょっとだけここに\nにげたい。";
static const char hub_extra_20_8[] = "ここにすわるとへや\nからでたくない。";
static const char hub_extra_20_9[] = "このいすだけはわた\nしのみかた。";
static const char hub_extra_20_10[] = "ちょっときしむけど\nまだだいじょうぶ。";
static const char hub_extra_20_11[] = "すわるまえよりねむ\nくなった。";
static const char hub_extra_20_12[] = "ここがいちばんおち\nつく。";
static const char hub_extra_20_13[] = "すわるとじかんがと\nける。";
static const char hub_extra_20_14[] = "ちょっとにげてもい\nいよね。";
static const char hub_extra_20_15[] = "きょうもおつかれ。\nわたし。";
static const char hub_extra_21_0[] = "ちいさいけどちゃん\nといる。";
static const char hub_extra_21_1[] = "つまずきそう。きを\nつけよう。";
static const char hub_extra_21_2[] = "まるい。なんかかわ\nいい。";
static const char hub_extra_21_3[] = "ちいさいけどべんり\n。";
static const char hub_extra_21_4[] = "たまにけりそうにな\nる。";
static const char hub_extra_21_5[] = "ここにあるとちょう\nどいい。";
static const char hub_extra_21_6[] = "まるいものってなん\nかゆるせる。";
static const char hub_extra_21_7[] = "ちいさいのにちゃん\nとやくだつ。";
static const char hub_extra_21_8[] = "つまさきでまたけり\nそうになった。";
static const char hub_extra_21_9[] = "ちいさいものほどな\nぜかじゃま。";
static const char hub_extra_21_10[] = "でもないとちょっと\nこまる。";
static const char hub_extra_21_11[] = "このたかさがちょう\nどいい。";
static const char hub_extra_21_12[] = "ちいさい。でもたよ\nれる。";
static const char hub_extra_21_13[] = "またけりそう。あぶ\nない。";
static const char hub_extra_21_14[] = "まるいとなんかかわ\nいい。";
static const char hub_extra_21_15[] = "ここにいるだけでべ\nんり。";
static const char hub_extra_22_0[] = "しまらない。でもす\nてない。";
static const char hub_extra_22_1[] = "いちばんしたはひみ\nつ。";
static const char hub_extra_22_2[] = "ふくがふえた？きの\nせい。";
static const char hub_extra_22_3[] = "せいりはまたこんど\n。";
static const char hub_extra_22_4[] = "ひきだし、もうしま\nらない。";
static const char hub_extra_22_5[] = "みないふりもだいじ\n。";
static const char hub_extra_22_6[] = "ひきだしのなかはじ\nゆうくうかん。";
static const char hub_extra_22_7[] = "しまうっていうより\nかくしてる。";
static const char hub_extra_22_8[] = "あけるたびになにか\nおちそう。";
static const char hub_extra_22_9[] = "ふくはなぜかかって\nにふえる。";
static const char hub_extra_22_10[] = "いちどぜんぶだした\nらまけ。";
static const char hub_extra_22_11[] = "とびらがしまればせ\nいりせいとん。";
static const char hub_extra_22_12[] = "しまうよりかくすが\nはやい。";
static const char hub_extra_22_13[] = "ひきだしまたぎゅう\nぎゅう。";
static const char hub_extra_22_14[] = "ふくってなぜふえる\nの。";
static const char hub_extra_22_15[] = "いちばんしたはみな\nい。";
static const char hub_extra_23_0[] = "くまにはなんでもい\nえる。";
static const char hub_extra_23_1[] = "ずっとここにいてく\nれた。";
static const char hub_extra_23_2[] = "このこはなんでもし\nってる。";
static const char hub_extra_23_3[] = "ぐちはきいてくれる\n。";
static const char hub_extra_23_4[] = "きょうもそこにいる\n。";
static const char hub_extra_23_5[] = "ちょっとだけだきし\nめたい。";
static const char hub_extra_23_6[] = "このこにはみえみえ\nなんだろうな。";
static const char hub_extra_23_7[] = "くまのまえだとすな\nおになれる。";
static const char hub_extra_23_8[] = "きょうのぐちもきい\nてください。";
static const char hub_extra_23_9[] = "このこだけははなし\nをさえぎらない。";
static const char hub_extra_23_10[] = "だきしめるにはちょ\nうどいい。";
static const char hub_extra_23_11[] = "くまのかおってずっ\nとおなじ。";
static const char hub_extra_23_12[] = "きょうもきいてね。\nくま。";
static const char hub_extra_23_13[] = "ぐちはここだけのひ\nみつ。";
static const char hub_extra_23_14[] = "だきしめるとちょっ\nとなおる。";
static const char hub_extra_23_15[] = "このこはずっとみか\nた。";
static const char hub_extra_24_0[] = "もうねたい。ぜんぶ\nあした。";
static const char hub_extra_24_1[] = "やすむのもだいじだ\nよね。";
static const char hub_extra_24_2[] = "ベッドがよんでる。";
static const char hub_extra_24_3[] = "あとごふん...だ\nけ。";
static const char hub_extra_24_4[] = "ふとんってずるい。";
static const char hub_extra_24_5[] = "ねころぶとぜんぶお\nわる。";
static const char hub_extra_24_6[] = "きょうのつかれ、ぜ\nんぶすいこんで。";
static const char hub_extra_24_7[] = "ふとんのまほうにま\nけそう。";
static const char hub_extra_24_8[] = "ふとんのなかならぜ\nんぶへいわ。";
static const char hub_extra_24_9[] = "ねるじゅんびだけや\nたらはやい。";
static const char hub_extra_24_10[] = "ここにすわるだけの\nつもりだった。";
static const char hub_extra_24_11[] = "あしたはちゃんとお\nきられますように。";
static const char hub_extra_24_12[] = "ベッドがつよくよん\nでる。";
static const char hub_extra_24_13[] = "あとごふん。ほんと\n。";
static const char hub_extra_24_14[] = "ふとんにぜんぶまか\nせたい。";
static const char hub_extra_24_15[] = "ねたらあしたになる\n。";
static const char hub_extra_25_0[] = "このもよう、なつか\nしい。";
static const char hub_extra_25_1[] = "きのうとちがってみ\nえる。";
static const char hub_extra_25_2[] = "ここだけふわっとす\nる。";
static const char hub_extra_25_3[] = "まんなかがいちばん\nすき。";
static const char hub_extra_25_4[] = "すこしずれた。なお\nす？";
static const char hub_extra_25_5[] = "あしもとがあったか\nい。";
static const char hub_extra_25_6[] = "ふみごこちできぶん\nがかわる。";
static const char hub_extra_25_7[] = "このラグ、きょうは\nやさしい。";
static const char hub_extra_25_8[] = "このうえだけあしが\nよろこぶ。";
static const char hub_extra_25_9[] = "ラグのはしがまため\nくれてる。";
static const char hub_extra_25_10[] = "ねころぶほどではな\nい。たぶん。";
static const char hub_extra_25_11[] = "へやのまんなかにち\nゃんといてくれる。";
static const char hub_extra_25_12[] = "ここだけあしがほっ\nとする。";
static const char hub_extra_25_13[] = "ラグってへやのほっ\nぺ。";
static const char hub_extra_25_14[] = "またずれた。あとで\n。";
static const char hub_extra_25_15[] = "ねころぶとたぶんお\nわる。";
static const char hub_extra_26_0[] = "あけたらなにかかわ\nる？";
static const char hub_extra_26_1[] = "むこうのけはい、ち\nょっとへん。";
static const char hub_extra_26_2[] = "ドアのむこう、しず\nかすぎる。";
static const char hub_extra_26_3[] = "いまはあけなくてい\nい。";
static const char hub_extra_26_4[] = "ここだけかぜがつめ\nたい。";
static const char hub_extra_26_5[] = "ノブ、ちょっとつめ\nたい。";
static const char hub_extra_26_6[] = "ドアのむこうをかん\nがえるだけでいい。";
static const char hub_extra_26_7[] = "あけるかどうかもき\nょうのきぶん。";
static const char hub_extra_26_8[] = "そとにでるまでがい\nちばんめんどう。";
static const char hub_extra_26_9[] = "ノブにてをかけてち\nょっとやめる。";
static const char hub_extra_26_10[] = "むこうのくうきはき\nょうもおなじかな。";
static const char hub_extra_26_11[] = "でかけるりゆうをい\nまかんがえる。";
static const char hub_extra_26_12[] = "むこうがしずか。へ\nん。";
static const char hub_extra_26_13[] = "ノブがひやっとした\n。";
static const char hub_extra_26_14[] = "あける？やめる？う\nーん。";
static const char hub_extra_26_15[] = "きょうはまだここに\nいる。";

static const char * const hub_room_extra_texts[HUB_ROOM_OBJECT_COUNT][HUB_ROOM_EXTRA_VARIANT_COUNT] = {
    { hub_extra_14_0, hub_extra_14_1, hub_extra_14_2, hub_extra_14_3, hub_extra_14_4, hub_extra_14_5, hub_extra_14_6, hub_extra_14_7, hub_extra_14_8, hub_extra_14_9, hub_extra_14_10, hub_extra_14_11, hub_extra_14_12, hub_extra_14_13, hub_extra_14_14, hub_extra_14_15 },
    { hub_extra_15_0, hub_extra_15_1, hub_extra_15_2, hub_extra_15_3, hub_extra_15_4, hub_extra_15_5, hub_extra_15_6, hub_extra_15_7, hub_extra_15_8, hub_extra_15_9, hub_extra_15_10, hub_extra_15_11, hub_extra_15_12, hub_extra_15_13, hub_extra_15_14, hub_extra_15_15 },
    { hub_extra_16_0, hub_extra_16_1, hub_extra_16_2, hub_extra_16_3, hub_extra_16_4, hub_extra_16_5, hub_extra_16_6, hub_extra_16_7, hub_extra_16_8, hub_extra_16_9, hub_extra_16_10, hub_extra_16_11, hub_extra_16_12, hub_extra_16_13, hub_extra_16_14, hub_extra_16_15 },
    { hub_extra_17_0, hub_extra_17_1, hub_extra_17_2, hub_extra_17_3, hub_extra_17_4, hub_extra_17_5, hub_extra_17_6, hub_extra_17_7, hub_extra_17_8, hub_extra_17_9, hub_extra_17_10, hub_extra_17_11, hub_extra_17_12, hub_extra_17_13, hub_extra_17_14, hub_extra_17_15 },
    { hub_extra_18_0, hub_extra_18_1, hub_extra_18_2, hub_extra_18_3, hub_extra_18_4, hub_extra_18_5, hub_extra_18_6, hub_extra_18_7, hub_extra_18_8, hub_extra_18_9, hub_extra_18_10, hub_extra_18_11, hub_extra_18_12, hub_extra_18_13, hub_extra_18_14, hub_extra_18_15 },
    { hub_extra_19_0, hub_extra_19_1, hub_extra_19_2, hub_extra_19_3, hub_extra_19_4, hub_extra_19_5, hub_extra_19_6, hub_extra_19_7, hub_extra_19_8, hub_extra_19_9, hub_extra_19_10, hub_extra_19_11, hub_extra_19_12, hub_extra_19_13, hub_extra_19_14, hub_extra_19_15 },
    { hub_extra_20_0, hub_extra_20_1, hub_extra_20_2, hub_extra_20_3, hub_extra_20_4, hub_extra_20_5, hub_extra_20_6, hub_extra_20_7, hub_extra_20_8, hub_extra_20_9, hub_extra_20_10, hub_extra_20_11, hub_extra_20_12, hub_extra_20_13, hub_extra_20_14, hub_extra_20_15 },
    { hub_extra_21_0, hub_extra_21_1, hub_extra_21_2, hub_extra_21_3, hub_extra_21_4, hub_extra_21_5, hub_extra_21_6, hub_extra_21_7, hub_extra_21_8, hub_extra_21_9, hub_extra_21_10, hub_extra_21_11, hub_extra_21_12, hub_extra_21_13, hub_extra_21_14, hub_extra_21_15 },
    { hub_extra_22_0, hub_extra_22_1, hub_extra_22_2, hub_extra_22_3, hub_extra_22_4, hub_extra_22_5, hub_extra_22_6, hub_extra_22_7, hub_extra_22_8, hub_extra_22_9, hub_extra_22_10, hub_extra_22_11, hub_extra_22_12, hub_extra_22_13, hub_extra_22_14, hub_extra_22_15 },
    { hub_extra_23_0, hub_extra_23_1, hub_extra_23_2, hub_extra_23_3, hub_extra_23_4, hub_extra_23_5, hub_extra_23_6, hub_extra_23_7, hub_extra_23_8, hub_extra_23_9, hub_extra_23_10, hub_extra_23_11, hub_extra_23_12, hub_extra_23_13, hub_extra_23_14, hub_extra_23_15 },
    { hub_extra_24_0, hub_extra_24_1, hub_extra_24_2, hub_extra_24_3, hub_extra_24_4, hub_extra_24_5, hub_extra_24_6, hub_extra_24_7, hub_extra_24_8, hub_extra_24_9, hub_extra_24_10, hub_extra_24_11, hub_extra_24_12, hub_extra_24_13, hub_extra_24_14, hub_extra_24_15 },
    { hub_extra_25_0, hub_extra_25_1, hub_extra_25_2, hub_extra_25_3, hub_extra_25_4, hub_extra_25_5, hub_extra_25_6, hub_extra_25_7, hub_extra_25_8, hub_extra_25_9, hub_extra_25_10, hub_extra_25_11, hub_extra_25_12, hub_extra_25_13, hub_extra_25_14, hub_extra_25_15 },
    { hub_extra_26_0, hub_extra_26_1, hub_extra_26_2, hub_extra_26_3, hub_extra_26_4, hub_extra_26_5, hub_extra_26_6, hub_extra_26_7, hub_extra_26_8, hub_extra_26_9, hub_extra_26_10, hub_extra_26_11, hub_extra_26_12, hub_extra_26_13, hub_extra_26_14, hub_extra_26_15 }
};

static const UINT8 hub_room_extra_emotions[HUB_ROOM_OBJECT_COUNT][HUB_ROOM_EXTRA_VARIANT_COUNT] = {
    { HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_CURIOUS },
    { HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL },
    { HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_SURPRISED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_SURPRISED },
    { HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_ANNOYED },
    { HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_TIRED },
    { HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL },
    { HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL },
    { HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_NEUTRAL },
    { HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_NEUTRAL },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL }
};

static const UINT8 hub_room_effect_param_a[26u] = {
    PARAM_MEMORY, PARAM_ACCEPTANCE, PARAM_ACCEPTANCE, PARAM_CONNECTION, PARAM_RESPONSIBILITY, PARAM_REALITY, PARAM_MEMORY, PARAM_INTRUSION, PARAM_ACCEPTANCE, PARAM_REALITY, PARAM_RESPONSIBILITY, PARAM_RESPONSIBILITY, PARAM_ATTACHMENT, PARAM_TENSION, PARAM_ACCEPTANCE, PARAM_DANGER, PARAM_ORDER, PARAM_SECRECY, PARAM_TRUST, PARAM_MEMORY, PARAM_RESPONSIBILITY, PARAM_ACCEPTANCE, PARAM_MEMORY, PARAM_DEJA_VU, PARAM_CURIOSITY, PARAM_DANGER
};
static const INT8 hub_room_effect_delta_a[26u] = {
    10, 10, 10, 10, 10, -5, 10, 10, 10, -10, -10, 10, 10, -10, 5, 5, -10, 10, 10, 10, -10, 10, 10, 10, 10, 10
};
static const UINT8 hub_room_effect_param_b[26u] = {
    PARAM_ATTACHMENT, PARAM_ATTACHMENT, PARAM_NORMALITY, PARAM_ALTRUISM, PARAM_EMPATHY, PARAM_CURIOSITY, PARAM_DOUBT, PARAM_CURIOSITY, PARAM_NORMALITY, PARAM_TENSION, PARAM_ORDER, PARAM_ORDER, PARAM_NORMALITY, PARAM_ACCEPTANCE, PARAM_NORMALITY, PARAM_RESPONSIBILITY, PARAM_ATTACHMENT, PARAM_CURIOSITY, PARAM_CONNECTION, PARAM_ATTACHMENT, PARAM_INTERVENTION, PARAM_TENSION, PARAM_NORMALITY, PARAM_REALITY, PARAM_INTERVENTION, PARAM_INTRUSION
};
static const INT8 hub_room_effect_delta_b[26u] = {
    5, 5, 5, 5, 10, 5, 5, 10, 5, 10, -5, 10, 5, 5, 10, 5, 10, 5, 10, 10, -5, -10, 5, -5, 10, 10
};

static UINT8 hub_room_object_index(UINT8 event_id) {
    if (event_id < MAP_EVENT_ROOM_POSTER0 || event_id > MAP_EVENT_ROOM_BACKDOOR) return 0xFFu;
    return (UINT8)(event_id - MAP_EVENT_ROOM_POSTER0);
}

void hub_flavor_room_extra_copy(UINT8 event_id, UINT8 extra_index, char *out, UINT8 max_len) BANKED {
    UINT8 obj;
    UINT8 i;
    const char *src;
    if (out == 0 || max_len == 0u) return;
    out[0] = '\0';
    obj = hub_room_object_index(event_id);
    if (obj == 0xFFu || extra_index >= HUB_ROOM_EXTRA_VARIANT_COUNT) return;
    src = hub_room_extra_texts[obj][extra_index];
    i = 0u;
    while (src[i] != '\0' && i < (UINT8)(max_len - 1u)) {
        out[i] = src[i];
        i++;
    }
    out[i] = '\0';
}

UINT8 hub_flavor_room_extra_emotion(UINT8 event_id, UINT8 extra_index) BANKED {
    UINT8 obj;
    obj = hub_room_object_index(event_id);
    if (obj == 0xFFu || extra_index >= HUB_ROOM_EXTRA_VARIANT_COUNT) return HUB_FLAVOR_EMOTION_NEUTRAL;
    return hub_room_extra_emotions[obj][extra_index];
}

UINT8 hub_flavor_room_extra_apply_effect(UINT8 event_id, UINT8 extra_index) BANKED {
    UINT8 obj;
    UINT8 local_effect;
    UINT8 read_id;
    obj = hub_room_object_index(event_id);
    if (obj == 0xFFu || extra_index >= 2u) return 0u;
    local_effect = (UINT8)(obj * 2u + extra_index);
    read_id = (UINT8)(((UINT8)(event_id - MAP_EVENT_LAUNDRY_MACHINE0) * 2u) + extra_index);
    return event_parameter_apply_read(read_id,
                                      hub_room_effect_param_a[local_effect], hub_room_effect_delta_a[local_effect],
                                      hub_room_effect_param_b[local_effect], hub_room_effect_delta_b[local_effect]);
}
