#pragma bank 55

#include "hub_flavor_runtime.h"
#include <gb/gb.h>
#include "hub_flavor_extra_runtime.h"
#include "field_feature_runtime.h"
#include "event_parameter_runtime.h"

#define HUB_EXTRA_VARIANT_COUNT 16u
#define HUB_LAUNDRY_OBJECT_COUNT 14u

static const char hub_extra_0_0[] = "このきず、まえにも\nみた？";
static const char hub_extra_0_1[] = "とまってるのになか\nでおとがした。";
static const char hub_extra_0_2[] = "まるいまど、ほっぺ\nみたい。";
static const char hub_extra_0_3[] = "きょうはしずかでえ\nらい。";
static const char hub_extra_0_4[] = "あわのむこう、ずっ\nとみちゃう。";
static const char hub_extra_0_5[] = "わたしよりはたらい\nてる。";
static const char hub_extra_0_6[] = "まどにうつるかおが\nつかれてる。";
static const char hub_extra_0_7[] = "きょうはすこしごき\nげんなおと。";
static const char hub_extra_0_8[] = "あわってみてるとじ\nかんわすれる。";
static const char hub_extra_0_9[] = "ぐるぐるしてる。ま\nじめだなあ。";
static const char hub_extra_0_10[] = "まどのなかだけちい\nさなうみ。";
static const char hub_extra_0_11[] = "きょうのせんたくぶ\nじにおわれ。";
static const char hub_extra_0_12[] = "きょうもぐるぐる。\nえらい。";
static const char hub_extra_0_13[] = "あわってずっとみる\nとねむい。";
static const char hub_extra_0_14[] = "このおと、なんだか\nおちつく。";
static const char hub_extra_0_15[] = "まどごしにせかいが\nまわってる。";
static const char hub_extra_1_0[] = "ドアのうらにちいさ\nなきず。";
static const char hub_extra_1_1[] = "だれかがさきにあけ\nたあと？";
static const char hub_extra_1_2[] = "またくつした、かく\nした？";
static const char hub_extra_1_3[] = "ボタンだけつよそう\n。";
static const char hub_extra_1_4[] = "ドア、おもい。うで\nがまける。";
static const char hub_extra_1_5[] = "ちょっとだけいじわ\nるそう。";
static const char hub_extra_1_6[] = "このドアだけむっつ\nりしてる。";
static const char hub_extra_1_7[] = "ちゃんとしめてもち\nょっとこわい。";
static const char hub_extra_1_8[] = "くつしたいっこまた\nいない。";
static const char hub_extra_1_9[] = "ドアをしめるとちょ\nっとあんしん。";
static const char hub_extra_1_10[] = "このボタンだけおさ\nれすぎ。";
static const char hub_extra_1_11[] = "きょうはちゃんとい\nうこときいて。";
static const char hub_extra_1_12[] = "ドアさんきょうはお\nもいね。";
static const char hub_extra_1_13[] = "くつしたかくしてな\nい？ほんと？";
static const char hub_extra_1_14[] = "ボタンをおすたびき\nんちょう。";
static const char hub_extra_1_15[] = "このこ、ちょっとだ\nけがんこ。";
static const char hub_extra_2_0[] = "あたたかいかぜ、な\nまえよんだ？";
static const char hub_extra_2_1[] = "このこ、わたしをま\nってたみたい。";
static const char hub_extra_2_2[] = "ふゆならここがいち\nばん。";
static const char hub_extra_2_3[] = "タオルがふかふかに\nなる。";
static const char hub_extra_2_4[] = "あったかすぎてねむ\nくなる。";
static const char hub_extra_2_5[] = "ピッていうまでもう\nすこし。";
static const char hub_extra_2_6[] = "あったかいってそれ\nだけでえらい。";
static const char hub_extra_2_7[] = "くつしたまでごきげ\nんになる。";
static const char hub_extra_2_8[] = "あったかいかぜでほ\nっぺがゆるむ。";
static const char hub_extra_2_9[] = "ふかふかのタオルち\nょっとぜいたく。";
static const char hub_extra_2_10[] = "このまえにいるとふ\nゆだけすき。";
static const char hub_extra_2_11[] = "かわくまでならぼー\nっとできる。";
static const char hub_extra_2_12[] = "あったか。てをかざ\nすとしあわせ。";
static const char hub_extra_2_13[] = "ふゆだけここにすみ\nたい。";
static const char hub_extra_2_14[] = "タオルがふわふわ。\nえらい。";
static const char hub_extra_2_15[] = "かぜのにおいまでや\nさしい。";
static const char hub_extra_3_0[] = "ゴトン、っていまだ\nけへん。";
static const char hub_extra_3_1[] = "ふたはちゃんとしめ\nておこう。";
static const char hub_extra_3_2[] = "またげんきにゴトン\nっていった。";
static const char hub_extra_3_3[] = "なつはちかづきたく\nない。";
static const char hub_extra_3_4[] = "このおとだけおぼえ\nちゃった。";
static const char hub_extra_3_5[] = "あついのにげんきだ\nなあ。";
static const char hub_extra_3_6[] = "またゴトン。へんな\nくせだね。";
static const char hub_extra_3_7[] = "おおきなおとでびっ\nくりしたよ。";
static const char hub_extra_3_8[] = "ゴトンのたびにこっ\nちみちゃう。";
static const char hub_extra_3_9[] = "きょうもおおきなひ\nとりごと。";
static const char hub_extra_3_10[] = "あついしうるさい。\nでもたよりになる。";
static const char hub_extra_3_11[] = "しずかだとそれはそ\nれでこわい。";
static const char hub_extra_3_12[] = "ゴトン。いまのはな\nに？";
static const char hub_extra_3_13[] = "おとがおおきいとむ\nっとする。";
static const char hub_extra_3_14[] = "げんきはいいけどほ\nどほどに。";
static const char hub_extra_3_15[] = "このリズムなぜかお\nぼえた。";
static const char hub_extra_4_0[] = "このきず、なつかし\nい。";
static const char hub_extra_4_1[] = "ふるいけどまだだい\nじょうぶ。";
static const char hub_extra_4_2[] = "ボタンのクセ、もう\nしってる。";
static const char hub_extra_4_3[] = "きょうもよろしくね\n。";
static const char hub_extra_4_4[] = "すこしふるい。そこ\nがいい。";
static const char hub_extra_4_5[] = "まだまだがんばれそ\nう。";
static const char hub_extra_4_6[] = "ふるいぶんだけきも\nちがわかる。";
static const char hub_extra_4_7[] = "きかいにもねんきっ\nてある。";
static const char hub_extra_4_8[] = "このボタンのへこみ\nなんかすき。";
static const char hub_extra_4_9[] = "ながくいるものはえ\nらいなあ。";
static const char hub_extra_4_10[] = "ふるいおとってちょ\nっとおちつく。";
static const char hub_extra_4_11[] = "まだげんえき。みな\nらいたい。";
static const char hub_extra_4_12[] = "ふるいけどまだまだ\nげんき。";
static const char hub_extra_4_13[] = "きずまでちょっとか\nわいい。";
static const char hub_extra_4_14[] = "ながいことここにい\nるんだね。";
static const char hub_extra_4_15[] = "ボタンのへこみがな\nつかしい。";
static const char hub_extra_5_0[] = "ここだけにおいがへ\nん。";
static const char hub_extra_5_1[] = "せんざいはきっちり\nはかる。";
static const char hub_extra_5_2[] = "せっけんのにおいが\nする。";
static const char hub_extra_5_3[] = "いれすぎはほんとだ\nめ。";
static const char hub_extra_5_4[] = "あまいにおい。ちょ\nっとすき。";
static const char hub_extra_5_5[] = "こぼしたの、だれで\nすかー。";
static const char hub_extra_5_6[] = "においだけできょう\nがわかる。";
static const char hub_extra_5_7[] = "せんざいのふた、ま\nたかたい。";
static const char hub_extra_5_8[] = "せんざいのにおいふ\nくにつきそう。";
static const char hub_extra_5_9[] = "ちょっといれすぎた\nひといるな。";
static const char hub_extra_5_10[] = "あわはおおければい\nいわけじゃない。";
static const char hub_extra_5_11[] = "このへんだけあまい\nにおい。";
static const char hub_extra_5_12[] = "せんざい、またすこ\nしこぼれた。";
static const char hub_extra_5_13[] = "あまいにおいはすき\n。";
static const char hub_extra_5_14[] = "いれすぎ。だれです\nか。もう。";
static const char hub_extra_5_15[] = "ここだけせっけんの\nくも。";
static const char hub_extra_6_0[] = "このずれかた、まえ\nとおなじ。";
static const char hub_extra_6_1[] = "うらになにかある？";
static const char hub_extra_6_2[] = "またちょっとまがっ\nてる。";
static const char hub_extra_6_3[] = "なおすのはあしたで\nいい？";
static const char hub_extra_6_4[] = "このいろ、けっこう\nすき。";
static const char hub_extra_6_5[] = "まっすぐってむずか\nしい。";
static const char hub_extra_6_6[] = "ちょっとななめ。そ\nれもあじ。";
static const char hub_extra_6_7[] = "このずれ、なおすか\nなやむ。";
static const char hub_extra_6_8[] = "またすこしだけかた\nむいてる。";
static const char hub_extra_6_9[] = "なおしたはずなのに\nもどってる。";
static const char hub_extra_6_10[] = "このずれかたもみな\nれてきた。";
static const char hub_extra_6_11[] = "まっすぐじゃなくて\nもまあいいか。";
static const char hub_extra_6_12[] = "またよんだふり。ご\nめん。";
static const char hub_extra_6_13[] = "もじよりすみっこが\nきになる。";
static const char hub_extra_6_14[] = "このひ、いつのおし\nらせ？";
static const char hub_extra_6_15[] = "はがすのちょっとめ\nんどう。";
static const char hub_extra_7_0[] = "ふつうのおしらせだ\nよね。";
static const char hub_extra_7_1[] = "よくみるとひづけが\nへん。";
static const char hub_extra_7_2[] = "こっちはまじめなか\nんじ。";
static const char hub_extra_7_3[] = "すこしレトロ。かわ\nいい。";
static const char hub_extra_7_4[] = "よむひと、いるのか\nな。";
static const char hub_extra_7_5[] = "はりかえるのめんど\nうだなあ。";
static const char hub_extra_7_6[] = "よむふりだけしてる\nときもある。";
static const char hub_extra_7_7[] = "おしらせってだいた\nいおそい。";
static const char hub_extra_7_8[] = "おしらせはいつもよ\nむのがおそい。";
static const char hub_extra_7_9[] = "ちいさいもじはちょ\nっとつらい。";
static const char hub_extra_7_10[] = "だれかちゃんとよん\nでるかな。";
static const char hub_extra_7_11[] = "はしっこがまためく\nれてる。";
static const char hub_extra_7_12[] = "まじめなかおしてる\n。ポスター。";
static const char hub_extra_7_13[] = "よくみるとちょっと\nかわいい。";
static const char hub_extra_7_14[] = "だれもよまないとさ\nみしい？";
static const char hub_extra_7_15[] = "はしっこがまためく\nれてる。";
static const char hub_extra_8_0[] = "みずをあげる。げん\nきでいてね。";
static const char hub_extra_8_1[] = "このこもここでくら\nしてる。";
static const char hub_extra_8_2[] = "はっぱがまたふえた\n。";
static const char hub_extra_8_3[] = "わたしよりげんきそ\nう。";
static const char hub_extra_8_4[] = "みどりがあるとほっ\nとする。";
static const char hub_extra_8_5[] = "みず、あげたっけ。";
static const char hub_extra_8_6[] = "はっぱにまでみまも\nられてる。";
static const char hub_extra_8_7[] = "みどりがあるとへや\nがやさしい。";
static const char hub_extra_8_8[] = "はっぱにほこり。ふ\nいてあげよう。";
static const char hub_extra_8_9[] = "みずやりだけはさぼ\nれない。";
static const char hub_extra_8_10[] = "あたらしいはっぱち\nょっとうれしい。";
static const char hub_extra_8_11[] = "ここでいちばんのん\nびりしてる。";
static const char hub_extra_8_12[] = "おみず、きょうはあ\nげた。";
static const char hub_extra_8_13[] = "はっぱがぴん。よし\n。";
static const char hub_extra_8_14[] = "このこはぐちをいわ\nない。";
static const char hub_extra_8_15[] = "みどりってちゃんと\nやさしい。";
static const char hub_extra_9_0[] = "すこしやすもう。い\nまだけ。";
static const char hub_extra_9_1[] = "だれかのぬくもりま\nだある？";
static const char hub_extra_9_2[] = "すわったらたちたく\nない。";
static const char hub_extra_9_3[] = "ちょっときしむんだ\nよね。";
static const char hub_extra_9_4[] = "ここでぼーっとした\nくなる。";
static const char hub_extra_9_5[] = "ひとやすみ...は\n、まだ。";
static const char hub_extra_9_6[] = "すわったらねむけが\nくる。";
static const char hub_extra_9_7[] = "このいすだけゆるし\nてくる。";
static const char hub_extra_9_8[] = "このいすにすわると\nながくなる。";
static const char hub_extra_9_9[] = "ちょっとだけならや\nすんでいいよね。";
static const char hub_extra_9_10[] = "せなかをあずけると\nもうだめ。";
static const char hub_extra_9_11[] = "だれもいないとここ\nをえらびがち。";
static const char hub_extra_9_12[] = "すわるともううごけ\nない。";
static const char hub_extra_9_13[] = "このいすわたしをだ\nめにする。";
static const char hub_extra_9_14[] = "ひとやすみだけなら\nいいよね。";
static const char hub_extra_9_15[] = "きしむけどそこもす\nき。";
static const char hub_extra_10_0[] = "わすれもの。とって\nおこう。";
static const char hub_extra_10_1[] = "だれかのためにふい\nておこう。";
static const char hub_extra_10_2[] = "またパンくず。だれ\nですかー。";
static const char hub_extra_10_3[] = "ここでコーヒー、ち\nょっといい。";
static const char hub_extra_10_4[] = "たたむとすぐいっぱ\nいになる。";
static const char hub_extra_10_5[] = "このつくえ、なぜか\nおちつく。";
static const char hub_extra_10_6[] = "たたむよりつみがち\nになる。";
static const char hub_extra_10_7[] = "ここでおやつはたぶ\nんだめ。";
static const char hub_extra_10_8[] = "たたむばしょなのに\nものがふえる。";
static const char hub_extra_10_9[] = "ここでたたむとちょ\nっとはかどる。";
static const char hub_extra_10_10[] = "すみっこにまたなに\nかおちてる。";
static const char hub_extra_10_11[] = "つくえはだまってぜ\nんぶうけとめる。";
static const char hub_extra_10_12[] = "たたむのあとで。あ\nとで。";
static const char hub_extra_10_13[] = "またパンくず。だれ\nー。";
static const char hub_extra_10_14[] = "コーヒーここならお\nいしそう。";
static const char hub_extra_10_15[] = "つくえまでつかれて\nみえる。";
static const char hub_extra_11_0[] = "だれもこないとすこ\nしさみしい。";
static const char hub_extra_11_1[] = "ここだけおとがとお\nい。";
static const char hub_extra_11_2[] = "こっちはいつもすい\nてる。";
static const char hub_extra_11_3[] = "つくえふき、あとで\nしよう。";
static const char hub_extra_11_4[] = "ここだけちょっとひ\nんやり。";
static const char hub_extra_11_5[] = "おきっぱなしはだめ\nですよー。";
static const char hub_extra_11_6[] = "すみにいるときもち\nがちいさくなる。";
static const char hub_extra_11_7[] = "しずかなばしょ、ち\nょっとすき。";
static const char hub_extra_11_8[] = "こっちのつくえはな\nんかしずか。";
static const char hub_extra_11_9[] = "ひとがいるときだけ\nちゃんとしてみえる\n。";
static const char hub_extra_11_10[] = "またちいさなごみ。\nあとでひろおう。";
static const char hub_extra_11_11[] = "ここにもせいかつの\nあとがのこる。";
static const char hub_extra_11_12[] = "こっちはなんだかし\nずか。";
static const char hub_extra_11_13[] = "ひとがこないとさみ\nしい。";
static const char hub_extra_11_14[] = "おきっぱなしはだめ\n。";
static const char hub_extra_11_15[] = "すみっこ、ちょっと\nおちつく。";
static const char hub_extra_12_0[] = "このいち、まえもこ\nこだっけ。";
static const char hub_extra_12_1[] = "まっすぐになおして\nおく。";
static const char hub_extra_12_2[] = "ちょっとだけずれて\nる。";
static const char hub_extra_12_3[] = "ふみごこち、まあま\nあ。";
static const char hub_extra_12_4[] = "なぜかここ、ふみた\nくなる。";
static const char hub_extra_12_5[] = "まんなかだときにな\nる。";
static const char hub_extra_12_6[] = "いちどきにせんたく\nしたいきぶん。";
static const char hub_extra_12_7[] = "あしもとがきれいだ\nとうれしい。";
static const char hub_extra_12_8[] = "くつのうらまできれ\nいにしたい。";
static const char hub_extra_12_9[] = "このうえだけちょっ\nとふかふか。";
static const char hub_extra_12_10[] = "まんなかをふむとな\nんかおちつく。";
static const char hub_extra_12_11[] = "ずれたらなおす。そ\nれだけでいい。";
static const char hub_extra_12_12[] = "まんなかふむときも\nちいい。";
static const char hub_extra_12_13[] = "またずれてる。なお\nそ。";
static const char hub_extra_12_14[] = "あしもとだけはきれ\nいに。";
static const char hub_extra_12_15[] = "このいろけっこうす\nき。";
static const char hub_extra_13_0[] = "あけてみたい。すこ\nしだけ。";
static const char hub_extra_13_1[] = "いまはやめよう。な\nんかこわい。";
static const char hub_extra_13_2[] = "ここをあけるとしご\nとがふえる。";
static const char hub_extra_13_3[] = "うらはスタッフだけ\n。";
static const char hub_extra_13_4[] = "ドアのむこう、しず\nかだなあ。";
static const char hub_extra_13_5[] = "いまはみなかったこ\nとに。";
static const char hub_extra_13_6[] = "このむこうにもせい\nかつがある。";
static const char hub_extra_13_7[] = "しごとのにおい、す\nこしだけする。";
static const char hub_extra_13_8[] = "むこうでなにかおち\nたおと。";
static const char hub_extra_13_9[] = "あけるようじはいま\nはない。";
static const char hub_extra_13_10[] = "ノブをみるだけでし\nごとをおもう。";
static const char hub_extra_13_11[] = "このドアだけくうき\nがちがう。";
static const char hub_extra_13_12[] = "むこうでなにかおち\nた？";
static const char hub_extra_13_13[] = "あけたらしごとがふ\nえる。";
static const char hub_extra_13_14[] = "ドアのすきまがつめ\nたい。";
static const char hub_extra_13_15[] = "いまはそっとしとこ\nう。";

