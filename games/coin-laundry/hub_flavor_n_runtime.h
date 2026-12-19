#ifndef HUB_FLAVOR_N_RUNTIME_H
#define HUB_FLAVOR_N_RUNTIME_H
#include <gb/gb.h>
#define HUB_FLAVOR_N_VARIANTS 3u
UINT8 hub_flavor_n_count(UINT8 event_id) BANKED;
void hub_flavor_n_copy(UINT8 event_id, UINT8 index, char *out, UINT8 max_len) BANKED;
UINT8 hub_flavor_n_emotion(UINT8 event_id, UINT8 index) BANKED;
#endif
