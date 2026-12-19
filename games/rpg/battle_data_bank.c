#pragma bank 10

#include <gb/gb.h>
#include "battle_data.h"
#include "field_feature_runtime.h"
#include "field_debug_runtime.h"

BANKREF(battle_data_bank)

#if FIELD_DEBUG_RUNTIME_ENABLED
#define BDATA_DBG(stage, a, x, y) field_debug_runtime_step_values((UINT8)(stage), (UINT8)(a), (UINT8)(x), (UINT8)(y))
#else
#define BDATA_DBG(stage, a, x, y) do { (void)(stage); (void)(a); (void)(x); (void)(y); } while (0)
#endif

typedef struct BattleEnemyTemplate {
    const char *name;
    UINT16 max_hp;
    UINT8 attack;
    UINT8 defense;
    UINT8 agility;
    UINT8 sprite_kind;
    UINT8 size_kind;
    UINT8 element_flags;
} BattleEnemyTemplate;

typedef struct BattleEncounterTemplate {
    UINT8 count;
    UINT8 enemy_ids[BATTLE_DATA_MAX_ENEMIES];
} BattleEncounterTemplate;

static const char name_bit[]   = "ビット";
static const char name_beast[] = "けもの";
static const char name_baby[] = "ベビー";
static const char name_mimic[] = "ミミック";
static const char name_warmachine[] = "ウォーマシン";
static const char name_golem[] = "ゴーレム";
static const char name_cave_ogre[] = "どうくつオーガ";
static const char name_sea_wraith[] = "うみぼうず";
static const char name_cave_lord[] = "ひのばんにん";
static const char name_skeleton[] = "スケルトン";
static const char name_plant_eye[] = "プラントアイ";
static const char name_plant_gaze[] = "プラントゲイズ";
static const char name_evil_eye[] = "エビルアイ";
static const char name_red_dragon[] = "レッドドラゴン";
static const char name_blue_dragon[] = "ブルードラゴン";
static const char name_kuroki_kemuri[] = "けむりのかげ";
static const char name_waterway_lord[] = "ほのおのぬし";
static const char name_tower_l[] = "まじゅうとう";

