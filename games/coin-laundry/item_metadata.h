#ifndef ITEM_METADATA_H
#define ITEM_METADATA_H

#include <gb/gb.h>

/* Stable metadata boundary for item-driven games.
 * Inventory owns counts/save IDs. Providers own presentation metadata.
 */
#define ITEM_META_CATEGORY_NONE      0u
#define ITEM_META_CATEGORY_USABLE    1u
#define ITEM_META_CATEGORY_KEY       2u
#define ITEM_META_CATEGORY_EQUIP     3u
#define ITEM_META_CATEGORY_MATERIAL  4u

const char *item_metadata_name(UINT8 item_id) BANKED;
const char *item_metadata_short_name(UINT8 item_id) BANKED;
UINT16 item_metadata_base_price(UINT8 item_id) BANKED;
UINT8 item_metadata_category(UINT8 item_id) BANKED;
void item_metadata_put_name(UINT8 x, UINT8 y, UINT8 width, UINT8 item_id) BANKED;
void item_metadata_put_short_name(UINT8 x, UINT8 y, UINT8 width, UINT8 item_id) BANKED;

#endif