static const char * const hub_extra_texts[HUB_LAUNDRY_OBJECT_COUNT][HUB_EXTRA_VARIANT_COUNT] = {
    { hub_extra_0_0, hub_extra_0_1, hub_extra_0_2, hub_extra_0_3, hub_extra_0_4, hub_extra_0_5, hub_extra_0_6, hub_extra_0_7, hub_extra_0_8, hub_extra_0_9, hub_extra_0_10, hub_extra_0_11, hub_extra_0_12, hub_extra_0_13, hub_extra_0_14, hub_extra_0_15 },
    { hub_extra_1_0, hub_extra_1_1, hub_extra_1_2, hub_extra_1_3, hub_extra_1_4, hub_extra_1_5, hub_extra_1_6, hub_extra_1_7, hub_extra_1_8, hub_extra_1_9, hub_extra_1_10, hub_extra_1_11, hub_extra_1_12, hub_extra_1_13, hub_extra_1_14, hub_extra_1_15 },
    { hub_extra_2_0, hub_extra_2_1, hub_extra_2_2, hub_extra_2_3, hub_extra_2_4, hub_extra_2_5, hub_extra_2_6, hub_extra_2_7, hub_extra_2_8, hub_extra_2_9, hub_extra_2_10, hub_extra_2_11, hub_extra_2_12, hub_extra_2_13, hub_extra_2_14, hub_extra_2_15 },
    { hub_extra_3_0, hub_extra_3_1, hub_extra_3_2, hub_extra_3_3, hub_extra_3_4, hub_extra_3_5, hub_extra_3_6, hub_extra_3_7, hub_extra_3_8, hub_extra_3_9, hub_extra_3_10, hub_extra_3_11, hub_extra_3_12, hub_extra_3_13, hub_extra_3_14, hub_extra_3_15 },
    { hub_extra_4_0, hub_extra_4_1, hub_extra_4_2, hub_extra_4_3, hub_extra_4_4, hub_extra_4_5, hub_extra_4_6, hub_extra_4_7, hub_extra_4_8, hub_extra_4_9, hub_extra_4_10, hub_extra_4_11, hub_extra_4_12, hub_extra_4_13, hub_extra_4_14, hub_extra_4_15 },
    { hub_extra_5_0, hub_extra_5_1, hub_extra_5_2, hub_extra_5_3, hub_extra_5_4, hub_extra_5_5, hub_extra_5_6, hub_extra_5_7, hub_extra_5_8, hub_extra_5_9, hub_extra_5_10, hub_extra_5_11, hub_extra_5_12, hub_extra_5_13, hub_extra_5_14, hub_extra_5_15 },
    { hub_extra_6_0, hub_extra_6_1, hub_extra_6_2, hub_extra_6_3, hub_extra_6_4, hub_extra_6_5, hub_extra_6_6, hub_extra_6_7, hub_extra_6_8, hub_extra_6_9, hub_extra_6_10, hub_extra_6_11, hub_extra_6_12, hub_extra_6_13, hub_extra_6_14, hub_extra_6_15 },
    { hub_extra_7_0, hub_extra_7_1, hub_extra_7_2, hub_extra_7_3, hub_extra_7_4, hub_extra_7_5, hub_extra_7_6, hub_extra_7_7, hub_extra_7_8, hub_extra_7_9, hub_extra_7_10, hub_extra_7_11, hub_extra_7_12, hub_extra_7_13, hub_extra_7_14, hub_extra_7_15 },
    { hub_extra_8_0, hub_extra_8_1, hub_extra_8_2, hub_extra_8_3, hub_extra_8_4, hub_extra_8_5, hub_extra_8_6, hub_extra_8_7, hub_extra_8_8, hub_extra_8_9, hub_extra_8_10, hub_extra_8_11, hub_extra_8_12, hub_extra_8_13, hub_extra_8_14, hub_extra_8_15 },
    { hub_extra_9_0, hub_extra_9_1, hub_extra_9_2, hub_extra_9_3, hub_extra_9_4, hub_extra_9_5, hub_extra_9_6, hub_extra_9_7, hub_extra_9_8, hub_extra_9_9, hub_extra_9_10, hub_extra_9_11, hub_extra_9_12, hub_extra_9_13, hub_extra_9_14, hub_extra_9_15 },
    { hub_extra_10_0, hub_extra_10_1, hub_extra_10_2, hub_extra_10_3, hub_extra_10_4, hub_extra_10_5, hub_extra_10_6, hub_extra_10_7, hub_extra_10_8, hub_extra_10_9, hub_extra_10_10, hub_extra_10_11, hub_extra_10_12, hub_extra_10_13, hub_extra_10_14, hub_extra_10_15 },
    { hub_extra_11_0, hub_extra_11_1, hub_extra_11_2, hub_extra_11_3, hub_extra_11_4, hub_extra_11_5, hub_extra_11_6, hub_extra_11_7, hub_extra_11_8, hub_extra_11_9, hub_extra_11_10, hub_extra_11_11, hub_extra_11_12, hub_extra_11_13, hub_extra_11_14, hub_extra_11_15 },
    { hub_extra_12_0, hub_extra_12_1, hub_extra_12_2, hub_extra_12_3, hub_extra_12_4, hub_extra_12_5, hub_extra_12_6, hub_extra_12_7, hub_extra_12_8, hub_extra_12_9, hub_extra_12_10, hub_extra_12_11, hub_extra_12_12, hub_extra_12_13, hub_extra_12_14, hub_extra_12_15 },
    { hub_extra_13_0, hub_extra_13_1, hub_extra_13_2, hub_extra_13_3, hub_extra_13_4, hub_extra_13_5, hub_extra_13_6, hub_extra_13_7, hub_extra_13_8, hub_extra_13_9, hub_extra_13_10, hub_extra_13_11, hub_extra_13_12, hub_extra_13_13, hub_extra_13_14, hub_extra_13_15 }
};

