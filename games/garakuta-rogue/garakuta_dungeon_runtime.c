#pragma bank 51

#include <gb/gb.h>
#include "garakuta_dungeon_runtime.h"
#include "item_ids.h"

BANKREF(garakuta_dungeon_runtime_bank)

extern UINT8 world_chunk_x;
extern UINT8 world_chunk_y;

#define DUNGEON_W 16u
#define DUNGEON_H 16u
#define CELL_FLOOR 0u
#define CELL_WALL  1u
#define CELL_ITEM_HERB      33u
#define CELL_ITEM_POTION    34u
#define CELL_ITEM_MANA      35u
#define CELL_ITEM_ANTIDOTE  36u
#define ROOM_COUNT 5u
#define ITEMS_PER_AREA 2u
#define WALL_BYTES_PER_AREA 32u

/* V014 keeps WRAM lower than V013 despite expanding 32x32 -> 64x64.
 * A wall/floor cell is one bit instead of one byte: 16*16*16 = 4096 cells
 * consume only 512 bytes. */
static UINT8 dungeon_wall_bits[GARAKUTA_DUNGEON_AREA_COUNT][WALL_BYTES_PER_AREA];
static UINT8 dungeon_item_x[GARAKUTA_DUNGEON_AREA_COUNT][ITEMS_PER_AREA];
static UINT8 dungeon_item_y[GARAKUTA_DUNGEON_AREA_COUNT][ITEMS_PER_AREA];
static UINT8 dungeon_item_id[GARAKUTA_DUNGEON_AREA_COUNT][ITEMS_PER_AREA];
static UINT8 dungeon_item_active[GARAKUTA_DUNGEON_AREA_COUNT][ITEMS_PER_AREA];
static UINT8 dungeon_rand_state = 0x5Du;
static UINT8 dungeon_generation = 0u;

static UINT8 dungeon_rand8(void) BANKED {
    UINT8 x;
    x = dungeon_rand_state;
    x ^= (UINT8)(x << 3u);
    x ^= (UINT8)(x >> 5u);
    x ^= (UINT8)(x << 1u);
    if (x == 0u) x = 0xA7u;
    dungeon_rand_state = x;
    return x;
}

static UINT8 dungeon_area_index(UINT8 area) BANKED {
    if (!GARAKUTA_DUNGEON_IS_AREA(area)) return 0xFFu;
    /* V020: gameplay keeps one stable dungeon area ID for the whole 64x64
     * floor.  Local 16x16 map queries therefore resolve against the current
     * world sector instead of treating each sector as an area transition. */
    if (area == GARAKUTA_DUNGEON_AREA) {
        return (UINT8)(((world_chunk_y & 3u) << 2u) + (world_chunk_x & 3u));
    }
    return (UINT8)(area - GARAKUTA_DUNGEON_AREA_BASE);
}

static UINT8 dungeon_bit_index(UINT8 x, UINT8 y) BANKED {
    return (UINT8)((y << 1u) + (x >> 3u));
}

static UINT8 dungeon_bit_mask(UINT8 x) BANKED {
    return (UINT8)(0x80u >> (x & 7u));
}

static void dungeon_set_wall(UINT8 index, UINT8 x, UINT8 y, UINT8 wall) BANKED {
    UINT8 bi;
    UINT8 mask;
    if (x >= DUNGEON_W || y >= DUNGEON_H) return;
    bi = dungeon_bit_index(x, y);
    mask = dungeon_bit_mask(x);
    if (wall) dungeon_wall_bits[index][bi] |= mask;
    else dungeon_wall_bits[index][bi] &= (UINT8)(~mask);
}

static UINT8 dungeon_is_wall(UINT8 index, UINT8 x, UINT8 y) BANKED {
    UINT8 bi;
    UINT8 mask;
    if (x >= DUNGEON_W || y >= DUNGEON_H) return 1u;
    bi = dungeon_bit_index(x, y);
    mask = dungeon_bit_mask(x);
    return (UINT8)((dungeon_wall_bits[index][bi] & mask) != 0u);
}

static void dungeon_fill_walls(UINT8 index) BANKED {
    UINT8 i;
    for (i = 0u; i < WALL_BYTES_PER_AREA; i++) dungeon_wall_bits[index][i] = 0xFFu;
}

