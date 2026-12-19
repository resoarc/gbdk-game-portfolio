#ifndef BATTLE_GROWTH_RUNTIME_H
#define BATTLE_GROWTH_RUNTIME_H

#include <gb/gb.h>

void battle_growth_clear(void) BANKED;
void battle_growth_apply(UINT8 chance_roll, UINT8 choice_roll) BANKED;
UINT8 battle_growth_message_id(void) BANKED;

#endif
