#pragma bank 44
#include <gb/gb.h>
#include "scenario_dialogue.h"
#include "scenario_locations.h"
BANKREF(scenario_dialogue_bank)
UINT8 scenario_dialogue_message_for_event(UINT8 event_id) BANKED {
    return scenario_locations_msg_for_event(event_id);
}
