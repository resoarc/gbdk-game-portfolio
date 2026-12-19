#pragma bank 1

#include <gb/gb.h>
#include "messages.h"
#include "actor_runtime.h"
#include "field_feature_runtime.h"
#include "sprites.h"
#include "banked_graphics.h"
#include "audio.h"
#include "scenario_interior.h"

BANKREF(actor_runtime_bank)

/*
 * rpg106:
 * Actor initialization moved out of main.c's static initializer.
 * This removes roughly 88 bytes from _INITIALIZER/_INITIALIZED pressure.
 *
 * The struct layout below intentionally mirrors main.c.
 * Keep this file updated if Actor/Fighter layout changes.
 */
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

#define NPC0_SPRITE_BASE_RT   4u
#define ENEMY0_SPRITE_BASE_RT 8u
#define TEST_ACTOR_SPRITE_BASE_RT 12u

#define PLAYER_TILE_BASE_RT   0u
#define NPC0_TILE_BASE_RT     32u
#define ENEMY0_TILE_BASE_RT   64u

#define NPC_EDITOR_SPRITE_NPC     0u
#define NPC_EDITOR_SPRITE_ENEMY   1u
#define NPC_EDITOR_SPRITE_PLAYER  2u
#define NPC_EDITOR_SPRITE_CHILD   3u
#define NPC_EDITOR_SPRITE_SOLDIER 4u
#define NPC_EDITOR_SPRITE_MERCHANT 5u
#define NPC_EDITOR_SPRITE_SIGN    6u
#define NPC_EDITOR_SPRITE_MONSTER 7u

extern ActorRuntime actors[6u];
extern UINT8 current_area;
extern UINT8 camera_px;
extern UINT8 camera_py;

BANKREF_EXTERN(sprite_data_bank)

void refresh_field_actors_marker(void);

#define EMOTION_OLD_SPRITE_BASE_RT 20u
#define EMOTION_SPRITE_BASE_RT 32u
#define EMOTION_TILE_BASE_RT 233u
#define EMOTION_OBJ_PROP_RT 0x08u /* CGB OBJ VRAM bank 1: keep JP glyph cache safe. */
#define EMOTION_OBJ_VRAM_BANK_RT 1u
#define ACTOR_AUTO_PENDING_NONE 0xFFu
#define NPC_BUBBLE_ISOLATION_DISABLE 1u

UINT8 actor_emotion_ids[3u] = {0u, 0u, 0u};
static UINT8 emotion_tiles_loaded_rt = 0u;
static UINT8 actor_emotion_active_index = ACTOR_AUTO_PENDING_NONE;
static UINT8 actor_auto_pending_area = ACTOR_AUTO_PENDING_NONE;
static UINT8 actor_auto_pending_seed = 0u;

UINT8 actor_runtime_at_tile(UINT8 tx, UINT8 ty, UINT8 *enemy_index) BANKED {
    UINT8 i;
    UINT8 npc_area;
    *enemy_index = 0xFFu;

    /* Exact banked mirror of the former main.c actor_visible_in_current_area()
     * query used by movement collision.  Moving it out of fixed Bank 0 gives
     * the wall-input fix enough permanent link margin. */
    if (current_area == AREA_FIELD) return 0u;
    npc_area = (UINT8)(current_area == AREA_TOWN || current_area == AREA_PORT ||
                       current_area == AREA_DUNGEON || current_area == AREA_RUINS ||
                       current_area == AREA_TOWER || current_area == AREA_FIELD_EAST ||
                       current_area == AREA_EAST_TOWN ||
                       current_area >= AREA_SCENARIO_VILLAGE_BASE);
    if (!npc_area) return 0u;

    for (i = 0u; i < 6u; i++) {
        if (!actors[i].active || !actors[i].solid) continue;
        if (actors[i].kind != ACTOR_KIND_NPC_RT) continue;
        if (actors[i].tx == tx && actors[i].ty == ty) return 1u;
    }
    return 0u;
}

static void actor_runtime_event_wait(UINT8 frames) BANKED;
static void actor_runtime_turn_actor(UINT8 index, UINT8 dir) BANKED;
static void actor_runtime_face_each_other(UINT8 a, UINT8 b) BANKED;
static void actor_runtime_react_slide(UINT8 index, UINT8 dir) BANKED;