static const BattleEnemyTemplate enemy_table[] = {
    /* id, name, hp, atk, def, agi, art, size, element */
    /*  0 BATTLE_ENEMY_ID_BIT_A */
    {name_bit,          16u, 4u, 1u, 8u, BATTLE_ENEMY_ART_BIT, BATTLE_ENEMY_SIZE_S, BATTLE_ELEMENT_NONE},
    /*  1 BATTLE_ENEMY_ID_BIT_B */
    {name_bit,          16u, 4u, 1u, 8u, BATTLE_ENEMY_ART_BIT, BATTLE_ENEMY_SIZE_S, BATTLE_ELEMENT_NONE},
    /*  2 BATTLE_ENEMY_ID_BEAST */
    {name_beast,        28u, 7u, 3u, 4u, BATTLE_ENEMY_ART_BEAST, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_NONE},
    /*  3 BATTLE_ENEMY_ID_WARMACHINE_M */
    {name_warmachine,   36u, 9u, 4u, 5u, BATTLE_ENEMY_ART_WARMACHINE_M, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_NONE},
    /*  4 BATTLE_ENEMY_ID_GOLEM_L */
    {name_golem,        88u, 12u, 8u, 2u, BATTLE_ENEMY_ART_GOLEM_L, BATTLE_ENEMY_SIZE_L, BATTLE_ELEMENT_NONE},
    /*  5 BATTLE_ENEMY_ID_WARMACHINE_L */
    {name_warmachine,   96u, 14u, 9u, 3u, BATTLE_ENEMY_ART_WARMACHINE_L, BATTLE_ENEMY_SIZE_L, BATTLE_ELEMENT_NONE},
    /*  6 BATTLE_ENEMY_ID_CAVE_OGRE */
    {name_cave_ogre,    70u, 16u, 8u, 5u, BATTLE_ENEMY_ART_WARMACHINE_M, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_NONE},
    /*  7 BATTLE_ENEMY_ID_SEA_WRAITH */
    {name_sea_wraith,   64u, 15u, 7u, 7u, BATTLE_ENEMY_ART_BEAST, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_WATER},
    /*  8 BATTLE_ENEMY_ID_BABY */
    {name_baby,         40u, 10u, 4u, 8u, BATTLE_ENEMY_ART_BABY, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_NONE},
    /*  9 BATTLE_ENEMY_ID_MIMIC */
    {name_mimic,        58u, 16u, 8u, 5u, BATTLE_ENEMY_ART_MIMIC, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_NONE},
    /* 10 BATTLE_ENEMY_ID_SKELETON */
    {name_skeleton,     54u, 14u, 6u, 8u, BATTLE_ENEMY_ART_SKELETON, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_NONE},
    /* 11 BATTLE_ENEMY_ID_PLANT_EYE */
    {name_plant_eye,    48u, 12u, 5u, 9u, BATTLE_ENEMY_ART_PLANT_EYE, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_NONE},
    /* 12 BATTLE_ENEMY_ID_CAVE_LORD */
    {name_cave_lord,   118u, 18u, 10u, 7u, BATTLE_ENEMY_ART_WARMACHINE_M, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_FIRE},
    /* 13 BATTLE_ENEMY_ID_PLANT_GAZE */
    {name_plant_gaze,   56u, 13u, 6u, 9u, BATTLE_ENEMY_ART_PLANT_GAZE, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_NONE},
    /* 14 BATTLE_ENEMY_ID_EVIL_EYE */
    {name_evil_eye,     60u, 14u, 7u, 10u, BATTLE_ENEMY_ART_EVIL_EYE, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_NONE},
    /* 15 BATTLE_ENEMY_ID_RED_DRAGON */
    {name_red_dragon,  220u, 24u, 12u, 8u, BATTLE_ENEMY_ART_DRAGON_RED, BATTLE_ENEMY_SIZE_L, BATTLE_ELEMENT_FIRE},
    /* 16 BATTLE_ENEMY_ID_BLUE_DRAGON */
    {name_blue_dragon, 240u, 26u, 13u, 9u, BATTLE_ENEMY_ART_DRAGON_BLUE, BATTLE_ENEMY_SIZE_L, BATTLE_ELEMENT_WATER},
    /* 17 BATTLE_ENEMY_ID_KUROKI_KEMURI */
    {name_kuroki_kemuri, 52u, 12u, 5u, 8u, BATTLE_ENEMY_ART_EVIL_EYE, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_NONE},
    /* 18 BATTLE_ENEMY_ID_WATERWAY_LORD */
    {name_waterway_lord, 74u, 15u, 7u, 5u, BATTLE_ENEMY_ART_BEAST, BATTLE_ENEMY_SIZE_M, BATTLE_ELEMENT_FIRE},
    /* 19 BATTLE_ENEMY_ID_TOWER_L */
    {name_tower_l,      132u, 18u, 11u, 3u, BATTLE_ENEMY_ART_TOWER_L, BATTLE_ENEMY_SIZE_L, BATTLE_ELEMENT_NONE}
};

