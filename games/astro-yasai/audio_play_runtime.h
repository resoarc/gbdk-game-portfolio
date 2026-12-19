#ifndef AUDIO_PLAY_RUNTIME_H
#define AUDIO_PLAY_RUNTIME_H

#include <gb/gb.h>

void audio_play_track_banked(UINT8 track) BANKED;
void audio_stop_all_banked(void) BANKED;

#endif /* AUDIO_PLAY_RUNTIME_H */
