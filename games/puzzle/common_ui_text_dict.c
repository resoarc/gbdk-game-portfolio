#pragma bank 25

#include <gb/gb.h>
#include "menu_text_dict.h"
#include "item_metadata.h"
#include "jpfont.h"

BANKREF(common_ui_text_dict_bank)

/* V017 compact UI dictionary for derived-game profiles.
 *
 * RPG item names deliberately do not live in this module. The legacy
 * menu_text_dict.c remains untouched and is linked only by PROFILE=RPG.
 * Item-name ABI functions delegate to the selected Item Metadata provider,
 * which returns WRAM-backed text in minimal profiles (V016 contract).
 */
#define UI_TEXT_BUF_COUNT 4u
#define UI_TEXT_BUF_LEN   32u
static char g_ui_text_buf[UI_TEXT_BUF_COUNT][UI_TEXT_BUF_LEN];
static UINT8 g_ui_text_buf_index;

static const char msg_item_help[] = "A=つかう B=もどる";
static const char msg_item_help_kanji[] = "A=使う B=戻る";
static const char msg_empty_usable[] = "使える道具なし";
static const char msg_target[] = "だれに つかう?";
static const char msg_no_effect[] = "こうかが ない";
static const char msg_items_title[] = "もちもの";
static const char msg_empty[] = "なにもない";
static const char msg_cannot_use[] = "そのままでは つかえない";
static const char msg_used[] = "つかった!";
static const char msg_upped[] = "あがった";
static const char msg_heal[] = "かいふく";
static const char msg_target_no_space[] = "だれにつかう？";
static const char msg_shop_item[] = "どうぐや";
static const char msg_shop_weapon[] = "ぶぐや";
static const char msg_shop_help[] = "A かう  B やめる";
static const char msg_shop_bought[] = "かった！";
static const char msg_no_money[] = "Gが たりない";
static const char msg_inn_title[] = "やどや";
static const char msg_inn_ask[] = "10Gで とまりますか";
static const char msg_inn_help[] = "A とまる  B やめる";
static const char msg_inn_healed[] = "みんな かいふくした";
static const char msg_battle_attack[] = "こうげき";
static const char msg_battle_magic[] = "まほう";
static const char msg_battle_skill[] = "とくぎ";
static const char msg_battle_defense[] = "ぼうぎょ";
static const char msg_battle_escape[] = "にげる";
static const char msg_menu_title[] = "メニュー";
static const char msg_menu_status[] = "つよさ";
static const char msg_menu_equip[] = "そうび";
static const char msg_menu_objective[] = "もくてき";
static const char msg_item_kind[] = "どうぐ";
static const char msg_astro_crop_none[] = "-";
static const char msg_astro_crop_bean[] = "まめ";
static const char msg_astro_crop_sweetbean[] = "あままめ";
static const char msg_astro_crop_bigbean[] = "おおまめ";
static const char msg_astro_crop_dreambean[] = "ゆめまめ";
static const char msg_astro_crop_starbean[] = "ほしまめ";
static const char msg_astro_trait_sweet[] = "あまさ";
static const char msg_astro_trait_size[] = "おおきさ";
static const char msg_astro_trait_vigor[] = "せいめい";
static const char msg_astro_trait_rare[] = "めずらしさ";
static const char msg_astro_rank_bad[] = "BAD";
static const char msg_astro_rank_p0[] = "+0";
static const char msg_astro_rank_p1[] = "+1";
static const char msg_astro_rank_p2[] = "+2";
static const char msg_astro_rank_good[] = "GOOD";
static const char msg_astro_rank_p3[] = "+3";
static const char msg_astro_rank_p4[] = "+4";
static const char msg_astro_rank_p5[] = "+5";
static const char msg_astro_rank_great[] = "GREAT";
static const char msg_astro_rank_p6[] = "+6";
static const char msg_astro_rank_p7[] = "+7";
static const char msg_astro_rank_p8[] = "+8";
static const char msg_astro_rank_final[] = "FINAL";
static const char msg_astro_rank_m2[] = "-2";
static const char msg_astro_rank_m3[] = "-3";
static const char msg_astro_rank_m4[] = "-4";
static const char msg_astro_rank_devil[] = "DEVIL";
static const char msg_astro_rank_m5[] = "-5";
static const char msg_astro_rank_m6[] = "-6";
static const char msg_astro_rank_m7[] = "-7";
static const char msg_astro_rank_tend[] = "T.END";
static const char msg_astro_quality_d[] = "D";
static const char msg_astro_quality_c[] = "C";
static const char msg_astro_quality_b[] = "B";
static const char msg_astro_quality_a[] = "A";
static const char msg_astro_quality_s[] = "S";
static const char msg_astro_crop_01[] = "丸ダイコン";
static const char msg_astro_crop_02[] = "風船オクラ";
static const char msg_astro_crop_03[] = "ツララ菜";
static const char msg_astro_crop_04[] = "渦ショウガ";
static const char msg_astro_crop_05[] = "羽ラディ";
static const char msg_astro_crop_06[] = "丸ズッキ";
static const char msg_astro_crop_07[] = "王冠ミョウガ";
static const char msg_astro_crop_08[] = "雫アロエ";
static const char msg_astro_crop_09[] = "爆玉カブ";
static const char msg_astro_crop_10[] = "透け菜";
static const char msg_astro_crop_11[] = "壺パプリカ";
static const char msg_astro_crop_12[] = "達磨ヤーコン";
static const char msg_astro_crop_13[] = "笑い菜";
static const char msg_astro_crop_14[] = "網マクワ";
static const char msg_astro_crop_15[] = "ドリル芋";
static const char msg_astro_crop_16[] = "ヒヨコ実";
static const char msg_astro_crop_17[] = "雪玉アザミ";
static const char msg_astro_crop_18[] = "ロウソク穂";
static const char msg_astro_crop_19[] = "仮面ウリ";
static const char msg_astro_crop_20[] = "太鼓マメ";
static const char msg_astro_crop_21[] = "砲丸スモモ";
static const char msg_astro_crop_22[] = "火吹き菜";
static const char msg_astro_crop_23[] = "粒グミ";
static const char msg_astro_crop_24[] = "大風呂敷";
static const char msg_astro_crop_25[] = "針ネギ";
static const char msg_astro_crop_26[] = "百枚竜果";
static const char msg_astro_crop_27[] = "兜ウド";
static const char msg_astro_crop_28[] = "踊りモロヘ";
static const char msg_astro_crop_29[] = "櫓ヘチマ";
static const char msg_astro_crop_30[] = "化石キノコ";
static const char msg_astro_crop_31[] = "階段ケール";
static const char msg_astro_crop_32[] = "鼻つまみ";
static const char msg_astro_crop_33[] = "鈴ホオズキ";
static const char msg_astro_crop_34[] = "白ドレス葱";
static const char msg_astro_crop_35[] = "万華シソ";
static const char msg_astro_crop_36[] = "畑のヌシ";
static const char msg_fallback[] = "";