static const BattleEncounterTemplate encounter_table[] = {
    {6u, {BATTLE_ENEMY_ID_BIT_A, BATTLE_ENEMY_ID_BIT_A, BATTLE_ENEMY_ID_BIT_A, BATTLE_ENEMY_ID_BIT_A, BATTLE_ENEMY_ID_BIT_A, BATTLE_ENEMY_ID_BIT_A}}, /*  0 BATTLE_ENCOUNTER_BIT_X6 */
    {4u, {BATTLE_ENEMY_ID_BIT_A, BATTLE_ENEMY_ID_BIT_A, BATTLE_ENEMY_ID_BIT_A, BATTLE_ENEMY_ID_BIT_A, 0u, 0u}}, /*  1 BATTLE_ENCOUNTER_BIT_X4 */
    {3u, {BATTLE_ENEMY_ID_BEAST, BATTLE_ENEMY_ID_WARMACHINE_M, BATTLE_ENEMY_ID_BEAST, 0u, 0u, 0u}}, /*  2 BATTLE_ENCOUNTER_MIXED_X3 */
    {2u, {BATTLE_ENEMY_ID_BEAST, BATTLE_ENEMY_ID_WARMACHINE_M, 0u, 0u, 0u, 0u}}, /*  3 BATTLE_ENCOUNTER_MIXED_X2 */
    {1u, {BATTLE_ENEMY_ID_GOLEM_L, 0u, 0u, 0u, 0u, 0u}}, /*  4 BATTLE_ENCOUNTER_GOLEM_L */
    {1u, {BATTLE_ENEMY_ID_WARMACHINE_L, 0u, 0u, 0u, 0u, 0u}}, /*  5 BATTLE_ENCOUNTER_WARMACHINE_L */
    {1u, {BATTLE_ENEMY_ID_SKELETON, 0u, 0u, 0u, 0u, 0u}}, /*  6 BATTLE_ENCOUNTER_SKELETON */
    {1u, {BATTLE_ENEMY_ID_PLANT_EYE, 0u, 0u, 0u, 0u, 0u}}, /*  7 BATTLE_ENCOUNTER_PLANT_EYE */
    {2u, {BATTLE_ENEMY_ID_PLANT_EYE, BATTLE_ENEMY_ID_PLANT_GAZE, 0u, 0u, 0u, 0u}}, /*  8 BATTLE_ENCOUNTER_PLANT_PAIR_A */
    {2u, {BATTLE_ENEMY_ID_PLANT_GAZE, BATTLE_ENEMY_ID_PLANT_EYE, 0u, 0u, 0u, 0u}}, /*  9 BATTLE_ENCOUNTER_PLANT_PAIR_B */
    {3u, {BATTLE_ENEMY_ID_PLANT_EYE, BATTLE_ENEMY_ID_PLANT_GAZE, BATTLE_ENEMY_ID_EVIL_EYE, 0u, 0u, 0u}}, /* 10 BATTLE_ENCOUNTER_PLANT_TRIO */
    {1u, {BATTLE_ENEMY_ID_BABY, 0u, 0u, 0u, 0u, 0u}}, /* 11 BATTLE_ENCOUNTER_BABY */
    {1u, {BATTLE_ENEMY_ID_SKELETON, 0u, 0u, 0u, 0u, 0u}}, /* 12 BATTLE_ENCOUNTER_SKELETON_CHEST */
    {1u, {BATTLE_ENEMY_ID_CAVE_LORD, 0u, 0u, 0u, 0u, 0u}}, /* 13 BATTLE_ENCOUNTER_CAVE_BOSS */
    {1u, {BATTLE_ENEMY_ID_MIMIC, 0u, 0u, 0u, 0u, 0u}}, /* 14 BATTLE_ENCOUNTER_MIMIC */
    {1u, {BATTLE_ENEMY_ID_RED_DRAGON, 0u, 0u, 0u, 0u, 0u}}, /* 15 BATTLE_ENCOUNTER_RED_DRAGON */
    {1u, {BATTLE_ENEMY_ID_BLUE_DRAGON, 0u, 0u, 0u, 0u, 0u}}, /* 16 BATTLE_ENCOUNTER_BLUE_DRAGON */
    {1u, {BATTLE_ENEMY_ID_KUROKI_KEMURI, 0u, 0u, 0u, 0u, 0u}}, /* 17 BATTLE_ENCOUNTER_KUROKI_KEMURI */
    {1u, {BATTLE_ENEMY_ID_WATERWAY_LORD, 0u, 0u, 0u, 0u, 0u}}, /* 18 BATTLE_ENCOUNTER_WATERWAY_LORD */
    {1u, {BATTLE_ENEMY_ID_TOWER_L, 0u, 0u, 0u, 0u, 0u}}, /* 19 BATTLE_ENCOUNTER_TOWER_L */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 20 BATTLE_ENCOUNTER_EDITOR0 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 21 BATTLE_ENCOUNTER_EDITOR1 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 22 BATTLE_ENCOUNTER_EDITOR2 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 23 BATTLE_ENCOUNTER_EDITOR3 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 24 BATTLE_ENCOUNTER_EDITOR4 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 25 BATTLE_ENCOUNTER_EDITOR5 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 26 BATTLE_ENCOUNTER_EDITOR6 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 27 BATTLE_ENCOUNTER_EDITOR7 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 28 BATTLE_ENCOUNTER_EDITOR8 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 29 BATTLE_ENCOUNTER_EDITOR9 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 30 BATTLE_ENCOUNTER_EDITOR10 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 31 BATTLE_ENCOUNTER_EDITOR11 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 32 BATTLE_ENCOUNTER_EDITOR12 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 33 BATTLE_ENCOUNTER_EDITOR13 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 34 BATTLE_ENCOUNTER_EDITOR14 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 35 BATTLE_ENCOUNTER_EDITOR15 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 36 BATTLE_ENCOUNTER_EDITOR16 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 37 BATTLE_ENCOUNTER_EDITOR17 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 38 BATTLE_ENCOUNTER_EDITOR18 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 39 BATTLE_ENCOUNTER_EDITOR19 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 40 BATTLE_ENCOUNTER_EDITOR20 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 41 BATTLE_ENCOUNTER_EDITOR21 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 42 BATTLE_ENCOUNTER_EDITOR22 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 43 BATTLE_ENCOUNTER_EDITOR23 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 44 BATTLE_ENCOUNTER_EDITOR24 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 45 BATTLE_ENCOUNTER_EDITOR25 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 46 BATTLE_ENCOUNTER_EDITOR26 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 47 BATTLE_ENCOUNTER_EDITOR27 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 48 BATTLE_ENCOUNTER_EDITOR28 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 49 BATTLE_ENCOUNTER_EDITOR29 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 50 BATTLE_ENCOUNTER_EDITOR30 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 51 BATTLE_ENCOUNTER_EDITOR31 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 52 BATTLE_ENCOUNTER_EDITOR32 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 53 BATTLE_ENCOUNTER_EDITOR33 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 54 BATTLE_ENCOUNTER_EDITOR34 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 55 BATTLE_ENCOUNTER_EDITOR35 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 56 BATTLE_ENCOUNTER_EDITOR36 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 57 BATTLE_ENCOUNTER_EDITOR37 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 58 BATTLE_ENCOUNTER_EDITOR38 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 59 BATTLE_ENCOUNTER_EDITOR39 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 60 BATTLE_ENCOUNTER_EDITOR40 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 61 BATTLE_ENCOUNTER_EDITOR41 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}}, /* 62 BATTLE_ENCOUNTER_EDITOR42 */
    {1u, {BATTLE_ENEMY_ID_BIT_A, 0u, 0u, 0u, 0u, 0u}} /* 63 BATTLE_ENCOUNTER_EDITOR43 */
};