void actor_runtime_load_emotion_tiles(void) BANKED {
    if ((scenario_interior_is_dungeon_area(current_area) || scenario_interior_is_ruins_area(current_area)) &&
        scenario_interior_floor(current_area) == 3u &&
        !scenario_interior_guard_defeated(current_area)) {
        /* Tile upload only. Actor state is selected by the area setup and the
         * post-restore guardian commit path. */
        set_banked_sprite_data(ENEMY0_TILE_BASE_RT, ACTOR_TOTAL_TILES, field_dragon_tiles, BANK(sprite_data_bank));
    }
#if NPC_BUBBLE_ISOLATION_DISABLE
    /* rpg470: battle-stop isolation build.  Do not touch OBJ mode or sprite
     * tile VRAM for bubbles.  If battles stop freezing in this build, the
     * previous OBJ bubble path is the prime suspect.
     */
    emotion_tiles_loaded_rt = 0u;
#else
    SPRITES_8x8;
    set_banked_sprite_data_vram_bank(EMOTION_TILE_BASE_RT, EMOTION_BUBBLE_TOTAL_TILES, emotion_bubble_tiles, BANK(sprite_data_bank), EMOTION_OBJ_VRAM_BANK_RT);
    emotion_tiles_loaded_rt = 1u;
#endif
}

void actor_runtime_hide_emotion(UINT8 index) BANKED {
    UINT8 base;
    UINT8 old_base = 0u;
    if (index >= 3u) return;

    /* rpg469:
     * Current bubble OAM is moved to 32-35 so it no longer overlaps battle
     * party icons/cursor (24-30).  Also clear the old rpg466/rpg467 slots
     * 20-31 in case a save-state or prior frame still has them visible.
     */
    if (index == 0u) {
        base = EMOTION_SPRITE_BASE_RT;
        move_sprite(base + 0u, 0u, 0u);
        move_sprite(base + 1u, 0u, 0u);
        move_sprite(base + 2u, 0u, 0u);
        move_sprite(base + 3u, 0u, 0u);
    }

#if NPC_BUBBLE_ISOLATION_DISABLE
    /* rpg663: do not clear OAM20-31; those slots are used by editor NPC slots 3-5. */
    (void)old_base;
#else
    old_base = (UINT8)(EMOTION_OLD_SPRITE_BASE_RT + (index * 4u));
    move_sprite(old_base + 0u, 0u, 0u);
    move_sprite(old_base + 1u, 0u, 0u);
    move_sprite(old_base + 2u, 0u, 0u);
    move_sprite(old_base + 3u, 0u, 0u);
#endif
}

void actor_runtime_hide_all_emotions(void) BANKED {
    actor_runtime_hide_emotion(0u);
    actor_runtime_hide_emotion(1u);
    actor_runtime_hide_emotion(2u);
}

void actor_runtime_clear_emotions(void) BANKED {
    actor_emotion_ids[0u] = ACTOR_EMOTION_NONE;
    actor_emotion_ids[1u] = ACTOR_EMOTION_NONE;
    actor_emotion_ids[2u] = ACTOR_EMOTION_NONE;
    actor_emotion_active_index = ACTOR_AUTO_PENDING_NONE;
    actor_runtime_hide_all_emotions();
}

void actor_runtime_prepare_for_battle(void) BANKED {
    UINT8 i;
    actor_runtime_clear_emotions();
    /* rpg470: aggressively sanitize the OAM area touched by the field bubble
     * experiments before battle starts.  This intentionally clears 20-39;
     * battle will redraw the party icons/cursor afterward.
     */
    for (i = 20u; i < 40u; i++) {
        move_sprite(i, 0u, 0u);
        set_sprite_prop(i, 0u);
    }
    SPRITES_8x16;
    emotion_tiles_loaded_rt = 0u;
}

