#include <gb/gb.h>
#include "revive_runtime.h"
#pragma bank 44
/* Battle-disabled profiles never enter the revive prompt. If a legacy caller
 * reaches it anyway, decline immediately without touching input/audio state. */
UINT8 revive_runtime_wait_choice_ab(void) BANKED { return 0u; }
