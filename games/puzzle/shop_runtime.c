#pragma bank 58

#include <gb/gb.h>
#include <gb/hardware.h>
#include "shop_runtime.h"
#include "jpfont.h"
#include "menu_text_dict.h"
#include "item_metadata.h"
#include "audio.h"
#include "inventory.h"
#include "party_runtime.h"
#include "field_feature_runtime.h"
#include "messages.h"
#include "ui_icons.h"

BANKREF(shop_runtime_bank)
extern UINT8 current_area;

static void shop_audio_pump(void) {
    /* rpg450: keep BGM alive while shop/menu BG windows redraw. */
    audio_update();
}

#ifndef VBK_TILES
#define VBK_TILES 0u
#endif
#ifndef VBK_ATTRIBUTES
#define VBK_ATTRIBUTES 1u
#endif

static UINT8 shop_attr_row[20u];

static void shop_attr_rect0(UINT8 x, UINT8 y, UINT8 w, UINT8 h) {
    UINT8 i;
    UINT8 yy;
    if (w == 0u || h == 0u) return;
    if (w > 20u) w = 20u;
    for (i = 0u; i < w; i++) shop_attr_row[i] = 0u;
    VBK_REG = VBK_ATTRIBUTES;
    for (yy = 0u; yy < h; yy++) {
        set_bkg_tiles(x, (UINT8)(y + yy), w, 1u, shop_attr_row);
    }
    VBK_REG = VBK_TILES;
}

static UINT8 shop_town_pot_opened;

#define SHOP_ITEM_COUNT 6u

static const UINT8 item_shop_ids[SHOP_ITEM_COUNT] = {
    ITEM_HERB, ITEM_POTION, ITEM_NAGAI_TEA, ITEM_MANA_HERB, ITEM_ANTIDOTE, ITEM_TENT
};
static const UINT16 item_shop_prices[SHOP_ITEM_COUNT] = {8u, 20u, 55u, 30u, 8u, 95u};
static const UINT8 equip_shop_ids[SHOP_ITEM_COUNT] = {
    ITEM_IRON_SWORD, ITEM_LEATHER_ARMOR, ITEM_LONG_BOW, ITEM_OAK_STAFF, ITEM_CHARM, ITEM_FEATHER
};
static const UINT16 equip_shop_prices[SHOP_ITEM_COUNT] = {60u, 45u, 90u, 70u, 25u, 45u};
static const UINT8 strong_item_shop_ids[SHOP_ITEM_COUNT] = {
    ITEM_HIGH_POTION, ITEM_NAGAI_TEA, ITEM_MANA_BOTTLE, ITEM_REVIVE_STONE, ITEM_PANACEA, ITEM_RETURN_FEATHER
};
static const UINT16 strong_item_shop_prices[SHOP_ITEM_COUNT] = {80u, 55u, 90u, 180u, 150u, 220u};
static const UINT8 strong_equip_shop_ids[SHOP_ITEM_COUNT] = {
    ITEM_SILVER_SWORD, ITEM_STEEL_ARMOR, ITEM_STAR_BOW, ITEM_SAGE_STAFF, ITEM_POWER_RING, ITEM_FOCUS_RING
};
static const UINT16 strong_equip_shop_prices[SHOP_ITEM_COUNT] = {220u, 180u, 260u, 240u, 160u, 160u};

/* rpg806: shop runtime was moved from crowded bank 5 to bank 58.
 * The rpg805 progressive catalog remains unchanged. */
