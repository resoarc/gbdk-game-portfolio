#pragma bank 51

#include <gb/gb.h>
#include <gb/hardware.h>
#include "garakuta_rogue_runtime.h"
#include "garakuta_dungeon_runtime.h"
#include "inventory.h"
#include "item_ids.h"
#include "messages.h"
#include "garakuta_message_runtime.h"
#include "field_feature_runtime.h"
#include "field_map_render_runtime.h"
#include "audio.h"

BANKREF(garakuta_rogue_runtime_bank)

typedef enum DirectionRuntime {
    DIR_DOWN_RT = 0,
    DIR_UP_RT,
    DIR_LEFT_RT,
    DIR_RIGHT_RT
} DirectionRuntime;

typedef enum ActorKindRuntime {
    ACTOR_KIND_NPC_RT = 0,
    ACTOR_KIND_ENEMY_RT = 1
} ActorKindRuntime;

typedef struct FighterRuntime {
    const char *name;
    UINT16 max_hp;
    UINT16 hp;
    UINT16 max_mp;
    UINT16 mp;
    UINT8 attack;
    UINT8 defense;
    UINT8 skill_power;
    UINT8 heal_power;
    UINT8 magic_mastery;
    UINT8 agility;
} FighterRuntime;

typedef struct ActorRuntime {
    ActorKindRuntime kind;
    UINT8 active;
    UINT8 solid;
    UINT8 talkable;
    UINT8 tx;
    UINT8 ty;
    DirectionRuntime dir;
    UINT8 walk_frame;
    UINT8 sprite_base;
    UINT8 tile_base;
    UINT8 message_id;
    FighterRuntime stats;
} ActorRuntime;

extern ActorRuntime actors[6u];
extern UINT8 current_area;
extern UINT8 player_tx;
extern UINT8 player_ty;
extern UINT8 player_dir;
extern UINT8 world_chunk_x;
extern UINT8 world_chunk_y;
void refresh_field_actors_marker(void);
void change_area_marker(UINT8 before_msg, UINT8 area, UINT8 music,
                        UINT8 tx, UINT8 ty, UINT8 dir, UINT8 after_msg);

#define ROGUE_PLAYER_MAX_HP 32u
#define ROGUE_ENEMY_MAX_HP   9u
#define ROGUE_PLAYER_DAMAGE  3u
#define ROGUE_ENEMY_DAMAGE   2u
#define ROGUE_ENEMY_ACTOR    0u

#define ROGUE_HUD_NUMBER_SPRITE_BASE 34u
#define ROGUE_HUD_NUMBER_TILE_BASE 210u
#define ROGUE_HUD_NUMBER_DIGITS 2u
#define ROGUE_HUD_SPRITE_BASE 36u
#define ROGUE_HUD_TILE_BASE 220u
#define ROGUE_HUD_SEGMENTS 4u
#define ROGUE_HUD_OBJ_PALETTE 4u
#define ROGUE_HUD_INNER_PIXELS 30u
#define CGB_PAL_AUTOINC 0x80u
#define CGB_RGB5(r,g,b) ((UINT16)((r) | ((UINT16)(g) << 5) | ((UINT16)(b) << 10)))

static UINT8 rogue_player_hp = ROGUE_PLAYER_MAX_HP;
static UINT8 rogue_enemy_area = GARAKUTA_DUNGEON_ENTRY_AREA;
static UINT8 rogue_enemy_tx = 8u;
static UINT8 rogue_enemy_ty = 8u;
static UINT8 rogue_enemy_hp = ROGUE_ENEMY_MAX_HP;
static UINT8 rogue_enemy_alive = 1u;


/* V011: compact 8x8 numeric tiles for the current HP value shown immediately
 * to the left of the 32-pixel HP bar. */