static void dungeon_carve_room(UINT8 index, UINT8 x, UINT8 y, UINT8 w, UINT8 h) BANKED {
    UINT8 xx;
    UINT8 yy;
    UINT8 max_x;
    UINT8 max_y;
    max_x = (UINT8)(x + w);
    max_y = (UINT8)(y + h);
    if (max_x > DUNGEON_W) max_x = DUNGEON_W;
    if (max_y > DUNGEON_H) max_y = DUNGEON_H;
    for (yy = y; yy < max_y; yy++) {
        for (xx = x; xx < max_x; xx++) dungeon_set_wall(index, xx, yy, 0u);
    }
}

static void dungeon_carve_h(UINT8 index, UINT8 x1, UINT8 x2, UINT8 y) BANKED {
    UINT8 x;
    UINT8 lo;
    UINT8 hi;
    UINT8 t;
    lo = x1;
    hi = x2;
    if (lo > hi) { t = lo; lo = hi; hi = t; }
    if (y >= DUNGEON_H) return;
    if (hi >= DUNGEON_W) hi = (UINT8)(DUNGEON_W - 1u);
    for (x = lo; x <= hi; x++) dungeon_set_wall(index, x, y, 0u);
}

static void dungeon_carve_v(UINT8 index, UINT8 y1, UINT8 y2, UINT8 x) BANKED {
    UINT8 y;
    UINT8 lo;
    UINT8 hi;
    UINT8 t;
    lo = y1;
    hi = y2;
    if (lo > hi) { t = lo; lo = hi; hi = t; }
    if (x >= DUNGEON_W) return;
    if (hi >= DUNGEON_H) hi = (UINT8)(DUNGEON_H - 1u);
    for (y = lo; y <= hi; y++) dungeon_set_wall(index, x, y, 0u);
}

static void dungeon_connect_sector_edges(UINT8 index) BANKED {
    UINT8 sx;
    UINT8 sy;
    sx = (UINT8)(index & 3u);
    sy = (UINT8)(index >> 2u);

    /* Every sector owns a central hub. All valid neighbouring sector doors
     * connect directly to it, so the entire 4x4 graph is always reachable. */
    dungeon_carve_room(index, 6u, 6u, 5u, 5u);
    if (sy != 0u) {
        dungeon_carve_v(index, 0u, 8u, 7u);
        dungeon_carve_v(index, 0u, 8u, 8u);
        dungeon_carve_v(index, 0u, 8u, 9u);
    }
    if (sy < 3u) {
        dungeon_carve_v(index, 8u, 15u, 7u);
        dungeon_carve_v(index, 8u, 15u, 8u);
        dungeon_carve_v(index, 8u, 15u, 9u);
    }
    if (sx != 0u) {
        dungeon_carve_h(index, 0u, 8u, 7u);
        dungeon_carve_h(index, 0u, 8u, 8u);
        dungeon_carve_h(index, 0u, 8u, 9u);
    }
    if (sx < 3u) {
        dungeon_carve_h(index, 8u, 15u, 7u);
        dungeon_carve_h(index, 8u, 15u, 8u);
        dungeon_carve_h(index, 8u, 15u, 9u);
    }

    if (index == GARAKUTA_DUNGEON_ENTRY_INDEX) {
        dungeon_carve_h(index, GARAKUTA_DUNGEON_ENTRY_TX, 8u, GARAKUTA_DUNGEON_ENTRY_TY);
        dungeon_carve_v(index, GARAKUTA_DUNGEON_SPAWN_TY, GARAKUTA_DUNGEON_ENTRY_TY, GARAKUTA_DUNGEON_ENTRY_TX);
    }
}

