#pragma bank 48

#include <gb/gb.h>
#include "main_field_actions_runtime.h"
#include "main_support_runtime.h"
#include "audio.h"
#include "menu_runtime.h"
#include "field_feature_runtime.h"
#include "map_event_runtime.h"
#include "field_map_render_runtime.h"
#include "garakuta_dungeon_runtime.h"
#include "garakuta_rogue_runtime.h"

#define MAIN_FIELD_FLAG_ENEMY_DEFEATED 0u
#define MAIN_FIELD_DIR_DOWN 0u
#define MAIN_FIELD_DIR_UP 1u
#define MAIN_FIELD_DIR_LEFT 2u
#define MAIN_FIELD_DIR_RIGHT 3u

extern UINT8 current_area;
extern UINT8 player_tx;
extern UINT8 player_ty;
extern UINT8 player_dir;

extern void restore_field_vram_state(void);

void open_main_menu(void) BANKED {
    UINT8 defeated;

    DISPLAY_OFF;
    HIDE_WIN;
    HIDE_SPRITES;
    SHOW_BKG;
    move_bkg(0u, 0u);
    audio_waitpadup();

    defeated = check_event_flag(MAIN_FIELD_FLAG_ENEMY_DEFEATED);
    menu_runtime_open(defeated);

    restore_field_vram_state();
    audio_play_music(field_feature_music_track(current_area));
}

void try_interact(void) BANKED {
    UINT8 tx = player_tx;
    UINT8 ty = player_ty;
    UINT8 event_id;
    UINT8 object_kind;
    UINT8 action;

    switch (player_dir) {
        case MAIN_FIELD_DIR_UP:    if (ty > 0u) ty--; break;
        case MAIN_FIELD_DIR_DOWN:  ty++; break;
        case MAIN_FIELD_DIR_LEFT:  if (tx > 0u) tx--; break;
        case MAIN_FIELD_DIR_RIGHT: tx++; break;
        default: break;
    }

    /* V010: inside the rogue dungeon A is a one-turn attack action.  Keep the
     * generic template input loop untouched and consume the action here. */
    if (GARAKUTA_DUNGEON_IS_AREA(current_area)) {
        garakuta_rogue_player_attack_tile(tx, ty);
        return;
    }

    event_id = field_feature_map_event(current_area, tx, ty);
    object_kind = current_object16_at(tx, ty);
    if (event_id == MAP_EVENT_NONE && object_kind == 4u) event_id = MAP_EVENT_CHEST;
    if (event_id == MAP_EVENT_NONE) return;

    action = map_event_runtime_apply_interact_event(event_id, current_area, tx, ty, player_tx, player_ty, object_kind);
    if (action == MAP_EVENT_ACTION_TILE_REFRESH) {
        field_map_render_runtime_refresh_metatile(current_area, tx, ty);
    } else if (action >= MAP_EVENT_ACTION_FIELD_REFRESH) {
        restore_field_vram_state();
    }
}
