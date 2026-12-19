#pragma bank 58

#include <gb/gb.h>
#include <gb/hardware.h>
#include "player_emotion_runtime.h"
#include "hub_flavor_runtime.h"
#include "sprites.h"
#include "banked_graphics.h"
#include "main_support_runtime.h"

BANKREF_EXTERN(sprite_data_bank)

#define PLAYER_SPRITE_BASE_FEEDBACK 16u
#define PLAYER_EMOTION_SPRITE_BASE 32u
#define PLAYER_EMOTION_TILE_BASE 233u
#define PLAYER_EMOTION_OBJ_PROP 0x08u /* CGB OBJ VRAM bank 1. */
#define PLAYER_EMOTION_OBJ_VRAM_BANK 1u

extern UINT8 player_px;
extern UINT8 player_py;
extern UINT8 camera_px;
extern UINT8 camera_py;
extern void refresh_field_actors_marker(void);

static UINT8 player_dialogue_hidden;

/* Physical visual order in emotion_bubble_tiles.
 * Do not route through the legacy ACTOR_EMOTION_* compatibility names here:
 * the artwork itself is authoritative for COIN_LAUNDRY.
 *   1 = blank balloon (runtime composition base)
 *   2 = question mark
 *   3 = heart
 *   4 = spiral
 *   5 = sweat
 *
 * COIN_LAUNDRY additions:
 *   NEUTRAL    = no balloon
 *   SAD              = blank balloon + "TT"
 *   SURPRISED        = blank balloon + "!"
 *   SLEEPY           = blank balloon + "zZ"
 *   CHEERFUL         = blank balloon + music note
 *   AWKWARD / COLD   = blank balloon + ellipsis
 */
#define PLAYER_BUBBLE_BLANK     1u
#define PLAYER_BUBBLE_QUESTION  2u
#define PLAYER_BUBBLE_HEART     3u
#define PLAYER_BUBBLE_SWIRL     4u
#define PLAYER_BUBBLE_SWEAT     5u

static UINT8 player_emotion_visual(UINT8 emotion) {
    switch (emotion) {
        case HUB_FLAVOR_EMOTION_HAPPY:
            return PLAYER_BUBBLE_HEART;
        case HUB_FLAVOR_EMOTION_ANNOYED:
            return PLAYER_BUBBLE_SWIRL;
        case HUB_FLAVOR_EMOTION_CURIOUS:
            return PLAYER_BUBBLE_QUESTION;
        case HUB_FLAVOR_EMOTION_EMBARRASSED:
        case HUB_FLAVOR_EMOTION_UNEASY:
        case HUB_FLAVOR_EMOTION_TIRED:
            return PLAYER_BUBBLE_SWEAT;
        case HUB_FLAVOR_EMOTION_SAD:
        case HUB_FLAVOR_EMOTION_SURPRISED:
        case HUB_FLAVOR_EMOTION_SLEEPY:
        case HUB_FLAVOR_EMOTION_CHEERFUL:
        case HUB_FLAVOR_EMOTION_AWKWARD:
        case HUB_FLAVOR_EMOTION_COLD:
        case HUB_FLAVOR_EMOTION_NEUTRAL:
        default:
            return PLAYER_BUBBLE_BLANK;
    }
}

void player_emotion_runtime_hide(void) BANKED {
    UINT8 i;
    for (i = 0u; i < 4u; i++) move_sprite((UINT8)(PLAYER_EMOTION_SPRITE_BASE + i), 0u, 0u);
}