/* rpg805: all 16 scenario villages have four progression shop tiers. */
static const UINT8 scenario_item_shop_ids[4u][SHOP_ITEM_COUNT] = {
    { ITEM_HERB, ITEM_POTION, ITEM_MANA_HERB, ITEM_ANTIDOTE, ITEM_WAKE_HERB, ITEM_TENT },
    { ITEM_POTION, ITEM_MEDICINE, ITEM_MANA_DROP, ITEM_SMOKE_BOMB, ITEM_EYE_DROP, ITEM_RETURN_FEATHER },
    { ITEM_HIGH_POTION, ITEM_MANA_BOTTLE, ITEM_PANACEA, ITEM_REVIVE_STONE, ITEM_FIRE_BOMB, ITEM_BARRIER_SEED },
    { ITEM_ELIXIR, ITEM_FULL_HERB, ITEM_REVIVE_STONE, ITEM_BARRIER_SEED, ITEM_POWER_SEED, ITEM_SPEED_SEED }
};
static const UINT16 scenario_item_shop_prices[4u][SHOP_ITEM_COUNT] = {
    { 8u, 20u, 30u, 12u, 18u, 90u },
    { 35u, 70u, 85u, 90u, 55u, 180u },
    { 140u, 180u, 220u, 360u, 240u, 280u },
    { 900u, 520u, 700u, 480u, 620u, 620u }
};
static const UINT8 scenario_equip_shop_ids[4u][SHOP_ITEM_COUNT] = {
    { ITEM_WOOD_SWORD, ITEM_CLOTH_ARMOR, ITEM_SHORT_BOW, ITEM_OAK_STAFF, ITEM_CHARM, ITEM_FEATHER },
    { ITEM_COPPER_SWORD, ITEM_IRON_ARMOR, ITEM_LONG_BOW, ITEM_IRON_GLOVES, ITEM_MAGE_ROBE, ITEM_POISON_GUARD },
    { ITEM_STEEL_SWORD, ITEM_STEEL_ARMOR, ITEM_STEEL_BOW, ITEM_SAGE_STAFF, ITEM_POWER_RING, ITEM_QUICK_BOOTS },
    { ITEM_SILVER_SWORD, ITEM_DRAGON_ARMOR, ITEM_DRAGON_SPEAR, ITEM_FLAME_SWORD, ITEM_STAR_BOW, ITEM_DRAGON_SCALE }
};
static const UINT16 scenario_equip_shop_prices[4u][SHOP_ITEM_COUNT] = {
    { 30u, 25u, 35u, 40u, 20u, 28u },
    { 120u, 150u, 135u, 110u, 145u, 130u },
    { 420u, 480u, 390u, 450u, 360u, 340u },
    { 1200u, 1800u, 1700u, 1500u, 1650u, 1900u }
};

static UINT8 shop_scenario_tier(void) BANKED {
    UINT8 index;
    if (current_area < AREA_SCENARIO_VILLAGE_BASE ||
        current_area >= (UINT8)(AREA_SCENARIO_VILLAGE_BASE + AREA_SCENARIO_VILLAGE_COUNT)) return 0xFFu;
    index = (UINT8)(current_area - AREA_SCENARIO_VILLAGE_BASE);
    return (UINT8)(index >> 2u);
}

static void shop_select_catalog(UINT8 kind, const UINT8 **ids, const UINT16 **prices) BANKED {
    UINT8 tier;
    tier = shop_scenario_tier();
    if (tier != 0xFFu && (kind == SHOP_KIND_ITEM || kind == SHOP_KIND_EQUIP)) {
        if (kind == SHOP_KIND_ITEM) { *ids = scenario_item_shop_ids[tier]; *prices = scenario_item_shop_prices[tier]; }
        else { *ids = scenario_equip_shop_ids[tier]; *prices = scenario_equip_shop_prices[tier]; }
        return;
    }
    if (kind == SHOP_KIND_ITEM_STRONG) { *ids = strong_item_shop_ids; *prices = strong_item_shop_prices; }
    else if (kind == SHOP_KIND_EQUIP_STRONG) { *ids = strong_equip_shop_ids; *prices = strong_equip_shop_prices; }
    else if (kind == SHOP_KIND_ITEM) { *ids = item_shop_ids; *prices = item_shop_prices; }
    else { *ids = equip_shop_ids; *prices = equip_shop_prices; }
}

