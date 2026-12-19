#ifndef SCENARIO_FLAGS_H
#define SCENARIO_FLAGS_H

#include <gb/gb.h>
#include "field_feature_runtime.h"
#include "event_script_runtime.h"

#define SCENARIO_MAIN_COUNT 33u
#define SCENARIO_SIDEQUEST_COUNT 40u
#define SCENARIO_EVENT_COUNT 73u
#define SCENARIO_MAIN_FLAG_BASE EVENT_EDITOR_FLAG0
#define SCENARIO_SIDE_FLAG_BASE (EVENT_EDITOR_FLAG0 + SCENARIO_MAIN_COUNT)
#define SCENARIO_MAIN_FLAG(id) ((UINT8)(SCENARIO_MAIN_FLAG_BASE + ((id) - 1u)))
#define SCENARIO_SIDE_FLAG(id) ((UINT8)(SCENARIO_SIDE_FLAG_BASE + ((id) - 1u)))

/* rpg730: 16 dungeon bosses + 24 ruins bosses = 40 persistent flags.
 * EVENT_EDITOR_FLAG73..112 are unused by rpg728 scenario completion flags.
 */
#define SCENARIO_BOSS_FLAG_BASE EVENT_EDITOR_FLAG73
#define SCENARIO_BOSS_FLAG_COUNT 40u

#define SCENARIO_MSG_BASE 152u
#define SCENARIO_MSG_LOCKED 225u

#endif
