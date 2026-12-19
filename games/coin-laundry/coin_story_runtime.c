#pragma bank 61

#include <gb/gb.h>
#include "coin_story_runtime.h"
#include "coin_story_lore.h"
#include "coin_ending_credits.h"
#include "field_feature_runtime.h"
#include "dialogue_portrait_runtime.h"
#include "event_script_runtime.h"
#include "event_parameter_runtime.h"
#include "save_runtime.h"
#include "save_bridge_runtime.h"
#include "inventory.h"

/* V042: the previously unused editor-flag bytes 80..86 are already serialized
 * by SaveSnapshot. Keep the format unchanged for V040/V041 saves.
 * These bytes are raw state counters, never passed through the boolean flag API.
 */
extern UINT8 event_editor_flags[];
extern SaveSnapshot save_snapshot_work;
#define STORY_DAY        event_editor_flags[80u]
#define STORY_WORK_MASK  event_editor_flags[81u]
#define STORY_PHASE      event_editor_flags[82u]
#define STORY_SF         event_editor_flags[83u]
#define STORY_HORROR     event_editor_flags[84u]
#define STORY_FANTASY    event_editor_flags[85u]
#define STORY_ENDING     event_editor_flags[86u]
/* Existing save format already stores 128 editor-flag bytes. Reserve unused slots. */
#define STORY_B_CANCELS  event_editor_flags[87u]
#define STORY_ROUTE      event_editor_flags[88u]

#define STORY_FINAL_DAY  10u
#define STORY_PHASE_WORK 0u
#define STORY_PHASE_BED  1u
#define STORY_PHASE_END  2u
#define STORY_END_REALITY 1u
#define STORY_END_SF 2u
#define STORY_END_HORROR 3u
#define STORY_END_FANTASY 4u
#define STORY_END_CROSSROADS 5u
#define STORY_END_TRUTH 6u
#define STORY_ROUTE_NEUTRAL 0u
#define STORY_ROUTE_SF 1u
#define STORY_ROUTE_HORROR 2u
#define STORY_ROUTE_FANTASY 3u
#define STORY_B_ALL_DAYS 10u

/* Text pointers live in ROM bank 61; dialogue code executes in bank 62.
 * Copy to the common WRAM before crossing banks, otherwise glyphs corrupt.
 * 0..95 holds long story pages, 96..127 holds a second choice label.
 */
static char coin_story_text_wram[128u];

static void coin_story_copy_to_wram(char *out, const char *text, UINT8 limit) {
    UINT8 i = 0u;
    if (text == 0 || limit == 0u) return;
    while (text[i] && i < (UINT8)(limit - 1u)) {
        out[i] = text[i];
        i++;
    }
    out[i] = '\0';
}
static void coin_story_show(UINT8 face_id, const char *text) {
    coin_story_copy_to_wram(coin_story_text_wram, text, 96u);
    dialogue_portrait_show(face_id, coin_story_text_wram);
}
static UINT8 coin_story_choose_result(UINT8 face_id, const char *first, const char *second) {
    coin_story_copy_to_wram(coin_story_text_wram, first, 32u);
    coin_story_copy_to_wram(coin_story_text_wram + 96u, second, 32u);
    return dialogue_portrait_choose_result(face_id, coin_story_text_wram, coin_story_text_wram + 96u);
}
static UINT8 coin_story_choose(UINT8 face_id, const char *first, const char *second) {
    return (UINT8)(coin_story_choose_result(face_id,first,second) == 1u);
}
/* ROM 56 prose to common WRAM; bank 62 draws only this stable buffer. */
static void coin_story_show_lore(UINT8 face, UINT8 topic, UINT8 route, UINT8 day) {
    coin_story_lore_copy(topic, route, day, coin_story_text_wram, 96u);
    dialogue_portrait_show(face, coin_story_text_wram);
}
static UINT8 coin_story_choose_with_lore(UINT8 face, const char *first,
                                         UINT8 topic, UINT8 route, UINT8 day) {
    coin_story_copy_to_wram(coin_story_text_wram, first, 32u);
    coin_story_lore_copy(topic, route, day, coin_story_text_wram + 96u, 32u);
    return dialogue_portrait_choose_result(face, coin_story_text_wram,
                                          coin_story_text_wram + 96u);
}

