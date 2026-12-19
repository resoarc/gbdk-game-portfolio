#ifndef HUB_FLAVOR_EXTRA_RUNTIME_H
#define HUB_FLAVOR_EXTRA_RUNTIME_H

#include <gb/gb.h>

UINT8 hub_flavor_extra_count(UINT8 event_id) BANKED;
void hub_flavor_extra_copy(UINT8 event_id, UINT8 extra_index, char *out, UINT8 max_len) BANKED;
UINT8 hub_flavor_extra_apply_effect(UINT8 event_id, UINT8 extra_index) BANKED;
UINT8 hub_flavor_extra_emotion(UINT8 event_id, UINT8 extra_index) BANKED;

#endif
