#ifndef BANK_IDS_H
#define BANK_IDS_H

/*
 * rpg136 scheduled bank architecture
 *
 * This file documents the intended ROM-bank ownership used by the long-running
 * design reviews. Keep Bank 0 as a tiny non-banked dispatcher. Put bulky
 * runtime/data in banked modules.
 *
 * Current build is expanded to 32 ROM banks (-Wl-yo32) so future systems can
 * be allocated without squeezing every new feature into bank 7.
 */

#define ROM_BANK_CORE                 0u
#define ROM_BANK_UI_ICONS_CONCRETE     1u
#define ROM_BANK_BATTLE_RUNTIME       1u
#define ROM_BANK_MESSAGES             2u
#define ROM_BANK_GRAPHICS             3u
#define ROM_BANK_MAP_DATA             27u
#define ROM_BANK_FIELD_FEATURES       5u
#define ROM_BANK_FONT_DATA            6u
#define ROM_BANK_RUNTIME_MISC         7u
#define ROM_BANK_REVIVE_RUNTIME_CONCRETE 44u

#define ROM_BANK_FUTURE_BATTLE        8u
#define ROM_BANK_FUTURE_ENEMY_AI      9u
#define ROM_BANK_AUDIO_BOSS_L_CONCRETE 9u
#define ROM_BANK_FUTURE_SKILL_MAGIC   10u
#define ROM_BANK_FUTURE_EVENT_QUEST   11u
#define ROM_BANK_FUTURE_MENU_UI       12u
#define ROM_BANK_FUTURE_AUDIO_FIELD   13u
#define ROM_BANK_FUTURE_AUDIO         14u
#define ROM_BANK_FUTURE_SAVE_COMPAT   15u


/* rpg194 concrete split: move actor runtime out of overfull bank 7. */
#define ROM_BANK_ACTOR_RUNTIME_CONCRETE 1u

/* rpg175 concrete split: move inventory runtime out of overfull bank 7. */
#define ROM_BANK_INVENTORY_RUNTIME_CONCRETE 11u

/* rpg164 concrete split: move quest runtime out of overfull bank 7. */
#define ROM_BANK_QUEST_RUNTIME_CONCRETE 10u

/* rpg202 concrete split: ITIL tower quiz runtime. */
#define ROM_BANK_ITIL_TOWER_CONCRETE 16u
#define ROM_BANK_ITIL_QUIZ_DATA_CONCRETE 18u
#define ROM_BANK_MAP_EVENT_RUNTIME_CONCRETE 17u

/* rpg183 concrete split: move game_flags runtime out of overfull bank 7. */
#define ROM_BANK_GAME_FLAGS_CONCRETE 10u

/* rpg144 concrete audio usage aliases */
#define ROM_BANK_AUDIO_DEEP_DUNGEON_CONCRETE 11u
#define ROM_BANK_AUDIO_TOWN_CONCRETE       12u
#define ROM_BANK_AUDIO_FIELD_CONCRETE      13u
#define ROM_BANK_AUDIO_RUINS_CONCRETE      14u
#define ROM_BANK_AUDIO_BATTLE_CONCRETE     15u

/* rpg188 concrete split: battle_data_bank moved out of bank 7 to protect party/menu additions. */
#define ROM_BANK_BATTLE_DATA_CONCRETE 10u

