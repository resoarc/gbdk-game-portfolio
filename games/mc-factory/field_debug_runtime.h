#ifndef FIELD_DEBUG_RUNTIME_H
#define FIELD_DEBUG_RUNTIME_H

#include <gb/gb.h>

#ifndef FIELD_DEBUG_RUNTIME_ENABLED
/* rpg508: stable build default. Set to 1 to restore visible debug HUD. */
#define FIELD_DEBUG_RUNTIME_ENABLED 0u
#endif

#ifndef FIELD_DEBUG_STEP_ENABLED
/* rpg508: set to 1 with FIELD_DEBUG_RUNTIME_ENABLED to restore A-button step mode. */
#define FIELD_DEBUG_STEP_ENABLED 0u
#endif

BANKREF_EXTERN(field_debug_runtime)

extern UINT8 field_debug_stage;
extern UINT8 field_debug_step_mode;

void field_debug_runtime_show(UINT8 stage, UINT8 area, UINT8 tx, UINT8 ty) BANKED;
void field_debug_runtime_show_global(void) BANKED;
void field_debug_runtime_step_enable(void) BANKED;
void field_debug_runtime_step_disable(void) BANKED;
void field_debug_runtime_stop_and_hide(void) BANKED;
void field_debug_runtime_force(UINT8 stage, UINT8 area, UINT8 tx, UINT8 ty) BANKED;
void field_debug_runtime_step_values(UINT8 stage, UINT8 area, UINT8 tx, UINT8 ty) BANKED;
void field_debug_runtime_hide(void) BANKED;

#endif