static const UINT8 hub_extra_emotions[HUB_LAUNDRY_OBJECT_COUNT][HUB_EXTRA_VARIANT_COUNT] = {
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_SURPRISED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL },
    { HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_ANNOYED },
    { HUB_FLAVOR_EMOTION_SURPRISED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_SURPRISED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_SURPRISED, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL },
    { HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL },
    { HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL },
    { HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_ANNOYED },
    { HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_NEUTRAL },
    { HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CHEERFUL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_TIRED },
    { HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CHEERFUL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY },
    { HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_SURPRISED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_NEUTRAL }
};

static const UINT8 hub_effect_param_a[28u] = {
    PARAM_MEMORY, PARAM_INTRUSION, PARAM_CURIOSITY, PARAM_SECRECY, PARAM_REALITY, PARAM_MACHINE_BOND, PARAM_DANGER, PARAM_RESPONSIBILITY, PARAM_MEMORY, PARAM_ACCEPTANCE, PARAM_TAINT, PARAM_ORDER, PARAM_DEJA_VU, PARAM_CURIOSITY, PARAM_NORMALITY, PARAM_DOUBT, PARAM_EMPATHY, PARAM_CONNECTION, PARAM_TENSION, PARAM_CONNECTION, PARAM_JUSTICE, PARAM_ALTRUISM, PARAM_CONNECTION, PARAM_REALITY, PARAM_DEJA_VU, PARAM_ORDER, PARAM_CURIOSITY, PARAM_CURIOSITY
};
static const INT8 hub_effect_delta_a[28u] = {
    10, 10, 10, 10, -10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, -10, 5, 10, 10, -10, -5, 10, 10, 10, -10
};
static const UINT8 hub_effect_param_b[28u] = {
    PARAM_DEJA_VU, PARAM_DOUBT, PARAM_DOUBT, PARAM_DOUBT, PARAM_MACHINE_BOND, PARAM_ATTACHMENT, PARAM_TENSION, PARAM_ORDER, PARAM_ATTACHMENT, PARAM_MACHINE_BOND, PARAM_DOUBT, PARAM_RESPONSIBILITY, PARAM_MEMORY, PARAM_DOUBT, PARAM_REALITY, PARAM_INTRUSION, PARAM_RESPONSIBILITY, PARAM_NORMALITY, PARAM_NORMALITY, PARAM_CURIOSITY, PARAM_RESPONSIBILITY, PARAM_EMPATHY, PARAM_TENSION, PARAM_CONNECTION, PARAM_DOUBT, PARAM_NORMALITY, PARAM_INTERVENTION, PARAM_INTERVENTION
};
static const INT8 hub_effect_delta_b[28u] = {
    10, 10, 5, 10, 10, 5, 10, 10, 10, 5, 5, 10, 5, 10, 5, 5, 5, 5, 5, 5, 10, 5, -5, -5, 5, 5, 10, -10
};