static void actor_runtime_draw_emotion_one(UINT8 index) BANKED {
    INT16 x;
    INT16 y;
    UINT8 bubble;
    UINT8 visual;
    UINT8 base;
    UINT8 tile;
    ActorRuntime *a;

    if (index >= 3u) return;
    a = &actors[index];
    if (current_area == AREA_FIELD || !a->active || a->kind != ACTOR_KIND_NPC_RT) {
        actor_runtime_hide_emotion(index);
        return;
    }
    bubble = actor_emotion_ids[index];
    if (bubble == ACTOR_EMOTION_NONE || bubble > ACTOR_EMOTION_SWEAT) {
        actor_runtime_hide_emotion(index);
        return;
    }

    visual = bubble;
    if (bubble == ACTOR_EMOTION_DAZED || bubble == ACTOR_EMOTION_SWEAT) visual = ACTOR_EMOTION_QUESTION;

    x = (INT16)(((INT16)a->tx * 16) - (INT16)camera_px);
    y = (INT16)(((INT16)a->ty * 16) - (INT16)camera_py);
    if (x < -16 || y < -24 || x > 160 || y > 144) {
        actor_runtime_hide_emotion(index);
        return;
    }

    base = EMOTION_SPRITE_BASE_RT;
    tile = (UINT8)(EMOTION_TILE_BASE_RT + ((visual - 1u) * EMOTION_BUBBLE_TILE_COUNT));
    set_sprite_tile(base + 0u, tile + 0u);
    set_sprite_tile(base + 1u, tile + 1u);
    set_sprite_tile(base + 2u, tile + 2u);
    set_sprite_tile(base + 3u, tile + 3u);
    set_sprite_prop(base + 0u, EMOTION_OBJ_PROP_RT);
    set_sprite_prop(base + 1u, EMOTION_OBJ_PROP_RT);
    set_sprite_prop(base + 2u, EMOTION_OBJ_PROP_RT);
    set_sprite_prop(base + 3u, EMOTION_OBJ_PROP_RT);

    move_sprite(base + 0u, (UINT8)(x + 8),  (UINT8)(y + 0));
    move_sprite(base + 1u, (UINT8)(x + 16), (UINT8)(y + 0));
    move_sprite(base + 2u, (UINT8)(x + 8),  (UINT8)(y + 8));
    move_sprite(base + 3u, (UINT8)(x + 16), (UINT8)(y + 8));
}

void actor_runtime_draw_all_emotions(void) BANKED {
#if NPC_BUBBLE_ISOLATION_DISABLE
    /* rpg470: hard-disable bubble rendering while keeping talk logic intact.
     * This prevents OAM use, SPRITES_8x8 switches, and sprite tile uploads.
     */
    actor_runtime_hide_all_emotions();
    return;
#else
    /* rpg469:
     * Only one talk bubble is allowed at a time.  This keeps OAM usage to
     * 32-35 and avoids overlap with battle UI OAM 24-30.
     */
    if (actor_emotion_active_index == ACTOR_AUTO_PENDING_NONE ||
        actor_emotion_ids[actor_emotion_active_index] == ACTOR_EMOTION_NONE) {
        actor_runtime_hide_all_emotions();
        return;
    }

    SPRITES_8x8;
    if (!emotion_tiles_loaded_rt) actor_runtime_load_emotion_tiles();
    actor_runtime_draw_emotion_one(actor_emotion_active_index);
#endif
}

void actor_runtime_set_emotion(UINT8 index, UINT8 emotion) BANKED {
    if (index >= 3u) return;
    if (emotion > ACTOR_EMOTION_SWEAT) emotion = ACTOR_EMOTION_SWEAT;
    actor_emotion_ids[0u] = ACTOR_EMOTION_NONE;
    actor_emotion_ids[1u] = ACTOR_EMOTION_NONE;
    actor_emotion_ids[2u] = ACTOR_EMOTION_NONE;
    actor_emotion_ids[index] = emotion;
    actor_emotion_active_index = index;
    actor_runtime_draw_all_emotions();
}

void actor_runtime_react_for_talk(UINT8 index) BANKED {
    UINT8 emo;
    if (index >= 3u) return;
    emo = ACTOR_EMOTION_BLANK;
    if (current_area == AREA_TOWER) {
        emo = ACTOR_EMOTION_QUESTION;
    } else if (actors[index].message_id == MSG_BERNA_CHILDHOOD || actors[index].message_id == MSG_MIHARU_CHILD || actors[index].message_id == MSG_COAL_GIRL) {
        emo = ACTOR_EMOTION_GOOD;
    } else if (actors[index].message_id == MSG_FOREST_SMOKE || actors[index].message_id == MSG_WATERWAY_NOTE2 || actors[index].message_id == MSG_BLUE_GATE_HINT || actors[index].message_id == MSG_BLUE_DRAGON_RUMOR2) {
        emo = ACTOR_EMOTION_TROUBLE;
    } else if (actors[index].message_id == MSG_EAST_FIELD_HINT || actors[index].message_id == MSG_RUINS_NPC_SCHOLAR || actors[index].message_id == MSG_FIRE_GATE_APPROACH) {
        emo = ACTOR_EMOTION_QUESTION;
    }
    actor_emotion_ids[0u] = ACTOR_EMOTION_NONE;
    actor_emotion_ids[1u] = ACTOR_EMOTION_NONE;
    actor_emotion_ids[2u] = ACTOR_EMOTION_NONE;
    actor_emotion_ids[index] = emo;
    actor_emotion_active_index = index;
    actor_runtime_draw_all_emotions();
}

