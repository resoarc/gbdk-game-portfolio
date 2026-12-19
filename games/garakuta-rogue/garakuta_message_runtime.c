#pragma bank 52

#include <gb/gb.h>
#include "garakuta_message_runtime.h"
#include "messages.h"
#include "dialogue.h"

BANKREF(garakuta_message_runtime_bank)

#define GARAKUTA_DAMAGE_BUFFER_LEN 96u
#define GARAKUTA_DAMAGE_MARKER 0x1Cu

static char garakuta_damage_buffer[GARAKUTA_DAMAGE_BUFFER_LEN];

/*
 * V013: dynamic damage insertion deliberately lives in bank 52.
 * V011 placed the same feature in messages_runtime.c as NONBANKED code,
 * overflowing the fixed 16 KiB Bank 0.  Keep the template message runtime
 * untouched and build the Garakuta-specific string in WRAM here instead.
 */
void garakuta_message_show_damage(UINT8 id, UINT8 damage) BANKED {
    const char *src;
    UINT8 si;
    UINT8 di;
    UINT8 digit;

    src = message_get_buffered(id);
    si = 0u;
    di = 0u;

    while (di < (UINT8)(GARAKUTA_DAMAGE_BUFFER_LEN - 1u) && src[si] != '\0') {
        if ((UINT8)src[si] == GARAKUTA_DAMAGE_MARKER) {
            if (damage >= 100u && di < (UINT8)(GARAKUTA_DAMAGE_BUFFER_LEN - 1u)) {
                digit = (UINT8)(damage / 100u);
                garakuta_damage_buffer[di++] = (char)('0' + digit);
            }
            if (damage >= 10u && di < (UINT8)(GARAKUTA_DAMAGE_BUFFER_LEN - 1u)) {
                digit = (UINT8)((damage / 10u) % 10u);
                garakuta_damage_buffer[di++] = (char)('0' + digit);
            }
            if (di < (UINT8)(GARAKUTA_DAMAGE_BUFFER_LEN - 1u)) {
                digit = (UINT8)(damage % 10u);
                garakuta_damage_buffer[di++] = (char)('0' + digit);
            }
            si++;
            continue;
        }
        garakuta_damage_buffer[di++] = src[si++];
    }
    garakuta_damage_buffer[di] = '\0';
    dialogue_message(garakuta_damage_buffer);
}
