#ifndef COIN_STORY_LORE_H
#define COIN_STORY_LORE_H
#include <gb/gb.h>
#define LORE_MORNING 1u
#define LORE_EARLY 2u
#define LORE_ROUTE_PRESSURE 3u
#define LORE_ROUTE_PROBE 4u
#define LORE_ROUTE_CAUTION 5u
#define LORE_ROUTE_NIGHT 6u
#define LORE_REAL_NIGHT 7u
#define LORE_REAL_AFTER 8u
#define LORE_ROUTE_LOWER 9u
#define LORE_B_ECHO 10u
void coin_story_lore_copy(UINT8 topic, UINT8 route, UINT8 day, char *out, UINT8 limit) BANKED;
#endif