static UINT8 actor_runtime_area_has_npc_reaction(UINT8 area) BANKED {
    return (UINT8)(area == AREA_TOWN || area == AREA_PORT || area == AREA_DUNGEON || area == AREA_RUINS || area == AREA_TOWER || area == AREA_FIELD_EAST || area == AREA_EAST_TOWN);
}

void actor_runtime_prepare_auto_area(UINT8 area, UINT8 seed) BANKED {
    if (actor_runtime_area_has_npc_reaction(area)) {
        actor_auto_pending_area = area;
        actor_auto_pending_seed = seed;
    } else {
        actor_auto_pending_area = ACTOR_AUTO_PENDING_NONE;
    }
}

static UINT8 actor_runtime_auto_emotion(UINT8 area, UINT8 index) BANKED {
    UINT8 mix;
    mix = (UINT8)(actor_auto_pending_seed ^ (UINT8)(area * 13u) ^ (UINT8)(index * 37u) ^ DIV_REG);
    if (area == AREA_RUINS || area == AREA_SHRINE_OUTSKIRTS) return ACTOR_EMOTION_QUESTION;
    if (area == AREA_TOWER || area == AREA_NORTH_PASS) return (mix & 1u) ? ACTOR_EMOTION_TROUBLE : ACTOR_EMOTION_QUESTION;
    if (area == AREA_FIELD_EAST || area == AREA_BURNT_FOREST) return (mix & 1u) ? ACTOR_EMOTION_TROUBLE : ACTOR_EMOTION_BLANK;
    if (area == AREA_PORT || area == AREA_CHARCOAL_VILLAGE) return (mix & 1u) ? ACTOR_EMOTION_GOOD : ACTOR_EMOTION_TROUBLE;
    return (mix & 1u) ? ACTOR_EMOTION_GOOD : ACTOR_EMOTION_BLANK;
}

void actor_runtime_auto_reaction_area(UINT8 area) BANKED {
    UINT8 i;
    UINT8 first;
    UINT8 second;
    if (actor_auto_pending_area != area) return;
    actor_auto_pending_area = ACTOR_AUTO_PENDING_NONE;
    if (!actor_runtime_area_has_npc_reaction(area)) return;

    /* rpg467: Auto reactions are motion/turn-only now.  Bubbles are limited
     * to the period between manual talk start and talk end.
     */
    actor_runtime_clear_emotions();
    first = 0xFFu;
    second = 0xFFu;
    for (i = 0u; i < 3u; i++) {
        if (actors[i].active && actors[i].kind == ACTOR_KIND_NPC_RT) {
            if (first == 0xFFu) first = i;
            else if (second == 0xFFu) second = i;
        }
    }
    actor_runtime_event_wait(6u);

    if (first != 0xFFu && second != 0xFFu) {
        actor_runtime_face_each_other(first, second);
    } else if (first != 0xFFu) {
        actor_runtime_react_slide(first, (UINT8)((actor_auto_pending_seed & 1u) ? DIR_LEFT_RT : DIR_RIGHT_RT));
    }
    actor_runtime_clear_emotions();
}

static void actor_runtime_clear_fighter(FighterRuntime *f) BANKED {
    f->name = "";
    f->max_hp = 0u;
    f->hp = 0u;
    f->max_mp = 0u;
    f->mp = 0u;
    f->attack = 0u;
    f->defense = 0u;
    f->skill_power = 0u;
    f->heal_power = 0u;
    f->magic_mastery = 0u;
    f->agility = 0u;
}

static void actor_runtime_set_props(UINT8 sprite_base, UINT8 prop) BANKED {
    UINT8 i;
    for (i = 0u; i < 4u; i++) set_sprite_prop((UINT8)(sprite_base + i), prop);
}