/* A scene is at most three rows of nine kana each, matching portrait VRAM. */
static const char * const work_messages[6u] = {
    "せんざいを\nたしかめた。",
    "こぜにをかぞえて\nほきゅうした。",
    "ふぃるたーの\nほこりをとった。",
    "どあのふちを\nふきあげた。",
    "きかいのうらを\nそうじした。",
    "さいごにおとを\nたしかめた。"
};
static const char * const anomalies[STORY_FINAL_DAY] = {
    "たたんだはずの\nたおるがひとつ\nおおい。",
    "まだこないあすの\nてんけんひょうが\nおいてある。",
    "だれもいないのに\nぬれたふくから\nなまえをよばれた。",
    "せんたくのあわに\nちいさなほしが\nまたたいた。",
    "みらいのじぶんが\nきかいのなかで\nてをふっている。",
    "どあのむこうに\nもうひとりの\nじぶんがいる。",
    "ぬれたそでから\nこもれびのもりが\nのぞいている。",
    "まだないまちが\nどらむのなかで\nまわっている。",
    "かべにのびた\nかげだけが\nあるいている。",
    "あわのむこうに\nちいさなくにの\nもんがひらいた。"
};
static const char * const investigation[STORY_FINAL_DAY] = {
    "まいにちのことを\nかきとめておこう。",
    "ちずにないひづけ\nだけがよめた。",
    "よぶこえに\nこたえたら\nみずがつめたい。",
    "あわのほしが\nゆびにひとつ\nおちてきた。",
    "きかいのむこうの\nわたしが\nいきをあわせた。",
    "あしあとが\nわたしよりさきに\nあるいていく。",
    "てのひらに\nみどりのかぜが\nのこっていた。",
    "みらいのひとが\nわたしのなまえを\nしっていた。",
    "かげはわたしに\nいっしょにこいと\nささやいた。",
    "あわのむこうで\nおうさまが\nあたまをさげた。"
};
static const char * const practical[STORY_FINAL_DAY] = {
    "かずをあわせて\nきろくしよう。",
    "ふるいでんぴょう\nだったのかも。",
    "おとをしらべて\nしごとにもどる。",
    "せんざいのあわを\nよくながした。",
    "きかいのはんしゃ\nかもしれない。",
    "どあのかぎを\nたしかめた。",
    "まどをあけて\nくうきをかえた。",
    "かんしきろくに\nのこしておこう。",
    "でんきのかげを\nたしかめた。",
    "しごとがおわり\nどあをしめた。"
};
static const char * const story_choice_probe[STORY_FINAL_DAY] = {
    "かずをみる",
    "ひづけをみる",
    "こえにこたえる",
    "ほしをひろう",
    "てをふりかえす",
    "あとをおう",
    "そでにふれる",
    "まちをたずねる",
    "かげをよぶ",
    "もんへはいる"
};
static const char * const story_choice_real[STORY_FINAL_DAY] = {
    "きろくする",
    "しまっておく",
    "きかいをみる",
    "あわをながす",
    "でんげんをきる",
    "どあをしめる",
    "あらいなおす",
    "てんけんする",
    "あかりをつける",
    "みせにもどる"
};
/* When reality was consistently chosen, late anomalies remain plausible. */
static const char * const anomalies_grounded[6u] = {
    "こわれたでんきが\nまどにふしぎな\nひかりをうつす。",
    "がらすのすみに\nじぶんのかげが\nふたつみえる。",
    "ぬれたふくから\nくさのにおいが\nしてきた。",
    "てんけんらんに\nしらないしるし。\nだれのものかな。",
    "よるのあかりで\nかげがながく\nのびている。",
    "あわがふわりと\nみせいっぱいに\nひろがった。"
};
static const char * const route_anomalies[3u][6u] = {
  {
    "どらむのなかに\nあすのわたしが\nたっている。",
    "みらいのひょうが\nきょうのしごとを\nしっている。",
    "みえないでんぱが\nくつしたのなかを\nながれていく。",
    "まだないまちへ\nしろいひかりの\nせんがつづく。",
    "とけいがぜんぶ\nあしたをさして\nうごかない。",
    "せんたくきのむこう\nきのうとあすが\nつながった。"
  },
  {
    "からのどらむから\nだれかのいきが\nきこえてくる。",
    "しめたはずの\nどあのうらに\nあしあとがある。",
    "ぬれたてがみは\nいなくなったひとの\nなまえだった。",
    "よるのろくおんに\nしらないこえが\nまざっている。",
    "わたしのかげが\nわたしよりさきに\nてをふった。",
    "まわるどらむに\nだれもいない\nかおがうつる。"
  },
  {
    "あわにまざった\nちいさなようせいが\nあくびをした。",
    "ぬれたまんとが\nかぜもないのに\nそらへうかぶ。",
    "そでのむこうに\nひかるもりへの\nみちができた。",
    "このみせのゆかに\nほしのちずが\nひろがった。",
    "かげのかわりに\nきんのしっぽが\nおどっている。",
    "あわのしろいもん\nむこうでおうさまが\nまっている。"
  }
};
static const char * const route_answers[3u][6u] = {
  {
    "あすのわたしは\nこのひをすでに\nしっている。",
    "いっぷんさきの\nきろくがほんもの\nだった。",
    "わたしのこえで\nでんぱがこたえる\nようになった。",
    "まちのじこくは\nいまよりずっと\nさきだった。",
    "とけいをとめて\nあすをえらぶのは\nわたしだ。",
    "きかいのとびらを\nひらけばみらいが\nまっている。"
  },
  {
    "そのひとはまだ\nみせをでられずに\nいるらしい。",
    "あしあとだけが\nぬれたゆかから\nきえていった。",
    "なまえをよぶと\nかべのむこうが\nなきはじめた。",
    "ろくおんをとめる\nそれでもこえは\nつづいている。",
    "かげはわたしの\nしらないきおくを\nもっていた。",
    "こわくてもここで\nだれかのなまえを\nよびかえす。"
  },
  {
    "ようせいはそっと\nわたしのてへ\nほしをおいた。",
    "まんとのうらに\nちいさなおしろが\nぬわれていた。",
    "もりのこえが\nこのみせのなを\nおぼえている。",
    "ちずのまんなかに\nわたしのいえが\nかいてある。",
    "しっぽをたどる\nおしろのかぎが\nみつかった。",
    "あたらしいくにで\nせんたくやさんが\nひつようらしい。"
  }
};
static const char * const route_choices[3u][6u] = {
  {
    "じかんをきく",
    "きろくをよむ",
    "でんぱをおう",
    "まちへすすむ",
    "とけいをさわる",
    "あすへいく"
  },
  {
    "こえをきく",
    "あしあとをおう",
    "なまえをよぶ",
    "ろくおんをきく",
    "かげをつかむ",
    "かおをみる"
  },
  {
    "ようせいをよぶ",
    "まんとをひらく",
    "もりへすすむ",
    "ちずをひらく",
    "しっぽをおう",
    "おしろへいく"
  }
};
static const char * const true_clues[STORY_FINAL_DAY] = {
  "たおるのすみに\nあたらしいぬいめ\nひとつだけ。",
  "てんけんひょうの\nひづけはあとから\nかかれていた。",
  "どらむのうらに\nちいさなすぴーか\nみつけた。",
  "まどのそとには\nひかりをうつす\nはこがある。",
  "にせもののかお\nがらすのうらから\nうつっていた。",
  "きかいのうらに\nみしらぬけーぶる\nつながっていた。",
  "ぬれたそでから\nみせのかぎが\nでてきた。",
  "でんぴょうのすみ\nかいしゃのはんこ\nおしてある。",
  "このみせをかう\nけいかくしょだけ\nのこっていた。",
  "しゅうりやさんも\nおなじかいしゃの\nひとだった。"
};
static const char * const truth_pages[5u] = {
  "ぜんぶのふしぎは\nこのみせをつぶす\nためのしかけ。",
  "かいはつがいしゃ\nしゅうりやさんと\nてをくんでいた。",
  "しごとのきろくを\nひとつずつならべ\nしょうこにした。",
  "みせをまもるのは\nゆめでもまほうでも\nないわたし。",
  "またあしたから\nふつうのせんたくが\nはじまる。"
};
static const char * const route_final[3u][2u] = {
  {"あしたのまちは\nきのうのわたしを\nよんでいた。", "みらいをつくる\nちいさなてが\nここにある。"},
  {"いなくなったこえ\nそれはこのみせの\nさいごのきゃく。", "こわくてもわたし\nそのなまえだけは\nわすれない。"},
  {"ちいさなおうこく\nきょうからわたしも\nそこのひと。", "まほうのあわで\nみんなのきもちを\nあらっていこう。"}
};

