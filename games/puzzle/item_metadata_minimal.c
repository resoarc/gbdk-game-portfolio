#pragma bank 25

#include <gb/gb.h>
#include "item_metadata.h"
#include "item_ids.h"
#include "jpfont.h"

BANKREF(item_metadata_minimal_bank)

/* V016: Bank-safe minimal metadata provider.
 *
 * Never return a pointer to a string literal that lives in this switchable
 * ROM bank. BANKED calls restore the caller bank before returning, so such a
 * pointer becomes invalid immediately and previously caused blank shop names
 * and garbled inventory text.
 *
 * Copy presentation text to WRAM first and return the WRAM pointer instead.
 */
#define ITEM_META_TEXT_BUF_COUNT 4u
#define ITEM_META_TEXT_BUF_LEN   24u

static char g_item_meta_text_buf[ITEM_META_TEXT_BUF_COUNT][ITEM_META_TEXT_BUF_LEN];
static UINT8 g_item_meta_text_buf_index;

static const char *item_metadata_minimal_source(UINT8 item_id) {
    switch (item_id) {
        case ITEM_HERB: return "やくそう";
        case ITEM_POTION: return "ポーション";
        case ITEM_CASTLE_KEY: return "かぎ";
        case ITEM_ANTIDOTE: return "どくけし";
        case ITEM_TOOL_KIT: return "どうぐ";
        case ITEM_MEDICINE: return "くすり";
        default: return "アイテム";
    }
}

static const char *item_metadata_copy_to_wram(const char *src) {
    UINT8 i;
    UINT8 slot;
    char *dst;

    slot = g_item_meta_text_buf_index;
    g_item_meta_text_buf_index = (UINT8)((g_item_meta_text_buf_index + 1u) & (ITEM_META_TEXT_BUF_COUNT - 1u));
    dst = g_item_meta_text_buf[slot];

    i = 0u;
    while (src != 0 && *src != '\0' && i < (UINT8)(ITEM_META_TEXT_BUF_LEN - 1u)) {
        dst[i++] = *src++;
    }
    dst[i] = '\0';
    return dst;
}

const char *item_metadata_name(UINT8 item_id) BANKED {
    return item_metadata_copy_to_wram(item_metadata_minimal_source(item_id));
}

const char *item_metadata_short_name(UINT8 item_id) BANKED {
    return item_metadata_copy_to_wram(item_metadata_minimal_source(item_id));
}

UINT16 item_metadata_base_price(UINT8 item_id) BANKED {
    switch (item_id) {
        case ITEM_HERB: return 8u;
        case ITEM_POTION: return 20u;
        case ITEM_ANTIDOTE: return 30u;
        case ITEM_MEDICINE: return 80u;
        default: return 0u;
    }
}

UINT8 item_metadata_category(UINT8 item_id) BANKED {
    switch (item_id) {
        case ITEM_CASTLE_KEY: return ITEM_META_CATEGORY_KEY;
        case ITEM_HERB:
        case ITEM_POTION:
        case ITEM_ANTIDOTE:
        case ITEM_MEDICINE:
            return ITEM_META_CATEGORY_USABLE;
        default:
            return ITEM_META_CATEGORY_NONE;
    }
}

void item_metadata_put_name(UINT8 x, UINT8 y, UINT8 width, UINT8 item_id) BANKED {
    const char *name;
    name = item_metadata_copy_to_wram(item_metadata_minimal_source(item_id));
    jp_bkg_clear_area(x, y, width, 1u);
    jp_put_bkg_text(x, y, name);
}

void item_metadata_put_short_name(UINT8 x, UINT8 y, UINT8 width, UINT8 item_id) BANKED {
    const char *name;
    name = item_metadata_copy_to_wram(item_metadata_minimal_source(item_id));
    jp_bkg_clear_area(x, y, width, 1u);
    jp_put_bkg_text(x, y, name);
}
