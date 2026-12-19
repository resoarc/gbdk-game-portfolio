#ifndef HUB_FLAVOR_RUNTIME_H
#define HUB_FLAVOR_RUNTIME_H

#include <gb/gb.h>

#define HUB_FLAVOR_MSG_NONE 0xFFu

/* Semantic emotion tag attached to every flavor text.
 * Kept separate from the current portrait count so future face sheets can map
 * directly from text emotion. Player bubbles use the physical artwork order:
 * blank / ? / heart / spiral / sweat. */
#define HUB_FLAVOR_EMOTION_NEUTRAL      0u
#define HUB_FLAVOR_EMOTION_HAPPY        1u
#define HUB_FLAVOR_EMOTION_ANNOYED      2u
#define HUB_FLAVOR_EMOTION_SAD          3u
#define HUB_FLAVOR_EMOTION_SURPRISED    4u
#define HUB_FLAVOR_EMOTION_CURIOUS      5u
#define HUB_FLAVOR_EMOTION_EMBARRASSED  6u
#define HUB_FLAVOR_EMOTION_UNEASY       7u
#define HUB_FLAVOR_EMOTION_TIRED        8u
#define HUB_FLAVOR_EMOTION_SLEEPY       9u
#define HUB_FLAVOR_EMOTION_CHEERFUL    10u
#define HUB_FLAVOR_EMOTION_AWKWARD     11u
#define HUB_FLAVOR_EMOTION_COLD        12u
#define HUB_FLAVOR_EMOTION_COUNT       13u

void hub_flavor_prepare_area(UINT8 area, UINT8 entropy) BANKED;
UINT8 hub_flavor_message_id(UINT8 event_id) BANKED;
const char *hub_flavor_text(UINT8 event_id) BANKED;
UINT8 hub_flavor_face_id(UINT8 event_id) BANKED;
UINT8 hub_flavor_emotion_id(UINT8 event_id) BANKED;
UINT8 hub_flavor_apply_effect(UINT8 event_id) BANKED;

#endif