static void actor_runtime_setup_npc(ActorRuntime *actor, UINT8 sprite_base, UINT8 tx, UINT8 ty, UINT8 solid, UINT8 message_id) BANKED {
    actor_runtime_clear_fighter(&actor->stats);
    actor->kind = ACTOR_KIND_NPC_RT;
    actor->active = 1u;
    actor->solid = solid;
    actor->talkable = 1u;
    actor->tx = tx;
    actor->ty = ty;
    actor->dir = DIR_DOWN_RT;
    actor->walk_frame = 0u;
    actor->sprite_base = sprite_base;
    actor->tile_base = NPC0_TILE_BASE_RT;
    actor->message_id = message_id;
    actor_runtime_set_props(sprite_base, 0u);
}

static void actor_runtime_hide_npc(ActorRuntime *actor, UINT8 sprite_base) BANKED {
    actor_runtime_clear_fighter(&actor->stats);
    actor->kind = ACTOR_KIND_NPC_RT;
    actor->active = 0u;
    actor->solid = 0u;
    actor->talkable = 0u;
    actor->tx = 0u;
    actor->ty = 0u;
    actor->dir = DIR_DOWN_RT;
    actor->walk_frame = 0u;
    actor->sprite_base = sprite_base;
    actor->tile_base = NPC0_TILE_BASE_RT;
    actor->message_id = MSG_NONE;
    actor_runtime_set_props(sprite_base, 0u);
}

static void actor_runtime_setup_enemy_template(void) BANKED {
    actor_runtime_clear_fighter(&actors[1].stats);
    actors[1].kind = ACTOR_KIND_ENEMY_RT;
    actors[1].active = 1u;
    actors[1].solid = 1u;
    actors[1].talkable = 0u;
    actors[1].tx = 7u;
    actors[1].ty = 2u;
    actors[1].dir = DIR_DOWN_RT;
    actors[1].walk_frame = 0u;
    actors[1].sprite_base = ENEMY0_SPRITE_BASE_RT;
    actors[1].tile_base = ENEMY0_TILE_BASE_RT;
    actors[1].message_id = MSG_NONE;
    actors[1].stats.name = "";
    actors[1].stats.max_hp = 20u;
    actors[1].stats.hp = 20u;
    actors[1].stats.max_mp = 0u;
    actors[1].stats.mp = 0u;
    actors[1].stats.attack = 5u;
    actors[1].stats.defense = 2u;
    actors[1].stats.skill_power = 0u;
    actors[1].stats.heal_power = 0u;
    actors[1].stats.magic_mastery = 0u;
    actors[1].stats.agility = 5u;
}


/* NPC_EDITOR_TABLE_BEGIN */
typedef struct NpcEditorDef {
    UINT8 area;
    UINT8 slot;
    UINT8 active;
    UINT8 tx;
    UINT8 ty;
    UINT8 dir;
    UINT8 message_id;
    UINT8 solid;
    UINT8 sprite_kind;
    UINT8 route_id; /* reserved for future walking-route execution */
} NpcEditorDef;

static const NpcEditorDef npc_editor_defs[] = {
    /* Dummy disabled row: SDCC/GBDK does not accept unknown-size empty initializers. */
    { AREA_FIELD, 0u, 0u, 0u, 0u, 0u, MSG_NONE, 0u, NPC_EDITOR_SPRITE_NPC, 0u },
};

static UINT8 npc_editor_sprite_base(UINT8 slot) BANKED {
    if (slot == 0u) return NPC0_SPRITE_BASE_RT;
    if (slot == 1u) return ENEMY0_SPRITE_BASE_RT;
    if (slot == 2u) return TEST_ACTOR_SPRITE_BASE_RT;
    if (slot == 3u) return 20u;
    if (slot == 4u) return 24u;
    return 28u;
}

static UINT8 npc_editor_tile_base(UINT8 sprite_kind) BANKED {
    if (sprite_kind == NPC_EDITOR_SPRITE_ENEMY || sprite_kind == NPC_EDITOR_SPRITE_MONSTER) return ENEMY0_TILE_BASE_RT;
    if (sprite_kind == NPC_EDITOR_SPRITE_PLAYER || sprite_kind == NPC_EDITOR_SPRITE_SOLDIER) return PLAYER_TILE_BASE_RT;
    return NPC0_TILE_BASE_RT;
}