static UINT16 shop_inn_price(void) BANKED {
    static const UINT16 prices[4u] = {10u, 30u, 70u, 140u};
    UINT8 tier;
    tier = shop_scenario_tier();
    if (tier == 0xFFu) return 10u;
    return prices[tier];
}

static void shop_clear(void) BANKED {
    ui_icons_load();
    /* rpg172:
     * Shop UI is a screen-fixed BG window.  Field camera uses move_bkg(), so
     * reset the BG scroll before drawing the shop; otherwise the shop frame
     * shifts depending on the current camera position.
     */
    DISPLAY_OFF;
    HIDE_WIN;
    SHOW_BKG;
    HIDE_SPRITES;
    move_bkg(0u, 0u);
    jp_bkg_clear_area(0u, 0u, 20u, 18u);
    jp_draw_bkg_frame(0u, 0u, 20u, 18u);
    shop_attr_rect0(0u, 0u, 20u, 18u);
    DISPLAY_ON;
}

static void shop_u16_to_dec(UINT16 value, char *out) BANKED {
    UINT8 i;
    UINT8 started;
    UINT16 div;

    i = 0u;
    started = 0u;
    div = 10000u;
    while (div > 0u) {
        UINT8 digit = 0u;
        while (value >= div) {
            value = (UINT16)(value - div);
            digit++;
        }
        if (digit != 0u || started || div == 1u) {
            out[i++] = (char)('0' + digit);
            started = 1u;
        }
        div /= 10u;
    }
    out[i] = '\0';
}

static void shop_draw_money(UINT8 y) BANKED {
    char buf[8];
    jp_bkg_clear_area(1u, y, 18u, 1u);
    jp_put_bkg_text(1u, y, "G ");
    shop_u16_to_dec(inventory_get_money(), buf);
    jp_put_bkg_text(3u, y, buf);
}

static const char *shop_item_name(UINT8 item_id) BANKED {
    /* rpg276: share the item/equipment dictionary with inventory/equipment so
     * shop names do not duplicate message ROM and use the same cached glyphs. */
    return item_metadata_name(item_id);
}

static void shop_draw_cursor(UINT8 cursor, UINT8 count) BANKED {
    UINT8 i;
    for (i = 0u; i < count; i++) {
        jp_put_bkg_text(1u, (UINT8)(4u + i), (cursor == i) ? ">" : " ");
    }
}

static void shop_update_cursor(UINT8 old_cursor, UINT8 cursor) BANKED {
    if (old_cursor == cursor) return;
    jp_put_bkg_text(1u, (UINT8)(4u + old_cursor), " ");
    jp_put_bkg_text(1u, (UINT8)(4u + cursor), ">");
}


#define SHOP_REPEAT_DELAY 12u
#define SHOP_REPEAT_RATE   4u

static UINT8 shop_wait_keys_repeat(UINT8 mask) BANKED {
    static UINT8 last_keys;
    static UINT8 repeat_count;
    UINT8 keys;
    UINT8 pressed;
    UINT8 dirs;

    while (1) {
        keys = (UINT8)(joypad() & mask);
        pressed = (UINT8)(keys & (UINT8)~last_keys);
        if (pressed & (UINT8)(J_A | J_B | J_START)) {
            last_keys = keys;
            repeat_count = 0u;
            audio_update();
            return (UINT8)(pressed & (UINT8)(J_A | J_B | J_START));
        }

        dirs = (UINT8)(keys & (UINT8)(J_UP | J_DOWN | J_LEFT | J_RIGHT));
        if (dirs != 0u) {
            if (dirs != (UINT8)(last_keys & (UINT8)(J_UP | J_DOWN | J_LEFT | J_RIGHT))) {
                last_keys = keys;
                repeat_count = 0u;
                audio_update();
                return dirs;
            }
            if (repeat_count < SHOP_REPEAT_DELAY) {
                repeat_count++;
            } else {
                repeat_count = (UINT8)(SHOP_REPEAT_DELAY - SHOP_REPEAT_RATE);
                last_keys = keys;
                audio_update();
                return dirs;
            }
        } else {
            repeat_count = 0u;
        }

        last_keys = keys;
        audio_wait_vbl();
    }
}

