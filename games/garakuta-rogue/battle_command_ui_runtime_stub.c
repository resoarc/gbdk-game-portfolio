#pragma bank 22
#include <gb/gb.h>
#include "battle_command_ui_runtime.h"
BANKREF(battle_command_ui_runtime)
void battle_command_ui_runtime_draw(void) BANKED { }
void battle_command_ui_runtime_move_cursor(UINT8 menu_index) BANKED { (void)menu_index; }
