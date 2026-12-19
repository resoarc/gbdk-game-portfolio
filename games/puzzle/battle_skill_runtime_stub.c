#pragma bank 20
#include <gb/gb.h>
#include "battle_skill_runtime.h"
#include "skill_defs.h"

static char empty_skill_name[1] = { '\0' };

void battle_skill_runtime_start(UINT8 party_turn_slot) BANKED { (void)party_turn_slot; }
void battle_skill_runtime_start_magic(UINT8 party_turn_slot) BANKED { (void)party_turn_slot; }
UINT8 battle_skill_runtime_update(UINT8 *skill_id) BANKED { if (skill_id) *skill_id = SKILL_NONE; return BATTLE_SKILL_EVENT_CANCEL; }
void battle_skill_runtime_start_ally(UINT8 skill_id) BANKED { (void)skill_id; }
UINT8 battle_skill_runtime_update_ally(UINT8 *skill_id, UINT8 *ally_slot) BANKED { if (skill_id) *skill_id = SKILL_NONE; if (ally_slot) *ally_slot = 0u; return BATTLE_SKILL_EVENT_CANCEL; }
UINT8 battle_skill_runtime_kind(UINT8 skill_id) BANKED { (void)skill_id; return BATTLE_SKILL_KIND_DAMAGE; }
UINT8 battle_skill_runtime_mp_cost(UINT8 skill_id) BANKED { (void)skill_id; return 0u; }
UINT8 battle_skill_runtime_is_magic(UINT8 skill_id) BANKED { (void)skill_id; return 0u; }
UINT8 battle_skill_runtime_is_heal_magic(UINT8 skill_id) BANKED { (void)skill_id; return 0u; }
UINT8 battle_skill_runtime_is_buff_magic(UINT8 skill_id) BANKED { (void)skill_id; return 0u; }
UINT8 battle_skill_runtime_is_all_target(UINT8 skill_id) BANKED { (void)skill_id; return 0u; }
UINT8 battle_skill_runtime_magic_category(UINT8 skill_id) BANKED { (void)skill_id; return 0u; }
UINT16 battle_skill_runtime_calc_damage(UINT8 skill_id, UINT8 attack, UINT8 magic_power, UINT8 magic_mastery, UINT8 defense) BANKED { (void)skill_id; (void)attack; (void)magic_power; (void)magic_mastery; (void)defense; return 0u; }
UINT16 battle_skill_runtime_calc_heal(UINT8 skill_id, UINT8 magic_power, UINT8 magic_mastery) BANKED { (void)skill_id; (void)magic_power; (void)magic_mastery; return 0u; }
const char *battle_skill_runtime_name(UINT8 skill_id) BANKED { (void)skill_id; return empty_skill_name; }
const char *battle_skill_runtime_name_buffered(UINT8 skill_id) BANKED { (void)skill_id; return empty_skill_name; }
void battle_skill_runtime_put_name(UINT8 x, UINT8 y, UINT8 skill_id) BANKED { (void)x; (void)y; (void)skill_id; }
UINT8 battle_skill_spark_pick_tech(UINT8 weapon_type, UINT8 mastery, UINT8 seed, const UINT8 *learned_skills) BANKED { (void)weapon_type; (void)mastery; (void)seed; (void)learned_skills; return SKILL_NONE; }
UINT8 battle_skill_spark_pick_tech_starter(UINT8 weapon_type, UINT8 mastery, UINT8 seed, const UINT8 *learned_skills) BANKED { (void)weapon_type; (void)mastery; (void)seed; (void)learned_skills; return SKILL_NONE; }
UINT8 battle_skill_spark_pick_tech_from(UINT8 weapon_type, UINT8 trigger_skill_id, UINT8 mastery, UINT8 seed, const UINT8 *learned_skills) BANKED { (void)weapon_type; (void)trigger_skill_id; (void)mastery; (void)seed; (void)learned_skills; return SKILL_NONE; }
UINT8 battle_skill_spark_pick_magic(UINT8 magic_category, UINT8 mastery, UINT8 seed, const UINT8 *learned_skills) BANKED { (void)magic_category; (void)mastery; (void)seed; (void)learned_skills; return SKILL_NONE; }
