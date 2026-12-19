#ifndef ASTRO_SEED_MANAGE_RUNTIME_H
#define ASTRO_SEED_MANAGE_RUNTIME_H

#include <gb/gb.h>

#define ASTRO_SEED_MANAGE_CANCEL   0u
#define ASTRO_SEED_MANAGE_CHANGED  1u
#define ASTRO_SEED_MANAGE_BOOK     2u

#define ASTRO_SEED_SORT_ACQUIRED   0u
#define ASTRO_SEED_SORT_SPECIES    1u
#define ASTRO_SEED_SORT_QUALITY    2u
#define ASTRO_SEED_SORT_COUNT      3u

void astro_seed_manage_sort_rebuild(UINT8 mode) BANKED;
UINT8 astro_seed_manage_sort_count(void) BANKED;
UINT8 astro_seed_manage_sort_slot(UINT8 index) BANKED;
UINT8 astro_seed_manage_runtime_run(UINT8 slot) BANKED;

#endif