static const UINT8 rogue_hp_digit_tiles[10u * 16u] = {
    0x00u,0x00u,0x38u,0x38u,0x44u,0x44u,0x4Cu,0x4Cu,0x54u,0x54u,0x64u,0x64u,0x44u,0x44u,0x38u,0x38u,
    0x00u,0x00u,0x10u,0x10u,0x30u,0x30u,0x10u,0x10u,0x10u,0x10u,0x10u,0x10u,0x10u,0x10u,0x38u,0x38u,
    0x00u,0x00u,0x38u,0x38u,0x44u,0x44u,0x04u,0x04u,0x08u,0x08u,0x10u,0x10u,0x20u,0x20u,0x7Cu,0x7Cu,
    0x00u,0x00u,0x78u,0x78u,0x04u,0x04u,0x04u,0x04u,0x38u,0x38u,0x04u,0x04u,0x04u,0x04u,0x78u,0x78u,
    0x00u,0x00u,0x08u,0x08u,0x18u,0x18u,0x28u,0x28u,0x48u,0x48u,0x7Cu,0x7Cu,0x08u,0x08u,0x08u,0x08u,
    0x00u,0x00u,0x7Cu,0x7Cu,0x40u,0x40u,0x40u,0x40u,0x78u,0x78u,0x04u,0x04u,0x04u,0x04u,0x78u,0x78u,
    0x00u,0x00u,0x38u,0x38u,0x40u,0x40u,0x40u,0x40u,0x78u,0x78u,0x44u,0x44u,0x44u,0x44u,0x38u,0x38u,
    0x00u,0x00u,0x7Cu,0x7Cu,0x04u,0x04u,0x08u,0x08u,0x10u,0x10u,0x20u,0x20u,0x20u,0x20u,0x20u,0x20u,
    0x00u,0x00u,0x38u,0x38u,0x44u,0x44u,0x44u,0x44u,0x38u,0x38u,0x44u,0x44u,0x44u,0x44u,0x38u,0x38u,
    0x00u,0x00u,0x38u,0x38u,0x44u,0x44u,0x44u,0x44u,0x3Cu,0x3Cu,0x04u,0x04u,0x04u,0x04u,0x38u,0x38u
};

/* V012: the outer 32x8 frame is fixed.  Only the 30-pixel interior fill
 * changes with HP.  The four 8x8 OBJ tiles are rebuilt in RAM so the frame
 * never shrinks or changes shape.  Color index 1 is green; color index 2 is
 * the dark frame. */
static UINT8 rogue_hp_bar_tiles[ROGUE_HUD_SEGMENTS * 16u];

static void rogue_hud_write_green_palette(void) BANKED {
    static const UINT16 palette[4u] = {
        CGB_RGB5(31u,31u,31u),
        CGB_RGB5(3u,26u,4u),
        CGB_RGB5(0u,0u,0u),
        CGB_RGB5(12u,31u,12u)
    };
    UINT8 i;
    UINT16 c;
    if (_cpu != CGB_TYPE) return;
    OCPS_REG = (UINT8)(CGB_PAL_AUTOINC | (UINT8)(ROGUE_HUD_OBJ_PALETTE << 3u));
    for (i = 0u; i < 4u; i++) {
        c = palette[i];
        OCPD_REG = (UINT8)c;
        OCPD_REG = (UINT8)(c >> 8u);
    }
}

static void rogue_hud_build_bar_tiles(UINT8 hp) BANKED {
    UINT8 fill_pixels;
    UINT8 segment;
    UINT8 row;
    UINT8 x;
    UINT8 available;
    UINT8 fill_start;
    UINT8 local_fill;
    UINT8 low_plane;
    UINT8 high_plane;
    UINT8 tile_offset;
    UINT8 px;

    if (hp > ROGUE_PLAYER_MAX_HP) hp = ROGUE_PLAYER_MAX_HP;
    fill_pixels = (UINT8)(((UINT16)hp * ROGUE_HUD_INNER_PIXELS +
                           (ROGUE_PLAYER_MAX_HP - 1u)) / ROGUE_PLAYER_MAX_HP);

    for (segment = 0u; segment < ROGUE_HUD_SEGMENTS; segment++) {
        if (segment == 0u) {
            available = 7u;
            fill_start = 0u;
        } else if (segment == 1u) {
            available = 8u;
            fill_start = 7u;
        } else if (segment == 2u) {
            available = 8u;
            fill_start = 15u;
        } else {
            available = 7u;
            fill_start = 23u;
        }

        if (fill_pixels <= fill_start) local_fill = 0u;
        else if ((UINT8)(fill_pixels - fill_start) >= available) local_fill = available;
        else local_fill = (UINT8)(fill_pixels - fill_start);

        tile_offset = (UINT8)(segment * 16u);
        for (row = 0u; row < 8u; row++) {
            low_plane = 0u;
            high_plane = 0u;

            if (row == 0u || row == 7u) {
                high_plane = 0xFFu;
            } else {
                if (segment == 0u) high_plane |= 0x80u;
                if (segment == (ROGUE_HUD_SEGMENTS - 1u)) high_plane |= 0x01u;

                for (x = 0u; x < local_fill; x++) {
                    if (segment == 0u) px = (UINT8)(x + 1u);
                    else px = x;
                    low_plane |= (UINT8)(0x80u >> px);
                }
            }

            rogue_hp_bar_tiles[(UINT8)(tile_offset + row * 2u)] = low_plane;
            rogue_hp_bar_tiles[(UINT8)(tile_offset + row * 2u + 1u)] = high_plane;
        }
    }
}