static const char *common_ui_message_source(UINT8 msg_id) {
    switch (msg_id) {
        case MENU_DICT_MSG_ITEM_HELP: return msg_item_help;
        case MENU_DICT_MSG_ITEM_HELP_KANJI: return msg_item_help_kanji;
        case MENU_DICT_MSG_EMPTY_USABLE: return msg_empty_usable;
        case MENU_DICT_MSG_TARGET: return msg_target;
        case MENU_DICT_MSG_NO_EFFECT: return msg_no_effect;
        case MENU_DICT_MSG_ITEMS_TITLE: return msg_items_title;
        case MENU_DICT_MSG_EMPTY: return msg_empty;
        case MENU_DICT_MSG_CANNOT_USE: return msg_cannot_use;
        case MENU_DICT_MSG_USED: return msg_used;
        case MENU_DICT_MSG_UPPED: return msg_upped;
        case MENU_DICT_MSG_HEAL: return msg_heal;
        case MENU_DICT_MSG_TARGET_NO_SPACE: return msg_target_no_space;
        case MENU_DICT_MSG_SHOP_ITEM: return msg_shop_item;
        case MENU_DICT_MSG_SHOP_WEAPON: return msg_shop_weapon;
        case MENU_DICT_MSG_SHOP_HELP: return msg_shop_help;
        case MENU_DICT_MSG_SHOP_BOUGHT: return msg_shop_bought;
        case MENU_DICT_MSG_NO_MONEY: return msg_no_money;
        case MENU_DICT_MSG_INN_TITLE: return msg_inn_title;
        case MENU_DICT_MSG_INN_ASK: return msg_inn_ask;
        case MENU_DICT_MSG_INN_HELP: return msg_inn_help;
        case MENU_DICT_MSG_INN_HEALED: return msg_inn_healed;
        case MENU_DICT_MSG_BATTLE_ATTACK: return msg_battle_attack;
        case MENU_DICT_MSG_BATTLE_MAGIC: return msg_battle_magic;
        case MENU_DICT_MSG_BATTLE_SKILL: return msg_battle_skill;
        case MENU_DICT_MSG_BATTLE_DEFENSE: return msg_battle_defense;
        case MENU_DICT_MSG_BATTLE_ESCAPE: return msg_battle_escape;
        case MENU_DICT_MSG_MENU_TITLE: return msg_menu_title;
        case MENU_DICT_MSG_MENU_STATUS: return msg_menu_status;
        case MENU_DICT_MSG_MENU_EQUIP: return msg_menu_equip;
        case MENU_DICT_MSG_MENU_OBJECTIVE: return msg_menu_objective;
        case MENU_DICT_MSG_ITEM_KIND: return msg_item_kind;
        case MENU_DICT_MSG_ASTRO_CROP_NONE: return msg_astro_crop_none;
        case MENU_DICT_MSG_ASTRO_CROP_BEAN: return msg_astro_crop_bean;
        case MENU_DICT_MSG_ASTRO_CROP_SWEETBEAN: return msg_astro_crop_sweetbean;
        case MENU_DICT_MSG_ASTRO_CROP_BIGBEAN: return msg_astro_crop_bigbean;
        case MENU_DICT_MSG_ASTRO_CROP_DREAMBEAN: return msg_astro_crop_dreambean;
        case MENU_DICT_MSG_ASTRO_CROP_STARBEAN: return msg_astro_crop_starbean;
        case MENU_DICT_MSG_ASTRO_TRAIT_SWEET: return msg_astro_trait_sweet;
        case MENU_DICT_MSG_ASTRO_TRAIT_SIZE: return msg_astro_trait_size;
        case MENU_DICT_MSG_ASTRO_TRAIT_VIGOR: return msg_astro_trait_vigor;
        case MENU_DICT_MSG_ASTRO_TRAIT_RARE: return msg_astro_trait_rare;
        case MENU_DICT_MSG_ASTRO_RANK_BAD: return msg_astro_rank_bad;
        case MENU_DICT_MSG_ASTRO_RANK_P0: return msg_astro_rank_p0;
        case MENU_DICT_MSG_ASTRO_RANK_P1: return msg_astro_rank_p1;
        case MENU_DICT_MSG_ASTRO_RANK_P2: return msg_astro_rank_p2;
        case MENU_DICT_MSG_ASTRO_RANK_GOOD: return msg_astro_rank_good;
        case MENU_DICT_MSG_ASTRO_RANK_P3: return msg_astro_rank_p3;
        case MENU_DICT_MSG_ASTRO_RANK_P4: return msg_astro_rank_p4;
        case MENU_DICT_MSG_ASTRO_RANK_P5: return msg_astro_rank_p5;
        case MENU_DICT_MSG_ASTRO_RANK_GREAT: return msg_astro_rank_great;
        case MENU_DICT_MSG_ASTRO_RANK_P6: return msg_astro_rank_p6;
        case MENU_DICT_MSG_ASTRO_RANK_P7: return msg_astro_rank_p7;
        case MENU_DICT_MSG_ASTRO_RANK_P8: return msg_astro_rank_p8;
        case MENU_DICT_MSG_ASTRO_RANK_FINAL: return msg_astro_rank_final;
        case MENU_DICT_MSG_ASTRO_RANK_M2: return msg_astro_rank_m2;
        case MENU_DICT_MSG_ASTRO_RANK_M3: return msg_astro_rank_m3;
        case MENU_DICT_MSG_ASTRO_RANK_M4: return msg_astro_rank_m4;
        case MENU_DICT_MSG_ASTRO_RANK_DEVIL: return msg_astro_rank_devil;
        case MENU_DICT_MSG_ASTRO_RANK_M5: return msg_astro_rank_m5;
        case MENU_DICT_MSG_ASTRO_RANK_M6: return msg_astro_rank_m6;
        case MENU_DICT_MSG_ASTRO_RANK_M7: return msg_astro_rank_m7;
        case MENU_DICT_MSG_ASTRO_RANK_TEND: return msg_astro_rank_tend;
        case MENU_DICT_MSG_ASTRO_QUALITY_D: return msg_astro_quality_d;
        case MENU_DICT_MSG_ASTRO_QUALITY_C: return msg_astro_quality_c;
        case MENU_DICT_MSG_ASTRO_QUALITY_B: return msg_astro_quality_b;
        case MENU_DICT_MSG_ASTRO_QUALITY_A: return msg_astro_quality_a;
        case MENU_DICT_MSG_ASTRO_QUALITY_S: return msg_astro_quality_s;
        default: return msg_fallback;
    }
}

