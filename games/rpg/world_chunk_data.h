#ifndef WORLD_CHUNK_DATA_H
#define WORLD_CHUNK_DATA_H

#include <gb/gb.h>
#include "world_map_runtime.h"

#define WORLD_CHUNK_DATA_BANK_CHUNKS 32u
#define WORLD_SURFACE_CHUNK_DATA_BANK_COUNT 8u
#define WORLD_UNDERGROUND_CHUNK_DATA_BANK_COUNT 2u
#define WORLD_MOON_CHUNK_DATA_BANK_COUNT 1u
#define WORLD_MOON_CHUNK_COUNT 16u

BANKREF_EXTERN(world_chunk_runtime_bank)

BANKREF_EXTERN(world_chunk_data_bank0)
BANKREF_EXTERN(world_chunk_data_bank1)
BANKREF_EXTERN(world_chunk_data_bank2)
BANKREF_EXTERN(world_chunk_data_bank3)
BANKREF_EXTERN(world_chunk_data_bank4)
BANKREF_EXTERN(world_chunk_data_bank5)
BANKREF_EXTERN(world_chunk_data_bank6)
BANKREF_EXTERN(world_chunk_data_bank7)
BANKREF_EXTERN(underworld_chunk_data_bank0)
BANKREF_EXTERN(underworld_chunk_data_bank1)
BANKREF_EXTERN(moon_chunk_data_bank0)

extern const unsigned char world_object_chunks_0[WORLD_CHUNK_DATA_BANK_CHUNKS][WORLD_CHUNK_TILE_H][WORLD_CHUNK_TILE_W];
extern const unsigned char world_object_chunks_1[WORLD_CHUNK_DATA_BANK_CHUNKS][WORLD_CHUNK_TILE_H][WORLD_CHUNK_TILE_W];
extern const unsigned char world_object_chunks_2[WORLD_CHUNK_DATA_BANK_CHUNKS][WORLD_CHUNK_TILE_H][WORLD_CHUNK_TILE_W];
extern const unsigned char world_object_chunks_3[WORLD_CHUNK_DATA_BANK_CHUNKS][WORLD_CHUNK_TILE_H][WORLD_CHUNK_TILE_W];
extern const unsigned char world_object_chunks_4[WORLD_CHUNK_DATA_BANK_CHUNKS][WORLD_CHUNK_TILE_H][WORLD_CHUNK_TILE_W];
extern const unsigned char world_object_chunks_5[WORLD_CHUNK_DATA_BANK_CHUNKS][WORLD_CHUNK_TILE_H][WORLD_CHUNK_TILE_W];
extern const unsigned char world_object_chunks_6[WORLD_CHUNK_DATA_BANK_CHUNKS][WORLD_CHUNK_TILE_H][WORLD_CHUNK_TILE_W];
extern const unsigned char world_object_chunks_7[WORLD_CHUNK_DATA_BANK_CHUNKS][WORLD_CHUNK_TILE_H][WORLD_CHUNK_TILE_W];

extern const unsigned char underworld_object_chunks_0[WORLD_CHUNK_DATA_BANK_CHUNKS][WORLD_CHUNK_TILE_H][WORLD_CHUNK_TILE_W];
extern const unsigned char underworld_object_chunks_1[WORLD_CHUNK_DATA_BANK_CHUNKS][WORLD_CHUNK_TILE_H][WORLD_CHUNK_TILE_W];
extern const unsigned char moon_object_chunks_0[WORLD_MOON_CHUNK_COUNT][WORLD_CHUNK_TILE_H][WORLD_CHUNK_TILE_W];

UINT8 world_chunk_data0_object16_at(UINT8 slot, UINT8 tx, UINT8 ty) BANKED;
UINT8 world_chunk_data1_object16_at(UINT8 slot, UINT8 tx, UINT8 ty) BANKED;
UINT8 world_chunk_data2_object16_at(UINT8 slot, UINT8 tx, UINT8 ty) BANKED;
UINT8 world_chunk_data3_object16_at(UINT8 slot, UINT8 tx, UINT8 ty) BANKED;
UINT8 world_chunk_data4_object16_at(UINT8 slot, UINT8 tx, UINT8 ty) BANKED;
UINT8 world_chunk_data5_object16_at(UINT8 slot, UINT8 tx, UINT8 ty) BANKED;
UINT8 world_chunk_data6_object16_at(UINT8 slot, UINT8 tx, UINT8 ty) BANKED;
UINT8 world_chunk_data7_object16_at(UINT8 slot, UINT8 tx, UINT8 ty) BANKED;
UINT8 underworld_chunk_data0_object16_at(UINT8 slot, UINT8 tx, UINT8 ty) BANKED;
UINT8 underworld_chunk_data1_object16_at(UINT8 slot, UINT8 tx, UINT8 ty) BANKED;
UINT8 moon_chunk_data0_object16_at(UINT8 slot, UINT8 tx, UINT8 ty) BANKED;

UINT8 world_chunk_runtime_object16_at(UINT8 tx, UINT8 ty) BANKED;
UINT8 world_chunk_runtime_object16_at_world(UINT8 gx, UINT8 gy) BANKED;

#endif
