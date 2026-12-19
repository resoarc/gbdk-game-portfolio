#pragma bank 1

#include <gb/gb.h>
#include "actor_runtime.h"
#include "messages.h"
#include "scenario_interior.h"
#include "garakuta_dungeon_runtime.h"
#include "garakuta_rogue_runtime.h"

BANKREF(actor_runtime_bank)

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

#define NPC0_SPRITE_BASE_RT 4u
#define NPC1_SPRITE_BASE_RT 8u
#define NPC2_SPRITE_BASE_RT 12u
#define NPC3_SPRITE_BASE_RT 20u
#define NPC0_TILE_BASE_RT 32u
#define ENEMY0_TILE_BASE_RT 64u

extern ActorRuntime actors[6u];

static void actor_core_clear_stats(FighterRuntime *f) BANKED {
    f->name = "";
    f->max_hp = 0u; f->hp = 0u;
    f->max_mp = 0u; f->mp = 0u;
    f->attack = 0u; f->defense = 0u;
    f->skill_power = 0u; f->heal_power = 0u;
    f->magic_mastery = 0u; f->agility = 0u;
}

static void actor_core_hide(UINT8 index, UINT8 sprite_base) BANKED {
    UINT8 i;
    ActorRuntime *a;
    if (index >= 6u) return;
    a = &actors[index];
    actor_core_clear_stats(&a->stats);
    a->kind = ACTOR_KIND_NPC_RT;
    a->active = 0u;
    a->solid = 0u;
    a->talkable = 0u;
    a->tx = 0u; a->ty = 0u;
    a->dir = DIR_DOWN_RT;
    a->walk_frame = 0u;
    a->sprite_base = sprite_base;
    a->tile_base = NPC0_TILE_BASE_RT;
    a->message_id = MSG_NONE;
    for (i = 0u; i < 4u; i++) move_sprite((UINT8)(sprite_base + i), 0u, 0u);
}

static void actor_core_setup_npc(UINT8 index, UINT8 sprite_base, UINT8 tx, UINT8 ty, UINT8 solid, UINT8 message_id) BANKED {
    ActorRuntime *a;
    if (index >= 6u) return;
    a = &actors[index];
    actor_core_clear_stats(&a->stats);
    a->kind = ACTOR_KIND_NPC_RT;
    a->active = 1u;
    a->solid = solid;
    a->talkable = (UINT8)(message_id != MSG_NONE);
    a->tx = tx; a->ty = ty;
    a->dir = DIR_DOWN_RT;
    a->walk_frame = 0u;
    a->sprite_base = sprite_base;
    a->tile_base = NPC0_TILE_BASE_RT;
    a->message_id = message_id;
}

static void actor_core_setup_enemy(UINT8 index, UINT8 sprite_base, UINT8 tx, UINT8 ty, UINT8 hp) BANKED {
    ActorRuntime *a;
    if (index >= 6u) return;
    a = &actors[index];
    actor_core_clear_stats(&a->stats);
    a->kind = ACTOR_KIND_NPC_RT;
    a->active = 1u;
    a->solid = 1u;
    a->talkable = 0u;
    a->tx = tx; a->ty = ty;
    a->dir = DIR_DOWN_RT;
    a->walk_frame = 0u;
    a->sprite_base = sprite_base;
    a->tile_base = ENEMY0_TILE_BASE_RT;
    a->message_id = MSG_NONE;
    a->stats.max_hp = hp;
    a->stats.hp = hp;
    a->stats.attack = 2u;
    a->stats.defense = 0u;
}


extern UINT8 current_area;

void actor_runtime_load_emotion_tiles(void) BANKED {
    garakuta_rogue_hud_load();
    garakuta_rogue_hud_draw(current_area);
}
void actor_runtime_clear_emotions(void) BANKED { }
void actor_runtime_prepare_for_battle(void) BANKED { }
void actor_runtime_hide_all_emotions(void) BANKED { }
void actor_runtime_draw_all_emotions(void) BANKED { }
void actor_runtime_set_emotion(UINT8 index, UINT8 emotion) BANKED { (void)index; (void)emotion; }
void actor_runtime_react_for_talk(UINT8 index) BANKED { (void)index; }
void actor_runtime_prepare_auto_area(UINT8 area, UINT8 seed) BANKED { (void)area; (void)seed; }
void actor_runtime_auto_reaction_area(UINT8 area) BANKED { (void)area; }

void actor_runtime_apply_area_npcs(UINT8 area) BANKED {
    actor_core_hide(0u, NPC0_SPRITE_BASE_RT);
    actor_core_hide(1u, NPC1_SPRITE_BASE_RT);
    actor_core_hide(2u, NPC2_SPRITE_BASE_RT);
    actor_core_hide(3u, NPC3_SPRITE_BASE_RT);
    actor_core_hide(4u, 24u);
    actor_core_hide(5u, 28u);

    if (GARAKUTA_DUNGEON_IS_AREA(area)) {
        UINT8 enemy_tx;
        UINT8 enemy_ty;
        UINT8 enemy_hp;
        if (garakuta_rogue_enemy_for_area(area, &enemy_tx, &enemy_ty, &enemy_hp)) {
            actor_core_setup_enemy(0u, NPC0_SPRITE_BASE_RT, enemy_tx, enemy_ty, enemy_hp);
        }
        return;
    }

    if (scenario_interior_is_village_area(area)) {
        /* Keep the three counter/shopkeeper positions used by the village map. */
        actor_core_setup_npc(0u, NPC0_SPRITE_BASE_RT, 4u, 2u, 1u, MSG_NONE);
        actor_core_setup_npc(1u, NPC1_SPRITE_BASE_RT, 8u, 2u, 1u, MSG_NONE);
        actor_core_setup_npc(2u, NPC2_SPRITE_BASE_RT, 12u, 2u, 1u, MSG_NONE);
        /* Generic talkable village marker/NPC. */
        actor_core_setup_npc(3u, NPC3_SPRITE_BASE_RT, 5u, 8u, 1u,
                             scenario_interior_village_name_message(area));
    }
}

void actor_runtime_remove_scenario_guard(UINT8 area) BANKED { (void)area; }

void actor_runtime_init_actors(void) BANKED {
    actor_runtime_apply_area_npcs(AREA_FIELD);
}
