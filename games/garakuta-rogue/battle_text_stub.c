#pragma bank 10
#include <gb/gb.h>
#include "battle_text.h"
BANKREF(battle_text_bank)
static char battle_text_stub_buffer[2] = { '\0', '\0' };
const char *battle_compact_message(const char *text) BANKED { (void)text; battle_text_stub_buffer[0] = '\0'; return battle_text_stub_buffer; }
const char *battle_format_damage_message(const char *prefix, UINT16 value) BANKED { (void)prefix; (void)value; battle_text_stub_buffer[0] = '\0'; return battle_text_stub_buffer; }