static UINT8 rogue_current_sector_area(void) BANKED {
    return GARAKUTA_DUNGEON_AREA_FROM_SECTOR((UINT8)(world_chunk_x & 3u),
                                              (UINT8)(world_chunk_y & 3u));
}

static UINT8 rogue_abs_diff(UINT8 a, UINT8 b) BANKED {
    return (a >= b) ? (UINT8)(a - b) : (UINT8)(b - a);
}

static void rogue_enemy_sync_from_actor(void) BANKED {
    ActorRuntime *enemy;
    enemy = &actors[ROGUE_ENEMY_ACTOR];
    if (!rogue_enemy_alive || !enemy->active) return;
    rogue_enemy_tx = enemy->tx;
    rogue_enemy_ty = enemy->ty;
}

static UINT8 rogue_enemy_can_step(UINT8 tx, UINT8 ty) BANKED {
    if (tx == player_tx && ty == player_ty) return 0u;
    if (garakuta_dungeon_collision_at(current_area, tx, ty)) return 0u;
    return 1u;
}

static UINT8 rogue_enemy_try_axis(ActorRuntime *enemy, UINT8 horizontal_first) BANKED {
    UINT8 nx;
    UINT8 ny;
    nx = enemy->tx;
    ny = enemy->ty;

    if (horizontal_first) {
        if (player_tx < enemy->tx) { if (enemy->tx != 0u) nx--; enemy->dir = DIR_LEFT_RT; }
        else if (player_tx > enemy->tx) { nx++; enemy->dir = DIR_RIGHT_RT; }
        else if (player_ty < enemy->ty) { if (enemy->ty != 0u) ny--; enemy->dir = DIR_UP_RT; }
        else if (player_ty > enemy->ty) { ny++; enemy->dir = DIR_DOWN_RT; }
    } else {
        if (player_ty < enemy->ty) { if (enemy->ty != 0u) ny--; enemy->dir = DIR_UP_RT; }
        else if (player_ty > enemy->ty) { ny++; enemy->dir = DIR_DOWN_RT; }
        else if (player_tx < enemy->tx) { if (enemy->tx != 0u) nx--; enemy->dir = DIR_LEFT_RT; }
        else if (player_tx > enemy->tx) { nx++; enemy->dir = DIR_RIGHT_RT; }
    }

    if (nx >= 16u || ny >= 16u) return 0u;
    if (!rogue_enemy_can_step(nx, ny)) return 0u;
    enemy->tx = nx;
    enemy->ty = ny;
    enemy->walk_frame ^= 1u;
    return 1u;
}

static void rogue_player_defeated(void) BANKED {
    rogue_player_hp = 0u;
    garakuta_rogue_hud_draw(current_area);
    change_area_marker(MSG_BATTLE_LOSE,
                       AREA_SCENARIO_VILLAGE_BASE,
                       AUDIO_TRACK_TOWN,
                       2u, 13u, DIR_UP_RT, MSG_NONE);
}

static void rogue_enemy_attack_player(void) BANKED {
    UINT8 damage;
    damage = (rogue_player_hp < ROGUE_ENEMY_DAMAGE) ? rogue_player_hp : ROGUE_ENEMY_DAMAGE;
    if (rogue_player_hp <= damage) rogue_player_hp = 0u;
    else rogue_player_hp = (UINT8)(rogue_player_hp - damage);
    garakuta_rogue_hud_draw(current_area);
    garakuta_message_show_damage(MSG_BATTLE_ENEMY_ATTACK, damage);
    if (rogue_player_hp == 0u) rogue_player_defeated();
}