void hub_flavor_room_extra_copy(UINT8 event_id, UINT8 extra_index, char *out, UINT8 max_len) BANKED;
UINT8 hub_flavor_room_extra_apply_effect(UINT8 event_id, UINT8 extra_index) BANKED;
UINT8 hub_flavor_room_extra_emotion(UINT8 event_id, UINT8 extra_index) BANKED;

static UINT8 hub_laundry_object_index(UINT8 event_id) {
    if (event_id < MAP_EVENT_LAUNDRY_MACHINE0 || event_id > MAP_EVENT_LAUNDRY_BACKDOOR) return 0xFFu;
    return (UINT8)(event_id - MAP_EVENT_LAUNDRY_MACHINE0);
}

UINT8 hub_flavor_extra_count(UINT8 event_id) BANKED {
    if (event_id < MAP_EVENT_LAUNDRY_MACHINE0 || event_id > MAP_EVENT_ROOM_BACKDOOR) return 0u;
    return HUB_EXTRA_VARIANT_COUNT;
}

void hub_flavor_extra_copy(UINT8 event_id, UINT8 extra_index, char *out, UINT8 max_len) BANKED {
    UINT8 obj;
    UINT8 i;
    const char *src;
    if (out == 0 || max_len == 0u) return;
    out[0] = '\0';
    if (event_id >= MAP_EVENT_ROOM_POSTER0 && event_id <= MAP_EVENT_ROOM_BACKDOOR) {
        hub_flavor_room_extra_copy(event_id, extra_index, out, max_len);
        return;
    }
    obj = hub_laundry_object_index(event_id);
    if (obj == 0xFFu || extra_index >= HUB_EXTRA_VARIANT_COUNT) return;
    src = hub_extra_texts[obj][extra_index];
    i = 0u;
    while (src[i] != '\0' && i < (UINT8)(max_len - 1u)) {
        out[i] = src[i];
        i++;
    }
    out[i] = '\0';
}

