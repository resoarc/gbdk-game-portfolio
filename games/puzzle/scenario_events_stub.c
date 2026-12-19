#pragma bank 44
#include <gb/gb.h>
#include "scenario_events.h"
BANKREF(scenario_events_stub_bank)
UINT8 scenario_events_handle(UINT8 event_id, UINT8 current_area) BANKED {
    (void)event_id;
    (void)current_area;
    return 0u;
}