static void rogue_enemy_turn(void) BANKED {
    ActorRuntime *enemy;
    UINT8 dx;
    UINT8 dy;
    UINT8 moved;

    if (!GARAKUTA_DUNGEON_IS_AREA(current_area)) return;
    if (!rogue_enemy_alive || rogue_enemy_area != rogue_current_sector_area()) return;

    enemy = &actors[ROGUE_ENEMY_ACTOR];
    if (!enemy->active) return;

    dx = rogue_abs_diff(enemy->tx, player_tx);
    dy = rogue_abs_diff(enemy->ty, player_ty);
    if ((UINT8)(dx + dy) == 1u) {
        rogue_enemy_attack_player();
        refresh_field_actors_marker();
        return;
    }

    moved = 0u;
    if (dx >= dy) moved = rogue_enemy_try_axis(enemy, 1u);
    else moved = rogue_enemy_try_axis(enemy, 0u);
    if (!moved) {
        if (dx >= dy) moved = rogue_enemy_try_axis(enemy, 0u);
        else moved = rogue_enemy_try_axis(enemy, 1u);
    }
    (void)moved;
    rogue_enemy_sync_from_actor();
    refresh_field_actors_marker();
}

static UINT8 rogue_attack_enemy(UINT8 enemy_index) BANKED {
    ActorRuntime *enemy;
    if (!GARAKUTA_DUNGEON_IS_AREA(current_area)) return 0u;
    if (enemy_index != ROGUE_ENEMY_ACTOR || !rogue_enemy_alive || rogue_enemy_area != rogue_current_sector_area()) return 0u;
    enemy = &actors[enemy_index];
    if (!enemy->active) return 0u;

    {
        UINT8 damage;
        damage = (rogue_enemy_hp < ROGUE_PLAYER_DAMAGE) ? rogue_enemy_hp : ROGUE_PLAYER_DAMAGE;
        if (rogue_enemy_hp <= damage) rogue_enemy_hp = 0u;
        else rogue_enemy_hp = (UINT8)(rogue_enemy_hp - damage);
        enemy->stats.hp = rogue_enemy_hp;
        garakuta_message_show_damage(MSG_BATTLE_ATTACK, damage);
    }

    if (rogue_enemy_hp == 0u) {
        rogue_enemy_alive = 0u;
        enemy->active = 0u;
        enemy->solid = 0u;
        refresh_field_actors_marker();
        message_show(MSG_BATTLE_WIN);
        return 1u;
    }

    rogue_enemy_turn();
    return 1u;
}

void garakuta_rogue_reset_run(void) BANKED {
    rogue_player_hp = ROGUE_PLAYER_MAX_HP;
    rogue_enemy_area = GARAKUTA_DUNGEON_ENTRY_AREA;
    rogue_enemy_tx = 8u;
    rogue_enemy_ty = 8u;
    rogue_enemy_hp = ROGUE_ENEMY_MAX_HP;
    rogue_enemy_alive = 1u;
}

UINT8 garakuta_rogue_enemy_for_area(UINT8 area, UINT8 *tx, UINT8 *ty, UINT8 *hp) BANKED {
    if (!GARAKUTA_DUNGEON_IS_AREA(area)) return 0u;
    if (!rogue_enemy_alive || rogue_current_sector_area() != rogue_enemy_area) return 0u;
    if (tx != 0) *tx = rogue_enemy_tx;
    if (ty != 0) *ty = rogue_enemy_ty;
    if (hp != 0) *hp = rogue_enemy_hp;
    return 1u;
}

/* V015: sector seams inside the 64x64 Garakuta dungeon are not real area
 * reloads.  Keep the actor table coherent without actor_runtime_apply_area_npcs(),
 * which hides/rebuilds all six actor slots and touches up to 24 OBJ sprites.
 * Actor 0 was fully initialized when the dungeon was entered, so seam crossing
 * only needs to publish whether that one enemy belongs to the current sector. */
void garakuta_rogue_sector_changed(UINT8 area) BANKED {
    ActorRuntime *enemy;
    UINT8 sector_area;
    if (!GARAKUTA_DUNGEON_IS_AREA(area)) return;
    sector_area = rogue_current_sector_area();
    enemy = &actors[ROGUE_ENEMY_ACTOR];
    if (rogue_enemy_alive && sector_area == rogue_enemy_area) {
        enemy->active = 1u;
        enemy->solid = 1u;
        enemy->talkable = 0u;
        enemy->tx = rogue_enemy_tx;
        enemy->ty = rogue_enemy_ty;
        enemy->stats.hp = rogue_enemy_hp;
    } else {
        enemy->active = 0u;
        enemy->solid = 0u;
        enemy->talkable = 0u;
    }
}