typedef struct AreaEncounterDef {
    UINT8 area;
    UINT8 encounter_ids[4u];
} AreaEncounterDef;

/* EVENT_EDITOR_AREA_ENCOUNTER_BEGIN */
static const AreaEncounterDef event_editor_area_encounters[] = {
    { AREA_FIELD,      { BATTLE_ENCOUNTER_BIT_X6, BATTLE_ENCOUNTER_BIT_X4, BATTLE_ENCOUNTER_MIXED_X3, BATTLE_ENCOUNTER_MIXED_X2 } },
    { AREA_FIELD_EAST, { BATTLE_ENCOUNTER_MIXED_X3, BATTLE_ENCOUNTER_MIXED_X2, BATTLE_ENCOUNTER_PLANT_PAIR_A, BATTLE_ENCOUNTER_PLANT_PAIR_B } },
    { AREA_DUNGEON,    { BATTLE_ENCOUNTER_SKELETON, BATTLE_ENCOUNTER_MIMIC, BATTLE_ENCOUNTER_PLANT_EYE, BATTLE_ENCOUNTER_MIXED_X2 } },
    { AREA_RUINS,      { BATTLE_ENCOUNTER_PLANT_EYE, BATTLE_ENCOUNTER_PLANT_PAIR_A, BATTLE_ENCOUNTER_PLANT_PAIR_B, BATTLE_ENCOUNTER_PLANT_TRIO } },
    { AREA_CAVE_1,     { BATTLE_ENCOUNTER_PLANT_PAIR_A, BATTLE_ENCOUNTER_PLANT_PAIR_B, BATTLE_ENCOUNTER_PLANT_EYE, BATTLE_ENCOUNTER_MIXED_X2 } },
    { AREA_CAVE_2,     { BATTLE_ENCOUNTER_PLANT_PAIR_A, BATTLE_ENCOUNTER_PLANT_PAIR_B, BATTLE_ENCOUNTER_PLANT_TRIO, BATTLE_ENCOUNTER_SKELETON } },
    { AREA_CAVE_3,     { BATTLE_ENCOUNTER_PLANT_PAIR_A, BATTLE_ENCOUNTER_PLANT_PAIR_B, BATTLE_ENCOUNTER_PLANT_TRIO, BATTLE_ENCOUNTER_MIMIC } },
    { AREA_CAVE_4,     { BATTLE_ENCOUNTER_PLANT_PAIR_A, BATTLE_ENCOUNTER_PLANT_PAIR_B, BATTLE_ENCOUNTER_PLANT_TRIO, BATTLE_ENCOUNTER_CAVE_BOSS } },
    { AREA_KAMINOYAMA_F1, { BATTLE_ENCOUNTER_SKELETON, BATTLE_ENCOUNTER_PLANT_EYE, BATTLE_ENCOUNTER_PLANT_PAIR_A, BATTLE_ENCOUNTER_MIXED_X2 } },
    { AREA_KAMINOYAMA_F2, { BATTLE_ENCOUNTER_PLANT_PAIR_B, BATTLE_ENCOUNTER_SKELETON, BATTLE_ENCOUNTER_MIMIC, BATTLE_ENCOUNTER_MIXED_X3 } },
    { AREA_KAMINOYAMA_F3, { BATTLE_ENCOUNTER_SKELETON, BATTLE_ENCOUNTER_MIMIC, BATTLE_ENCOUNTER_PLANT_TRIO, BATTLE_ENCOUNTER_MIXED_X3 } }
};
/* EVENT_EDITOR_AREA_ENCOUNTER_END */