/* Choice themes: prologue, SF / HORROR / FANTASY repeated three times. */
static UINT8 coin_story_theme(UINT8 day) {
    if (day == 0u) return 0u;
    return (UINT8)(((day - 1u) % 3u) + 1u);
}
static UINT8 story_count_bits(UINT8 value) {
    UINT8 n = 0u;
    while (value) { n = (UINT8)(n + (value & 1u)); value >>= 1u; }
    return n;
}
static UINT8 story_is_today_machine(UINT8 machine) {
    /* Three machines every day, alternating rows to rotate the workload. */
    return (UINT8)((machine & 1u) == (STORY_DAY & 1u));
}
static UINT8 story_choice_theme_score(void) {
    UINT8 total = (UINT8)(STORY_SF + STORY_HORROR + STORY_FANTASY);
    UINT8 count_high = (UINT8)((STORY_SF >= 2u) + (STORY_HORROR >= 2u) + (STORY_FANTASY >= 2u));
    /* Unlike selecting the second A option, cancelling all ten days
     * means refusing the framing of EVERY decision. This is the real secret. */
    if (STORY_B_CANCELS == STORY_B_ALL_DAYS) return STORY_END_TRUTH;
    if (total < 3u) return STORY_END_REALITY;
    if (STORY_ROUTE >= STORY_ROUTE_SF && STORY_ROUTE <= STORY_ROUTE_FANTASY && total >= 3u)
        return (UINT8)(STORY_ROUTE + 1u);
    if (count_high >= 2u) return STORY_END_CROSSROADS;
    if (STORY_SF >= STORY_HORROR && STORY_SF >= STORY_FANTASY) return STORY_END_SF;
    if (STORY_HORROR >= STORY_FANTASY) return STORY_END_HORROR;
    return STORY_END_FANTASY;
}
static const char * const ending_names[5u] = {
    "いつものまち\nまたあしたも\nこのみせで。",
    "せんたくきから\nみらいのまちへ\nしごとにいこう。",
    "くらいどらむは\nわたしのこえを\nおぼえている。",
    "あわのむこうの\nまほうのくにで\nあさをむかえる。",
    "いくつものそら\nみんなのせかいが\nここでまわる。"
};
static const char * const ending_post[5u] = {
    "ふつうのまいにち\nそれがわたしの\nえらんだみち。",
    "あしたのせんたく\nきょうのわたしが\nまもっていく。",
    "それでもここで\nだれかのふくを\nあらいつづける。",
    "ふしぎなみずで\nみんなのきおくを\nあらってあげる。",
    "こわさもゆめも\nちがうあしたも\nひきうけていく。"
};
static void coin_story_show_ending(void) {
    UINT8 ending = STORY_ENDING;
    UINT8 i;
    if (ending < STORY_END_REALITY || ending > STORY_END_TRUTH) return;
    if (ending == STORY_END_TRUTH) {
        for (i = 0u; i < 5u; i++)
            coin_story_show((UINT8)((i & 1u) ? 13u : 14u), truth_pages[i]);
    } else {
        if (ending >= STORY_END_SF && ending <= STORY_END_FANTASY) {
            for (i = 0u; i < 2u; i++)
                coin_story_show((UINT8)((i & 1u) ? 13u : 14u),
                                route_final[(UINT8)(ending - STORY_END_SF)][i]);
        }
        coin_story_show(14u, ending_names[(UINT8)(ending - 1u)]);
        coin_story_show(13u, ending_post[(UINT8)(ending - 1u)]);
    }
    /* One end roll for all six endings, including the hidden reality truth. */
    coin_ending_credits_play(ending);
}
/* Short echo of the accumulated worldview, only once after selected workdays.
 * Existing daily anomalies still follow their authored chronology. */