static void dungeon_generate_sector(UINT8 index) BANKED {
    UINT8 i;
    UINT8 rx;
    UINT8 ry;
    UINT8 rw;
    UINT8 rh;
    UINT8 cx;
    UINT8 cy;
    UINT8 prev_cx;
    UINT8 prev_cy;

    prev_cx = 8u;
    prev_cy = 8u;
    dungeon_fill_walls(index);
    dungeon_connect_sector_edges(index);

    for (i = 0u; i < ROOM_COUNT; i++) {
        rw = (UINT8)(3u + (dungeon_rand8() & 3u));
        rh = (UINT8)(3u + (dungeon_rand8() & 3u));
        rx = (UINT8)(1u + (dungeon_rand8() % (UINT8)(14u - rw)));
        ry = (UINT8)(1u + (dungeon_rand8() % (UINT8)(14u - rh)));
        if ((UINT8)(rx + rw) > 15u) rx = (UINT8)(15u - rw);
        if ((UINT8)(ry + rh) > 15u) ry = (UINT8)(15u - rh);

        dungeon_carve_room(index, rx, ry, rw, rh);
        cx = (UINT8)(rx + (rw >> 1u));
        cy = (UINT8)(ry + (rh >> 1u));
        if (dungeon_rand8() & 1u) {
            dungeon_carve_h(index, prev_cx, cx, prev_cy);
            dungeon_carve_v(index, prev_cy, cy, cx);
        } else {
            dungeon_carve_v(index, prev_cy, cy, prev_cx);
            dungeon_carve_h(index, prev_cx, cx, cy);
        }
        prev_cx = cx;
        prev_cy = cy;
    }
    dungeon_connect_sector_edges(index);
}

static UINT8 dungeon_item_for_roll(UINT8 roll) BANKED {
    switch (roll & 3u) {
        case 0u: return ITEM_HERB;
        case 1u: return ITEM_POTION;
        case 2u: return ITEM_MANA_HERB;
        default: return ITEM_ANTIDOTE;
    }
}

static UINT8 dungeon_item_object_kind(UINT8 item_id) BANKED {
    switch (item_id) {
        case ITEM_HERB: return CELL_ITEM_HERB;
        case ITEM_POTION: return CELL_ITEM_POTION;
        case ITEM_MANA_HERB: return CELL_ITEM_MANA;
        default: return CELL_ITEM_ANTIDOTE;
    }
}

static UINT8 dungeon_reserved_tile(UINT8 index, UINT8 x, UINT8 y) BANKED {
    if (x == 8u && y == 8u) return 1u;
    if (index == GARAKUTA_DUNGEON_ENTRY_INDEX &&
        x == GARAKUTA_DUNGEON_SPAWN_TX && y == GARAKUTA_DUNGEON_SPAWN_TY) return 1u;
    if (index == GARAKUTA_DUNGEON_ENTRY_INDEX &&
        x == GARAKUTA_DUNGEON_ENTRY_TX && y == GARAKUTA_DUNGEON_ENTRY_TY) return 1u;
    if ((x == 8u && (y == 0u || y == 15u)) ||
        (y == 8u && (x == 0u || x == 15u))) return 1u;
    return 0u;
}

static void dungeon_place_items(UINT8 index) BANKED {
    UINT8 slot;
    UINT8 attempt;
    UINT8 x;
    UINT8 y;
    UINT8 ok;
    UINT8 prior;

    for (slot = 0u; slot < ITEMS_PER_AREA; slot++) {
        dungeon_item_active[index][slot] = 0u;
        dungeon_item_id[index][slot] = dungeon_item_for_roll(dungeon_rand8());
        ok = 0u;
        for (attempt = 0u; attempt < 48u; attempt++) {
            x = (UINT8)(1u + (dungeon_rand8() % 14u));
            y = (UINT8)(1u + (dungeon_rand8() % 14u));
            if (dungeon_is_wall(index, x, y)) continue;
            if (dungeon_reserved_tile(index, x, y)) continue;
            ok = 1u;
            for (prior = 0u; prior < slot; prior++) {
                if (dungeon_item_active[index][prior] &&
                    dungeon_item_x[index][prior] == x && dungeon_item_y[index][prior] == y) {
                    ok = 0u;
                    break;
                }
            }
            if (ok) break;
        }
        if (ok) {
            dungeon_item_x[index][slot] = x;
            dungeon_item_y[index][slot] = y;
            dungeon_item_active[index][slot] = 1u;
        }
    }
}

void garakuta_dungeon_generate(UINT8 seed) BANKED {
    UINT8 i;
    dungeon_generation++;
    dungeon_rand_state = (UINT8)(seed ^ (UINT8)(dungeon_generation * 37u) ^ 0xA5u);
    if (dungeon_rand_state == 0u) dungeon_rand_state = 0x5Du;
    for (i = 0u; i < GARAKUTA_DUNGEON_AREA_COUNT; i++) {
        dungeon_rand_state ^= (UINT8)(0x31u + i * 29u);
        dungeon_generate_sector(i);
        dungeon_place_items(i);
    }
}