UINT8 hub_flavor_extra_emotion(UINT8 event_id, UINT8 extra_index) BANKED {
    UINT8 obj;
    if (event_id >= MAP_EVENT_ROOM_POSTER0 && event_id <= MAP_EVENT_ROOM_BACKDOOR) {
        return hub_flavor_room_extra_emotion(event_id, extra_index);
    }
    obj = hub_laundry_object_index(event_id);
    if (obj == 0xFFu || extra_index >= HUB_EXTRA_VARIANT_COUNT) return HUB_FLAVOR_EMOTION_NEUTRAL;
    return hub_extra_emotions[obj][extra_index];
}

UINT8 hub_flavor_extra_apply_effect(UINT8 event_id, UINT8 extra_index) BANKED {
    UINT8 obj;
    UINT8 effect_id;
    if (event_id >= MAP_EVENT_ROOM_POSTER0 && event_id <= MAP_EVENT_ROOM_BACKDOOR) {
        return hub_flavor_room_extra_apply_effect(event_id, extra_index);
    }
    obj = hub_laundry_object_index(event_id);
    if (obj == 0xFFu || extra_index >= 2u) return 0u;
    effect_id = (UINT8)(obj * 2u + extra_index);
    return event_parameter_apply_read(effect_id,
                                      hub_effect_param_a[effect_id], hub_effect_delta_a[effect_id],
                                      hub_effect_param_b[effect_id], hub_effect_delta_b[effect_id]);
}
