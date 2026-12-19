#pragma bank 44
#include <gb/gb.h>
#include "scenario_sidequests.h"
#include "scenario_flags.h"
BANKREF(scenario_sidequests_bank)
UINT8 scenario_sidequests_count(void) BANKED { return SCENARIO_SIDEQUEST_COUNT; }
