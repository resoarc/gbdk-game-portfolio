
#include <gb/gb.h>
#include "audio.h"
#include "audio_dragon_return_runtime.h"
#include "dialogue.h"
#include "messages.h"
#include "jpfont.h"
#include "sprites.h"
#include "banked_graphics.h"
#include "map_data.h"
#include "main_support_runtime.h"
#include "main_field_actions_runtime.h"
#include "world_map_nav_runtime.h"
#include "main_warp_runtime.h"
#include "battle_data.h"
#include "battle_text.h"
#include "party_runtime.h"
#include "inventory.h"
#include "menu_runtime.h"
#include "event_parameter_runtime.h"
#include "actor_runtime.h"
#include "quest.h"
#include "field_feature_runtime.h"
#include "battle_skill_runtime.h"
#include "skill_defs.h"
#include "battle_growth_runtime.h"
#include "shop_runtime.h"
#include "save_runtime.h"
#include "save_bridge_runtime.h"
#include "revive_runtime.h"
#include "itil_tower_runtime.h"
#include "map_event_runtime.h"
#include "field_map_render_runtime.h"
#include "world_map_runtime.h"
#include "field_debug_runtime.h"
#include "battle_reward_runtime.h"
#include "battle_command_ui_runtime.h"
#include "battle_status_ui_runtime.h"
#include "battle_enemy_safe_runtime.h"
#include "battle_bank0_trim_runtime.h"
#include "cgb_fx_runtime.h"
#include "airship_runtime.h"
#include "scenario_interior.h"
#include "battle_runtime_driver.h"
#include "battle_runtime_legacy_api.h"

BANKREF_EXTERN(sprite_data_bank)

#define FIELD_MAP16_W 16u
#define FIELD_MAP16_H 16u
#define TOWN_MAP16_W 16u
#define TOWN_MAP16_H 16u
#define MAP16_W FIELD_MAP16_W
#define MAP16_H FIELD_MAP16_H
#define TILE16_PX 16u
#define BG_W 20u
#define BG_H 18u

#define BG_DRAW_W 32u
#define BG_DRAW_H 32u
#define DRAW_MAP16_W MAP16_W
#define DRAW_MAP16_H MAP16_H
#define SCREEN_PX_W 160u
#define SCREEN_PX_H 144u

/* rpg233: keep the field player away from OAM 0-15.
 * Battle enemies and several legacy UI paths aggressively reuse/hide OAM 0-23.
 * On field return this could leave only one quarter of the player visible on
 * some emulators/flash carts.  Use a later, field-only OAM slot and reset the
 * four player OBJ attributes every frame.
 */
#define PLAYER_SPRITE_BASE 16u
#define NPC0_SPRITE_BASE   4u
#define ENEMY0_SPRITE_BASE 8u

#define TEST_ACTOR_SPRITE_BASE 12u
#define BATTLE_PARTY_ICON0_SPRITE 24u
#define BATTLE_PARTY_ICON1_SPRITE 26u
#define BATTLE_PARTY_ICON2_SPRITE 28u
#define BATTLE_PARTY_ICON_TILE_BASE NPC0_TILE_BASE

#define PLAYER_TILE_BASE 0u
#define NPC0_TILE_BASE   32u
#define ENEMY0_TILE_BASE 64u
#define MAP_TILE_BASE    96u
#define MAP_TILE_FLOOR   (MAP_TILE_BASE + 0u)
#define MAP_TILE_WALL_TL (MAP_TILE_BASE + 1u)
#define MAP_TILE_WALL_TR (MAP_TILE_BASE + 2u)
#define MAP_TILE_WALL_BL (MAP_TILE_BASE + 3u)
#define MAP_TILE_WALL_BR (MAP_TILE_BASE + 4u)
#define MAP_TILE_CAP_TL  (MAP_TILE_BASE + 5u)
#define MAP_TILE_CAP_TR  (MAP_TILE_BASE + 6u)
#define MAP_TILE_CAP_BL  (MAP_TILE_BASE + 7u)
#define MAP_TILE_CAP_BR  (MAP_TILE_BASE + 8u)
#define MAP_TILE_TOWN_TL (MAP_TILE_BASE + 9u)
#define MAP_TILE_TOWN_TR (MAP_TILE_BASE + 10u)
#define MAP_TILE_TOWN_BL (MAP_TILE_BASE + 11u)
#define MAP_TILE_TOWN_BR (MAP_TILE_BASE + 12u)
#define MAP_TILE_FOREST_TL (MAP_TILE_BASE + 13u)
#define MAP_TILE_FOREST_TR (MAP_TILE_BASE + 14u)
#define MAP_TILE_FOREST_BL (MAP_TILE_BASE + 15u)
#define MAP_TILE_FOREST_BR (MAP_TILE_BASE + 16u)
#define MAP_TILE_DUNGEON_WALL_TL (MAP_TILE_BASE + 17u)
#define MAP_TILE_DUNGEON_WALL_TR (MAP_TILE_BASE + 18u)
#define MAP_TILE_DUNGEON_WALL_BL (MAP_TILE_BASE + 19u)
#define MAP_TILE_DUNGEON_WALL_BR (MAP_TILE_BASE + 20u)
#define MAP_TILE_DUNGEON_PIT_TL  (MAP_TILE_BASE + 21u)
#define MAP_TILE_DUNGEON_PIT_TR  (MAP_TILE_BASE + 22u)
#define MAP_TILE_DUNGEON_PIT_BL  (MAP_TILE_BASE + 23u)
#define MAP_TILE_DUNGEON_PIT_BR  (MAP_TILE_BASE + 24u)
#define MAP_TILE_CHEST_TL (MAP_TILE_BASE + 25u)
#define MAP_TILE_CHEST_TR (MAP_TILE_BASE + 26u)
#define MAP_TILE_CHEST_BL (MAP_TILE_BASE + 27u)
#define MAP_TILE_CHEST_BR (MAP_TILE_BASE + 28u)
#define FOREST_BG_X 6u
#define FOREST_BG_Y 5u

#define PLAYER_STEP_PIXELS 16u
#define WALK_ANIM_FRAMES 12u
#define ENEMY_ACTOR_INDEX 1u
#define CAMERA_CENTER_X 72u
#define CAMERA_CENTER_Y 64u
#define CAMERA_SPEED_PX 2u
#define RANDOM_ENCOUNTER_RATE 20u
#define RANDOM_ENCOUNTER_GRACE_STEPS 3u

/* rpg476: visible debug is updated from already-banked runtimes only.
 * Keep these markers as no-ops so Bank0 does not grow while chasing the
 * battle freeze.
 */
#if FIELD_DEBUG_RUNTIME_ENABLED
#define FIELD_DBG_STAGE(code) do { (void)(code); } while (0)
#define BATTLE_DBG_STAGE(code) do { (void)(code); } while (0)
#define RENDER_STEP_DBG(code) render_step_debug((UINT8)(code))
#else
#define FIELD_DBG_STAGE(code) do { (void)(code); } while (0)
#define BATTLE_DBG_STAGE(code) do { (void)(code); } while (0)
#define RENDER_STEP_DBG(code) do { (void)(code); } while (0)
#endif

#define BATTLE_MAX_ENEMY_COUNT BATTLE_DATA_MAX_ENEMIES
#define BATTLE_ENEMY0_SPRITE_BASE 0u
#define BATTLE_ENEMY1_SPRITE_BASE 8u
#define BATTLE_ENEMY2_SPRITE_BASE 16u

#define BATTLE_ENEMY_SPRITE_Y 40u
#define BATTLE_CURSOR_SPRITE 30u
#define BATTLE_CURSOR_TILE 44u
#define BATTLE_ENEMY_TILE_BASE 80u
#define BATTLE_ENEMY_TILE_COUNT 48u
#define BATTLE_MSG_X 0u
#define BATTLE_MSG_Y 13u
#define BATTLE_MSG_W 20u
#define BATTLE_MSG_H 5u

#define BATTLE_BG_SHIFT_X 0u
#define BATTLE_BG_SCROLL_X 0u
#define BATTLE_BG_X(x) ((UINT8)(x))
#define draw_bkg_box(x0, y0, w, h) jp_draw_bkg_frame(BATTLE_BG_X(x0), (y0), (w), (h))
#define battle_bkg_clear_area(x0, y0, w, h) jp_bkg_clear_area(BATTLE_BG_X(x0), (y0), (w), (h))
#define battle_put_bkg_text(col, row, text) jp_put_bkg_text(BATTLE_BG_X(col), (row), (text))
#define BATTLE_BG_Y(y) ((UINT8)(y))

#define BATTLE_DIRTY_NONE      0x00u
#define BATTLE_DIRTY_PARTY_HP  0x01u
#define BATTLE_DIRTY_PARTY_MP  0x02u
#define BATTLE_DIRTY_MESSAGE   0x04u
#define BATTLE_DIRTY_CURSOR    0x08u
#define BATTLE_DIRTY_ENEMY_OAM 0x10u
#define BATTLE_DIRTY_RESTORE_UI ((UINT8)(BATTLE_DIRTY_ENEMY_OAM | BATTLE_DIRTY_MESSAGE | BATTLE_DIRTY_CURSOR))

#define EVENT_FLAG_COUNT 36u
#define FLAG_ENEMY_DEFEATED 0u

#define GROWTH_NONE 0u
#define GROWTH_HP 1u
#define GROWTH_MP 2u
#define GROWTH_ATK 3u
#define GROWTH_DEF 4u
#define GROWTH_SKILL 5u
#define GROWTH_HEAL 6u
#define GROWTH_AGI 7u
#define GROWTH_STAT_COUNT 7u

#define PLAYER_HP_MP_MAX 999u
#define PLAYER_STAT_MAX 255u
#define ENEMY_RANK_MAX 5u

typedef struct GrowthResult {
    UINT8 actor_id;
    UINT8 stat_type;
    UINT16 old_value;
    UINT16 new_value;
} GrowthResult;

#define MENU_STATUS 0u
#define MENU_ITEM 1u
#define MENU_EQUIP 2u
#define MENU_OBJECTIVE 3u
#define MENU_COUNT 4u

/* rpg232: keep the per-direction/per-walk-frame actor sheet intact.
 * rpg231 copied the first 16x16 frame into every direction slot, so the
 * player always looked like the same sideways/right-facing sprite.
 * This flag now means "load each 4-tile frame separately", not duplicate it.
 */
#define SAFE_PER_FRAME_ACTOR_LOAD 1

typedef enum GameMode {
    MODE_MAP = 0,
    MODE_BATTLE
} GameMode;

typedef enum BattleState {
    BSTATE_PLAYER = 0,
    BSTATE_SKILL,
    BSTATE_TARGET,
    BSTATE_ALLY_TARGET,
    BSTATE_ENEMY,
    BSTATE_WIN,
    BSTATE_LOSE,
    BSTATE_ESCAPE
} BattleState;

typedef enum CommandType {
    CMD_ATTACK = 0,
    CMD_MAGIC,
    CMD_SKILL,
    CMD_ITEM,
    CMD_DEFEND,
    CMD_RUN,
    CMD_COUNT
} CommandType;

