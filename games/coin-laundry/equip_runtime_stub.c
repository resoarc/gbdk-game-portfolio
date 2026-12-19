#pragma bank 24

#include <gb/gb.h>
#include "equip_runtime.h"

BANKREF(equip_runtime_bank)

/* V018: equipment menu is intentionally unavailable in no-equipment profiles. */
void equip_runtime_precache(void) BANKED { }
void equip_runtime_show_loop(void) BANKED { }