static UINT8 event_editor_area_encounter(UINT8 area, UINT8 seed, UINT8 *encounter_id) {
    UINT8 i;
    const AreaEncounterDef *def;
    for (i = 0u; i < (UINT8)(sizeof(event_editor_area_encounters) / sizeof(event_editor_area_encounters[0])); i++) {
        def = &event_editor_area_encounters[i];
        if (def->area == area) {
            *encounter_id = def->encounter_ids[(UINT8)(seed & 3u)];
            return 1u;
        }
    }
    return 0u;
}

#define ENEMY_TABLE_COUNT ((UINT8)(sizeof(enemy_table) / sizeof(enemy_table[0])))
#define ENCOUNTER_TABLE_COUNT ((UINT8)(sizeof(encounter_table) / sizeof(encounter_table[0])))

typedef char enemy_table_count_must_match[(ENEMY_TABLE_COUNT == BATTLE_ENEMY_ID_COUNT) ? 1 : -1];
typedef char encounter_table_count_must_match[(ENCOUNTER_TABLE_COUNT == BATTLE_ENCOUNTER_COUNT) ? 1 : -1];

UINT8 battle_data_encounter_count_bank(void) {
    return ENCOUNTER_TABLE_COUNT;
}

void battle_data_copy_name_bank(UINT8 enemy_id, char *dst, UINT8 max_len) {
    UINT8 si;
    UINT8 di;
    UINT8 step;
    UINT8 k;
    const unsigned char *src;

    if (enemy_id >= ENEMY_TABLE_COUNT) enemy_id = 0u;
    src = (const unsigned char *)enemy_table[enemy_id].name;

    if (max_len == 0u) return;

    si = 0u;
    di = 0u;
    while (src[si] != '\0') {
        if ((src[si] & 0x80u) == 0u) step = 1u;
        else if ((src[si] & 0xE0u) == 0xC0u) step = 2u;
        else if ((src[si] & 0xF0u) == 0xE0u) step = 3u;
        else step = 1u;

        if ((UINT8)(di + step) >= max_len) break;

        for (k = 0u; k < step; k++) {
            dst[di] = (char)src[si];
            di++;
            si++;
        }
    }
    dst[di] = '\0';
}

