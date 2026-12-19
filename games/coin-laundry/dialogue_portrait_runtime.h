#ifndef DIALOGUE_PORTRAIT_RUNTIME_H
#define DIALOGUE_PORTRAIT_RUNTIME_H

#include <gb/gb.h>

#define DIALOGUE_PORTRAIT_FACE_COUNT 15u

void dialogue_portrait_show(UINT8 face_id, const char *text) BANKED;
/* V043: Up/Down moves the pointer; A accepts highlighted option,
 * B always cancels to the second (practical) choice. Returns 1 for first. */
UINT8 dialogue_portrait_choose(UINT8 face_id, const char *first, const char *second) BANKED;
/* 0=second choice via A, 1=first choice via A, 2=B cancel without selecting. */
UINT8 dialogue_portrait_choose_result(UINT8 face_id, const char *first, const char *second) BANKED;
void dialogue_portrait_show_pair(UINT8 first_face_id, const char *first_text,
                                 UINT8 second_face_id, const char *second_text) BANKED;

#endif
