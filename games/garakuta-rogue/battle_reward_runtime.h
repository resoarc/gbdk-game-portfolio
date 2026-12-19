#ifndef BATTLE_REWARD_RUNTIME_H
#define BATTLE_REWARD_RUNTIME_H

#include <gb/gb.h>

UINT8 battle_reward_runtime_apply(UINT8 enemy_rank, UINT8 rand_a, UINT8 rand_b,
                                  UINT8 cave_boss_pending, UINT8 suppress_item_drop) BANKED;

#endif
