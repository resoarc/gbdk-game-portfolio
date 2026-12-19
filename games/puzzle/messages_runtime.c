#include <gb/gb.h>
#include "dialogue.h"
#include "messages.h"
#include "menu_text_dict.h"

BANKREF_EXTERN(messages_bank)

extern const char * const message_table[MSG_COUNT];

/*
 * WRAM copy buffer.
 * dialogue_message() renders from this buffer after the source bank is restored,
 * so it never reads from a switched-out ROM bank.
 */
#define MESSAGE_BUFFER_LEN 96u
#define MESSAGE_TREASURE_MARKER 0x1Du

static char message_buffer[MESSAGE_BUFFER_LEN];

static void message_copy_from_bank(UINT8 id) NONBANKED {
    UINT8 i;
    UINT8 save_bank;
    const char *src;

    if (id >= MSG_COUNT) {
        id = MSG_COMMON_NPC;
    }

    save_bank = CURRENT_BANK;
    SWITCH_ROM(BANK(messages_bank));

    src = message_table[id];

    for (i = 0u; i < (UINT8)(MESSAGE_BUFFER_LEN - 1u); i++) {
        message_buffer[i] = src[i];
        if (src[i] == '\0') {
            break;
        }
    }
    message_buffer[MESSAGE_BUFFER_LEN - 1u] = '\0';

    SWITCH_ROM(save_bank);
}

void message_show(UINT8 id) NONBANKED {
    if (id == MSG_NONE) {
        return;
    }

    message_copy_from_bank(id);
    dialogue_message(message_buffer);
}

void message_show_treasure_item(UINT8 item_id) NONBANKED {
    const char *item_name;
    UINT8 marker_index;
    UINT8 template_end;
    UINT8 name_len;
    UINT8 max_name_len;
    UINT8 i;

    /* MSG_TREASURE_FOUND contains one control-byte marker.  Expand the
     * dictionary-backed item name into the WRAM message buffer after the ROM
     * bank has been restored, then render the real reward name. */
    message_copy_from_bank(MSG_TREASURE_FOUND);
    marker_index = 0u;
    while (marker_index < (UINT8)(MESSAGE_BUFFER_LEN - 1u) &&
           message_buffer[marker_index] != '\0' &&
           (UINT8)message_buffer[marker_index] != MESSAGE_TREASURE_MARKER) {
        marker_index++;
    }
    if ((UINT8)message_buffer[marker_index] != MESSAGE_TREASURE_MARKER) {
        dialogue_message(message_buffer);
        return;
    }

    item_name = menu_dict_item_name(item_id);
    name_len = 0u;
    while (item_name[name_len] != '\0' && name_len < (UINT8)(MESSAGE_BUFFER_LEN - 1u)) {
        name_len++;
    }
    if (name_len == 0u) {
        message_buffer[marker_index] = '?';
        dialogue_message(message_buffer);
        return;
    }

    template_end = (UINT8)(marker_index + 1u);
    while (template_end < (UINT8)(MESSAGE_BUFFER_LEN - 1u) &&
           message_buffer[template_end] != '\0') {
        template_end++;
    }
    max_name_len = (UINT8)(MESSAGE_BUFFER_LEN - template_end);
    if (name_len > max_name_len) name_len = max_name_len;

    /* Move the suffix and terminator backwards before replacing the marker. */
    i = template_end;
    while (i > marker_index) {
        message_buffer[(UINT8)(i + name_len - 1u)] = message_buffer[i];
        i--;
    }
    for (i = 0u; i < name_len; i++) {
        message_buffer[(UINT8)(marker_index + i)] = item_name[i];
    }
    dialogue_message(message_buffer);
}

const char *message_get_buffered(UINT8 id) NONBANKED {
    if (id == MSG_NONE) {
        message_buffer[0] = '\0';
        return message_buffer;
    }
    message_copy_from_bank(id);
    return message_buffer;
}