static const char * const story_route_echo[5u] = {
    "しごとのてじゅん\nきょうもかわらず\nおわっていく。",
    "またあのひかりが\nきかいのむこうで\nまたたいている。",
    "あのこえはまだ\nここにいるのかも\nしれない。",
    "このみせのどこか\nみしらぬもりの\nかぜがふいてる。",
    "いろんなせかいの\nおとがかさなって\nきこえてくる。"
};
static UINT8 story_current_echo(void) {
    UINT8 total = (UINT8)(STORY_SF + STORY_HORROR + STORY_FANTASY);
    if (total < 2u) return 0u;
    if ((UINT8)((STORY_SF >= 2u) + (STORY_HORROR >= 2u) + (STORY_FANTASY >= 2u)) >= 2u)
        return 4u;
    if (STORY_SF >= STORY_HORROR && STORY_SF >= STORY_FANTASY) return 1u;
    if (STORY_HORROR >= STORY_FANTASY) return 2u;
    return 3u;
}
static void coin_story_reveal(UINT8 day) {
    UINT8 choice, theme;
    UINT8 accumulated = (UINT8)(STORY_SF + STORY_HORROR + STORY_FANTASY);
    UINT8 routed = (UINT8)(day >= 4u && STORY_ROUTE >= STORY_ROUTE_SF &&
                          STORY_ROUTE <= STORY_ROUTE_FANTASY);
    UINT8 route_index = routed ? (UINT8)(STORY_ROUTE - 1u) : 0u;
    if (routed) {
        coin_story_show(14u, route_anomalies[route_index][(UINT8)(day - 4u)]);
        coin_story_show_lore(13u, LORE_ROUTE_PRESSURE, STORY_ROUTE, (UINT8)(day - 4u));
    } else if (day >= 4u && accumulated < 2u) {
        coin_story_show(14u, anomalies_grounded[(UINT8)(day - 4u)]);
    } else {
        coin_story_show(14u, anomalies[day]);
    }
    if (day < 4u) coin_story_show_lore(13u, LORE_EARLY, 0u, day);
    if (day == 5u || day == 8u)
        coin_story_show(13u, story_route_echo[story_current_echo()]);

    if (routed) {
        choice = coin_story_choose_with_lore(14u,
                     route_choices[route_index][(UINT8)(day - 4u)],
                     LORE_ROUTE_LOWER, STORY_ROUTE, (UINT8)(day - 4u));
    } else {
        choice = coin_story_choose_result(14u, story_choice_probe[day], story_choice_real[day]);
    }

    if (choice == 2u) {
        /* No choice was made. This is not equivalent to selecting the
         * practical item with A. Only the daily work prompt counts. */
        if (STORY_B_CANCELS < STORY_B_ALL_DAYS) STORY_B_CANCELS++;
        coin_story_show(1u, practical[day]);
        coin_story_show(13u, true_clues[day]);
        coin_story_show_lore(12u, LORE_B_ECHO, 0u, day);
        return;
    }
    if (choice == 1u) {
        theme = routed ? STORY_ROUTE : coin_story_theme(day);
        /* Early choices select a coherent genre; after day four it stays put.
         * If all early clues were declined, the first later investigation
         * selects a route without altering older save files. */
        if (theme && (day <= 3u || STORY_ROUTE == STORY_ROUTE_NEUTRAL))
            STORY_ROUTE = theme;
        if (theme == STORY_ROUTE_SF && STORY_SF < 100u) STORY_SF++;
        if (theme == STORY_ROUTE_HORROR && STORY_HORROR < 100u) STORY_HORROR++;
        if (theme == STORY_ROUTE_FANTASY && STORY_FANTASY < 100u) STORY_FANTASY++;
        if (routed) {
            coin_story_show(12u, route_answers[route_index][(UINT8)(day - 4u)]);
            coin_story_show_lore(13u, LORE_ROUTE_PROBE, STORY_ROUTE, (UINT8)(day - 4u));
        } else {
            coin_story_show(12u, investigation[day]);
        }
    } else {
        coin_story_show(1u, practical[day]);
        if (routed)
            coin_story_show_lore(13u, LORE_ROUTE_CAUTION, STORY_ROUTE, (UINT8)(day - 4u));
        else
            coin_story_show_lore(1u, LORE_REAL_AFTER, 0u, day);
    }
}
UINT8 coin_story_machine_work(UINT8 event_id) BANKED {
    UINT8 m, bit;
    if (event_id < MAP_EVENT_LAUNDRY_MACHINE0 || event_id > MAP_EVENT_LAUNDRY_MACHINE5) return 0u;
    if (STORY_PHASE == STORY_PHASE_END || STORY_DAY >= STORY_FINAL_DAY) return 0u;
    m = (UINT8)(event_id - MAP_EVENT_LAUNDRY_MACHINE0);
    if (!story_is_today_machine(m)) return 0u; /* other machines retain existing N flavor dialogue */
    bit = (UINT8)(1u << m);
    if (STORY_WORK_MASK & bit) return 0u; /* repeat inspection uses normal fixed flavor */
    if (STORY_PHASE != STORY_PHASE_WORK) {
        coin_story_show(1u, "きょうのしごとは\nもうおわった。");
        return 1u;
    }
    if (STORY_WORK_MASK == 0u) {
        coin_story_show(1u, "きょうは3だい\nてんけんしよう。");
        coin_story_show_lore(7u, LORE_MORNING, 0u, STORY_DAY);
    }
    coin_story_show(1u, work_messages[m]);
    STORY_WORK_MASK |= bit; /* once per machine per day, including across saves */
    inventory_add_money(100u);
    if (story_count_bits(STORY_WORK_MASK) >= 3u) {
        STORY_PHASE = STORY_PHASE_BED;
        coin_story_show(7u, "きょうのしごとは\nおわった。\nでも、なにかへん。");
        coin_story_reveal(STORY_DAY);
    }
    return 1u;
}
UINT8 coin_story_bed_interact(void) BANKED {
    UINT8 select;
    if (STORY_PHASE == STORY_PHASE_END || STORY_DAY >= STORY_FINAL_DAY) {
        coin_story_show_ending();
        return 1u;
    }
    if (STORY_PHASE == STORY_PHASE_WORK) {
        /* Accessible save point in the playable hubs, without overwriting slots. */
        coin_story_show(1u, "しごとのつづきが\nまだある。");
        select = coin_story_choose(1u, "せーぶする", "もどる");
        if (select) {
            save_bridge_build_snapshot(&save_snapshot_work);
            save_runtime_save_select(&save_snapshot_work);
        }
        return 1u;
    }
    select = coin_story_choose(9u, "ねむる", "もうすこし");
    if (!select) return 1u;
    /* One diary page when ending a day. Fixed room-flavor is unchanged. */
    if (STORY_DAY >= 4u && STORY_ROUTE >= STORY_ROUTE_SF &&
        STORY_ROUTE <= STORY_ROUTE_FANTASY)
        coin_story_show_lore(9u, LORE_ROUTE_NIGHT, STORY_ROUTE, (UINT8)(STORY_DAY - 4u));
    else
        coin_story_show_lore(9u, LORE_REAL_NIGHT, 0u, STORY_DAY);
    STORY_DAY++;
    STORY_WORK_MASK = 0u;
    if (STORY_DAY >= STORY_FINAL_DAY) {
        STORY_ENDING = story_choice_theme_score();
        STORY_PHASE = STORY_PHASE_END;
        coin_story_show_ending();
    } else {
        STORY_PHASE = STORY_PHASE_WORK;
        coin_story_show(7u, "あさがきた。\nきょうもみせへ\nいこう。");
    }
    /* Uses the pre-existing save-slot selection; no slot is overwritten silently. */
    save_bridge_build_snapshot(&save_snapshot_work);
    save_runtime_save_select(&save_snapshot_work);
    return 1u;
}
