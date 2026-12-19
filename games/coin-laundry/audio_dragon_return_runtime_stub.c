#include <gb/gb.h>
#include "audio.h"
#include "audio_dragon_return_runtime.h"
#pragma bank 55
extern UINT8 audio_current_track;
extern UINT16 audio_last_update_frame;
void audio_prepare_dragon_return(void) BANKED {
    if (audio_current_track == AUDIO_TRACK_DRAGON) {
        audio_current_track = AUDIO_TRACK_NONE;
        audio_last_update_frame = 0xFFFFu;
    }
}