UINT8 garakuta_rogue_player_attack_tile(UINT8 tx, UINT8 ty) BANKED {
    ActorRuntime *enemy;
    if (!GARAKUTA_DUNGEON_IS_AREA(current_area)) return 0u;

    enemy = &actors[ROGUE_ENEMY_ACTOR];
    if (rogue_enemy_alive && rogue_enemy_area == rogue_current_sector_area() && enemy->active &&
        enemy->tx == tx && enemy->ty == ty) {
        rogue_attack_enemy(ROGUE_ENEMY_ACTOR);
    } else {
        rogue_enemy_turn();
    }
    return 1u;
}

void garakuta_rogue_after_player_step(void) BANKED {
    UINT8 item_id;
    if (!GARAKUTA_DUNGEON_IS_AREA(current_area)) return;

    /* V020: current_area no longer changes at a 16x16 sector seam.  Publish
     * enemy visibility from world_chunk_x/y only after the step completes. */
    garakuta_rogue_sector_changed(current_area);

    item_id = garakuta_dungeon_take_item(current_area, player_tx, player_ty);
    if (item_id != ITEM_NONE) {
        if (inventory_add(item_id, 1u)) {
            field_map_render_runtime_refresh_metatile(current_area, player_tx, player_ty);
            message_show_treasure_item(item_id);
        }
    }
    if (GARAKUTA_DUNGEON_IS_AREA(current_area)) rogue_enemy_turn();
}

void garakuta_rogue_hud_load(void) BANKED {
    UINT8 saved_vbk;
    saved_vbk = VBK_REG;
    VBK_REG = 0u;
    set_sprite_data(ROGUE_HUD_NUMBER_TILE_BASE, 10u, rogue_hp_digit_tiles);
    rogue_hud_build_bar_tiles(ROGUE_PLAYER_MAX_HP);
    set_sprite_data(ROGUE_HUD_TILE_BASE, ROGUE_HUD_SEGMENTS, rogue_hp_bar_tiles);
    VBK_REG = saved_vbk;
    rogue_hud_write_green_palette();
}

void garakuta_rogue_hud_draw(UINT8 area) BANKED {
    UINT8 i;
    UINT8 tens;
    UINT8 ones;
    UINT8 saved_vbk;

    if (!GARAKUTA_DUNGEON_IS_AREA(area)) {
        for (i = 0u; i < ROGUE_HUD_NUMBER_DIGITS; i++) {
            move_sprite((UINT8)(ROGUE_HUD_NUMBER_SPRITE_BASE + i), 0u, 0u);
        }
        for (i = 0u; i < ROGUE_HUD_SEGMENTS; i++) {
            move_sprite((UINT8)(ROGUE_HUD_SPRITE_BASE + i), 0u, 0u);
        }
        return;
    }

    tens = (UINT8)(rogue_player_hp / 10u);
    ones = (UINT8)(rogue_player_hp % 10u);
    set_sprite_prop(ROGUE_HUD_NUMBER_SPRITE_BASE, 0u);
    set_sprite_prop((UINT8)(ROGUE_HUD_NUMBER_SPRITE_BASE + 1u), 0u);
    set_sprite_tile(ROGUE_HUD_NUMBER_SPRITE_BASE, (UINT8)(ROGUE_HUD_NUMBER_TILE_BASE + tens));
    set_sprite_tile((UINT8)(ROGUE_HUD_NUMBER_SPRITE_BASE + 1u), (UINT8)(ROGUE_HUD_NUMBER_TILE_BASE + ones));
    move_sprite(ROGUE_HUD_NUMBER_SPRITE_BASE, 8u, 16u);
    move_sprite((UINT8)(ROGUE_HUD_NUMBER_SPRITE_BASE + 1u), 16u, 16u);

    rogue_hud_build_bar_tiles(rogue_player_hp);
    saved_vbk = VBK_REG;
    VBK_REG = 0u;
    set_sprite_data(ROGUE_HUD_TILE_BASE, ROGUE_HUD_SEGMENTS, rogue_hp_bar_tiles);
    VBK_REG = saved_vbk;
    rogue_hud_write_green_palette();

    for (i = 0u; i < ROGUE_HUD_SEGMENTS; i++) {
        set_sprite_prop((UINT8)(ROGUE_HUD_SPRITE_BASE + i), ROGUE_HUD_OBJ_PALETTE);
        set_sprite_tile((UINT8)(ROGUE_HUD_SPRITE_BASE + i), (UINT8)(ROGUE_HUD_TILE_BASE + i));
        move_sprite((UINT8)(ROGUE_HUD_SPRITE_BASE + i), (UINT8)(24u + i * 8u), 16u);
    }
}
