#pragma bank 54
#include <gb/gb.h>
#include "battle_entry_runtime.h"
BANKREF(battle_entry_runtime_stub_bank)
UINT8 battle_entry_runtime_enabled(void) BANKED { return 0u; }
