#pragma bank 21
#include <gb/gb.h>
#include "battle_reward_runtime.h"
UINT8 battle_reward_runtime_apply(UINT8 enemy_rank, UINT8 rand_a, UINT8 rand_b, UINT8 cave_boss_pending, UINT8 suppress_item_drop) BANKED {
    (void)enemy_rank; (void)rand_a; (void)rand_b; (void)cave_boss_pending; (void)suppress_item_drop; return 0u;
}
