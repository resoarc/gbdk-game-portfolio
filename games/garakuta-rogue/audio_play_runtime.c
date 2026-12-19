#pragma bank 57

#include <gb/gb.h>
#include "audio.h"
#include "audio_play_runtime.h"
#include "audio_stop_runtime.h"
#include "deep_eerie_motif_dungeon_bgm.h"
#include "heavy_metal_celtic_battle_bgm.h"
#include "final_boss_balanced_pipe_organ_density_bgm.h"
#include "peaceful_balanced_town_bgm.h"
#include "sunset_ruins_field_bgm.h"
#include "sunset_strings_adventure_field_bgm.h"
#include "airship_skyward_bgm.h"
#include "dragon_wyrmheart_bgm.h"

extern UINT8 audio_current_track;
extern UINT16 audio_last_update_frame;

/* rpg800: keep the growing track-start dispatcher out of fixed Bank 0. */
void audio_play_track_banked(UINT8 track) BANKED {
    if (audio_current_track == track) return;

    audio_stop_track_banked(audio_current_track);
    audio_current_track = track;
    audio_last_update_frame = 0xFFFFu;

    if (track == AUDIO_TRACK_FIELD) {
        sunset_strings_adventure_field_bgm_init();
    } else if (track == AUDIO_TRACK_TOWN) {
        peaceful_balanced_town_bgm_init();
    } else if (track == AUDIO_TRACK_DUNGEON) {
        deep_eerie_motif_dungeon_bgm_init();
    } else if (track == AUDIO_TRACK_RUINS) {
        sunset_ruins_field_bgm_init();
    } else if (track == AUDIO_TRACK_BATTLE) {
        heavy_metal_celtic_battle_bgm_init();
    } else if (track == AUDIO_TRACK_BOSS_L) {
        final_boss_balanced_pipe_organ_density_bgm_init();
    } else if (track == AUDIO_TRACK_AIRSHIP) {
        airship_skyward_bgm_init();
    } else if (track == AUDIO_TRACK_DRAGON) {
        dragon_wyrmheart_bgm_init();
    } else {
        audio_current_track = AUDIO_TRACK_NONE;
    }
}

void audio_stop_all_banked(void) BANKED {
    audio_stop_track_banked(audio_current_track);
    audio_current_track = AUDIO_TRACK_NONE;
    audio_last_update_frame = 0xFFFFu;

    NR12_REG = 0x00u;
    NR22_REG = 0x00u;
    NR30_REG = 0x00u;
    NR42_REG = 0x00u;
}