static void actor_runtime_apply_editor_npcs(UINT8 area) BANKED {
    UINT8 i;
    ActorRuntime *a;
    const NpcEditorDef *n;
    for (i = 0u; i < (UINT8)(sizeof(npc_editor_defs) / sizeof(npc_editor_defs[0])); i++) {
        n = &npc_editor_defs[i];
        if (n->area != area || n->slot >= 6u) continue;
        a = &actors[n->slot];
        if (n->active) {
            actor_runtime_setup_npc(a, npc_editor_sprite_base(n->slot), n->tx, n->ty, n->solid, n->message_id);
            a->dir = (DirectionRuntime)n->dir;
            a->tile_base = npc_editor_tile_base(n->sprite_kind);
        } else {
            actor_runtime_hide_npc(a, npc_editor_sprite_base(n->slot));
        }
    }
}
/* NPC_EDITOR_TABLE_END */


void actor_runtime_apply_area_npcs(UINT8 area) BANKED {
    actor_runtime_clear_emotions();
    /* rpg137: Area-specific NPC placement.  Only actor[0] and actor[2]
     * are used for NPCs so actor[1] can remain the legacy enemy/battle
     * template.  This keeps OAM usage stable: player 4 sprites + 2 NPCs * 4.
     */
    actor_runtime_setup_enemy_template();

    if (area == AREA_TOWN) { /* はじまりのまち */
        actor_runtime_setup_npc(&actors[0], NPC0_SPRITE_BASE_RT, 4u, 8u, 1u, MSG_BERNA_MAYOR);
        actor_runtime_setup_npc(&actors[1], ENEMY0_SPRITE_BASE_RT, 8u, 8u, 1u, MSG_BERNA_BELL);
        actor_runtime_setup_npc(&actors[2], TEST_ACTOR_SPRITE_BASE_RT, 11u, 8u, 1u, MSG_BERNA_CHILDHOOD);
    } else if (area == AREA_CHARCOAL_VILLAGE) { /* 炭焼き村 */
        actor_runtime_setup_npc(&actors[0], NPC0_SPRITE_BASE_RT, 4u, 8u, 1u, MSG_COAL_CHIEF);
        actor_runtime_setup_npc(&actors[1], ENEMY0_SPRITE_BASE_RT, 9u, 8u, 1u, MSG_COAL_GIRL);
        actor_runtime_setup_npc(&actors[2], TEST_ACTOR_SPRITE_BASE_RT, 12u, 5u, 1u, MSG_BRIDGE_WORKER);
    } else if (area == AREA_BURNT_FOREST) { /* 焦げた森 */
        actor_runtime_setup_npc(&actors[0], NPC0_SPRITE_BASE_RT, 6u, 7u, 1u, MSG_FOREST_CLAW);
        actor_runtime_setup_npc(&actors[2], TEST_ACTOR_SPRITE_BASE_RT, 10u, 10u, 1u, MSG_FOREST_SMOKE);
    } else if (area == AREA_FIELD_EAST) { /* 北東フィールド */
        actor_runtime_setup_npc(&actors[0], NPC0_SPRITE_BASE_RT, 8u, 8u, 1u, MSG_EAST_FIELD_HINT);
        actor_runtime_hide_npc(&actors[2], TEST_ACTOR_SPRITE_BASE_RT);
    } else if (area == AREA_EAST_TOWN) { /* 水車町ミハル */
        actor_runtime_setup_npc(&actors[0], NPC0_SPRITE_BASE_RT, 6u, 8u, 1u, MSG_MIHARU_CHIEF);
        actor_runtime_setup_npc(&actors[2], TEST_ACTOR_SPRITE_BASE_RT, 10u, 8u, 1u, MSG_MIHARU_CHILD);
    } else if (area == AREA_TOWER) { /* 地下水路 */
        actor_runtime_setup_npc(&actors[0], NPC0_SPRITE_BASE_RT, 8u, 8u, 1u, MSG_WATERWAY_NOTE2);
        actor_runtime_setup_npc(&actors[2], TEST_ACTOR_SPRITE_BASE_RT, 12u, 8u, 1u, MSG_BLUE_DRAGON_RUMOR2);
    } else if (area == AREA_NORTH_PASS) {
        actor_runtime_setup_npc(&actors[0], NPC0_SPRITE_BASE_RT, 4u, 5u, 1u, MSG_FIRE_GATE_APPROACH);
        actor_runtime_setup_npc(&actors[2], TEST_ACTOR_SPRITE_BASE_RT, 10u, 11u, 1u, MSG_BLUE_GATE_HINT);
    } else if (area == AREA_SHRINE_OUTSKIRTS) {
        actor_runtime_setup_npc(&actors[0], NPC0_SPRITE_BASE_RT, 2u, 4u, 1u, MSG_RUINS_NPC_SCHOLAR);
        actor_runtime_setup_npc(&actors[2], TEST_ACTOR_SPRITE_BASE_RT, 10u, 12u, 1u, MSG_SHRINE_AFTER_BOSS);
    } else if (scenario_interior_is_village_area(area)) {
        /* rpg808: keep shopkeepers one tile behind the solid counter.  The
         * counter row itself owns the shop event, so buying works through the
         * wall without placing an NPC on top of the customer. */
        actor_runtime_setup_npc(&actors[0], NPC0_SPRITE_BASE_RT, 4u, 2u, 1u, MSG_NONE);
        actor_runtime_setup_npc(&actors[1], ENEMY0_SPRITE_BASE_RT, 8u, 2u, 1u, MSG_NONE);
        actor_runtime_setup_npc(&actors[2], TEST_ACTOR_SPRITE_BASE_RT, 12u, 2u, 1u, MSG_NONE);
    } else if ((scenario_interior_is_dungeon_area(area) || scenario_interior_is_ruins_area(area)) &&
               scenario_interior_floor(area) == 3u && !scenario_interior_guard_defeated(area)) {
        actor_runtime_hide_npc(&actors[0], NPC0_SPRITE_BASE_RT);
        actor_runtime_setup_npc(&actors[1], ENEMY0_SPRITE_BASE_RT, 11u, 12u, 1u, MSG_NONE);
        actors[1].tile_base = ENEMY0_TILE_BASE_RT;
        actors[1].talkable = 0u;
        actor_runtime_set_props(actors[1].sprite_base, scenario_interior_guard_palette(area));
        actor_runtime_hide_npc(&actors[2], TEST_ACTOR_SPRITE_BASE_RT);
    } else if (scenario_interior_is_dungeon_area(area) || scenario_interior_is_ruins_area(area)) {
        /* rpg811: do not leave the generic enemy template active on ordinary
         * scenario floors or after the guardian has been defeated. */
        actor_runtime_hide_npc(&actors[0], NPC0_SPRITE_BASE_RT);
        actor_runtime_hide_npc(&actors[1], ENEMY0_SPRITE_BASE_RT);
        actor_runtime_hide_npc(&actors[2], TEST_ACTOR_SPRITE_BASE_RT);
    } else {
        actor_runtime_hide_npc(&actors[0], NPC0_SPRITE_BASE_RT);
        actor_runtime_hide_npc(&actors[2], TEST_ACTOR_SPRITE_BASE_RT);
    }

    /* rpg663: extra editor NPC slots are hidden by default and then overlaid by the data table. */
    actor_runtime_hide_npc(&actors[3], npc_editor_sprite_base(3u));
    actor_runtime_hide_npc(&actors[4], npc_editor_sprite_base(4u));
    actor_runtime_hide_npc(&actors[5], npc_editor_sprite_base(5u));
    if (scenario_interior_is_village_area(area)) {
        actor_runtime_setup_npc(&actors[3], npc_editor_sprite_base(3u), 5u, 8u, 1u,
                                scenario_interior_village_name_message(area));
    }

    actor_runtime_apply_editor_npcs(area);
}


