#pragma bank 44
#include <gb/gb.h>
#include "scenario_rewards.h"
#include "scenario_locations.h"
#include "inventory.h"
BANKREF(scenario_rewards_bank)
void scenario_rewards_apply(UINT8 event_id) BANKED {
    UINT8 id;
    if (scenario_locations_is_main_event(event_id)) {
        id = scenario_locations_main_id_for_event(event_id);
        if (id == 4u || id == 8u || id == 13u || id == 19u || id == 24u || id == 27u || id == 33u) {
            inventory_add(ITEM_CASTLE_KEY, 1u);
        } else {
            inventory_add_money(25u);
        }
        return;
    }
    id = scenario_locations_side_id_for_event(event_id);
    switch ((UINT8)(id % 8u)) {
        case 0u: inventory_add(ITEM_LUCKY_COIN, 1u); break;
        case 1u: inventory_add(ITEM_CHARM, 1u); break;
        case 2u: inventory_add(ITEM_FEATHER, 1u); break;
        case 3u: inventory_add(ITEM_MANA_HERB, 2u); break;
        case 4u: inventory_add(ITEM_HIGH_POTION, 1u); break;
        case 5u: inventory_add(ITEM_ANTIDOTE, 2u); break;
        case 6u: inventory_add_money(120u); break;
        default: inventory_add(ITEM_NIJI_MEDICINE, 1u); break;
    }
}
