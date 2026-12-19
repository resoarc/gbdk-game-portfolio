#ifndef BATTLE_RUNTIME_DRIVER_H
#define BATTLE_RUNTIME_DRIVER_H

#include <gb/gb.h>

/* Template V035: compile-time replaceable battle runtime.
 * RPG    : legacy main.c battle state machine.
 * NONE   : no battle runtime is linked/executed.
 * CUSTOM : main loop delegates to battle_runtime_driver_update().
 */
#define BATTLE_RUNTIME_KIND_NONE   0
#define BATTLE_RUNTIME_KIND_RPG    1
#define BATTLE_RUNTIME_KIND_CUSTOM 2

#ifndef BATTLE_RUNTIME_KIND
#define BATTLE_RUNTIME_KIND BATTLE_RUNTIME_KIND_RPG
#endif

#if BATTLE_RUNTIME_KIND == BATTLE_RUNTIME_KIND_CUSTOM
UINT8 battle_runtime_driver_update(void) BANKED;
#endif

#endif
