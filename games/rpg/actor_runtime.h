#ifndef ACTOR_RUNTIME_H
#define ACTOR_RUNTIME_H

#include <gb/gb.h>

BANKREF_EXTERN(actor_runtime_bank)

#define ACTOR_EMOTION_NONE     0u
#define ACTOR_EMOTION_BLANK    1u
#define ACTOR_EMOTION_GOOD     2u
#define ACTOR_EMOTION_TROUBLE  3u
#define ACTOR_EMOTION_DAZED    4u
#define ACTOR_EMOTION_QUESTION 5u
#define ACTOR_EMOTION_SWEAT    6u

void actor_runtime_init_actors(void) BANKED;
void actor_runtime_apply_area_npcs(UINT8 area) BANKED;
void actor_runtime_remove_scenario_guard(UINT8 area) BANKED;
UINT8 actor_runtime_at_tile(UINT8 tx, UINT8 ty, UINT8 *enemy_index) BANKED;

/* rpg466: ITIL Quest style NPC reaction layer. */
void actor_runtime_load_emotion_tiles(void) BANKED;
void actor_runtime_clear_emotions(void) BANKED;
void actor_runtime_prepare_for_battle(void) BANKED;
void actor_runtime_hide_all_emotions(void) BANKED;
void actor_runtime_draw_all_emotions(void) BANKED;
void actor_runtime_set_emotion(UINT8 index, UINT8 emotion) BANKED;
void actor_runtime_react_for_talk(UINT8 index) BANKED;
void actor_runtime_prepare_auto_area(UINT8 area, UINT8 seed) BANKED;
void actor_runtime_auto_reaction_area(UINT8 area) BANKED;

#endif