void player_emotion_runtime_show(UINT8 flavor_emotion) BANKED {
    INT16 x;
    INT16 y;
    UINT8 stream_active;
    UINT8 visual;
    UINT8 tile;
    UINT8 i;

    if (_cpu != CGB_TYPE) return;

    /* Neutral flavor intentionally has no bubble. */
    if (flavor_emotion == HUB_FLAVOR_EMOTION_NEUTRAL) {
        player_emotion_runtime_hide();
        return;
    }

    stream_active = main_support_field_stream_area_active();
    x = main_support_screen_x(stream_active, player_px, camera_px);
    y = main_support_screen_y(stream_active, player_py, camera_py);
    if (x < -16 || x > 160 || y < 0 || y > 144) {
        player_emotion_runtime_hide();
        return;
    }

    /* Reload every time: other RPG/menu modules may reuse OBJ bank-1 VRAM.
     * 20 tiles is small, and this guarantees a clean bubble before dialogue. */
    SPRITES_8x8;
    set_banked_sprite_data_vram_bank(PLAYER_EMOTION_TILE_BASE,
                                     EMOTION_BUBBLE_TOTAL_TILES,
                                     emotion_bubble_tiles,
                                     BANK(sprite_data_bank),
                                     PLAYER_EMOTION_OBJ_VRAM_BANK);

    /* SAD/SURPRISED compose onto the existing blank-balloon 4-tile slot.
     * Never allocate tile IDs above the already-safe 233..252 region. */
    if (flavor_emotion == HUB_FLAVOR_EMOTION_SAD) {
        set_banked_sprite_data_vram_bank(PLAYER_EMOTION_TILE_BASE,
                                         EMOTION_BUBBLE_TILE_COUNT,
                                         emotion_bubble_sad_tiles,
                                         BANK(sprite_data_bank),
                                         PLAYER_EMOTION_OBJ_VRAM_BANK);
    } else if (flavor_emotion == HUB_FLAVOR_EMOTION_SURPRISED) {
        set_banked_sprite_data_vram_bank(PLAYER_EMOTION_TILE_BASE,
                                         EMOTION_BUBBLE_TILE_COUNT,
                                         emotion_bubble_surprised_tiles,
                                         BANK(sprite_data_bank),
                                         PLAYER_EMOTION_OBJ_VRAM_BANK);
    } else if (flavor_emotion == HUB_FLAVOR_EMOTION_SLEEPY) {
        set_banked_sprite_data_vram_bank(PLAYER_EMOTION_TILE_BASE,
                                         EMOTION_BUBBLE_TILE_COUNT,
                                         emotion_bubble_sleepy_tiles,
                                         BANK(sprite_data_bank),
                                         PLAYER_EMOTION_OBJ_VRAM_BANK);
    } else if (flavor_emotion == HUB_FLAVOR_EMOTION_CHEERFUL) {
        set_banked_sprite_data_vram_bank(PLAYER_EMOTION_TILE_BASE,
                                         EMOTION_BUBBLE_TILE_COUNT,
                                         emotion_bubble_cheerful_tiles,
                                         BANK(sprite_data_bank),
                                         PLAYER_EMOTION_OBJ_VRAM_BANK);
    } else if (flavor_emotion == HUB_FLAVOR_EMOTION_AWKWARD ||
               flavor_emotion == HUB_FLAVOR_EMOTION_COLD) {
        set_banked_sprite_data_vram_bank(PLAYER_EMOTION_TILE_BASE,
                                         EMOTION_BUBBLE_TILE_COUNT,
                                         emotion_bubble_ellipsis_tiles,
                                         BANK(sprite_data_bank),
                                         PLAYER_EMOTION_OBJ_VRAM_BANK);
    }

    visual = player_emotion_visual(flavor_emotion);
    tile = (UINT8)(PLAYER_EMOTION_TILE_BASE + ((visual - 1u) * EMOTION_BUBBLE_TILE_COUNT));
    for (i = 0u; i < 4u; i++) {
        set_sprite_tile((UINT8)(PLAYER_EMOTION_SPRITE_BASE + i), (UINT8)(tile + i));
        set_sprite_prop((UINT8)(PLAYER_EMOTION_SPRITE_BASE + i), PLAYER_EMOTION_OBJ_PROP);
    }
    /* Same 2x2 balloon geometry as the RPG actor emotion module, positioned
     * exactly one 16px cell above the operation character. */
    move_sprite(PLAYER_EMOTION_SPRITE_BASE + 0u, (UINT8)(x + 8),  (UINT8)(y + 0));
    move_sprite(PLAYER_EMOTION_SPRITE_BASE + 1u, (UINT8)(x + 16), (UINT8)(y + 0));
    move_sprite(PLAYER_EMOTION_SPRITE_BASE + 2u, (UINT8)(x + 8),  (UINT8)(y + 8));
    move_sprite(PLAYER_EMOTION_SPRITE_BASE + 3u, (UINT8)(x + 16), (UINT8)(y + 8));
}

void player_emotion_runtime_dialogue_begin(UINT8 window_y) BANKED {
    INT16 y;
    UINT8 stream_active;
    UINT8 i;
    player_dialogue_hidden = 0u;
    stream_active = main_support_field_stream_area_active();
    y = main_support_screen_y(stream_active, player_py, camera_py);

    /* The portrait WIN spans the whole screen width.  Hide only the player
     * when its 16px body actually intersects the window; otherwise leave the
     * operation character and emotion balloon visible. */
    if (y < 144 && (INT16)(y + 16) > (INT16)window_y) {
        for (i = 0u; i < 4u; i++) move_sprite((UINT8)(PLAYER_SPRITE_BASE_FEEDBACK + i), 0u, 0u);
        player_emotion_runtime_hide();
        player_dialogue_hidden = 1u;
    }
}

void player_emotion_runtime_dialogue_end(void) BANKED {
    if (player_dialogue_hidden) {
        refresh_field_actors_marker();
        player_dialogue_hidden = 0u;
    }
}
