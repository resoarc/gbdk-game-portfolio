#pragma bank 52

#include <gb/gb.h>
#include "world_map_nav_runtime.h"

BANKREF(world_map_nav_runtime_bank)

/* SELECT navigation is intentionally disabled when the streamed world module
 * is absent.  Keeping the function avoids touching lineage-sensitive callers. */
void world_map_nav_open(void) BANKED { }