void actor_runtime_remove_scenario_guard(UINT8 area) BANKED {
    UINT8 i;
    if (area != current_area) return;
    actor_runtime_hide_npc(&actors[1], ENEMY0_SPRITE_BASE_RT);
    for (i = 0u; i < 4u; i++) {
        move_sprite((UINT8)(ENEMY0_SPRITE_BASE_RT + i), 0u, 0u);
    }
}


static void actor_runtime_event_wait(UINT8 frames) BANKED {
    UINT8 i;
    for (i = 0u; i < frames; i++) {
        audio_wait_vbl();
    }
}

static void actor_runtime_turn_actor(UINT8 index, UINT8 dir) BANKED {
    if (index >= 3u) return;
    if (!actors[index].active) return;
    actors[index].dir = (DirectionRuntime)(dir & 3u);
    actors[index].walk_frame ^= 1u;
    refresh_field_actors_marker();
    actor_runtime_draw_all_emotions();
    actor_runtime_event_wait(8u);
}

static void actor_runtime_face_each_other(UINT8 a, UINT8 b) BANKED {
    INT8 dx;
    INT8 dy;
    UINT8 adir;
    UINT8 bdir;
    if (a >= 3u || b >= 3u) return;
    if (!actors[a].active || !actors[b].active) return;

    dx = (INT8)actors[b].tx - (INT8)actors[a].tx;
    dy = (INT8)actors[b].ty - (INT8)actors[a].ty;

    if (dx < 0) {
        if ((UINT8)(-dx) >= (UINT8)((dy < 0) ? -dy : dy)) {
            adir = DIR_LEFT_RT; bdir = DIR_RIGHT_RT;
        } else if (dy < 0) {
            adir = DIR_UP_RT; bdir = DIR_DOWN_RT;
        } else {
            adir = DIR_DOWN_RT; bdir = DIR_UP_RT;
        }
    } else {
        if ((UINT8)dx >= (UINT8)((dy < 0) ? -dy : dy)) {
            adir = DIR_RIGHT_RT; bdir = DIR_LEFT_RT;
        } else if (dy < 0) {
            adir = DIR_UP_RT; bdir = DIR_DOWN_RT;
        } else {
            adir = DIR_DOWN_RT; bdir = DIR_UP_RT;
        }
    }

    actor_runtime_turn_actor(a, adir);
    actor_runtime_turn_actor(b, bdir);
}