typedef enum Direction {
    DIR_DOWN = 0,
    DIR_UP,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef enum ActorKind {
    ACTOR_KIND_NPC = 0,
    ACTOR_KIND_ENEMY
} ActorKind;

typedef struct Fighter {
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
} Fighter;

typedef struct Actor {
    ActorKind kind;
    UINT8 active;
    UINT8 solid;
    UINT8 talkable;
    UINT8 tx;
    UINT8 ty;
    Direction dir;
    UINT8 walk_frame;
    UINT8 sprite_base;
    UINT8 tile_base;
    UINT8 message_id;
    Fighter stats;
} Actor;

Actor actors[6u];
#define ACTOR_COUNT ((UINT8)(sizeof(actors) / sizeof(actors[0])))

static GameMode game_mode;
static BattleState battle_state;
static UINT8 menu_index;
UINT8 rand_seed;
static UINT8 encounter_grace_steps;
UINT8 event_flags[EVENT_FLAG_COUNT];
UINT8 last_growth_type;
GrowthResult last_growth;
UINT8 battle_enemy_rank;
static UINT8 cave_boss_battle_pending;
SaveSnapshot save_snapshot_work;

static UINT8 prev_keys;
static UINT8 current_enemy_index;
UINT8 current_area;
UINT8 camera_tx;
UINT8 camera_ty;
UINT8 camera_px;
UINT8 camera_py;
UINT8 camera_target_px;
UINT8 camera_target_py;
static Fighter player_battle;
static Fighter enemy_battles[BATTLE_MAX_ENEMY_COUNT];
static BattleEnemyData battle_enemy_data_slots[BATTLE_MAX_ENEMY_COUNT];
static UINT8 battle_enemy_sprite_kinds[BATTLE_MAX_ENEMY_COUNT];
static UINT8 battle_enemy_size_kinds[BATTLE_MAX_ENEMY_COUNT];
/* rpg481: keep alive flags out of the stack while step-debug is active.
 * D62 freeze happened at battle_refresh_enemy_sprites_compact(), right before
 * passing a local stack array to the banked enemy BG draw routine.
 */
static UINT8 battle_enemy_alive_flags_cached[BATTLE_MAX_ENEMY_COUNT];
static UINT8 battle_enemy_count;
static UINT8 battle_target_index;
static UINT8 battle_pending_action;
static UINT8 battle_dirty_flags;
static const char *battle_message_text;
static UINT8 battle_first_player_refresh_pending;
static UINT8 force_boss_bgm_once;
static UINT8 battle_screen_ready;
static UINT8 battle_tall_priority_active;
static UINT8 battle_party_turn_slot;
static UINT8 battle_selected_skill;
static UINT8 battle_guard_flags;
#define enemy_battle (enemy_battles[battle_target_index])
UINT16 player_max_hp_stat;
UINT16 player_max_mp_stat;
UINT8 player_attack_stat;
UINT8 player_defense_stat;
UINT8 player_skill_power_stat;
UINT8 player_heal_power_stat;
UINT8 player_agility_stat;
UINT8 player_tx;
UINT8 player_ty;
UINT8 spawn_player_tx;
UINT8 spawn_player_ty;
UINT8 player_px;
UINT8 player_py;
UINT16 player_world_px;
UINT16 player_world_py;
UINT8 player_target_tx;
UINT8 player_target_ty;
UINT8 player_target_px;
UINT8 player_target_py;
UINT8 player_dir;
UINT8 walk_frame;
UINT8 player_moving;
static INT8 player_vx;
static INT8 player_vy;
UINT8 move_pixels_remaining;
UINT8 walk_anim_counter;


static void set_player_frame(Direction dir, UINT8 frame);
static void move_player_sprite_px(INT16 px, INT16 py);
static void set_actor_frame(const Actor *actor);
static void move_actor_sprite(const Actor *actor);
static void hide_actor_sprite(const Actor *actor);
static UINT8 actor_visible_in_current_area(const Actor *actor);
void draw_all_actors(void);
static void load_actor_sprite_data_safe(UINT8 tile_base, const unsigned char *tiles);
static void init_map_sprites(void);
void restore_field_vram_state(void);
static void load_map_mode(void);
static UINT8 map16_is_blocked(UINT8 tx, UINT8 ty);
static UINT8 actor_at_tile(UINT8 tx, UINT8 ty, UINT8 *enemy_index);
#define map_event_at_tile(tx, ty) field_feature_map_event(current_area, (tx), (ty))
#define CAMERA_MAX_PX_X ((UINT8)((MAP16_W * TILE16_PX > SCREEN_PX_W) ? (MAP16_W * TILE16_PX - SCREEN_PX_W) : 0u))
#define CAMERA_MAX_PX_Y ((UINT8)((MAP16_H * TILE16_PX > SCREEN_PX_H) ? (MAP16_H * TILE16_PX - SCREEN_PX_H) : 0u))
static void check_step_event(void);
static void begin_preloaded_special_battle(void);
void begin_special_battle_marker(UINT8 special_area);
static UINT8 airship_try_action(void);

static void start_move(Direction dir);
static void update_player_movement(void);
static void map_input(void);
static void draw_battle_enemy_names(void);
static void draw_battle_message_area(void);
static void battle_prepare_first_command_ui(void);
static void battle_enter_render_once(void);
#if FIELD_DEBUG_RUNTIME_ENABLED
static void render_step_debug(UINT8 code);
#endif
static void battle_update_dirty(void);
static void battle_set_message_dirty(const char *text);
void battle_show_message(const char *text);
void battle_show_damage_message(const char *prefix, UINT16 value);


static void battle_move_command_cursor_obj(void);
static void battle_move_target_cursor_obj(void);
static void battle_hide_command_cursor_obj(void);
static void battle_start_target_select(UINT8 action_id);
static UINT8 battle_select_next_alive_target(UINT8 forward);
static void battle_target_input(void);
static void battle_flash_enemy_sprite(UINT8 enemy_index);
static void battle_refresh_enemy_sprites_compact(UINT8 hide_first);


static void battle_reset_bg_origin(void);
static void battle_hide_window_and_reset_scroll(void);
static void hide_all_sprites_safe(void);
static void battle_copy_enemy_from_data(UINT8 slot);
static void battle_copy_all_enemies_from_data(void);
static UINT8 battle_select_first_alive(void);
static UINT8 battle_ensure_selected_alive(void);
static void draw_battle_menu(void);
static void update_battle_menu_cursor(UINT8 old_index, UINT8 new_index);
static void update_battle_status(void);
static void init_battle_from_enemy(UINT8 enemy_index);
static UINT8 field_random_encounter_should_start(void);
static void battle_start_effect(void);
static void enter_battle_screen(void);
static void init_random_battle_from_field(void);
static void battle_prepare_enemy_rank(void);
static void return_to_map_after_battle(UINT8 won);
static void battle_load_current_actor(Fighter *out);
static UINT8 battle_select_next_party_turn(void);
static void battle_finish_party_action(void);
static void battle_heal_actor_slot(UINT8 target_slot, UINT16 amount);
static void player_attack(void);
static void player_run(void);
static void battle_skill_input(void);
static void battle_ally_target_input(void);
static void enemy_turn(void);
static void battle_input(void);
static void init_game(void);


static UINT8 airship_try_action(void) {
    UINT8 result;
    UINT8 enemy_index;
    UINT8 blocked;
    UINT8 object_kind;

    blocked = 0u;
    object_kind = 0u;
    if (airship_boarded_public) {
        enemy_index = 0xFFu;
        blocked = map16_is_blocked(player_tx, player_ty);
        object_kind = current_object16_at(player_tx, player_ty);
        if (actor_at_tile(player_tx, player_ty, &enemy_index)) blocked = 1u;
    }

    result = airship_runtime_try_action(blocked, object_kind);
    if (result == AIRSHIP_ACTION_NONE) return 0u;

    player_moving = 0u;
    move_pixels_remaining = 0u;
    walk_frame = 0u;
    walk_anim_counter = 0u;

    if (result == AIRSHIP_ACTION_BOARDED) {
        /* rpg783:
         * Keep the already visible field on screen while boarding.  The
         * airship is always on the current or immediately adjacent world
         * tile, so the rolling world cache already contains the required BG.
         * Rebuilding the whole map after blanking the LCD produced a conspicuous
         * white flash.  Only synchronize absolute position and replace OAM
         * tiles/positions during VBlank; normal camera streaming catches up
         * on the following frames.
         */
        field_map_render_runtime_stream_band_cancel();
        field_map_render_runtime_sync_player_world();
        wait_vbl_done();
        draw_all_actors();
        return 1u;
    }

    draw_all_actors();
    return 1u;
}

static void set_player_frame(Direction dir, UINT8 frame) {
    UINT8 base;

    /* rpg819: a loaded direction/frame must never select NPC/BG tile ranges. */
    dir = (Direction)((UINT8)dir & 3u);
    frame &= 1u;

    if (airship_boarded_public) {
        airship_runtime_set_player_tiles();
        return;
    }

    /* rpg233: keep field player OBJ mode/properties clean after battle. */
    SPRITES_8x8;
    set_sprite_prop(PLAYER_SPRITE_BASE + 0u, 0u);
    set_sprite_prop(PLAYER_SPRITE_BASE + 1u, 0u);
    set_sprite_prop(PLAYER_SPRITE_BASE + 2u, 0u);
    set_sprite_prop(PLAYER_SPRITE_BASE + 3u, 0u);

    base = (UINT8)(((UINT8)dir * 2u + frame) * 4u);
    set_sprite_tile(PLAYER_SPRITE_BASE + 0u, PLAYER_TILE_BASE + base + 0u);
    set_sprite_tile(PLAYER_SPRITE_BASE + 1u, PLAYER_TILE_BASE + base + 1u);
    set_sprite_tile(PLAYER_SPRITE_BASE + 2u, PLAYER_TILE_BASE + base + 2u);
    set_sprite_tile(PLAYER_SPRITE_BASE + 3u, PLAYER_TILE_BASE + base + 3u);
}

static void move_player_sprite_px(INT16 px, INT16 py) {
    if (airship_boarded_public) {
        /* rpg789: the banked airship renderer owns the fixed-screen rider
         * decision.  Keeping this branch out of bank 0 restores linker room
         * while preserving the rpg788 high-speed visual lock. */
        airship_runtime_move_rider(px, py);
        return;
    }
    if (px < -16 || py < -16 || px > 160 || py > 144) {
        move_sprite(PLAYER_SPRITE_BASE + 0u, 0u, 0u);
        move_sprite(PLAYER_SPRITE_BASE + 1u, 0u, 0u);
        move_sprite(PLAYER_SPRITE_BASE + 2u, 0u, 0u);
        move_sprite(PLAYER_SPRITE_BASE + 3u, 0u, 0u);
        return;
    }
    move_sprite(PLAYER_SPRITE_BASE + 0u, (UINT8)(px + 8),  (UINT8)(py + 16));
    move_sprite(PLAYER_SPRITE_BASE + 1u, (UINT8)(px + 16), (UINT8)(py + 16));
    move_sprite(PLAYER_SPRITE_BASE + 2u, (UINT8)(px + 8),  (UINT8)(py + 24));
    move_sprite(PLAYER_SPRITE_BASE + 3u, (UINT8)(px + 16), (UINT8)(py + 24));
}

static void set_actor_frame(const Actor *actor) {
    UINT8 base;
    base = (UINT8)(actor->tile_base + (((UINT8)actor->dir * 2u + actor->walk_frame) * 4u));
    set_sprite_tile(actor->sprite_base + 0u, base + 0u);
    set_sprite_tile(actor->sprite_base + 1u, base + 1u);
    set_sprite_tile(actor->sprite_base + 2u, base + 2u);
    set_sprite_tile(actor->sprite_base + 3u, base + 3u);
}

static void move_actor_sprite(const Actor *actor) {
    INT16 x;
    INT16 y;
    x = main_support_screen_x(main_support_field_stream_area_active(), actor_px(actor->tx), camera_px);
    y = main_support_screen_y(main_support_field_stream_area_active(), actor_py(actor->ty), camera_py);
    if (x < -16 || y < -16 || x > 160 || y > 144) {
        hide_actor_sprite(actor);
        return;
    }
    move_sprite(actor->sprite_base + 0u, (UINT8)(x + 8),  (UINT8)(y + 16));
    move_sprite(actor->sprite_base + 1u, (UINT8)(x + 16), (UINT8)(y + 16));
    move_sprite(actor->sprite_base + 2u, (UINT8)(x + 8),  (UINT8)(y + 24));
    move_sprite(actor->sprite_base + 3u, (UINT8)(x + 16), (UINT8)(y + 24));
}

static void hide_actor_sprite(const Actor *actor) {
    move_sprite(actor->sprite_base + 0u, 0u, 0u);
    move_sprite(actor->sprite_base + 1u, 0u, 0u);
    move_sprite(actor->sprite_base + 2u, 0u, 0u);
    move_sprite(actor->sprite_base + 3u, 0u, 0u);
}

static UINT8 actor_visible_in_current_area(const Actor *actor) {
    if (current_area == AREA_FIELD) {
        
        return 0u;
    }

    if (current_area == AREA_TOWN || current_area == AREA_PORT || current_area == AREA_DUNGEON || current_area == AREA_RUINS || current_area == AREA_TOWER || current_area == AREA_FIELD_EAST || current_area == AREA_EAST_TOWN || current_area >= AREA_SCENARIO_VILLAGE_BASE) {
        return (UINT8)(actor->kind == ACTOR_KIND_NPC);
    }

    return 0u;
}

void draw_all_actors(void) {
    UINT8 i;
    set_player_frame(player_dir, walk_frame);
    move_player_sprite_px(main_support_screen_x(main_support_field_stream_area_active(), player_px, camera_px), main_support_screen_y(main_support_field_stream_area_active(), player_py, camera_py));
    for (i = 0u; i < ACTOR_COUNT; i++) {
        if (actors[i].active && actor_visible_in_current_area(&actors[i])) {
            set_actor_frame(&actors[i]);
            move_actor_sprite(&actors[i]);
        } else {
            hide_actor_sprite(&actors[i]);
        }
    }
    airship_runtime_draw_marker(current_area, camera_px, camera_py);
    /* rpg473: full bubble isolation.  Do not call the banked bubble draw path
     * from the field render loop while battle freeze is under investigation.
     */
}

static void move_all_actor_sprites_only(void) {
    UINT8 i;

    /* rpg645:
     * Streaming fields move the camera every pixel while the player is walking.
     * Calling draw_all_actors() there was expensive because it re-selected OBJ
     * tiles for every actor every frame.  During the scroll phase only screen
     * positions need to follow the camera; frame tiles are already set by
     * update_player_movement() or by the full redraw at step boundaries.
     */
    move_player_sprite_px(main_support_screen_x(main_support_field_stream_area_active(), player_px, camera_px), main_support_screen_y(main_support_field_stream_area_active(), player_py, camera_py));
    for (i = 0u; i < ACTOR_COUNT; i++) {
        if (actors[i].active && actor_visible_in_current_area(&actors[i])) {
            move_actor_sprite(&actors[i]);
        } else {
            hide_actor_sprite(&actors[i]);
        }
    }
    airship_runtime_draw_marker(current_area, camera_px, camera_py);
}

void refresh_field_actors_marker(void) {
    draw_all_actors();
}

static void load_actor_sprite_data_safe(UINT8 tile_base, const unsigned char *tiles) {
    UINT8 saved_vbk;
#if SAFE_PER_FRAME_ACTOR_LOAD
    UINT8 frame;
    const unsigned char *frame_tiles;
#endif

    /* rpg819: title/logo and CGB attribute drawing can leave VBK on bank 1.
     * Actor OAM uses property bank 0, so force every direction/walk frame into
     * OBJ tile bank 0 before the first post-load movement changes the tile ID. */
    saved_vbk = VBK_REG;
    VBK_REG = VBK_TILES;
#if SAFE_PER_FRAME_ACTOR_LOAD

    /* Actor sheets are 4 directions x 2 walk frames.
     * One 16x16 frame = 4 OBJ tiles = 64 bytes.
     *
     * rpg231 accidentally passed the same base pointer for every frame:
     *   set_banked_sprite_data(tile_base + frame*4, 4, tiles, bank)
     * This made all eight frame slots contain frame 0, so changing
     * player_dir / walk_frame could not change the displayed sprite.
     *
     * Keep the safe 4-tile chunked VRAM transfer, but advance the pointer
     * to the matching frame in the banked sheet.
     */
    for (frame = 0u; frame < (UINT8)(ACTOR_TOTAL_TILES / ACTOR_TILE_COUNT); frame++) {
        frame_tiles = tiles + ((UINT16)frame * (UINT16)ACTOR_TILE_COUNT * 16u);
        set_banked_sprite_data((UINT8)(tile_base + frame * ACTOR_TILE_COUNT), ACTOR_TILE_COUNT, frame_tiles, BANK(sprite_data_bank));
    }
#else
    set_banked_sprite_data(tile_base, ACTOR_TOTAL_TILES, tiles, BANK(sprite_data_bank));
#endif
    VBK_REG = saved_vbk;
}

static void init_map_sprites(void) {
    SPRITES_8x8;
    
    load_actor_sprite_data_safe(PLAYER_TILE_BASE, heroine_glasses_tiles);
    load_actor_sprite_data_safe(NPC0_TILE_BASE,   npc_tiles);
    load_actor_sprite_data_safe(ENEMY0_TILE_BASE, enemy_tiles);
    airship_runtime_load_tiles();
    actor_runtime_load_emotion_tiles();
    draw_all_actors();
}


void restore_field_vram_state(void) {
    DISPLAY_OFF;
    HIDE_WIN;
    SHOW_BKG;
    SHOW_SPRITES;

    
    hide_all_sprites_safe();

    
    field_map_render_runtime_draw(current_area);
    apply_camera_scroll();
    jp_init();
    init_map_sprites();

    DISPLAY_ON;
}

static void load_map_mode(void) {
    DISPLAY_OFF;
    SHOW_BKG;
    SHOW_SPRITES;
    HIDE_WIN;
    hide_all_sprites_safe();
    /* rpg819: never let a queued overworld band repaint a loaded town on the
     * first step.  snap_camera_to_player() will prime streaming only for a
     * genuine world area. */
    field_map_render_runtime_stream_band_cancel();
    snap_camera_to_player();
    field_map_render_runtime_draw(current_area);
    apply_camera_scroll();

    /* COIN_LAUNDRY_V021: the full-screen title owns almost all Bank-0 BG
     * tile data.  Rebuild the JP glyph/frame reservation before the first
     * field frame, exactly as menu entry already does.  Hub artwork stays in
     * CGB BG tile-data Bank 1, so this cannot overwrite either hub map. */
    jp_init();

    init_map_sprites();
    DISPLAY_ON;
}

static UINT8 map16_is_blocked(UINT8 tx, UINT8 ty) {
    if (tx >= MAP16_W || ty >= MAP16_H) return 1u;
    return current_collision16_at(tx, ty);
}

static UINT8 actor_at_tile(UINT8 tx, UINT8 ty, UINT8 *enemy_index) {
    UINT8 i;
    *enemy_index = 0xFFu;
    for (i = 0u; i < ACTOR_COUNT; i++) {
        if (!actors[i].active || !actors[i].solid) continue;
        if (!actor_visible_in_current_area(&actors[i])) continue;
        if (actors[i].tx == tx && actors[i].ty == ty) {
            if (actors[i].kind == ACTOR_KIND_ENEMY) *enemy_index = i;
            return 1u;
        }
    }
    return 0u;
}

#define MSG_NONE_LOCAL 0xFFu

void change_area_marker(UINT8 before_msg, UINT8 area, UINT8 music, UINT8 tx, UINT8 ty, UINT8 dir, UINT8 after_msg) {
    dialogue_location_cancel();
    if (before_msg != MSG_NONE_LOCAL) message_show(before_msg);
    field_transition_spiral_close();
    if (world_map_runtime_is_chunked_area(area)) {
        if (!world_map_runtime_is_chunked_area(current_area)) {
            /* rpg643: keep the last overworld chunk when returning from a
             * town/interior.  Resetting here made edited 2x maps re-enter the
             * wrong logical chunk and left sprites visually out of sync.
             */
        }
        current_area = world_map_runtime_current_area();
    } else {
        /* Preserve world_chunk_x/y while inside towns/dungeons so exits can
         * rebuild the correct streamed overworld chunk.
         */
        current_area = area;
    }
    actor_runtime_apply_area_npcs(current_area);
    actor_runtime_prepare_auto_area(current_area, (UINT8)(DIV_REG ^ current_area ^ tx ^ ty ^ world_chunk_x ^ world_chunk_y));
    audio_play_music(music);
    encounter_grace_steps = RANDOM_ENCOUNTER_GRACE_STEPS;
    warp_player_to_tile(tx, ty, dir);
    init_map_sprites();
    actor_runtime_auto_reaction_area(current_area);
    draw_all_actors();

    /* rpg864: the black full-screen WIN remains visible while the destination
     * is generated.  Reveal the completed BG centre-to-edge, then restore OBJ
     * only after every transition cell is stable. */
    field_transition_spiral_open();
    draw_all_actors();
    SHOW_SPRITES;
    audio_wait_vbl();

    /* The facility-name WIN begins on the first stable destination frame. */
    if (after_msg != MSG_NONE_LOCAL) message_show(after_msg);
    draw_all_actors();
}

void enter_itil_tower_marker(void) {
    itil_tower_start();
    change_area_marker(MSG_NONE_LOCAL, AREA_TOWER, AUDIO_TRACK_DUNGEON, 2u, 13u, DIR_UP, MSG_NONE_LOCAL);
    itil_tower_show_floor_banner();
    field_map_render_runtime_draw(current_area);
    apply_camera_scroll();
    draw_all_actors();
}

void leave_itil_tower_marker(void) {
    change_area_marker(MSG_DUNGEON_EXIT, AREA_FIELD, AUDIO_TRACK_FIELD, 8u, 14u, DIR_DOWN, MSG_NONE_LOCAL);
}

void advance_itil_tower_marker(void) {
    /* rpg611: bisection buildability trim.
     * Disable only ITIL tower floor advance so rpg557-line can link.
     * Enemy BG/Bank31 4x4 code is intentionally untouched for regression testing.
     */
    return;
}


static UINT8 field_random_encounter_should_start(void) {
    return field_feature_random_encounter_should_start_runtime(
        current_area,
        (UINT8)(game_mode == MODE_MAP && !dialogue_is_active() && !player_moving),
        player_tx,
        player_ty,
        &encounter_grace_steps,
        &rand_seed,
        RANDOM_ENCOUNTER_RATE
    );
}


static void check_step_event(void) {
    UINT8 event_id;
    if (airship_boarded_public) return;
    event_id = map_event_at_tile(player_tx, player_ty);
    if (map_event_runtime_apply_transition(event_id, current_area)) return;
    if (event_id != MAP_EVENT_NONE && map_event_runtime_apply_special_event(event_id, current_area)) return;
    if (event_id == MAP_EVENT_HEAL_SPRING) {
        field_feature_activate_heal_spring_runtime();
        draw_all_actors();
        return;
    }
    if (event_id != MAP_EVENT_NONE) return;

    if ((current_area == AREA_DUNGEON || current_area == AREA_RUINS || current_area == AREA_TOWER || current_area == AREA_CAVE_1 || current_area == AREA_CAVE_2 || current_area == AREA_CAVE_3 || current_area == AREA_CAVE_4) && current_object16_at(player_tx, player_ty) == 5u) {
        party_damage_active(0u, 2u);
        message_show(MSG_TRAP_DAMAGE);
        draw_all_actors();
        return;
    }

    if (field_random_encounter_should_start()) {
        FIELD_DBG_STAGE(1u); /* F1: random encounter decided */
        game_mode = MODE_BATTLE;
        player_moving = 0u;
        FIELD_DBG_STAGE(2u); /* F2: before random battle setup */
        init_random_battle_from_field();
        FIELD_DBG_STAGE(3u); /* F3: after random battle setup */
        enter_battle_screen();
    }
}

static void begin_preloaded_special_battle(void) {
    FIELD_DBG_STAGE(4u); /* F4: special/preloaded battle begin */
    game_mode = MODE_BATTLE;
    current_enemy_index = 0xFFu;
    /* rpg359: special encounters are generated from fixed valid tables,
     * so avoid extra Bank0 clamp code here.
     */
    battle_copy_all_enemies_from_data();
    battle_prepare_enemy_rank();
    battle_select_first_alive();
    menu_index = 0u;
    battle_guard_flags = 0u;
    battle_state = BSTATE_PLAYER;
    FIELD_DBG_STAGE(5u); /* F5: special/preloaded setup complete */
    enter_battle_screen();
}

void begin_special_battle_marker(UINT8 special_area) {
    if (special_area == BATTLE_AREA_SPECIAL_CAVE_BOSS) {
        cave_boss_battle_pending = 1u;
    }
    if (special_area >= BATTLE_AREA_SPECIAL_CAVE_BOSS) {
        force_boss_bgm_once = 1u;
    }
    FIELD_DBG_STAGE(6u); /* F6: before special battle data load */
    battle_data_load_random_area(0u, special_area, battle_enemy_data_slots, &battle_enemy_count);
    FIELD_DBG_STAGE(7u); /* F7: after special battle data load */
    begin_preloaded_special_battle();
}


static void start_move(Direction dir) {
    UINT8 next_tx;
    UINT8 next_ty;
    UINT8 enemy_index;
    UINT8 edge_result;
    UINT8 cross_area;
    UINT8 cross_tx;
    UINT8 cross_ty;

    if (dialogue_is_active() || player_moving) return;

    next_tx = player_tx;
    next_ty = player_ty;
    player_dir = dir;

    edge_result = world_map_runtime_try_edge_move(current_area, player_tx, player_ty, (UINT8)dir,
                                                  &cross_area, &cross_tx, &cross_ty);
    if (edge_result == WORLD_EDGE_BLOCKED) {
        set_player_frame(player_dir, 0u);
        return;
    }
    if (edge_result == WORLD_EDGE_CROSSED) {
        /* rpg636/rpg670: true no-transition stream step for both walking and airship. */
        current_area = cross_area;
        next_tx = cross_tx;
        next_ty = cross_ty;
        goto begin_stream_move;
    }

    switch (dir) {
        case DIR_UP:
            if (next_ty == 0u) { set_player_frame(player_dir, 0u); return; }
            next_ty--;
            break;
        case DIR_DOWN:
            next_ty++;
            break;
        case DIR_LEFT:
            if (next_tx == 0u) { set_player_frame(player_dir, 0u); return; }
            next_tx--;
            break;
        case DIR_RIGHT:
            next_tx++;
            break;
        default:
            return;
    }

begin_stream_move:
    /* rpg891: validate a walking step before touching the rolling streamer.
     * rpg890 queued a banked BG job and immediately cancelled it when the
     * destination was a wall or NPC.  Repeating that pair while holding toward
     * a wall caused a visible input pause even though the player never moved. */
    if (!airship_boarded_public) {
        enemy_index = 0xFFu;
        if (map16_is_blocked(next_tx, next_ty)) { set_player_frame(player_dir, 0u); return; }
        if (actor_at_tile(next_tx, next_ty, &enemy_index)) {
            if (enemy_index != 0xFFu) {
                field_map_render_runtime_stream_band_cancel();
                FIELD_DBG_STAGE(8u); /* F8: contact enemy battle decided */
                game_mode = MODE_BATTLE;
                player_moving = 0u;
                FIELD_DBG_STAGE(9u); /* F9: before contact battle setup */
                init_battle_from_enemy(enemy_index);
                FIELD_DBG_STAGE(10u); /* F10: after contact battle setup */
                enter_battle_screen();
            }
            else { set_player_frame(player_dir, 0u); }
            return;
        }
    }

    if (main_support_field_stream_area_active()) {
        field_map_render_runtime_stream_band_queue(current_area, next_tx, next_ty, (UINT8)dir);
    } else {
        field_map_render_runtime_stream_band_cancel();
    }

    player_target_tx = next_tx;
    player_target_ty = next_ty;
    player_target_px = actor_px(next_tx);
    player_target_py = actor_py(next_ty);
    player_vx = 0;
    player_vy = 0;
    if (dir == DIR_LEFT) player_vx = -1;
    else if (dir == DIR_RIGHT) player_vx = 1;
    else if (dir == DIR_UP) player_vy = -1;
    else if (dir == DIR_DOWN) player_vy = 1;

    player_moving = 1u;
    move_pixels_remaining = PLAYER_STEP_PIXELS;
    walk_anim_counter = 0u;
    walk_frame = 0u;

    /* rpg782:
     * Do not re-select every actor tile at every map-cell boundary.  Their
     * frames are already valid; only the player direction and screen
     * positions need updating while a held direction chains into the next
     * cell.  This removes the visible hitch between steps.
     */
    if (main_support_field_stream_area_active()) {
        /* rpg889: arming a step does not change the player world position.
         * Keep the previous centered shadow-OAM coordinates until the map-frame
         * camera update stages the one final position.  Moving actors here with
         * the old camera could be captured by an overrun VBlank and cause the
         * same horizontal shake as the mid-step write. */
        if (!airship_boarded_public) set_player_frame(player_dir, walk_frame);
    } else {
        draw_all_actors();
    }
}

static void update_player_movement(void) {
    UINT8 step_px;
    UINT8 keys;

    if (!player_moving) return;

    keys = joypad();
    if (airship_boarded_public) {
        /* rpg787: these constants come from airship_runtime.h.  main.rel has an
         * explicit Makefile dependency on that header so cached web builds
         * cannot keep an older 1px/2px flight speed. */
        step_px = (keys & J_B) ? AIRSHIP_BURST_STEP_PX : AIRSHIP_FAST_STEP_PX;
    } else {
        step_px = (keys & J_B) ? 2u : 1u;
        if (party_debug_escape_accessory_equipped()) {
            step_px = (UINT8)(step_px + 2u);
        }
    }

    /* rpg646: spread the incoming BG band over the walking frames so the
     * first frame of a step does not hitch.
     */
    field_map_render_runtime_stream_band_pump();

    while (step_px != 0u && move_pixels_remaining > 0u) {
        player_px = (UINT8)(player_px + player_vx);
        player_py = (UINT8)(player_py + player_vy);
        if (main_support_field_stream_area_active()) field_map_render_runtime_advance_player_world(player_vx, player_vy);
        move_pixels_remaining--;
        step_px--;
    }

    /* rpg446:
     * Use distance moved, not elapsed frame count, for the walk animation.
     * Normal speed: 16px move -> frame0 8px / frame1 8px.
     * Fast speed:   2px per update -> animation also accelerates naturally.
     */
    walk_anim_counter = (UINT8)(PLAYER_STEP_PIXELS - move_pixels_remaining);
    walk_frame = (walk_anim_counter >= (PLAYER_STEP_PIXELS >> 1u)) ? 1u : 0u;

    if (!airship_boarded_public) set_player_frame(player_dir, walk_frame);
    /* rpg889: on streamed fields, camera_px/camera_py are updated later in the
     * same map frame.  Writing player OAM here with the old camera allowed an
     * over-budget BG update to cross VBlank between the old and final OAM
     * positions, producing a one- or two-pixel horizontal shake.  Stage the
     * player only once, after the final camera coordinates are known. */
    if (!main_support_field_stream_area_active()) {
        move_player_sprite_px(main_support_screen_x(0u, player_px, camera_px),
                              main_support_screen_y(0u, player_py, camera_py));
    }

    if (move_pixels_remaining == 0u) {
        player_moving = 0u;
        player_tx = player_target_tx;
        player_ty = player_target_ty;
        player_px = player_target_px;
        player_py = player_target_py;
        if (main_support_field_stream_area_active()) field_map_render_runtime_sync_player_world();
        walk_frame = 0u;
        walk_anim_counter = 0u;
        if (!airship_boarded_public) set_player_frame(player_dir, walk_frame);
        if (!main_support_field_stream_area_active()) {
            move_player_sprite_px(main_support_screen_x(0u, player_px, camera_px),
                                  main_support_screen_y(0u, player_py, camera_py));
        }
        /* rpg819: an interior step has no rolling world band to commit.
         * Calling flush after cancel reused the old AREA_FIELD descriptor and
         * changed the village BG into the overworld exactly one step after a
         * continue. */
        if (main_support_field_stream_area_active()) {
            field_map_render_runtime_stream_band_flush();
        } else {
            field_map_render_runtime_stream_band_cancel();
        }

        /* rpg782 continuous hold movement:
         * Finish events first.  If nothing warped the player, opened a
         * dialogue or entered battle, immediately arm the next held step.
         * map_input() then sees player_moving and does not perform a duplicate
         * full redraw.  Releasing the pad still ends on an exact tile.
         */
        {
            UINT8 completed_area = current_area;
            UINT8 completed_tx = player_tx;
            UINT8 completed_ty = player_ty;

            check_step_event();
            if (game_mode == MODE_MAP && !dialogue_is_active() &&
                current_area == completed_area &&
                player_tx == completed_tx && player_ty == completed_ty) {
                keys = joypad();
                if (keys & J_LEFT) { start_move(DIR_LEFT); return; }
                if (keys & J_RIGHT) { start_move(DIR_RIGHT); return; }
                if (keys & J_UP) { start_move(DIR_UP); return; }
                if (keys & J_DOWN) { start_move(DIR_DOWN); return; }
            }
        }
        draw_all_actors();
    }
}

static void map_input(void) {
    UINT8 keys;
    UINT8 new_keys;

    /* rpg872: facility-name timing advances once per map frame without
     * blocking movement or camera updates. */
    dialogue_location_update();
    /* rpg890: previous-VBlank camera sync moved into the bank-19 stream pump.
     * The order remains committed edge -> stream retirement -> movement, while
     * Bank 0 no longer carries the extra banked-call bridge. */
    update_player_movement();
    /* rpg783: finish any small remainder of the rolling BG job while the
     * player is idle, instead of carrying it into the next key press. */
    if (!player_moving && main_support_field_stream_area_active()) {
        field_map_render_runtime_stream_band_pump();
    }
    if (main_support_update_camera_for_player()) {
        if (main_support_field_stream_area_active()) move_all_actor_sprites_only();
        else draw_all_actors();
    }

    keys = joypad();
    new_keys = (UINT8)(keys & (UINT8)(~prev_keys));


    if (dialogue_is_active()) {
        prev_keys = keys;
        return;
    }

    /* rpg873: share the location-banner cancel path for SELECT/START.
     * This preserves the rpg872 safety contract while avoiding a duplicate
     * BANKED call stub in fixed Bank 0. */
    if (new_keys & (J_SELECT | J_START)) {
        dialogue_location_cancel();
        if (new_keys & J_SELECT) world_map_nav_open();
        else open_main_menu();
        prev_keys = joypad();
        return;
    }

    if (player_moving) {
        prev_keys = keys;
        return;
    }

    if (new_keys & J_A) {
        if (airship_try_action()) {
            prev_keys = joypad();
            return;
        }
        try_interact();
        prev_keys = joypad();
        return;
    }

    if (keys & J_LEFT) start_move(DIR_LEFT);
    else if (keys & J_RIGHT) start_move(DIR_RIGHT);
    else if (keys & J_UP) start_move(DIR_UP);
    else if (keys & J_DOWN) start_move(DIR_DOWN);

    prev_keys = keys;
}

static void draw_battle_enemy_names(void) {
    UINT8 i;
    UINT8 j;
    UINT8 line;
    UINT8 count;
    UINT8 used[BATTLE_MAX_ENEMY_COUNT];

    draw_bkg_box(0u, 13u, 13u, 5u);
    battle_bkg_clear_area(1u, 14u, 11u, 3u);

    for (i = 0u; i < BATTLE_MAX_ENEMY_COUNT; i++) used[i] = 0u;

    line = 0u;
    for (i = 0u; i < battle_enemy_count && line < 3u; i++) {
        if (used[i] || enemy_battles[i].hp == 0u) continue;
        count = 1u;
        used[i] = 1u;
        for (j = (UINT8)(i + 1u); j < battle_enemy_count; j++) {
            if (enemy_battles[j].hp > 0u &&
                battle_enemy_sprite_kinds[j] == battle_enemy_sprite_kinds[i] &&
                battle_enemy_size_kinds[j] == battle_enemy_size_kinds[i]) {
                used[j] = 1u;
                count++;
            }
        }
        battle_b0trim_copy_enemy_line(line, enemy_battles[i].name, count);
        battle_put_bkg_text(1u, (UINT8)(14u + line), battle_b0trim_enemy_line(line));
        line++;
    }
}


static void hide_all_sprites_safe(void) {
    UINT8 i;
    for (i = 0u; i < 40u; i++) {
        move_sprite(i, 0u, 0u);
    }
}

static void battle_hide_field_actor_sprites(void) {
    UINT8 i;
    /* rpg831: field actors occupy OAM 0..23.  Battle UI starts at 24, so
     * suppress the field range after every battle redraw.  This prevents the
     * dungeon dragon/guardian OBJ from resurfacing over the battle screen. */
    for (i = 0u; i < 24u; i++) {
        move_sprite(i, 0u, 0u);
    }
}


static void battle_refresh_enemy_sprites_compact(UINT8 hide_first) {
    UINT8 i;

    (void)hide_first;

    /* rpg614:
     * Restore the visible BG enemy formation, but keep the safe Bank31 route.
     * Do not call the old sprites.c battle_enemy_bg_draw_* path here.
     * The Bank31 renderer loads only the current formation art and stamps it
     * as BG tiles, with the previous overlay OBJ pieces restored there too.
     */
    RENDER_STEP_DBG(0x64u); /* refresh enemy compact entered */

    for (i = 0u; i < BATTLE_MAX_ENEMY_COUNT; i++) {
        battle_enemy_alive_flags_cached[i] = (UINT8)((i < battle_enemy_count && enemy_battles[i].hp > 0u) ? 1u : 0u);
    }

    RENDER_STEP_DBG(0x66u); /* alive flags prepared */
    battle_enemy_safe_runtime_draw_formation(battle_enemy_count,
                                             battle_enemy_sprite_kinds,
                                             battle_enemy_size_kinds,
                                             battle_enemy_alive_flags_cached);
    RENDER_STEP_DBG(0x67u); /* safe BG formation draw finished */
}



static void battle_copy_enemy_from_data(UINT8 slot) {
    enemy_battles[slot].name = battle_enemy_data_slots[slot].name;
    enemy_battles[slot].max_hp = battle_enemy_data_slots[slot].max_hp;
    enemy_battles[slot].hp = battle_enemy_data_slots[slot].hp;
    enemy_battles[slot].attack = battle_enemy_data_slots[slot].attack;
    enemy_battles[slot].defense = battle_enemy_data_slots[slot].defense;
    enemy_battles[slot].skill_power = 0u;
    enemy_battles[slot].heal_power = 0u;
    enemy_battles[slot].agility = battle_enemy_data_slots[slot].agility;
    battle_enemy_sprite_kinds[slot] = battle_enemy_data_slots[slot].sprite_kind;
    battle_enemy_size_kinds[slot] = battle_enemy_data_slots[slot].size_kind;
}

static void battle_copy_all_enemies_from_data(void) {
    UINT8 i;
    for (i = 0u; i < battle_enemy_count; i++) {
        battle_copy_enemy_from_data(i);
    }
}

static UINT8 battle_select_first_alive(void) {
    UINT8 i;

    for (i = 0u; i < battle_enemy_count; i++) {
        if (enemy_battles[i].hp > 0u) {
            battle_target_index = i;
            return 1u;
        }
    }
    return 0u;
}

static UINT8 battle_ensure_selected_alive(void) {
    if (battle_target_index < battle_enemy_count && enemy_battles[battle_target_index].hp > 0u) {
        return 1u;
    }
    return battle_select_first_alive();
}

static void draw_battle_message_area(void) {
    
    if (battle_message_text == 0 || battle_message_text[0] == '\0') {
        draw_battle_enemy_names();
        draw_battle_menu();
        return;
    }
    battle_hide_command_cursor_obj();
    draw_bkg_box(BATTLE_MSG_X, BATTLE_MSG_Y, BATTLE_MSG_W, BATTLE_MSG_H);
    battle_bkg_clear_area((UINT8)(BATTLE_MSG_X + 1u), (UINT8)(BATTLE_MSG_Y + 1u), (UINT8)(BATTLE_MSG_W - 2u), 3u);
}

static void draw_battle_menu(void) {
    battle_command_ui_runtime_draw();
}

static void battle_move_command_cursor_obj(void) {
    battle_command_ui_runtime_move_cursor(menu_index);
}

static void battle_move_target_cursor_obj(void) {
    UINT8 col;
    UINT8 row;

    if (battle_target_index >= battle_enemy_count) {
        battle_select_first_alive();
    }
    battle_b0trim_target_bg_origin(battle_target_index, battle_enemy_count, battle_enemy_size_kinds, &col, &row);
    move_sprite(BATTLE_CURSOR_SPRITE,
                (UINT8)(col * 8u + 4u),
                (UINT8)(row * 8u + 16u));
}

static void battle_hide_command_cursor_obj(void) {
    move_sprite(BATTLE_CURSOR_SPRITE, 0u, 0u);
}

static void update_battle_menu_cursor(UINT8 old_index, UINT8 new_index) {
    (void)old_index;
    (void)new_index;
    battle_dirty_flags |= BATTLE_DIRTY_CURSOR;
    battle_update_dirty();
}

static void battle_flash_enemy_sprite(UINT8 enemy_index) {
    /* rpg484:
     * rpg483 reached command selection, then froze after ally attack.
     * This routine still called battle_enemy_bg_draw_slot_sized(), i.e. the
     * same sprites.c banked draw path that D66 isolated as dangerous.
     * For this debug build, skip enemy flash redraws entirely.
     */
    if (enemy_index >= battle_enemy_count) return;
    RENDER_STEP_DBG(0x84u); /* enemy flash redraw skipped */
}

static void battle_reset_bg_origin(void) {
    
    move_bkg(0u, 0u);
    SCX_REG = 0u;
    SCY_REG = 0u;
}

static void battle_hide_window_and_reset_scroll(void) {
    HIDE_WIN;
    move_win(JP_WIN_X, 144u);
    battle_reset_bg_origin();
    /* rpg295: keep field-player OBJ slots hidden while battle owns the screen. */
    move_sprite(PLAYER_SPRITE_BASE + 0u, 0u, 0u);
    move_sprite(PLAYER_SPRITE_BASE + 1u, 0u, 0u);
    move_sprite(PLAYER_SPRITE_BASE + 2u, 0u, 0u);
    move_sprite(PLAYER_SPRITE_BASE + 3u, 0u, 0u);
    battle_hide_field_actor_sprites();
    SHOW_BKG;
    SHOW_SPRITES;
}

static void battle_set_message_dirty(const char *text) {
    battle_message_text = text;
    battle_dirty_flags |= BATTLE_DIRTY_MESSAGE;
}

static void battle_update_dirty(void) {
    UINT8 flags;

    if (!battle_screen_ready) return;

    
    battle_hide_window_and_reset_scroll();

    flags = battle_dirty_flags;
    battle_dirty_flags = BATTLE_DIRTY_NONE;

    if (flags & BATTLE_DIRTY_ENEMY_OAM) {
        if (battle_message_text == 0 || battle_message_text[0] == '\0') {
            draw_battle_enemy_names();
            draw_battle_menu();
        }
        battle_refresh_enemy_sprites_compact(1u);
        if (battle_state == BSTATE_PLAYER && (battle_message_text == 0 || battle_message_text[0] == '\0')) {
            battle_status_ui_runtime_hide_command_status();
            battle_status_ui_runtime_show_command_status();
        }
    }
    if (flags & BATTLE_DIRTY_MESSAGE) {
        draw_battle_message_area();
        if (battle_message_text != 0 && battle_message_text[0] != '\0') {
            battle_put_bkg_text(1u, 14u, battle_message_text);
        } else if (battle_state == BSTATE_PLAYER) {
            battle_move_command_cursor_obj();
        }
    }
    if (flags & BATTLE_DIRTY_CURSOR) {
        if (battle_message_text == 0 || battle_message_text[0] == '\0') {
            battle_move_command_cursor_obj();
        }
    }

    battle_hide_field_actor_sprites();
    audio_wait_vbl();
}

static void battle_prepare_first_command_ui(void) {
    
    battle_hide_window_and_reset_scroll();

    battle_message_text = "";
    draw_battle_message_area();

    battle_refresh_enemy_sprites_compact(0u);
    battle_status_ui_runtime_show_command_status();
    battle_move_command_cursor_obj();
}

void battle_show_message(const char *text) {
    battle_set_message_dirty(text);
    battle_update_dirty();
    audio_waitpadup();
    audio_waitpad(J_A);
    audio_waitpadup();
    battle_set_message_dirty("");
    battle_update_dirty();
}

void battle_show_damage_message(const char *prefix, UINT16 value) {
    battle_show_message(battle_format_damage_message(prefix, value));
}

#if FIELD_DEBUG_RUNTIME_ENABLED
static void render_step_debug(UINT8 code) {
    field_debug_stage = code;
    field_debug_runtime_show_global();
}
#endif

static void battle_enter_render_once(void) {
    /* rpg480:
     * In step-debug mode, keep LCD on.  rpg479 reached D5B, then froze before
     * the next visible stage.  The old DISPLAY_OFF path can hide all later
     * debug output, so this build steps through the battle render while visible.
     */
    RENDER_STEP_DBG(0x5Cu); /* render enter */

    battle_screen_ready = 0u;
    /* rpg534:
     * 5C freeze happens before 5D.  The only heavy call in that gap was
     * battle_enemy_bg_apply_tall_priority(..., screen_ready=0, tower_alive=1).
     * Disable that pre-render priority pass for now and let normal enemy BG
     * placement happen later after the battle UI is initialized.
     */
    /* rpg550: battle_tall_priority_active remains 0 while tall pre-pass is disabled. */
    battle_status_ui_runtime_reset_command_status();
    battle_dirty_flags = BATTLE_DIRTY_NONE;
    battle_message_text = "";
    battle_first_player_refresh_pending = 0u;

    RENDER_STEP_DBG(0x5Du); /* before OAM/window/font reset */
    hide_all_sprites_safe();
    battle_hide_window_and_reset_scroll();
    SPRITES_8x16;
    jp_init();

    /* rpg494:
     * rpg493 proved 2x2 direct enemy BG placement is safe, but it was executed
     * too early: while the field BG was still visible, and before the later
     * battle UI clear.  Delay enemy tile load + 2x2 initial placement until
     * after the battle UI has cleared/drawn its background.
     */
    RENDER_STEP_DBG(0x5Eu); /* enemy BG load delayed until after battle UI clear */

    set_banked_sprite_data(BATTLE_PARTY_ICON_TILE_BASE, 12u, battle_party_display_tiles, BANK(sprite_data_bank));
    set_banked_sprite_data(BATTLE_CURSOR_TILE, 2u, battle_cursor_tiles, BANK(sprite_data_bank));
    set_sprite_tile(BATTLE_CURSOR_SPRITE, BATTLE_CURSOR_TILE);

    battle_hide_window_and_reset_scroll();
    battle_status_ui_runtime_clear_full();
    draw_battle_message_area();
    battle_status_ui_runtime_hide_command_status();

    /* rpg614:
     * Restore BG enemy display through the safe Bank31 formation renderer.
     * The temporary OBJ-only placeholder from rpg613 is no longer drawn, so
     * the battle screen uses the previous enemy art again without duplicating it.
     */
    battle_refresh_enemy_sprites_compact(1u);

    battle_move_command_cursor_obj();
    battle_hide_window_and_reset_scroll();

    battle_screen_ready = 1u;
    /* rpg498:
     * Battle item menu leaves via inventory_battle_leave_screen(), which turns
     * LCD off to hide the full-screen inventory BG.  The battle renderer had
     * stopped doing DISPLAY_ON during the step-debug investigation, so returning
     * from item list could look like a freeze.  Always re-enable LCD after the
     * battle screen has been rebuilt.
     */
    DISPLAY_ON;
    audio_wait_vbl();
}

static void update_battle_status(void) {
    battle_dirty_flags |= (UINT8)(BATTLE_DIRTY_PARTY_HP | BATTLE_DIRTY_PARTY_MP | BATTLE_DIRTY_ENEMY_OAM | BATTLE_DIRTY_CURSOR);
    battle_update_dirty();
}



static void init_battle_from_enemy(UINT8 enemy_index) {
    current_enemy_index = enemy_index;
    battle_guard_flags = 0u;
    battle_party_turn_slot = 0u;
    player_battle.name = "ゆうしゃ";
    player_battle.max_hp = player_max_hp_stat;
    player_battle.hp = player_max_hp_stat;
    player_battle.max_mp = player_max_mp_stat;
    player_battle.mp = player_max_mp_stat;
    player_battle.attack = player_attack_stat;
    player_battle.defense = player_defense_stat;
    player_battle.skill_power = player_skill_power_stat;
    player_battle.heal_power = player_heal_power_stat;
    player_battle.magic_mastery = 0u;
    player_battle.agility = player_agility_stat;

    
    battle_data_load_random_area((UINT8)(enemy_index + 5u), 0u, battle_enemy_data_slots, &battle_enemy_count);
    if (battle_enemy_count == 0u) battle_enemy_count = 1u;
    if (battle_enemy_count > BATTLE_MAX_ENEMY_COUNT) battle_enemy_count = BATTLE_MAX_ENEMY_COUNT;

    battle_copy_all_enemies_from_data();

    battle_prepare_enemy_rank();

    battle_select_first_alive();

    menu_index = 0u;
    battle_guard_flags = 0u;
    battle_state = BSTATE_PLAYER;
}

static void battle_start_effect(void) {
    HIDE_WIN;
    SHOW_BKG;
    SHOW_SPRITES;
    cgb_fx_battle_start_flash();
}

static void enter_battle_screen(void) {
    dialogue_location_cancel();
    BATTLE_DBG_STAGE(10u);
    /* rpg497:
     * Hide all field OBJ while they are still in map-side 8x8 mode.
     * Previously SPRITES_8x16 was applied first, so the player/NPC OBJ could
     * visually scramble for a moment before the later OAM cleanup.
     */
    HIDE_SPRITES;
    hide_all_sprites_safe();

    SPRITES_8x16;
    BATTLE_DBG_STAGE(11u);
    party_prepare_battle_members(player_max_hp_stat, player_max_mp_stat,
                                 player_attack_stat, player_defense_stat,
                                 player_skill_power_stat, player_heal_power_stat,
                                 player_agility_stat);
    BATTLE_DBG_STAGE(12u);
    last_growth_type = GROWTH_NONE;
    BATTLE_DBG_STAGE(13u);
    /* rpg478: restore normal battle BGM order, but step through the following
     * battle-entry stages with A via banked debug points.
     */
    audio_play_music(battle_b0trim_music_track(force_boss_bgm_once, battle_palette_set_current));
    force_boss_bgm_once = 0u;
    BATTLE_DBG_STAGE(14u);
    battle_start_effect();
    BATTLE_DBG_STAGE(15u);
    battle_enter_render_once();
    BATTLE_DBG_STAGE(16u);
    battle_show_message(message_get_buffered(MSG_BATTLE_APPEAR));
    BATTLE_DBG_STAGE(17u);
    battle_first_player_refresh_pending = 1u;
}


static void init_random_battle_from_field(void) {
    current_enemy_index = 0xFFu;

    player_battle.name = "ゆうしゃ";
    player_battle.max_hp = player_max_hp_stat;
    player_battle.hp = player_max_hp_stat;
    player_battle.max_mp = player_max_mp_stat;
    player_battle.mp = player_max_mp_stat;
    player_battle.attack = player_attack_stat;
    player_battle.defense = player_defense_stat;
    player_battle.skill_power = player_skill_power_stat;
    player_battle.heal_power = player_heal_power_stat;
    player_battle.magic_mastery = 0u;
    player_battle.agility = player_agility_stat;

    battle_data_load_random_area(random_u8(), current_area, battle_enemy_data_slots, &battle_enemy_count);
    if (battle_enemy_count == 0u) battle_enemy_count = 1u;
    if (battle_enemy_count > BATTLE_MAX_ENEMY_COUNT) battle_enemy_count = BATTLE_MAX_ENEMY_COUNT;

    battle_copy_all_enemies_from_data();

    battle_prepare_enemy_rank();

    battle_select_first_alive();

    menu_index = 0u;
    battle_guard_flags = 0u;
    battle_state = BSTATE_PLAYER;
}


static void battle_prepare_enemy_rank(void) {
    UINT8 i;
    UINT8 rank;
    UINT8 max_rank;

    max_rank = 1u;

    for (i = 0u; i < battle_enemy_count; i++) {
        rank = 1u;

        if (enemy_battles[i].max_hp >= 28u || enemy_battles[i].attack >= 7u) {
            rank = 3u;
        } else if (enemy_battles[i].max_hp >= 20u || enemy_battles[i].attack >= 5u) {
            rank = 2u;
        }

        if (rank > max_rank) {
            max_rank = rank;
        }
    }

    battle_enemy_rank = max_rank;
}

static void return_to_map_after_battle(UINT8 won) {
    UINT8 scenario_guardian_battle;
    UINT8 committed_scenario_area;
    UINT8 field_music_track;
    UINT8 growth_message_id;
    UINT8 growth_chance_roll;
    UINT8 growth_choice_roll;
    scenario_guardian_battle = scenario_interior_battle_pending();
    committed_scenario_area = 0xFFu;
    field_music_track = AUDIO_TRACK_NONE;
    growth_message_id = MSG_NONE;
    game_mode = MODE_MAP;
    encounter_grace_steps = RANDOM_ENCOUNTER_GRACE_STEPS;
    
    scenario_interior_battle_result(won);

    if (won) {
        if (battle_reward_runtime_apply(battle_enemy_rank, random_u8(), random_u8(),
                                        cave_boss_battle_pending, scenario_guardian_battle)) {
            set_event_flag(FLAG_CAVE_BOSS);
            cave_boss_battle_pending = 0u;
        }
        /* rpg814: acquire Bank 47 RNG values from Bank 0.  Bank 5 growth code
         * must not call random_u8() through a mismatched non-BANKED prototype. */
        growth_chance_roll = random_u8();
        growth_choice_roll = random_u8();
        battle_growth_apply(growth_chance_roll, growth_choice_roll);
        party_after_battle_growth(battle_enemy_rank, random_u8());
        if (current_enemy_index < ACTOR_COUNT &&
            actors[current_enemy_index].kind == ACTOR_KIND_ENEMY) {
            actors[current_enemy_index].active = 0u;
            actors[current_enemy_index].solid = 0u;
            set_event_flag(FLAG_ENEMY_DEFEATED);
        }
    } else {
        cave_boss_battle_pending = 0u;
    }

    /* Detach the large dragon music bank before any guardian/field bank work.
     * The normal music dispatcher then sees AUDIO_TRACK_NONE and cannot enter
     * the old BANK55 -> BANK56 stop chain. */
    if (scenario_guardian_battle) {
        audio_prepare_dragon_return();
    }

    /* Publish the guardian flag before rebuilding field VRAM.  The restore
     * then sees an already-defeated guard and does not upload/draw the dragon
     * again.  commit() is deliberately WRAM-only; actor removal is a separate
     * banked call from Bank 0 instead of a nested call from Bank 45. */
    committed_scenario_area = scenario_interior_battle_commit();
    if (committed_scenario_area != 0xFFu) {
        actor_runtime_remove_scenario_guard(committed_scenario_area);
    }

    restore_field_vram_state();
    field_music_track = field_feature_music_track(current_area);
    audio_play_music(field_music_track);
    if (won) {
        growth_message_id = battle_growth_message_id();
        if (growth_message_id != MSG_NONE) message_show(growth_message_id);
    }
}

static void battle_load_current_actor(Fighter *out) {
    PartyBattleFighter src;

    party_get_active_fighter(battle_party_turn_slot, &src);

    out->name = src.name;
    out->max_hp = src.max_hp;
    out->hp = src.hp;
    out->max_mp = src.max_mp;
    out->mp = src.mp;
    out->attack = src.attack;
    out->defense = src.defense;
    out->skill_power = src.skill_power;
    out->heal_power = src.heal_power;
    out->magic_mastery = src.magic_mastery;
    out->agility = src.agility;
}

static UINT8 battle_select_next_party_turn(void) {
    UINT8 slot;

    for (slot = (UINT8)(battle_party_turn_slot + 1u); slot < PARTY_ACTIVE_COUNT; slot++) {
        if (party_get_active_hp(slot) > 0u) {
            battle_party_turn_slot = slot;
            menu_index = CMD_ATTACK;
            return 1u;
        }
    }

    return 0u;
}

static UINT8 battle_select_next_alive_target(UINT8 forward) {
    UINT8 i;
    UINT8 idx;

    if (battle_enemy_count == 0u) return 0u;

    for (i = 0u; i < battle_enemy_count; i++) {
        if (forward) idx = (UINT8)((battle_target_index + 1u + i) % battle_enemy_count);
        else idx = (UINT8)((battle_target_index + battle_enemy_count - 1u - i) % battle_enemy_count);

        if (enemy_battles[idx].hp > 0u) {
            battle_target_index = idx;
            return 1u;
        }
    }

    return 0u;
}

static void battle_start_target_select(UINT8 action_id) {
    battle_pending_action = action_id;
    if (!battle_select_first_alive()) {
        battle_state = BSTATE_WIN;
        return;
    }

    battle_state = BSTATE_TARGET;
    battle_dirty_flags |= BATTLE_DIRTY_ENEMY_OAM;
    battle_set_message_dirty(battle_b0trim_text(BATTLE_B0TRIM_MSG_SELECT_TARGET));
    battle_update_dirty();
    battle_move_target_cursor_obj();
}

static void battle_finish_party_action(void) {
    /* rpg532: trimmed action debug: finish party action enter */
    update_battle_status();
    /* rpg532: trimmed action debug: battle status updated */

    if (!battle_select_first_alive()) {
        battle_state = BSTATE_WIN;
    /* rpg532: trimmed action debug: all enemies defeated */
        return;
    }

    if (battle_select_next_party_turn()) {
        battle_state = BSTATE_PLAYER;
    /* rpg532: trimmed action debug: next party member turn */
        update_battle_status();
    } else {
        battle_state = BSTATE_ENEMY;
    /* rpg532: trimmed action debug: enemy turn will start */
    }
}




static void battle_heal_actor_slot(UINT8 target_slot, UINT16 amount) {
    UINT16 hp;

    hp = party_heal_active(target_slot, amount);
    if (target_slot == 0u) {
        player_battle.hp = hp;
    }
}

static UINT16 battle_use_damage_skill_on_enemies(UINT8 skill_id, const Fighter *actor) {
    UINT8 i;
    UINT8 magic_power;
    UINT16 boosted_power;
    UINT16 amount;

    magic_power = actor->skill_power;
    if (skill_id == SKILL_MAGIC_AQUA &&
        party_equip_get_slot_item(battle_party_turn_slot, PARTY_EQUIP_SLOT_ACC) == ITEM_SHIZUKU_STONE) {
        boosted_power = (UINT16)magic_power + 16u;
        magic_power = (boosted_power > 255u) ? 255u : (UINT8)boosted_power;
    }

    if (!battle_skill_runtime_is_all_target(skill_id)) {
        amount = battle_skill_runtime_calc_damage(skill_id, actor->attack, magic_power, actor->magic_mastery, enemy_battle.defense);
        if (amount >= enemy_battle.hp) enemy_battle.hp = 0u;
        else enemy_battle.hp = (UINT16)(enemy_battle.hp - amount);
        battle_show_damage_message(battle_b0trim_text(battle_skill_runtime_is_magic(skill_id) ? BATTLE_B0TRIM_MSG_MAGIC : BATTLE_B0TRIM_MSG_SKILL), amount);
        battle_flash_enemy_sprite(battle_target_index);
        return amount;
    }

    for (i = 0u; i < battle_enemy_count; i++) {
        if (enemy_battles[i].hp == 0u) continue;
        amount = battle_skill_runtime_calc_damage(skill_id, actor->attack, magic_power, actor->magic_mastery, enemy_battles[i].defense);
        if (amount >= enemy_battles[i].hp) enemy_battles[i].hp = 0u;
        else enemy_battles[i].hp = (UINT16)(enemy_battles[i].hp - amount);
        battle_flash_enemy_sprite(i);
    }
    battle_refresh_enemy_sprites_compact(0u);
    return 0u;
}

static void battle_apply_spark_skill(UINT8 skill_id, UINT8 is_magic, const Fighter *actor) {
    (void)is_magic;
    party_add_learned_skill(battle_party_turn_slot, skill_id);
    battle_show_message(battle_b0trim_text(BATTLE_B0TRIM_MSG_SPARK));
    battle_show_message(battle_skill_runtime_name_buffered(skill_id));
    (void)battle_use_damage_skill_on_enemies(skill_id, actor);
}



static void player_attack(void) {
    UINT16 dmg;
    Fighter actor;
    /* rpg532: trimmed action debug: player attack enter */
    if (!battle_ensure_selected_alive()) {
        battle_state = BSTATE_WIN;
        return;
    }

    battle_load_current_actor(&actor);
    if (battle_party_turn_slot == 0u) last_growth_type = GROWTH_ATK;
    party_battle_op(PARTY_OP_NOTE_ATTACK, battle_party_turn_slot, 0u);
    if (actor.hp == 0u) {
        battle_finish_party_action();
        return;
    }

    dmg = battle_b0trim_attack_damage(actor.attack, enemy_battle.defense);
    if (dmg >= enemy_battle.hp) enemy_battle.hp = 0u;
    else enemy_battle.hp = (UINT16)(enemy_battle.hp - dmg);
    /* rpg532: trimmed action debug: damage applied; next show message */
    battle_show_damage_message(battle_b0trim_text(BATTLE_B0TRIM_MSG_ATTACK), dmg);
    /* rpg532: trimmed action debug: damage message closed */
    battle_flash_enemy_sprite(battle_target_index);
    /* rpg532: trimmed action debug: after enemy flash skip */

    {
        UINT8 spark_skill;
        if (party_try_spark_skill(battle_party_turn_slot, random_u8(), &spark_skill)) {
    /* rpg532: trimmed action debug: spark skill branch */
            battle_apply_spark_skill(spark_skill, 0u, &actor);
        }
    }
    /* rpg532: trimmed action debug: before finish party action */
    battle_finish_party_action();
}

static void player_use_skill_on_target(UINT8 skill_id, UINT8 ally_slot) {
    UINT16 amount;
    UINT8 mp_cost;
    Fighter actor;
    PartyBattleFighter target;

    if (skill_id == SKILL_NONE) {
        battle_show_message(message_get_buffered(MSG_BATTLE_LOW_MP));
        battle_state = BSTATE_PLAYER;
        update_battle_status();
        return;
    }

    battle_load_current_actor(&actor);
    mp_cost = battle_skill_runtime_mp_cost(skill_id);

    if (battle_skill_runtime_kind(skill_id) == BATTLE_SKILL_KIND_HEAL) {
        party_get_active_fighter(ally_slot, &target);
        if (target.hp >= target.max_hp) {
            battle_show_message(message_get_buffered(MSG_BATTLE_HP_FULL));
            battle_state = BSTATE_PLAYER;
            update_battle_status();
            return;
        }

        if (!((UINT8)party_battle_op(PARTY_OP_TRY_CONSUME_MP, battle_party_turn_slot, (UINT16)mp_cost))) {
            battle_show_message(message_get_buffered(MSG_BATTLE_LOW_MP));
            battle_state = BSTATE_PLAYER;
            update_battle_status();
            return;
        }

        amount = battle_skill_runtime_calc_heal(skill_id, actor.skill_power, actor.magic_mastery);
        if (battle_skill_runtime_is_heal_magic(skill_id)) party_battle_op(PARTY_OP_NOTE_MAGIC, battle_party_turn_slot, 0u);
        if (battle_party_turn_slot == 0u) last_growth_type = GROWTH_HEAL;
        battle_heal_actor_slot(ally_slot, amount);

        battle_show_damage_message(battle_b0trim_text(BATTLE_B0TRIM_MSG_HEAL), amount);
        if (battle_skill_runtime_is_heal_magic(skill_id)) {
            UINT8 spark_magic;
            if (party_try_spark_magic_from(battle_party_turn_slot, skill_id, random_u8(), &spark_magic)) {
                UINT16 spark_heal;
                party_add_learned_skill(battle_party_turn_slot, spark_magic);
                battle_show_message(battle_b0trim_text(BATTLE_B0TRIM_MSG_MAGIC_SPARK));
                battle_show_message(battle_skill_runtime_name_buffered(spark_magic));
                if (battle_skill_runtime_kind(spark_magic) == BATTLE_SKILL_KIND_HEAL) {
                    spark_heal = battle_skill_runtime_calc_heal(spark_magic, actor.skill_power, actor.magic_mastery);
                    battle_heal_actor_slot(ally_slot, spark_heal);
                    battle_show_damage_message(battle_b0trim_text(BATTLE_B0TRIM_MSG_HEAL), spark_heal);
                }
            }
        }
        battle_finish_party_action();
        return;
    }

    if (!battle_ensure_selected_alive()) {
        battle_state = BSTATE_WIN;
        return;
    }

    if (!((UINT8)party_battle_op(PARTY_OP_TRY_CONSUME_MP, battle_party_turn_slot, (UINT16)mp_cost))) {
        battle_show_message(message_get_buffered(MSG_BATTLE_LOW_MP));
        battle_state = BSTATE_PLAYER;
        update_battle_status();
        return;
    }

    if (battle_party_turn_slot == 0u) last_growth_type = GROWTH_SKILL;
    if (battle_skill_runtime_is_magic(skill_id)) {
        party_battle_op(PARTY_OP_NOTE_MAGIC, battle_party_turn_slot, 0u);
    }
    (void)battle_use_damage_skill_on_enemies(skill_id, &actor);

    if (battle_skill_runtime_is_magic(skill_id)) {
        UINT8 spark_magic;
        if (party_try_spark_magic_from(battle_party_turn_slot, skill_id, random_u8(), &spark_magic)) {
            battle_apply_spark_skill(spark_magic, 1u, &actor);
        }
    } else {
        UINT8 spark_skill;
        if (party_try_spark_skill_from(battle_party_turn_slot, skill_id, random_u8(), &spark_skill)) {
            battle_apply_spark_skill(spark_skill, 0u, &actor);
        }
    }

    battle_finish_party_action();
}



static void player_battle_item(void) {
    UINT8 result;

    battle_hide_command_cursor_obj();
    hide_all_sprites_safe();
    HIDE_SPRITES;
    result = inventory_battle_select_use(battle_party_turn_slot);

    battle_enter_render_once();

    if (result != 2u) {
        battle_state = BSTATE_PLAYER;
        battle_set_message_dirty("");
        battle_dirty_flags |= BATTLE_DIRTY_RESTORE_UI;
        battle_update_dirty();
        return;
    }
    battle_show_message(battle_b0trim_text(BATTLE_B0TRIM_MSG_ITEM_USED));
    update_battle_status();
    battle_finish_party_action();
}


static void player_run(void) {
    INT16 chance_i;
    UINT8 chance;
    UINT8 roll;
    Fighter actor;

    battle_load_current_actor(&actor);

    if (party_debug_escape_accessory_equipped()) {
        battle_show_message(message_get_buffered(MSG_BATTLE_ESCAPE_OK));
        battle_state = BSTATE_ESCAPE;
        return;
    }

    chance_i = (INT16)40 + (INT16)actor.agility - (INT16)enemy_battle.agility;
    if (chance_i < 5) chance = 5u;
    else if (chance_i > 95) chance = 95u;
    else chance = (UINT8)chance_i;

    roll = (UINT8)(random_u8() % 100u);
    if (roll < chance) {
        battle_show_message(message_get_buffered(MSG_BATTLE_ESCAPE_OK));
        battle_state = BSTATE_ESCAPE;
    } else {
        battle_show_message(message_get_buffered(MSG_BATTLE_ESCAPE_NG));
        battle_finish_party_action();
    }
}

static void enemy_turn(void) {
    UINT8 i;
    UINT8 target_slot;
    UINT16 dmg;
    Fighter target_fighter;
    PartyBattleFighter party_target;

    for (i = 0u; i < battle_enemy_count; i++) {
        if (enemy_battles[i].hp == 0u) continue;
        if (party_active_alive_count() == 0u) {
            battle_state = BSTATE_LOSE;
            return;
        }

        battle_target_index = i;
        target_slot = party_choose_random_alive_active_slot(random_u8());
        party_get_active_fighter(target_slot, &party_target);

        target_fighter.name = party_target.name;
        target_fighter.max_hp = party_target.max_hp;
        target_fighter.hp = party_target.hp;
        target_fighter.max_mp = party_target.max_mp;
        target_fighter.mp = party_target.mp;
        target_fighter.attack = party_target.attack;
        target_fighter.defense = party_target.defense;
        target_fighter.skill_power = party_target.skill_power;
        target_fighter.heal_power = party_target.heal_power;
        target_fighter.agility = party_target.agility;

        dmg = battle_b0trim_attack_damage(enemy_battles[i].attack, target_fighter.defense);
        /* rpg863: Shizuku Stone halves attacks from water-element enemies. */
        if ((battle_enemy_data_slots[i].element_flags & BATTLE_ELEMENT_WATER) != 0u &&
            party_equip_get_slot_item(target_slot, PARTY_EQUIP_SLOT_ACC) == ITEM_SHIZUKU_STONE) {
            dmg = (UINT16)((dmg + 1u) >> 1);
        }
        if (battle_guard_flags & (UINT8)(1u << target_slot)) {
            dmg = (UINT16)((dmg + 1u) >> 1);
        }
        party_damage_active(target_slot, dmg);

        battle_show_damage_message(battle_b0trim_text(BATTLE_B0TRIM_MSG_ENEMY_ATTACK), dmg);
        /* rpg832: force one existing hide/show cycle so every enemy hit,
         * including lethal damage, redraws the current HP value as 0. */
        battle_status_ui_runtime_hide_command_status();
        battle_status_ui_runtime_show_command_status();

        if (party_active_alive_count() == 0u) {
            battle_state = BSTATE_LOSE;
            return;
        }
    }

    battle_guard_flags = 0u;
    battle_party_turn_slot = 0u;
    if (party_get_active_hp(0u) == 0u) {
        if (!battle_select_next_party_turn()) {
            battle_state = BSTATE_LOSE;
            return;
        }
    }
    battle_select_first_alive();
    battle_state = BSTATE_PLAYER;
}

static void battle_input(void) {
    UINT8 keys;
    UINT8 old_menu_index;

    if (battle_first_player_refresh_pending) {
        battle_first_player_refresh_pending = 0u;
        battle_prepare_first_command_ui();
    }

    battle_status_ui_runtime_show_command_status();

    if (party_get_active_hp(battle_party_turn_slot) == 0u) {
        if (battle_select_next_party_turn()) {
            update_battle_status();
        } else {
            battle_state = BSTATE_ENEMY;
        }
        return;
    }

    keys = joypad();
    old_menu_index = menu_index;

    if (keys & J_UP) {
        if (menu_index == CMD_ATTACK) menu_index = CMD_DEFEND;
        else if (menu_index == CMD_MAGIC) menu_index = CMD_RUN;
        else menu_index = (UINT8)(menu_index - 2u);
        update_battle_menu_cursor(old_menu_index, menu_index);
        audio_waitpadup();
    } else if (keys & J_DOWN) {
        if (menu_index == CMD_DEFEND) menu_index = CMD_ATTACK;
        else if (menu_index == CMD_RUN) menu_index = CMD_MAGIC;
        else menu_index = (UINT8)(menu_index + 2u);
        update_battle_menu_cursor(old_menu_index, menu_index);
        audio_waitpadup();
    } else if (keys & J_LEFT) {
        if (menu_index & 1u) menu_index--;
        else menu_index++;
        update_battle_menu_cursor(old_menu_index, menu_index);
        audio_waitpadup();
    } else if (keys & J_RIGHT) {
        if (menu_index & 1u) menu_index--;
        else menu_index++;
        update_battle_menu_cursor(old_menu_index, menu_index);
        audio_waitpadup();
    } else if (keys & J_A) {
        audio_waitpadup();
        battle_status_ui_runtime_hide_command_status();
        if (battle_tall_priority_active) {
            battle_enemy_bg_apply_tall_priority(battle_enemy_count, battle_enemy_sprite_kinds, battle_enemy_size_kinds, battle_screen_ready, (UINT8)(enemy_battles[0].hp > 0u));
        }
        switch (menu_index) {
            case CMD_ATTACK:
                battle_start_target_select(CMD_ATTACK);
                break;
            case CMD_MAGIC:
                battle_hide_command_cursor_obj();
                battle_skill_runtime_start_magic(battle_party_turn_slot);
                battle_state = BSTATE_SKILL;
                break;
            case CMD_SKILL:
                battle_hide_command_cursor_obj();
                battle_skill_runtime_start(battle_party_turn_slot);
                battle_state = BSTATE_SKILL;
                break;
            case CMD_DEFEND:
                battle_guard_flags |= (UINT8)(1u << battle_party_turn_slot);
                battle_show_message(battle_b0trim_text(BATTLE_B0TRIM_MSG_DEFEND));
                battle_finish_party_action();
                break;
            case CMD_ITEM:
                player_battle_item();
                break;
            case CMD_RUN:
                player_run();
                break;
            default: break;
        }

        if (battle_state == BSTATE_PLAYER) {
            battle_dirty_flags |= BATTLE_DIRTY_RESTORE_UI;
            battle_update_dirty();
        }
    }
}

static void battle_skill_input(void) {
    UINT8 skill_id;
    UINT8 ev;

    ev = battle_skill_runtime_update(&skill_id);
    if (ev == BATTLE_SKILL_EVENT_CANCEL) {
        battle_state = BSTATE_PLAYER;
        battle_set_message_dirty("");
        battle_dirty_flags |= BATTLE_DIRTY_RESTORE_UI;
        battle_update_dirty();
    } else if (ev == BATTLE_SKILL_EVENT_ENEMY_SKILL) {
        battle_selected_skill = skill_id;
        battle_start_target_select(CMD_SKILL);
    } else if (ev == BATTLE_SKILL_EVENT_ALLY_SKILL) {
        battle_hide_command_cursor_obj();
        battle_skill_runtime_start_ally(skill_id);
        battle_state = BSTATE_ALLY_TARGET;
    }
}

static void battle_ally_target_input(void) {
    UINT8 skill_id;
    UINT8 ally_slot;
    UINT8 ev;

    ev = battle_skill_runtime_update_ally(&skill_id, &ally_slot);
    if (ev == BATTLE_SKILL_EVENT_CANCEL) {
        battle_state = BSTATE_PLAYER;
        battle_set_message_dirty("");
        battle_dirty_flags |= BATTLE_DIRTY_RESTORE_UI;
        battle_update_dirty();
    } else if (ev == BATTLE_SKILL_EVENT_ALLY_SKILL) {
        player_use_skill_on_target(skill_id, ally_slot);
        if (battle_state == BSTATE_PLAYER) {
            battle_dirty_flags |= BATTLE_DIRTY_RESTORE_UI;
            battle_update_dirty();
        }
    }
}

static void battle_target_input(void) {
    UINT8 keys;

    keys = joypad();

    if (keys & (UINT8)(J_LEFT | J_UP)) {
        battle_select_next_alive_target(0u);
        battle_move_target_cursor_obj();
        audio_waitpadup();
    } else if (keys & (UINT8)(J_RIGHT | J_DOWN)) {
        battle_select_next_alive_target(1u);
        battle_move_target_cursor_obj();
        audio_waitpadup();
    } else if (keys & J_B) {
        battle_state = BSTATE_PLAYER;
        battle_set_message_dirty("");
        battle_update_dirty();
        battle_move_command_cursor_obj();
        audio_waitpadup();
    } else if (keys & J_A) {
        audio_waitpadup();
        if (battle_pending_action == CMD_SKILL || battle_pending_action == CMD_MAGIC) {
            player_use_skill_on_target(battle_selected_skill, battle_party_turn_slot);
        } else {
            player_attack();
        }

        if (battle_state == BSTATE_PLAYER) {
            battle_dirty_flags |= BATTLE_DIRTY_RESTORE_UI;
            battle_update_dirty();
        }
    }
}

static void init_game(void) {
    rand_seed = DIV_REG;
    encounter_grace_steps = RANDOM_ENCOUNTER_GRACE_STEPS;
    init_event_flags();
    event_parameter_reset();
    scenario_interior_chests_clear();
    actor_runtime_init_actors();
    party_init_roster_defaults();
    battle_growth_clear();
    battle_enemy_rank = 1u;
    /* rpg815: start one tile south of the Astel village marker at world
     * (115,114).  Chunk (7,7), tile (3,3) is verified passable terrain. */
    spawn_player_tx = 3u;
    spawn_player_ty = 3u;
    player_tx = spawn_player_tx;
    player_ty = spawn_player_ty;
    player_px = actor_px(player_tx);
    player_py = actor_py(player_ty);
    player_target_tx = player_tx;
    player_target_ty = player_ty;
    player_target_px = player_px;
    player_target_py = player_py;
    player_dir = DIR_UP;
    walk_frame = 0u;
    prev_keys = 0u;
    current_enemy_index = 0xFFu;
    airship_runtime_init();
    world_map_runtime_reset();
    world_map_runtime_set_chunk(7u, 7u);
    current_area = world_map_runtime_current_area();
    field_map_render_runtime_sync_player_world();
    actor_runtime_apply_area_npcs(current_area);
    camera_tx = 0u;
    camera_ty = 0u;
    camera_px = 0u;
    camera_py = 0u;
    camera_target_px = 0u;
    camera_target_py = 0u;
    player_max_hp_stat = 38u;
    player_max_mp_stat = 24u;
    player_attack_stat = 7u;
    player_defense_stat = 3u;
    player_skill_power_stat = 8u;
    player_heal_power_stat = 10u;
    player_agility_stat = 8u;
    player_moving = 0u;
    player_vx = 0;
    player_vy = 0;
    move_pixels_remaining = 0u;
    walk_anim_counter = 0u;
    battle_first_player_refresh_pending = 0u;
    battle_guard_flags = 0u;
    battle_party_turn_slot = 0u;
    game_mode = MODE_MAP;
}

/* Template V037: stable bridge used by the external RPG battle driver.
 * Keep legacy battle helpers private; only these narrow stepping hooks cross
 * the module boundary. */
UINT8 battle_runtime_legacy_state(void) { return (UINT8)battle_state; }
void battle_runtime_legacy_player_step(void) { battle_input(); }
void battle_runtime_legacy_skill_step(void) { battle_skill_input(); }
void battle_runtime_legacy_target_step(void) { battle_target_input(); }
void battle_runtime_legacy_ally_target_step(void) { battle_ally_target_input(); }
void battle_runtime_legacy_enemy_step(void) {
    enemy_turn();
    if (battle_state == BSTATE_PLAYER) {
        battle_dirty_flags |= BATTLE_DIRTY_CURSOR;
        battle_update_dirty();
    }
}
void battle_runtime_legacy_win_step(void) {
    battle_show_message(message_get_buffered(MSG_BATTLE_WIN));
    return_to_map_after_battle(1u);
}
void battle_runtime_legacy_lose_step(void) {
    battle_show_message(message_get_buffered(MSG_BATTLE_LOSE));
    respawn_player_at_astel_front();
    return_to_map_after_battle(0u);
}
void battle_runtime_legacy_escape_step(void) { return_to_map_after_battle(0u); }
void battle_runtime_legacy_reset_state(void) { battle_state = BSTATE_PLAYER; }

void main(void) {
    UINT8 title_result;

    BGP_REG = 0xE4u;
    OBP0_REG = 0xE4u;
    OBP1_REG = 0xE4u;

    audio_init();
    dialogue_init();
    title_result = save_runtime_title_load(&save_snapshot_work);
    init_game();
    if (title_result == SAVE_TITLE_CONTINUE) {
        /* rpg818: stop showing the title VRAM while the save is restored, and
         * keep each banked restore as a separate top-level call. This avoids
         * the deep cross-bank return chain that could lock up after selecting
         * a town save. */
        DISPLAY_OFF;
        save_bridge_apply_snapshot(&save_snapshot_work);
        save_bridge_restore_scenario_chests(&save_snapshot_work);
        inventory_copy_from(save_snapshot_work.inventory_counts);
        inventory_set_money(save_snapshot_work.money);
        party_save_copy_from(&save_snapshot_work.party);
        shop_runtime_set_pot_opened(save_snapshot_work.pot_opened);
        field_map_render_runtime_stream_band_cancel();
        actor_runtime_apply_area_npcs(current_area);
        if (main_support_field_stream_area_active()) {
            field_map_render_runtime_sync_player_world();
        }
    }
    load_map_mode();
    audio_play_music(field_feature_music_track(current_area));

    while (1) {
        switch (game_mode) {
            case MODE_MAP:
                map_input();
                break;
            case MODE_BATTLE:
#if BATTLE_RUNTIME_KIND == BATTLE_RUNTIME_KIND_NONE
                game_mode = MODE_MAP;
#else
                if (!battle_runtime_driver_update()) {
                    game_mode = MODE_MAP;
                }
#endif
                break;
            default:
                game_mode = MODE_MAP;
                break;
        }
        /* rpg789: keep the complete VBlank/audio/camera tail in bank 47.
         * This preserves rpg788 synchronization and removes the bank-0
         * overflow introduced by the high-speed rider lock. */
        main_support_finish_frame((UINT8)game_mode);
    }
}