void battle_data_copy_enemy_bank(UINT8 enemy_id, BattleEnemyData *out) {
    if (enemy_id >= ENEMY_TABLE_COUNT) enemy_id = 0u;

    battle_data_copy_name_bank(enemy_id, out->name, BATTLE_NAME_LEN);
    out->max_hp = enemy_table[enemy_id].max_hp;
    out->hp = enemy_table[enemy_id].max_hp;
    out->attack = enemy_table[enemy_id].attack;
    out->defense = enemy_table[enemy_id].defense;
    out->agility = enemy_table[enemy_id].agility;
    out->sprite_kind = enemy_table[enemy_id].sprite_kind;
    out->size_kind = enemy_table[enemy_id].size_kind;
    out->element_flags = enemy_table[enemy_id].element_flags;
}


static UINT8 battle_palette_set_for_encounter_bank(UINT8 encounter_id) {
    if (encounter_id == BATTLE_ENCOUNTER_RED_DRAGON || encounter_id == BATTLE_ENCOUNTER_BLUE_DRAGON) {
        return BATTLE_PALSET_DRAGON_L;
    }
    if (encounter_id == BATTLE_ENCOUNTER_GOLEM_L) {
        return BATTLE_PALSET_GOLEM_L;
    }
    if (encounter_id == BATTLE_ENCOUNTER_TOWER_L) {
        return BATTLE_PALSET_TOWER_L;
    }
    if (encounter_id == BATTLE_ENCOUNTER_WARMACHINE_L) {
        return BATTLE_PALSET_WARMACHINE_L;
    }
    if (encounter_id == BATTLE_ENCOUNTER_CAVE_BOSS) {
        return BATTLE_PALSET_CAVE_S_M;
    }
    if (encounter_id == BATTLE_ENCOUNTER_PLANT_EYE ||
        encounter_id == BATTLE_ENCOUNTER_PLANT_PAIR_A ||
        encounter_id == BATTLE_ENCOUNTER_PLANT_PAIR_B ||
        encounter_id == BATTLE_ENCOUNTER_PLANT_TRIO) {
        return BATTLE_PALSET_PLANT_S_M;
    }
    if (encounter_id == BATTLE_ENCOUNTER_SKELETON ||
        encounter_id == BATTLE_ENCOUNTER_SKELETON_CHEST ||
        encounter_id == BATTLE_ENCOUNTER_MIMIC ||
        encounter_id == BATTLE_ENCOUNTER_KUROKI_KEMURI ||
        encounter_id == BATTLE_ENCOUNTER_WATERWAY_LORD) {
        return BATTLE_PALSET_CAVE_S_M;
    }
    return BATTLE_PALSET_FIELD_S_M;
}

