#include <gb/gb.h>
#include "battle_data.h"

BANKREF_EXTERN(battle_data_bank)

extern void battle_data_load_random_area_bank(UINT8 seed, UINT8 area, BattleEnemyData *out, UINT8 *count);

UINT8 battle_palette_set_current = BATTLE_PALSET_DEFAULT;

void battle_data_load_random_area(UINT8 seed, UINT8 area, BattleEnemyData *out, UINT8 *count) NONBANKED {
    UINT8 save_bank;

    save_bank = CURRENT_BANK;
    SWITCH_ROM(BANK(battle_data_bank));
    battle_data_load_random_area_bank(seed, area, out, count);
    SWITCH_ROM(save_bank);
}
