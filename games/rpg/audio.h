#ifndef AUDIO_H
#define AUDIO_H

#include <gb/gb.h>

#define AUDIO_TRACK_NONE   0u
#define AUDIO_TRACK_FIELD  1u
#define AUDIO_TRACK_TOWN   2u
#define AUDIO_TRACK_BATTLE 3u
#define AUDIO_TRACK_DUNGEON 4u
#define AUDIO_TRACK_RUINS   5u
#define AUDIO_TRACK_BOSS_L  6u
#define AUDIO_TRACK_AIRSHIP 7u
#define AUDIO_TRACK_DRAGON  8u

void audio_init(void);
void audio_play_music(UINT8 track);
void audio_stop_music(void);
void audio_update(void);
void audio_wait_vbl(void);
void audio_waitpadup(void);
UINT8 audio_waitpad(UINT8 mask);

#endif
