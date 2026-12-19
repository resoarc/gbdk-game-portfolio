#pragma bank 10

#include <gb/gb.h>
#include "quest.h"

/*
 * Optional-module stub for FEATURE_QUEST=0.
 * Keep the public ABI and save snapshot width stable while removing quest state
 * and progression logic from derived games.
 */
void quest_init(void) BANKED {
}

UINT8 quest_get_state(UINT8 quest_id) BANKED {
    (void)quest_id;
    return QST_NONE;
}

void quest_set_state(UINT8 quest_id, UINT8 state) BANKED {
    (void)quest_id;
    (void)state;
}

void quest_start(UINT8 quest_id) BANKED {
    (void)quest_id;
}

void quest_advance(UINT8 quest_id) BANKED {
    (void)quest_id;
}

void quest_ready(UINT8 quest_id) BANKED {
    (void)quest_id;
}

void quest_complete(UINT8 quest_id) BANKED {
    (void)quest_id;
}

UINT8 quest_is_done(UINT8 quest_id) BANKED {
    (void)quest_id;
    return 0u;
}

void quest_copy_to(UINT8 *dst) BANKED {
    UINT8 i;
    if (dst == 0) return;
    for (i = 0u; i < QUEST_MAX; i++) dst[i] = QST_NONE;
}

void quest_copy_from(const UINT8 *src) BANKED {
    (void)src;
}
