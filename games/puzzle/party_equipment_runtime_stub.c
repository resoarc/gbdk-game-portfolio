#pragma bank 25

#include <gb/gb.h>
#include "party_equipment_runtime.h"
#include "party_runtime.h"
#include "jpfont.h"

/* V018: ABI-preserving no-equipment provider for derived games. */

UINT8 party_equipment_data_count(void) BANKED { return 0u; }
UINT8 party_equipment_data_item_at(UINT8 index) BANKED { (void)index; return 0u; }
UINT8 party_equipment_data_exists(UINT8 item_id) BANKED { (void)item_id; return 0u; }
UINT8 party_equipment_data_slot(UINT8 item_id) BANKED { (void)item_id; return 0u; }
UINT8 party_equipment_data_weapon_type(UINT8 item_id) BANKED { (void)item_id; return 0u; }
UINT8 party_equipment_data_attack(UINT8 item_id) BANKED { (void)item_id; return 0u; }
UINT8 party_equipment_data_defense(UINT8 item_id) BANKED { (void)item_id; return 0u; }
UINT8 party_equipment_data_skill(UINT8 item_id) BANKED { (void)item_id; return 0u; }
UINT8 party_equipment_data_heal(UINT8 item_id) BANKED { (void)item_id; return 0u; }
UINT8 party_equipment_data_agility(UINT8 item_id) BANKED { (void)item_id; return 0u; }
UINT8 party_equipment_data_weight(UINT8 item_id) BANKED { (void)item_id; return 0u; }

const char *party_equip_get_item_name(UINT8 item_id) BANKED { (void)item_id; return "なし"; }
void party_equip_put_item_name(UINT8 x, UINT8 y, UINT8 width, UINT8 item_id) BANKED {
    (void)item_id;
    jp_bkg_clear_area(x, y, width, 1u);
    jp_put_bkg_text(x, y, "なし");
}
UINT8 party_equip_get_item_attack_value(UINT8 item_id) BANKED { (void)item_id; return 0u; }
UINT8 party_equip_get_item_defense_value(UINT8 item_id) BANKED { (void)item_id; return 0u; }
UINT8 party_equip_get_item_weight_value(UINT8 item_id) BANKED { (void)item_id; return 0u; }
UINT8 party_equip_get_item_weapon_type(UINT8 item_id) BANKED { (void)item_id; return 0u; }
void party_equip_put_weapon_type_value_name(UINT8 x, UINT8 y, UINT8 width, UINT8 weapon_type) BANKED {
    (void)weapon_type;
    jp_bkg_clear_area(x, y, width, 1u);
    jp_put_bkg_text(x, y, "なし");
}
UINT8 party_equipment_build_candidates(UINT8 current, UINT8 slot, UINT8 *out, UINT8 max_count) BANKED {
    (void)current; (void)slot;
    if (out != 0 && max_count != 0u) out[0] = 0u;
    return 0u;
}
