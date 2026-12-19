#pragma bank 55

#include <gb/gb.h>
#include "audio.h"
#include "audio_dragon_return_runtime.h"

extern UINT8 audio_current_track;
extern UINT16 audio_last_update_frame;

/* Leave the dragon player without entering its large ROM bank.  Once the
 * public track is NONE, audio_update() cannot call the old player again.  A
 * future dragon init resets all private sequencer state in bank 56. */
void audio_prepare_dragon_return(void) BANKED {
    if (audio_current_track != AUDIO_TRACK_DRAGON) return;

    NR12_REG = 0x00u;
    NR22_REG = 0x00u;
    NR30_REG = 0x00u;
    NR42_REG = 0x00u;
    audio_current_track = AUDIO_TRACK_NONE;
    audio_last_update_frame = 0xFFFFu;
}
