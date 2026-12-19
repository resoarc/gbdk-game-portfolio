#pragma bank 44
#include <gb/gb.h>
#include "scenario_rewards.h"
BANKREF(scenario_rewards_stub_bank)
void scenario_rewards_apply(UINT8 event_id) BANKED {
    (void)event_id;
}