#define ROM_BANK_FIELD_MAP_RENDER_CONCRETE 19u
#define ROM_BANK_SKILL_META_CONCRETE 20u
#define ROM_BANK_BATTLE_REWARD_CONCRETE 21u
#define ROM_BANK_BATTLE_COMMAND_UI_CONCRETE 22u
#define ROM_BANK_BATTLE_STATUS_UI_CONCRETE 23u
#define ROM_BANK_BATTLE_DEBUG_CONCRETE 24u
#define ROM_BANK_ENEMY_TOWER_L_CONCRETE 30u
#define ROM_BANK_AIRSHIP_RUNTIME_CONCRETE 53u
#define ROM_BANK_AUDIO_AIRSHIP_CONCRETE 54u
#define ROM_BANK_AUDIO_STOP_RUNTIME_CONCRETE 55u
#define ROM_BANK_AUDIO_DRAGON_CONCRETE 56u
#define ROM_BANK_AUDIO_PLAY_RUNTIME_CONCRETE 57u
#define ROM_BANK_SHOP_RUNTIME_CONCRETE 58u
#define ROM_BANK_SCENARIO_TRANSITION_TILES_CONCRETE 59u
#define ROM_BANK_SCENARIO_INTERIOR_CONCRETE 60u
#define ROM_BANK_PARTY_ITEM_CONCRETE 61u
#define ROM_BANK_BATTLE_ENEMY_SAFE_CONCRETE 31u


/* rpg674: independent 256x256 overworld object chunks.
 * 256 chunks are split as 8 banks x 32 chunks. Each bank is exactly 8192 bytes of object data.
 */
#define ROM_BANK_WORLD_CHUNK_DATA0_CONCRETE 32u
#define ROM_BANK_WORLD_CHUNK_DATA1_CONCRETE 33u
#define ROM_BANK_WORLD_CHUNK_DATA2_CONCRETE 34u
#define ROM_BANK_WORLD_CHUNK_DATA3_CONCRETE 35u
#define ROM_BANK_WORLD_CHUNK_DATA4_CONCRETE 36u
#define ROM_BANK_WORLD_CHUNK_DATA5_CONCRETE 37u
#define ROM_BANK_WORLD_CHUNK_DATA6_CONCRETE 38u
#define ROM_BANK_WORLD_CHUNK_DATA7_CONCRETE 39u
#define ROM_BANK_WORLD_CHUNK_RUNTIME_CONCRETE 28u
#define ROM_BANK_WORLD_UNDER_CHUNK_DATA0_CONCRETE 40u
#define ROM_BANK_WORLD_UNDER_CHUNK_DATA1_CONCRETE 41u
#define ROM_BANK_WORLD_MOON_CHUNK_DATA0_CONCRETE 42u
#define ROM_BANK_BATTLE_BANK0_TRIM_CONCRETE 43u

/* rpg731: scenario/internal flow and save bridge bank split. */
#define ROM_BANK_SCENARIO_DATA_CONCRETE 44u
#define ROM_BANK_SCENARIO_FLOW_CONCRETE 45u
#define ROM_BANK_SAVE_BRIDGE_CONCRETE 46u


#define BANK_MAIN_SUPPORT_RUNTIME 47u

#define BANK_MAIN_FIELD_ACTIONS_RUNTIME 48u
#define BANK_MAIN_WARP_RUNTIME 49u
#define ROM_BANK_SCENARIO_MAP_DATA_CONCRETE 50u

#define BANK_ID_WORLD_BIOME_TILES 51u


/* Template core extraction: fixed-Bank-0 wait/input helpers. */
#define ROM_BANK_AUDIO_WAIT_RUNTIME_CONCRETE 63u

#endif

/* rpg282 concrete split: move party runtime out of overfull bank 7. */
#define ROM_BANK_PARTY_RUNTIME_CONCRETE 26u

/* rpg283 concrete split: equipment definition/data helpers moved out of party runtime. */
#define ROM_BANK_PARTY_EQUIPMENT_RUNTIME_CONCRETE 25u

/* rpg287 concrete split: field item application helper moved out of party runtime. */
#define ROM_BANK_PARTY_ITEM_RUNTIME_CONCRETE 25u

/* rpg436:
 * Temporary stability branch.
 * Chest open/close dynamic replacement from rpg428+ is rolled back because
 * battle freezes persisted even after restoring main.c. Keep only pot/tree
 * sprite updates and the proven build fix: map_data_bank.c moved to bank 27.
 */

#define BANK_ID_WORLD_MAP_NAV 52u