UINT8 garakuta_dungeon_object_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    UINT8 index;
    UINT8 slot;
    index = dungeon_area_index(area);
    if (index == 0xFFu || tx >= DUNGEON_W || ty >= DUNGEON_H) return CELL_WALL;
    for (slot = 0u; slot < ITEMS_PER_AREA; slot++) {
        if (dungeon_item_active[index][slot] &&
            dungeon_item_x[index][slot] == tx && dungeon_item_y[index][slot] == ty) {
            return dungeon_item_object_kind(dungeon_item_id[index][slot]);
        }
    }
    return dungeon_is_wall(index, tx, ty) ? CELL_WALL : CELL_FLOOR;
}

/* V016: fast absolute-coordinate lookup used by the streaming renderer.
 * This bypasses world_map -> scenario_map -> dungeon bank hops for every
 * streamed metatile.  The dungeon is fixed at 4x4 sectors, so sector/local
 * coordinates are resolved directly here in the data-owning bank. */
static UINT8 dungeon_object_at_world_local(UINT8 gx, UINT8 gy) {
    UINT8 index;
    UINT8 tx;
    UINT8 ty;
    UINT8 slot;
    gx &= 63u;
    gy &= 63u;
    index = (UINT8)(((gy >> 4u) << 2u) + (gx >> 4u));
    tx = (UINT8)(gx & 15u);
    ty = (UINT8)(gy & 15u);
    for (slot = 0u; slot < ITEMS_PER_AREA; slot++) {
        if (dungeon_item_active[index][slot] &&
            dungeon_item_x[index][slot] == tx && dungeon_item_y[index][slot] == ty) {
            return dungeon_item_object_kind(dungeon_item_id[index][slot]);
        }
    }
    return dungeon_is_wall(index, tx, ty) ? CELL_WALL : CELL_FLOOR;
}

UINT8 garakuta_dungeon_object_at_world(UINT8 gx, UINT8 gy) BANKED {
    return dungeon_object_at_world_local(gx, gy);
}

UINT8 garakuta_dungeon_collision_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    UINT8 index;
    index = dungeon_area_index(area);
    if (index == 0xFFu || tx >= DUNGEON_W || ty >= DUNGEON_H) return 1u;
    return dungeon_is_wall(index, tx, ty);
}

UINT8 garakuta_dungeon_collision_at_world(UINT8 gx, UINT8 gy) BANKED {
    UINT8 index;
    UINT8 tx;
    UINT8 ty;
    gx &= 63u;
    gy &= 63u;
    index = (UINT8)(((gy >> 4u) << 2u) + (gx >> 4u));
    tx = (UINT8)(gx & 15u);
    ty = (UINT8)(gy & 15u);
    return dungeon_is_wall(index, tx, ty);
}

UINT8 garakuta_dungeon_event_at(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    if (GARAKUTA_DUNGEON_IS_AREA(area) &&
        world_chunk_x == GARAKUTA_DUNGEON_SECTOR_X(GARAKUTA_DUNGEON_ENTRY_AREA) &&
        world_chunk_y == GARAKUTA_DUNGEON_SECTOR_Y(GARAKUTA_DUNGEON_ENTRY_AREA) &&
        tx == GARAKUTA_DUNGEON_ENTRY_TX && ty == GARAKUTA_DUNGEON_ENTRY_TY) {
        return GARAKUTA_EVENT_VILLAGE_EXIT;
    }
    return 0u;
}

UINT8 garakuta_dungeon_transition(UINT8 area, UINT8 event_id,
                                  UINT8 *next_area, UINT8 *next_tx,
                                  UINT8 *next_ty, UINT8 *next_dir) BANKED {
    (void)area; (void)event_id; (void)next_area; (void)next_tx; (void)next_ty; (void)next_dir;
    /* V014 sector crossing is handled by world_map_runtime_try_edge_move(). */
    return 0u;
}

UINT8 garakuta_dungeon_take_item(UINT8 area, UINT8 tx, UINT8 ty) BANKED {
    UINT8 index;
    UINT8 slot;
    index = dungeon_area_index(area);
    if (index == 0xFFu) return ITEM_NONE;
    for (slot = 0u; slot < ITEMS_PER_AREA; slot++) {
        if (dungeon_item_active[index][slot] &&
            dungeon_item_x[index][slot] == tx && dungeon_item_y[index][slot] == ty) {
            dungeon_item_active[index][slot] = 0u;
            return dungeon_item_id[index][slot];
        }
    }
    return ITEM_NONE;
}
