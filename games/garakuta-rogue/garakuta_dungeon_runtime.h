#ifndef GARAKUTA_DUNGEON_RUNTIME_H
#define GARAKUTA_DUNGEON_RUNTIME_H

#include <gb/gb.h>

/* V020: one seamless 64x64 dungeon composed of 4x4 storage sectors.
 * Gameplay keeps current_area fixed at GARAKUTA_DUNGEON_AREA for the whole
 * floor.  The 64..79 IDs remain only as storage/render sector identifiers;
 * crossing a 16x16 boundary is not an area transition.
 *
 *   64 65 66 67
 *   68 69 70 71
 *   72 73 74 75
 *   76 77 78 79   <- village entry sector is 76
 */
#define GARAKUTA_DUNGEON_AREA_BASE 64u
#define GARAKUTA_DUNGEON_SECTOR_W 4u
#define GARAKUTA_DUNGEON_SECTOR_H 4u
#define GARAKUTA_DUNGEON_AREA_COUNT 16u
#define GARAKUTA_DUNGEON_AREA_LAST ((UINT8)(GARAKUTA_DUNGEON_AREA_BASE + GARAKUTA_DUNGEON_AREA_COUNT - 1u))
#define GARAKUTA_DUNGEON_ENTRY_INDEX 12u
#define GARAKUTA_DUNGEON_ENTRY_AREA ((UINT8)(GARAKUTA_DUNGEON_AREA_BASE + GARAKUTA_DUNGEON_ENTRY_INDEX))
#define GARAKUTA_DUNGEON_AREA GARAKUTA_DUNGEON_ENTRY_AREA

#define GARAKUTA_DUNGEON_ENTRY_TX 2u
#define GARAKUTA_DUNGEON_ENTRY_TY 10u
#define GARAKUTA_DUNGEON_SPAWN_TX 2u
#define GARAKUTA_DUNGEON_SPAWN_TY 9u

#define GARAKUTA_EVENT_VILLAGE_EXIT 204u

#define GARAKUTA_DUNGEON_IS_AREA(a) ((UINT8)((a) >= GARAKUTA_DUNGEON_AREA_BASE && (a) <= GARAKUTA_DUNGEON_AREA_LAST))
#define GARAKUTA_DUNGEON_SECTOR_X(a) ((UINT8)(((a) - GARAKUTA_DUNGEON_AREA_BASE) & 3u))
#define GARAKUTA_DUNGEON_SECTOR_Y(a) ((UINT8)(((a) - GARAKUTA_DUNGEON_AREA_BASE) >> 2u))
#define GARAKUTA_DUNGEON_AREA_FROM_SECTOR(sx, sy) ((UINT8)(GARAKUTA_DUNGEON_AREA_BASE + (((sy) & 3u) << 2u) + ((sx) & 3u)))

void garakuta_dungeon_generate(UINT8 seed) BANKED;
UINT8 garakuta_dungeon_object_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED;
UINT8 garakuta_dungeon_object_at_world(UINT8 gx, UINT8 gy) BANKED;
UINT8 garakuta_dungeon_collision_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED;
UINT8 garakuta_dungeon_collision_at_world(UINT8 gx, UINT8 gy) BANKED;
UINT8 garakuta_dungeon_event_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED;
UINT8 garakuta_dungeon_transition(UINT8 area, UINT8 event_id,
                                  UINT8 *next_area, UINT8 *next_tx,
                                  UINT8 *next_ty, UINT8 *next_dir) BANKED;
UINT8 garakuta_dungeon_take_item(UINT8 area, UINT8 tx, UINT8 ty) BANKED;

#endif
