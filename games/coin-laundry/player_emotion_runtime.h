#ifndef PLAYER_EMOTION_RUNTIME_H
#define PLAYER_EMOTION_RUNTIME_H

#include <gb/gb.h>

void player_emotion_runtime_show(UINT8 flavor_emotion) BANKED;
void player_emotion_runtime_hide(void) BANKED;
void player_emotion_runtime_dialogue_begin(UINT8 window_y) BANKED;
void player_emotion_runtime_dialogue_end(void) BANKED;

#endif
