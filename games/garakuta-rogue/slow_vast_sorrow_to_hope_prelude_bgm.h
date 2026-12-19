#ifndef SLOW_VAST_SORROW_TO_HOPE_PRELUDE_BGM_H
#define SLOW_VAST_SORROW_TO_HOPE_PRELUDE_BGM_H

#include <gb/gb.h>

#define SLOW_VAST_PRELUDE_CMD_INIT   0u
#define SLOW_VAST_PRELUDE_CMD_UPDATE 1u
#define SLOW_VAST_PRELUDE_CMD_STOP   2u

void slow_vast_sorrow_to_hope_prelude_bgm_control(UINT8 cmd) BANKED;

#endif /* SLOW_VAST_SORROW_TO_HOPE_PRELUDE_BGM_H */
