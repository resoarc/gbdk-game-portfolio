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
        default: return msg_fallback;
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
