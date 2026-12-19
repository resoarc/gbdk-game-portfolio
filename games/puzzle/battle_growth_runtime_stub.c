#pragma bank 5
#include <gb/gb.h>
#include "battle_growth_runtime.h"
void battle_growth_clear(void) BANKED {}
void battle_growth_apply(UINT8 chance_roll, UINT8 choice_roll) BANKED { (void)chance_roll; (void)choice_roll; }
UINT8 battle_growth_message_id(void) BANKED { return 0u; }
