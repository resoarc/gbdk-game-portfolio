#ifndef PUZZLE_AUDIO_RUNTIME_H
#define PUZZLE_AUDIO_RUNTIME_H

#include <gb/gb.h>

/* Puzzle-only audio driver. V017 BGM uses CH1-CH4; SFX temporarily steal
 * CH4 (and CH1 for chain chimes) and the music state is restored afterward. */
void puzzle_audio_start(void) BANKED;
void puzzle_audio_stop(void) BANKED;
void puzzle_audio_update(void) BANKED;
void puzzle_audio_sfx_pick(void) BANKED;
void puzzle_audio_sfx_slide(void) BANKED;
void puzzle_audio_sfx_drop(void) BANKED;
void puzzle_audio_sfx_land(void) BANKED;
void puzzle_audio_sfx_line(UINT8 chain) BANKED;
void puzzle_audio_sfx_rise(void) BANKED;
void puzzle_audio_game_over(void) BANKED;

#endif /* PUZZLE_AUDIO_RUNTIME_H */
