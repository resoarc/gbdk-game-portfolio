#ifndef BATTLE_RUNTIME_LEGACY_API_H
#define BATTLE_RUNTIME_LEGACY_API_H
#include <gb/gb.h>

typedef enum BattleRuntimeLegacyState {
    BATTLE_RUNTIME_STATE_PLAYER = 0,
    BATTLE_RUNTIME_STATE_SKILL,
    BATTLE_RUNTIME_STATE_TARGET,
    BATTLE_RUNTIME_STATE_ALLY_TARGET,
    BATTLE_RUNTIME_STATE_ENEMY,
    BATTLE_RUNTIME_STATE_WIN,
    BATTLE_RUNTIME_STATE_LOSE,
    BATTLE_RUNTIME_STATE_ESCAPE
} BattleRuntimeLegacyState;

UINT8 battle_runtime_legacy_state(void);
void battle_runtime_legacy_player_step(void);
void battle_runtime_legacy_skill_step(void);
void battle_runtime_legacy_target_step(void);
void battle_runtime_legacy_ally_target_step(void);
void battle_runtime_legacy_enemy_step(void);
void battle_runtime_legacy_win_step(void);
void battle_runtime_legacy_lose_step(void);
void battle_runtime_legacy_escape_step(void);
void battle_runtime_legacy_reset_state(void);

#endif
