#pragma bank 44
#include <gb/gb.h>
#include "scenario_dialogue.h"
BANKREF(scenario_dialogue_stub_bank)
UINT8 scenario_dialogue_message_for_event(UINT8 event_id) BANKED {
    (void)event_id;
    return 0xFFu;
}
