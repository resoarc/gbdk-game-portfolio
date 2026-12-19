#pragma bank 55

#include <gb/gb.h>
#include "audio.h"
#include "audio_stop_runtime.h"
#include "deep_eerie_motif_dungeon_bgm.h"
#include "heavy_metal_celtic_battle_bgm.h"
#include "final_boss_balanced_pipe_organ_density_bgm.h"
#include "peaceful_balanced_town_bgm.h"
#include "sunset_ruins_field_bgm.h"
#include "sunset_strings_adventure_field_bgm.h"
#include "airship_skyward_bgm.h"
#include "dragon_wyrmheart_bgm.h"

/* rpg796: move the seven-way stop dispatcher out of fixed Bank 0. */
void audio_stop_track_banked(UINT8 track) BANKED {
    if (track == AUDIO_TRACK_FIELD) {
        sunset_strings_adventure_field_bgm_stop();
    } else if (track == AUDIO_TRACK_TOWN) {
        peaceful_balanced_town_bgm_stop();
    } else if (track == AUDIO_TRACK_DUNGEON) {
        deep_eerie_motif_dungeon_bgm_stop();
    } else if (track == AUDIO_TRACK_RUINS) {
        sunset_ruins_field_bgm_stop();
    } else if (track == AUDIO_TRACK_BATTLE) {
        heavy_metal_celtic_battle_bgm_stop();
    } else if (track == AUDIO_TRACK_BOSS_L) {
        final_boss_balanced_pipe_organ_density_bgm_stop();
    } else if (track == AUDIO_TRACK_AIRSHIP) {
        airship_skyward_bgm_stop();
    } else if (track == AUDIO_TRACK_DRAGON) {
        dragon_wyrmheart_bgm_stop();
    }
}
