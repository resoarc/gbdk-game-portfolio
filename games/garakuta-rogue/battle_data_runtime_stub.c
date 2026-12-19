/* Template V019: battle-data OFF compatibility shim. */
#include <gb/gb.h>
#include "battle_data.h"

UINT8 battle_palette_set_current = BATTLE_PALSET_DEFAULT;

void battle_data_load_random_area(UINT8 seed, UINT8 area, BattleEnemyData *out, UINT8 *count) NONBANKED {
    (void)seed;
    (void)area;
    (void)out;
    battle_palette_set_current = BATTLE_PALSET_DEFAULT;
    if (count) *count = 0u;
}