void battle_data_load_encounter_bank(UINT8 encounter_id, BattleEnemyData *out, UINT8 *count) {
    BattleEncounterTemplate enc;

    if (encounter_id >= ENCOUNTER_TABLE_COUNT) encounter_id = 0u;
    battle_palette_set_current = battle_palette_set_for_encounter_bank(encounter_id);
    enc = encounter_table[encounter_id];

    *count = enc.count;
    if (*count == 0u) *count = 1u;
    if (*count > BATTLE_DATA_MAX_ENEMIES) *count = BATTLE_DATA_MAX_ENEMIES;

    BDATA_DBG(0x21u, encounter_id, *count, battle_palette_set_current); /* encounter selected */

    {
        UINT8 i;
        for (i = 0u; i < *count; i++) {
            BDATA_DBG(0x22u, i, enc.enemy_ids[i], encounter_id); /* before enemy template copy */
            battle_data_copy_enemy_bank(enc.enemy_ids[i], &out[i]);
            BDATA_DBG(0x23u, i, out[i].sprite_kind, out[i].size_kind); /* after enemy template copy */
        }
    }

    BDATA_DBG(0x24u, encounter_id, *count, battle_palette_set_current); /* encounter load complete */
}

void battle_data_load_random_area_bank(UINT8 seed, UINT8 area, BattleEnemyData *out, UINT8 *count) {
    UINT8 encounter_id;

    /* rpg478: once an encounter begins, switch into A-button step debug. */
    field_debug_runtime_step_enable();
    field_debug_stage = 0x10u;
    field_debug_runtime_show_global();

    if (area == BATTLE_AREA_SPECIAL_MIMIC) {
        encounter_id = BATTLE_ENCOUNTER_MIMIC;
    } else if (area == BATTLE_AREA_SPECIAL_CAVE_BOSS) {
        encounter_id = BATTLE_ENCOUNTER_CAVE_BOSS;
    } else if (area == BATTLE_AREA_SPECIAL_PLANT_TRIO) {
        encounter_id = BATTLE_ENCOUNTER_PLANT_TRIO;
    } else if (area == BATTLE_AREA_SPECIAL_RED_DRAGON) {
        encounter_id = BATTLE_ENCOUNTER_RED_DRAGON;
    } else if (area == BATTLE_AREA_SPECIAL_BLUE_DRAGON) {
        encounter_id = BATTLE_ENCOUNTER_BLUE_DRAGON;
    } else if (area == BATTLE_AREA_SPECIAL_KUROKI_KEMURI) {
        encounter_id = BATTLE_ENCOUNTER_KUROKI_KEMURI;
    } else if (area == BATTLE_AREA_SPECIAL_WATERWAY_LORD) {
        encounter_id = BATTLE_ENCOUNTER_WATERWAY_LORD;
    } else if (area == BATTLE_AREA_SPECIAL_TOWER_LORD) {
        encounter_id = BATTLE_ENCOUNTER_TOWER_L;
    } else if (event_editor_area_encounter(area, seed, &encounter_id)) {
        /* data-driven area encounter selected */
    } else if (area >= 7u && area <= 10u) {
        encounter_id = (UINT8)(BATTLE_ENCOUNTER_PLANT_PAIR_A + (seed % 2u));
    } else if (area == 6u) {
        encounter_id = (UINT8)(BATTLE_ENCOUNTER_MIXED_X3 + (seed % 2u));
    } else {
        encounter_id = (UINT8)(seed % 8u);
    }

    BDATA_DBG(0x11u, encounter_id, area, seed); /* random/special area resolved */
    battle_data_load_encounter_bank(encounter_id, out, count);
    field_debug_stage = 0x20u;
    field_debug_runtime_show_global();
}