static const char *common_ui_astro_crop_source(UINT8 crop_id) {
    switch(crop_id) {
        case 1u: return msg_astro_crop_01;
        case 2u: return msg_astro_crop_02;
        case 3u: return msg_astro_crop_03;
        case 4u: return msg_astro_crop_04;
        case 5u: return msg_astro_crop_05;
        case 6u: return msg_astro_crop_06;
        case 7u: return msg_astro_crop_07;
        case 8u: return msg_astro_crop_08;
        case 9u: return msg_astro_crop_09;
        case 10u: return msg_astro_crop_10;
        case 11u: return msg_astro_crop_11;
        case 12u: return msg_astro_crop_12;
        case 13u: return msg_astro_crop_13;
        case 14u: return msg_astro_crop_14;
        case 15u: return msg_astro_crop_15;
        case 16u: return msg_astro_crop_16;
        case 17u: return msg_astro_crop_17;
        case 18u: return msg_astro_crop_18;
        case 19u: return msg_astro_crop_19;
        case 20u: return msg_astro_crop_20;
        case 21u: return msg_astro_crop_21;
        case 22u: return msg_astro_crop_22;
        case 23u: return msg_astro_crop_23;
        case 24u: return msg_astro_crop_24;
        case 25u: return msg_astro_crop_25;
        case 26u: return msg_astro_crop_26;
        case 27u: return msg_astro_crop_27;
        case 28u: return msg_astro_crop_28;
        case 29u: return msg_astro_crop_29;
        case 30u: return msg_astro_crop_30;
        case 31u: return msg_astro_crop_31;
        case 32u: return msg_astro_crop_32;
        case 33u: return msg_astro_crop_33;
        case 34u: return msg_astro_crop_34;
        case 35u: return msg_astro_crop_35;
        case 36u: return msg_astro_crop_36;
        default: return msg_astro_crop_none;
    }
}