static void actor_runtime_move_sprite_px(ActorRuntime *actor, INT16 ox, INT16 oy) BANKED {
    INT16 x;
    INT16 y;
    x = (INT16)((INT16)actor->tx * 16) - (INT16)camera_px + ox;
    y = (INT16)((INT16)actor->ty * 16) - (INT16)camera_py + oy;
    move_sprite(actor->sprite_base + 0u, (UINT8)(x + 8),  (UINT8)(y + 16));
    move_sprite(actor->sprite_base + 1u, (UINT8)(x + 16), (UINT8)(y + 16));
    move_sprite(actor->sprite_base + 2u, (UINT8)(x + 8),  (UINT8)(y + 24));
    move_sprite(actor->sprite_base + 3u, (UINT8)(x + 16), (UINT8)(y + 24));
}

static void actor_runtime_react_slide(UINT8 index, UINT8 dir) BANKED {
    ActorRuntime *a;
    UINT8 p;
    INT16 ox;
    INT16 oy;
    if (index >= 3u) return;
    a = &actors[index];
    if (!a->active) return;
    a->dir = (DirectionRuntime)(dir & 3u);
    refresh_field_actors_marker();
    for (p = 0u; p <= 4u; p += 2u) {
        ox = 0; oy = 0;
        if (dir == DIR_LEFT_RT) ox = -((INT16)p);
        else if (dir == DIR_RIGHT_RT) ox = (INT16)p;
        else if (dir == DIR_UP_RT) oy = -((INT16)p);
        else oy = (INT16)p;
        a->walk_frame ^= 1u;
        refresh_field_actors_marker();
        actor_runtime_move_sprite_px(a, ox, oy);
        actor_runtime_draw_all_emotions();
        actor_runtime_event_wait(3u);
    }
    for (p = 4u; p > 0u; p -= 2u) {
        ox = 0; oy = 0;
        if (dir == DIR_LEFT_RT) ox = -((INT16)p);
        else if (dir == DIR_RIGHT_RT) ox = (INT16)p;
        else if (dir == DIR_UP_RT) oy = -((INT16)p);
        else oy = (INT16)p;
        a->walk_frame ^= 1u;
        refresh_field_actors_marker();
        actor_runtime_move_sprite_px(a, ox, oy);
        actor_runtime_draw_all_emotions();
        actor_runtime_event_wait(3u);
    }
    a->walk_frame = 0u;
    refresh_field_actors_marker();
    actor_runtime_draw_all_emotions();
}

void actor_runtime_init_actors(void) BANKED {
    actor_runtime_apply_area_npcs(AREA_FIELD);
}
