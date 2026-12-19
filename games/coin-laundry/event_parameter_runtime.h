#ifndef EVENT_PARAMETER_RUNTIME_H
#define EVENT_PARAMETER_RUNTIME_H

#include <gb/gb.h>

#define EVENT_PARAMETER_MIN (-100)
#define EVENT_PARAMETER_MAX 100
#define EVENT_PARAMETER_COUNT 22u
#define EVENT_PARAMETER_PERSONAL_COUNT 15u
#define EVENT_PARAMETER_WORLD_COUNT 7u
#define EVENT_PARAMETER_READ_FLAG_BYTES 8u
#define EVENT_PARAMETER_SEEN_FLAG_BYTES 4u
#define EVENT_PARAMETER_CHOICE_FLAG_BYTES 4u
#define EVENT_PARAMETER_CLEAR_FLAG_BYTES 2u
#define EVENT_PARAMETER_ENDING_FLAG_BYTES 1u
#define EVENT_PARAMETER_NONE 0xFFu

#define PARAM_JUSTICE 0u
#define PARAM_REALITY 1u
#define PARAM_DOUBT 2u
#define PARAM_INTERVENTION 3u
#define PARAM_EMPATHY 4u
#define PARAM_ATTACHMENT 5u
#define PARAM_TRUST 6u
#define PARAM_CURIOSITY 7u
#define PARAM_ORDER 8u
#define PARAM_MEMORY 9u
#define PARAM_CONNECTION 10u
#define PARAM_RESPONSIBILITY 11u
#define PARAM_ACCEPTANCE 12u
#define PARAM_ALTRUISM 13u
#define PARAM_NORMALITY 14u
#define PARAM_TAINT 15u
#define PARAM_INTRUSION 16u
#define PARAM_DEJA_VU 17u
#define PARAM_MACHINE_BOND 18u
#define PARAM_DANGER 19u
#define PARAM_TENSION 20u
#define PARAM_SECRECY 21u

typedef struct EventParameterSaveState {
    INT8 values[EVENT_PARAMETER_COUNT];
    UINT8 read_flags[EVENT_PARAMETER_READ_FLAG_BYTES];
    UINT8 seen_flags[EVENT_PARAMETER_SEEN_FLAG_BYTES];
    UINT8 choice_flags[EVENT_PARAMETER_CHOICE_FLAG_BYTES];
    UINT8 clear_flags[EVENT_PARAMETER_CLEAR_FLAG_BYTES];
    UINT8 ending_flags[EVENT_PARAMETER_ENDING_FLAG_BYTES];
    UINT8 loop_count;
} EventParameterSaveState;

void event_parameter_reset(void) BANKED;
INT8 event_parameter_get(UINT8 param_id) BANKED;
void event_parameter_change(UINT8 param_id, INT8 delta) BANKED;
UINT8 event_parameter_apply_read(UINT8 read_id, UINT8 param_a, INT8 delta_a, UINT8 param_b, INT8 delta_b) BANKED;
UINT8 event_parameter_at_least(UINT8 param_id, INT8 threshold) BANKED;
UINT8 event_parameter_at_most(UINT8 param_id, INT8 threshold) BANKED;
void event_parameter_copy_to(EventParameterSaveState *out) BANKED;
void event_parameter_copy_from(const EventParameterSaveState *in) BANKED;
void event_parameter_menu_loop(void) BANKED;

#endif
