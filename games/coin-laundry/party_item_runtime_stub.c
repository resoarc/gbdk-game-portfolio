#pragma bank 61

#include <gb/gb.h>
#include "party_item_runtime.h"

BANKREF(party_item_runtime_bank)

/* Template V014:
 * Derived games may keep Inventory Core while unlinking RPG-specific
 * healing/status/growth item effects.  Preserve the exact public ABI so
 * party_runtime.c and inventory.c do not need feature-specific branches.
 */
UINT8 party_item_runtime_apply(UINT8 item_id,
                               UINT16 *hp, UINT16 *max_hp,
                               UINT16 *mp, UINT16 *max_mp,
                               UINT8 *status_flags,
                               UINT8 *defense,
                               UINT8 *attack,
                               UINT8 *skill_power,
                               UINT8 *heal_power,
                               UINT8 *agility,
                               UINT8 *focus,
                               UINT8 *morale,
                               UINT8 *last_amount,
                               UINT8 *last_kind) BANKED {
    (void)item_id;
    (void)hp; (void)max_hp;
    (void)mp; (void)max_mp;
    (void)status_flags;
    (void)defense; (void)attack;
    (void)skill_power; (void)heal_power;
    (void)agility; (void)focus; (void)morale;
    if (last_amount) *last_amount = 0u;
    if (last_kind) *last_kind = 0u;
    return 0u;
}
