#pragma bank 54

#include <gb/gb.h>
#include "airship_skyward_bgm.h"

/* FEATURE_AIRSHIP=0: preserve audio dispatcher ABI without song data. */
void airship_skyward_bgm_init(void) BANKED { }
void airship_skyward_bgm_update(void) BANKED { }
void airship_skyward_bgm_stop(void) BANKED { }
