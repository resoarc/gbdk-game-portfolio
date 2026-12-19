#ifndef DIALOGUE_H
#define DIALOGUE_H

#include <gb/gb.h>

BANKREF_EXTERN(dialogue_bank)

void dialogue_init(void) BANKED;
void dialogue_hide(void) BANKED;
UINT8 dialogue_is_active(void) BANKED;
void dialogue_message(const char *text) BANKED;
void dialogue_message_nowait_window(const char *text) BANKED;

/* MC_v029 stage 6: location-window lifetime API.
 * The existing blocking dialogue_message() path still uses this API internally,
 * so visible behaviour remains unchanged. A later stage can call update once per
 * frame without rewriting the renderer or WIN ownership rules. */
UINT8 dialogue_location_begin(const char *text) BANKED;
void dialogue_location_update(void) BANKED;
void dialogue_location_cancel(void) BANKED;
UINT8 dialogue_location_is_active(void) BANKED;

#endif