static const char *common_ui_copy_to_wram(const char *src) {
    UINT8 i;
    UINT8 slot;
    char *dst;
    slot = g_ui_text_buf_index;
    g_ui_text_buf_index = (UINT8)((g_ui_text_buf_index + 1u) & (UI_TEXT_BUF_COUNT - 1u));
    dst = g_ui_text_buf[slot];
    i = 0u;
    while (src != 0 && *src != '\0' && i < (UINT8)(UI_TEXT_BUF_LEN - 1u)) {
        dst[i++] = *src++;
    }
    dst[i] = '\0';
    return dst;
}

const char *menu_dict_item_name(UINT8 item_id) BANKED {
    return item_metadata_name(item_id);
}

const char *menu_dict_item_short_name(UINT8 item_id) BANKED {
    return item_metadata_short_name(item_id);
}

const char *menu_dict_message(UINT8 msg_id) BANKED {
    return common_ui_copy_to_wram(common_ui_message_source(msg_id));
}

const char *menu_dict_astro_crop_name(UINT8 crop_id) BANKED {
    return common_ui_copy_to_wram(common_ui_astro_crop_source(crop_id));
}

void menu_dict_put_item_name(UINT8 x, UINT8 y, UINT8 width, UINT8 item_id) BANKED {
    item_metadata_put_name(x, y, width, item_id);
}

void menu_dict_put_item_short_name(UINT8 x, UINT8 y, UINT8 width, UINT8 item_id) BANKED {
    item_metadata_put_short_name(x, y, width, item_id);
}

void menu_dict_put_message(UINT8 x, UINT8 y, UINT8 width, UINT8 msg_id) BANKED {
    const char *text;
    text = common_ui_copy_to_wram(common_ui_message_source(msg_id));
    jp_bkg_clear_area(x, y, width, 1u);
    jp_put_bkg_text(x, y, text);
}
