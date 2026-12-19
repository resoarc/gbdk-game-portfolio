#ifndef BATTLE_DATA_H
#define BATTLE_DATA_H

#include <gb/gb.h>

#define BATTLE_DATA_MAX_ENEMIES 6u
#define BATTLE_NAME_LEN 24u

#define BATTLE_ENEMY_SIZE_S 0u /* 16x16, up to 6 */
#define BATTLE_ENEMY_SIZE_M 1u /* 32x32, up to 3 */
#define BATTLE_ENEMY_SIZE_L 2u /* 96x32 base, extended L art may use 144x40/48 */

/* Enemy attack element flags used by equipment resistance effects. */
#define BATTLE_ELEMENT_NONE  0x00u
#define BATTLE_ELEMENT_FIRE  0x01u
#define BATTLE_ELEMENT_WATER 0x02u

/*
 * Central battle numbering registry.
 *
 * Rule for future monster additions:
 * - Append new enemy IDs and encounter IDs at the end.
 * - Do not insert in the middle during feature work.
 * - When the table gets messy, renumber in one dedicated cleanup pass only.
 *
 * This keeps Bank0/main.c free from scattered magic numbers and makes the
 * prebank checker able to catch ID/table drift before linking.
 */
#define BATTLE_ENEMY_ID_BIT_A             0u
#define BATTLE_ENEMY_ID_BIT_B             1u
#define BATTLE_ENEMY_ID_BEAST             2u
#define BATTLE_ENEMY_ID_WARMACHINE_M      3u
#define BATTLE_ENEMY_ID_GOLEM_L           4u
#define BATTLE_ENEMY_ID_WARMACHINE_L      5u
#define BATTLE_ENEMY_ID_CAVE_OGRE         6u
#define BATTLE_ENEMY_ID_SEA_WRAITH        7u
#define BATTLE_ENEMY_ID_BABY              8u
#define BATTLE_ENEMY_ID_MIMIC             9u
#define BATTLE_ENEMY_ID_SKELETON         10u
#define BATTLE_ENEMY_ID_PLANT_EYE        11u
#define BATTLE_ENEMY_ID_CAVE_LORD        12u
#define BATTLE_ENEMY_ID_PLANT_GAZE       13u
#define BATTLE_ENEMY_ID_EVIL_EYE         14u
#define BATTLE_ENEMY_ID_RED_DRAGON       15u
#define BATTLE_ENEMY_ID_BLUE_DRAGON      16u
#define BATTLE_ENEMY_ID_KUROKI_KEMURI    17u
#define BATTLE_ENEMY_ID_WATERWAY_LORD    18u
#define BATTLE_ENEMY_ID_TOWER_L         19u
#define BATTLE_ENEMY_ID_COUNT            20u

#define BATTLE_ENCOUNTER_BIT_X6           0u
#define BATTLE_ENCOUNTER_BIT_X4           1u
#define BATTLE_ENCOUNTER_MIXED_X3         2u
#define BATTLE_ENCOUNTER_MIXED_X2         3u
#define BATTLE_ENCOUNTER_GOLEM_L          4u
#define BATTLE_ENCOUNTER_WARMACHINE_L     5u
#define BATTLE_ENCOUNTER_SKELETON         6u
#define BATTLE_ENCOUNTER_PLANT_EYE        7u
#define BATTLE_ENCOUNTER_PLANT_PAIR_A     8u
#define BATTLE_ENCOUNTER_PLANT_PAIR_B     9u
#define BATTLE_ENCOUNTER_PLANT_TRIO      10u
#define BATTLE_ENCOUNTER_BABY            11u
#define BATTLE_ENCOUNTER_SKELETON_CHEST  12u
#define BATTLE_ENCOUNTER_CAVE_BOSS       13u
#define BATTLE_ENCOUNTER_MIMIC           14u
#define BATTLE_ENCOUNTER_RED_DRAGON      15u
#define BATTLE_ENCOUNTER_BLUE_DRAGON     16u
#define BATTLE_ENCOUNTER_KUROKI_KEMURI   17u
#define BATTLE_ENCOUNTER_WATERWAY_LORD   18u
#define BATTLE_ENCOUNTER_TOWER_L        19u
#define BATTLE_ENCOUNTER_EDITOR0        20u
#define BATTLE_ENCOUNTER_EDITOR1        21u
#define BATTLE_ENCOUNTER_EDITOR2        22u
#define BATTLE_ENCOUNTER_EDITOR3        23u
#define BATTLE_ENCOUNTER_EDITOR4        24u
#define BATTLE_ENCOUNTER_EDITOR5        25u
#define BATTLE_ENCOUNTER_EDITOR6        26u
#define BATTLE_ENCOUNTER_EDITOR7        27u
#define BATTLE_ENCOUNTER_EDITOR8        28u
#define BATTLE_ENCOUNTER_EDITOR9        29u
#define BATTLE_ENCOUNTER_EDITOR10       30u
#define BATTLE_ENCOUNTER_EDITOR11       31u
#define BATTLE_ENCOUNTER_EDITOR12       32u
#define BATTLE_ENCOUNTER_EDITOR13       33u
#define BATTLE_ENCOUNTER_EDITOR14       34u
#define BATTLE_ENCOUNTER_EDITOR15       35u
#define BATTLE_ENCOUNTER_EDITOR16       36u
#define BATTLE_ENCOUNTER_EDITOR17       37u
#define BATTLE_ENCOUNTER_EDITOR18       38u
#define BATTLE_ENCOUNTER_EDITOR19       39u
#define BATTLE_ENCOUNTER_EDITOR20       40u
#define BATTLE_ENCOUNTER_EDITOR21       41u
#define BATTLE_ENCOUNTER_EDITOR22       42u
#define BATTLE_ENCOUNTER_EDITOR23       43u
#define BATTLE_ENCOUNTER_EDITOR24       44u
#define BATTLE_ENCOUNTER_EDITOR25       45u
#define BATTLE_ENCOUNTER_EDITOR26       46u
#define BATTLE_ENCOUNTER_EDITOR27       47u
#define BATTLE_ENCOUNTER_EDITOR28       48u
#define BATTLE_ENCOUNTER_EDITOR29       49u
#define BATTLE_ENCOUNTER_EDITOR30       50u
#define BATTLE_ENCOUNTER_EDITOR31       51u
#define BATTLE_ENCOUNTER_EDITOR32       52u
#define BATTLE_ENCOUNTER_EDITOR33       53u
#define BATTLE_ENCOUNTER_EDITOR34       54u
#define BATTLE_ENCOUNTER_EDITOR35       55u
#define BATTLE_ENCOUNTER_EDITOR36       56u
#define BATTLE_ENCOUNTER_EDITOR37       57u
#define BATTLE_ENCOUNTER_EDITOR38       58u
#define BATTLE_ENCOUNTER_EDITOR39       59u
#define BATTLE_ENCOUNTER_EDITOR40       60u
#define BATTLE_ENCOUNTER_EDITOR41       61u
#define BATTLE_ENCOUNTER_EDITOR42       62u
#define BATTLE_ENCOUNTER_EDITOR43       63u
#define BATTLE_ENCOUNTER_COUNT           64u