static void shop_draw_list(UINT8 kind, UINT8 cursor) BANKED {
    const UINT8 *ids;
    const UINT16 *prices;
    UINT8 i;
    UINT8 price_len;
    UINT8 price_x;
    char buf[8];

    shop_select_catalog(kind, &ids, &prices);

    shop_clear();
    jp_put_bkg_text(1u, 1u, (kind == SHOP_KIND_ITEM || kind == SHOP_KIND_ITEM_STRONG) ? menu_dict_message(MENU_DICT_MSG_SHOP_ITEM) : menu_dict_message(MENU_DICT_MSG_SHOP_WEAPON));
    shop_draw_money(2u);

    for (i = 0u; i < SHOP_ITEM_COUNT; i++) {
        ui_put_icon(2u, (UINT8)(4u + i), ui_icon_tile_for_item(ids[i]));
        jp_put_bkg_text(4u, (UINT8)(4u + i), shop_item_name(ids[i]));
        shop_u16_to_dec(prices[i], buf);
        /* rpg813: the old G at x=17 overwrote the last digit of every
         * four-digit late-game price (1200 appeared as 120G).  Reserve x=18
         * for G and right-align up to five price digits in x=13..17. */
        price_len = 0u;
        while (buf[price_len] != '\0' && price_len < 5u) price_len++;
        price_x = (UINT8)(18u - price_len);
        jp_put_bkg_text(price_x, (UINT8)(4u + i), buf);
        jp_put_bkg_text(18u, (UINT8)(4u + i), "G");
    }
    jp_put_bkg_text(1u, 16u, menu_dict_message(MENU_DICT_MSG_SHOP_HELP));
    shop_draw_cursor(cursor, SHOP_ITEM_COUNT);
    DISPLAY_ON;
}

static void shop_buy_loop(UINT8 kind) BANKED {
    UINT8 cursor;
    UINT8 old_cursor;
    UINT8 keys;
    const UINT8 *ids;
    const UINT16 *prices;

    cursor = 0u;
    shop_select_catalog(kind, &ids, &prices);

    shop_draw_list(kind, cursor);
    while (1) {
        keys = shop_wait_keys_repeat(J_UP | J_DOWN | J_A | J_B | J_START);

        if (keys & J_UP) {
            old_cursor = cursor;
            if (cursor == 0u) cursor = SHOP_ITEM_COUNT - 1u;
            else cursor--;
            shop_update_cursor(old_cursor, cursor);
        } else if (keys & J_DOWN) {
            old_cursor = cursor;
            cursor++;
            if (cursor >= SHOP_ITEM_COUNT) cursor = 0u;
            shop_update_cursor(old_cursor, cursor);
        } else if (keys & (J_B | J_START)) {
            break;
        } else if (keys & J_A) {
            jp_bkg_clear_area(1u, 13u, 18u, 2u);
            if (inventory_spend_money(prices[cursor])) {
                inventory_add(ids[cursor], 1u);
                jp_put_bkg_text(1u, 13u, menu_dict_message(MENU_DICT_MSG_SHOP_BOUGHT));
            } else {
                jp_put_bkg_text(1u, 13u, menu_dict_message(MENU_DICT_MSG_NO_MONEY));
            }
            shop_draw_money(2u);
        }
    }
}

