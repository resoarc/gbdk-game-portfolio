#include "audio.h"
#include "deep_eerie_motif_dungeon_bgm.h"
#include "heavy_metal_celtic_battle_bgm.h"
#include "final_boss_balanced_pipe_organ_density_bgm.h"
#include "peaceful_balanced_town_bgm.h"
#include "sunset_ruins_field_bgm.h"
#include "sunset_strings_adventure_field_bgm.h"
#include "airship_skyward_bgm.h"
#include "audio_stop_runtime.h"
#include "audio_play_runtime.h"
#include "dragon_wyrmheart_bgm.h"

/*
 * rpg147_peaceful_balanced_town_bgm:
 * Central audio dispatcher.
 *
 * Heavy data-driven BGM players are BANKED and kept out of Bank 0:
 * - FIELD   : sunset_strings_adventure_field_bgm   bank 13
 * - TOWN    : peaceful_balanced_town_bgm             bank 12
 * - DUNGEON : deep_eerie_motif_dungeon_bgm       bank 11
 * - RUINS   : sunset_ruins_field_bgm             bank 14
 * - BATTLE  : melodic_rock strings finale via heavy_metal_celtic_battle_bgm API bank 15
 * - DRAGON  : original Wyrmheart Clash via dragon_wyrmheart_bgm bank 56
 *
 * audio.c intentionally remains small: track start/stop dispatch lives in
 * banks 57/55, while this file calls the active BANKED player once per frame.
 */

UINT8 audio_current_track;
UINT16 audio_last_update_frame;
void audio_init(void) {
    /* Enable master sound, route all channels to both speakers, set modest volume. */
    NR52_REG = 0x80u;
    NR51_REG = 0xFFu;
    NR50_REG = 0x66u;

    audio_current_track = AUDIO_TRACK_NONE;
    audio_last_update_frame = 0xFFFFu;
}

void audio_stop_music(void) {
    audio_stop_all_banked();
}

void audio_play_music(UINT8 track) {
    audio_play_track_banked(track);
}

void audio_update(void) {
    UINT16 now;
    now = sys_time;
    if (audio_last_update_frame == now) return;
    audio_last_update_frame = now;

    if (audio_current_track == AUDIO_TRACK_FIELD) {
        sunset_strings_adventure_field_bgm_update();
        return;
    }

    if (audio_current_track == AUDIO_TRACK_TOWN) {
        peaceful_balanced_town_bgm_update();
        return;
    }

    if (audio_current_track == AUDIO_TRACK_DUNGEON) {
        deep_eerie_motif_dungeon_bgm_update();
        return;
    }

    if (audio_current_track == AUDIO_TRACK_RUINS) {
        sunset_ruins_field_bgm_update();
        return;
    }

    if (audio_current_track == AUDIO_TRACK_BATTLE) {
        heavy_metal_celtic_battle_bgm_update();
        return;
    }

    if (audio_current_track == AUDIO_TRACK_BOSS_L) {
        final_boss_balanced_pipe_organ_density_bgm_update();
        return;
    }

    if (audio_current_track == AUDIO_TRACK_AIRSHIP) {
        airship_skyward_bgm_update();
        return;
    }

    if (audio_current_track == AUDIO_TRACK_DRAGON) {
        dragon_wyrmheart_bgm_update();
        return;
    }
}

void audio_wait_vbl(void) {
    audio_update();
    wait_vbl_done();
    audio_update();
}

void audio_waitpadup(void) {
    while (joypad()) audio_wait_vbl();
}

UINT8 audio_waitpad(UINT8 mask) {
    UINT8 keys;

    while (1) {
        keys = joypad();
        if (keys & mask) {
            /* rpg447: keep music from hiccuping on confirm/cancel frames. */
            audio_update();
            return keys;
        }
        audio_wait_vbl();
    }
}