/* Synthetic area IDs used only by battle_data_load_random_area(). */
#define BATTLE_AREA_SPECIAL_MIMIC        12u
#define BATTLE_AREA_SPECIAL_CAVE_BOSS    13u
#define BATTLE_AREA_SPECIAL_PLANT_TRIO   14u
#define BATTLE_AREA_SPECIAL_RED_DRAGON   15u
#define BATTLE_AREA_SPECIAL_BLUE_DRAGON  16u
#define BATTLE_AREA_SPECIAL_KUROKI_KEMURI 17u
#define BATTLE_AREA_SPECIAL_WATERWAY_LORD 18u
#define BATTLE_AREA_SPECIAL_TOWER_LORD 19u

#define BATTLE_ENEMY_ART_BIT              0u
#define BATTLE_ENEMY_ART_BABY             1u
#define BATTLE_ENEMY_ART_BEAST            2u
#define BATTLE_ENEMY_ART_WARMACHINE_M     3u
#define BATTLE_ENEMY_ART_GOLEM_L          4u
#define BATTLE_ENEMY_ART_WARMACHINE_L     5u
#define BATTLE_ENEMY_ART_MIMIC            6u
#define BATTLE_ENEMY_ART_SKELETON         7u
#define BATTLE_ENEMY_ART_PLANT_EYE        8u
#define BATTLE_ENEMY_ART_PLANT_GAZE       9u
#define BATTLE_ENEMY_ART_EVIL_EYE        10u
#define BATTLE_ENEMY_ART_DRAGON_RED      11u
#define BATTLE_ENEMY_ART_DRAGON_BLUE     12u
#define BATTLE_ENEMY_ART_TOWER_L        13u
#define BATTLE_ENEMY_ART_DRAGON_FIRST    BATTLE_ENEMY_ART_DRAGON_RED
#define BATTLE_ENEMY_ART_DRAGON_LAST     BATTLE_ENEMY_ART_DRAGON_BLUE

/*
 * Battle BG palette slot reservation.
 *
 * Rule:
 * - BG palette 0 is reserved for UI/text/window/background paper tone.
 * - BG palettes 1..4 are reserved for up to four color variants.
 * - BG palettes 5..7 are extra slots for shadows, horns, metals, glow, belly, etc.
 * - New monsters should get a new palette group by default.
 * - Palette group sharing is allowed only when explicitly requested.
 * - S/M monsters use palette groups by encounter/area family.
 * - L monsters use palette groups by independent monster species.
 */
#define BATTLE_BG_PAL_UI                0u
#define BATTLE_BG_PAL_VARIANT1          1u
#define BATTLE_BG_PAL_VARIANT2          2u
#define BATTLE_BG_PAL_VARIANT3          3u
#define BATTLE_BG_PAL_VARIANT4          4u
#define BATTLE_BG_PAL_EXTRA1            5u
#define BATTLE_BG_PAL_EXTRA2            6u
#define BATTLE_BG_PAL_EXTRA3            7u

#define BATTLE_PALSET_DEFAULT           0u
#define BATTLE_PALSET_FIELD_S_M         1u
#define BATTLE_PALSET_CAVE_S_M          2u
#define BATTLE_PALSET_PLANT_S_M         3u
#define BATTLE_PALSET_DRAGON_L          4u
#define BATTLE_PALSET_GOLEM_L           5u
#define BATTLE_PALSET_WARMACHINE_L      6u
#define BATTLE_PALSET_CAVE_LORD_L       7u
#define BATTLE_PALSET_TOWER_L           8u
#define BATTLE_PALSET_COUNT             9u

extern UINT8 battle_palette_set_current;

typedef struct BattleEnemyData {
    char name[BATTLE_NAME_LEN];
    UINT16 max_hp;
    UINT16 hp;
    UINT8 attack;
    UINT8 defense;
    UINT8 agility;
    UINT8 sprite_kind;
    UINT8 size_kind;
    UINT8 element_flags;
} BattleEnemyData;

void battle_data_load_random_area(UINT8 seed, UINT8 area, BattleEnemyData *out, UINT8 *count) NONBANKED;

#endif
