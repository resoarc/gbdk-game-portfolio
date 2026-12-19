#pragma bank 51

#include <gb/gb.h>
#include "world_biome_tiles.h"

BANKREF(world_biome_tiles_bank)

void world_biome_load_tiles(void) BANKED {
    /* V032 derived fixed-village profiles do not use streaming world biomes. */
}
