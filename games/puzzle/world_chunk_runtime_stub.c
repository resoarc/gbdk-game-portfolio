#pragma bank 28

#include <gb/gb.h>
#include "world_chunk_data.h"

BANKREF(world_chunk_runtime_bank)

/* No streamed chunks in FEATURE_WORLD_MAP=0 builds.  Return empty/non-object
 * cells; fixed village/town map data continues to come from map_data_runtime. */
UINT8 world_chunk_runtime_object16_at(UINT8 tx, UINT8 ty) BANKED {
    (void)tx; (void)ty; return 0u;
}
UINT8 world_chunk_runtime_object16_at_world(UINT8 gx, UINT8 gy) BANKED {
    (void)gx; (void)gy; return 0u;
}