static void shop_inn_loop(void) BANKED {
    UINT8 keys;

    shop_clear();
    jp_put_bkg_text(1u, 1u, menu_dict_message(MENU_DICT_MSG_INN_TITLE));
    shop_draw_money(2u);
    jp_put_bkg_text(2u, 5u, menu_dict_message(MENU_DICT_MSG_INN_ASK));
    jp_put_bkg_text(1u, 16u, menu_dict_message(MENU_DICT_MSG_INN_HELP));

    keys = audio_waitpad(J_A | J_B | J_START);
    audio_waitpadup();
    if (keys & J_A) {
        jp_bkg_clear_area(1u, 12u, 18u, 2u);
        if (inventory_spend_money(shop_inn_price())) {
            party_heal_all_active();
            jp_put_bkg_text(1u, 12u, menu_dict_message(MENU_DICT_MSG_INN_HEALED));
        } else {
            jp_put_bkg_text(1u, 12u, menu_dict_message(MENU_DICT_MSG_NO_MONEY));
        }
        shop_draw_money(2u);
        audio_waitpad(J_A | J_B | J_START);
        audio_waitpadup();
    }
}


UINT16 shop_runtime_sell_price(UINT8 item_id) BANKED {
    UINT16 base = item_metadata_base_price(item_id);
    if (base == 0u) return 0u;
    base >>= 1;
    return (base == 0u) ? 1u : base;
}

UINT8 shop_runtime_sell_counter(UINT8 *count, UINT8 amount, UINT16 unit_price) BANKED {
    UINT16 total;
    if (count == 0 || amount == 0u || unit_price == 0u) return 0u;
    if (*count < amount) return 0u;
    total = (UINT16)(unit_price * (UINT16)amount);
    *count = (UINT8)(*count - amount);
    inventory_add_money(total);
    return 1u;
}

UINT8 shop_runtime_sell_inventory(UINT8 item_id, UINT8 amount) BANKED {
    UINT16 unit_price;
    if (amount == 0u || !inventory_has(item_id, amount)) return 0u;
    unit_price = shop_runtime_sell_price(item_id);
    if (unit_price == 0u) return 0u;
    if (!inventory_remove(item_id, amount)) return 0u;
    inventory_add_money((UINT16)(unit_price * (UINT16)amount));
    return 1u;
}

void shop_runtime_open(UINT8 shop_kind) BANKED {
    if (shop_kind == SHOP_KIND_INN) {
        shop_inn_loop();
    } else if (shop_kind == SHOP_KIND_ITEM || shop_kind == SHOP_KIND_EQUIP || shop_kind == SHOP_KIND_ITEM_STRONG || shop_kind == SHOP_KIND_EQUIP_STRONG) {
        shop_buy_loop(shop_kind);
    }
}

UINT8 shop_runtime_handle_event(UINT8 event_id) BANKED {
    if (event_id == MAP_EVENT_SHOP_INN) {
        shop_runtime_open(SHOP_KIND_INN);
        return 1u;
    }
    if (event_id == MAP_EVENT_SHOP_ITEM) {
        shop_runtime_open(SHOP_KIND_ITEM);
        return 1u;
    }
    if (event_id == MAP_EVENT_SHOP_EQUIP) {
        shop_runtime_open(SHOP_KIND_EQUIP);
        return 1u;
    }
    if (event_id == MAP_EVENT_SHOP_ITEM_STRONG) {
        shop_runtime_open(SHOP_KIND_ITEM_STRONG);
        return 1u;
    }
    if (event_id == MAP_EVENT_SHOP_EQUIP_STRONG) {
        shop_runtime_open(SHOP_KIND_EQUIP_STRONG);
        return 1u;
    }
    if (event_id == MAP_EVENT_POT) {
        if (shop_town_pot_opened) {
            message_show(MSG_TREASURE_EMPTY);
        } else {
            shop_town_pot_opened = 1u;
            inventory_add(ITEM_HERB, 1u);
            message_show(MSG_POT_FOUND);
        }
    }
    return 0u;
}

UINT8 shop_runtime_get_pot_opened(void) BANKED {
    return shop_town_pot_opened;
}

void shop_runtime_set_pot_opened(UINT8 opened) BANKED {
    shop_town_pot_opened = opened ? 1u : 0u;
}
