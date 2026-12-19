#pragma bank 26

#include <gb/gb.h>
#include <gb/hardware.h>
#include "party_runtime.h"
#include "field_debug_runtime.h"
#include "skill_defs.h"
#include "inventory.h"
#include "menu_text_dict.h"
#include "jpfont.h"
#include "audio.h"
#include "ui_icons.h"
#include "banked_graphics.h"
#include "sprites.h"
#include "battle_skill_runtime.h"
#include "party_equipment_runtime.h"
#include "party_item_runtime.h"

BANKREF_EXTERN(sprite_data_bank)

BANKREF(party_runtime_bank)

#ifndef PARTY_TECH_FLAG_NONE
#define PARTY_TECH_FLAG_NONE 0x00u
#endif
#ifndef PARTY_ACTION_ATTACK
#define PARTY_ACTION_ATTACK 4u
#endif


#ifndef PARTY_WEAPON_COUNT
#define PARTY_WEAPON_NONE  0u
#define PARTY_WEAPON_SWORD 1u
#define PARTY_WEAPON_STAFF 2u
#define PARTY_WEAPON_BOW   3u
#define PARTY_WEAPON_GLOVE 4u
#define PARTY_WEAPON_TOOL  5u
#define PARTY_WEAPON_SPEAR 6u
#define PARTY_WEAPON_AXE   7u
#define PARTY_WEAPON_COUNT 8u
#endif
#define PARTY_MASTERY_MAX  99u


/* rpg115: original growth pack without LP.
 * Keep all new gameplay foundations inside bank 7 and do not add public APIs.
 * main.c and party_runtime.h are intentionally unchanged to protect Bank 0.
 */
#define PARTY_TECH_FLAG_SKILL   0x01u
#define PARTY_TECH_FLAG_HEAL    0x02u
#define PARTY_TECH_FLAG_RANK1   0x04u
#define PARTY_TECH_FLAG_RANK2   0x08u
#define PARTY_TECH_FLAG_SPARK   0x10u
#define PARTY_TECH_FLAG_FOCUS   0x20u
#define PARTY_TECH_FLAG_COUNTER 0x40u
#define PARTY_TECH_FLAG_TOOL    0x80u

#define PARTY_MAGIC_FLAG_FIRE    0x01u
#define PARTY_MAGIC_FLAG_ICE     0x02u
#define PARTY_MAGIC_FLAG_HEAL    0x04u
#define PARTY_MAGIC_FLAG_LIGHT   0x08u
#define PARTY_MAGIC_FLAG_THUNDER 0x10u
#define PARTY_MAGIC_FLAG_DARK    0x20u

#define PARTY_RACE_HUMAN   0u
#define PARTY_RACE_MUTANT  1u
#define PARTY_RACE_MECH    2u
#define PARTY_RACE_MONSTER 3u

#define PARTY_STATUS_POISON 0x01u
#define PARTY_STATUS_SLEEP  0x02u
#define PARTY_STATUS_STUN   0x04u
#define PARTY_STATUS_TIRED  0x08u
#define PARTY_STATUS_BLIND  0x10u
#define PARTY_STATUS_DOWN   0x80u

#define PARTY_ELEM_FIRE    0x01u
#define PARTY_ELEM_ICE     0x02u
#define PARTY_ELEM_THUNDER 0x04u
#define PARTY_ELEM_LIGHT   0x08u
#define PARTY_ELEM_DARK    0x10u

#define PARTY_FORM_FRONT 0u
#define PARTY_FORM_BACK  1u
#define PARTY_FORM_SWIFT 2u
#define PARTY_FORM_GUARD 3u
#define PARTY_FORM_FOCUS 4u

#define PARTY_EQUIP_SLOT_WEAPON 0u
#define PARTY_EQUIP_SLOT_ARMOR  1u
#define PARTY_EQUIP_SLOT_ACC    2u

/* rpg282: equipment definition table moved to party_equipment_runtime.c (bank 27). */


#define PARTY_ACTION_NONE   0u
#define PARTY_ACTION_SKILL  1u
#define PARTY_ACTION_HEAL   2u
#define PARTY_ACTION_DAMAGE 3u
#define PARTY_ACTION_MAGIC  4u

#define PARTY_MORALE_MAX  31u
#define PARTY_FOCUS_MAX   31u
#define PARTY_SENSE_MAX   63u
#define PARTY_FATIGUE_MAX 31u

typedef struct PartyMemberRuntime {
    const char *name;
    UINT16 max_hp;
    UINT16 hp;
    UINT16 max_mp;
    UINT16 mp;
    UINT8 attack;
    UINT8 defense;
    UINT8 skill_power;
    UINT8 heal_power;
    UINT8 agility;
    UINT8 sprite_tile_offset;
    UINT8 weapon_id;
    UINT8 armor_id;
    UINT8 accessory_id;
    UINT8 weapon_type;
    UINT8 weapon_mastery[PARTY_WEAPON_COUNT];
    UINT8 magic_mastery;
    UINT8 learned_tech_flags;
    UINT8 learned_magic_flags;
    UINT8 learned_skills[PLAYER_SKILL_SLOT_COUNT];
    UINT8 race_type;
    UINT8 equip_weight;
    UINT8 formation_role;
    UINT8 status_flags;
    UINT8 element_resist_flags;
    UINT8 element_weak_flags;
    UINT8 morale;
    UINT8 focus;
    UINT8 adventure_sense;
    UINT8 fatigue;
    UINT8 last_action_style;
} PartyMemberRuntime;

static PartyMemberRuntime party_roster[PARTY_ROSTER_COUNT];
static UINT8 party_active_slots[PARTY_ACTIVE_COUNT];

UINT8 party_add_learned_skill(UINT8 active_slot, UINT8 skill_id) BANKED;
UINT8 party_has_learned_skill(UINT8 active_slot, UINT8 skill_id) BANKED;

static void party_init_member(UINT8 id, const char *name, UINT16 hp, UINT16 mp,
                              UINT8 atk, UINT8 def, UINT8 skill, UINT8 heal,
                              UINT8 agi, UINT8 sprite_tile_offset) BANKED {
    UINT8 i;
    if (id >= PARTY_ROSTER_COUNT) return;

    party_roster[id].name = name;
    party_roster[id].max_hp = hp;
    party_roster[id].hp = hp;
    party_roster[id].max_mp = mp;
    party_roster[id].mp = mp;
    party_roster[id].attack = atk;
    party_roster[id].defense = def;
    party_roster[id].skill_power = skill;
    party_roster[id].heal_power = heal;
    party_roster[id].magic_mastery = 0u;
    party_roster[id].agility = agi;
    party_roster[id].sprite_tile_offset = sprite_tile_offset;
    party_roster[id].weapon_id = ITEM_NONE;
    party_roster[id].armor_id = ITEM_NONE;
    party_roster[id].accessory_id = ITEM_NONE;
    party_roster[id].weapon_type = PARTY_WEAPON_NONE;
    for (i = 0u; i < PARTY_WEAPON_COUNT; i++) party_roster[id].weapon_mastery[i] = 0u;
    for (i = 0u; i < PLAYER_SKILL_SLOT_COUNT; i++) party_roster[id].learned_skills[i] = SKILL_NONE;
    party_roster[id].learned_tech_flags = 0u;
    party_roster[id].learned_magic_flags = 0u;
    party_roster[id].race_type = PARTY_RACE_HUMAN;
    party_roster[id].equip_weight = 2u;
    party_roster[id].formation_role = PARTY_FORM_FRONT;
    party_roster[id].status_flags = 0u;
    party_roster[id].element_resist_flags = 0u;
    party_roster[id].element_weak_flags = 0u;
    party_roster[id].morale = 2u;
    party_roster[id].focus = 0u;
    party_roster[id].adventure_sense = 0u;
    party_roster[id].fatigue = 0u;
    party_roster[id].last_action_style = PARTY_ACTION_NONE;
}

void party_init_roster_defaults(void) BANKED {
    party_active_slots[0] = PARTY_MEMBER_HERO;
    party_active_slots[1] = PARTY_MEMBER_PRIEST;
    party_active_slots[2] = PARTY_MEMBER_MAGE;

    party_init_member(PARTY_MEMBER_HERO,    "ゆうしゃ", 38u, 24u, 7u, 3u, 8u, 10u, 8u, 0u);
    party_init_member(PARTY_MEMBER_PRIEST,  "そうりょ", 24u, 18u, 4u, 3u, 4u, 14u, 5u, 8u);
    party_init_member(PARTY_MEMBER_MAGE,    "まほう",   20u, 30u, 3u, 2u, 15u, 6u, 6u, 4u);

    party_init_member(PARTY_MEMBER_WARRIOR, "せんし",   42u,  6u, 9u, 5u, 3u, 3u, 4u, 0u);
    party_init_member(PARTY_MEMBER_ARCHER,  "かりうど", 30u, 12u, 7u, 3u, 6u, 5u, 9u, 4u);
    party_init_member(PARTY_MEMBER_MONK,    "ぶとうか", 34u, 10u, 8u, 4u, 5u, 5u, 10u, 8u);

    party_roster[PARTY_MEMBER_HERO].weapon_id = ITEM_IRON_SWORD;
    party_roster[PARTY_MEMBER_HERO].armor_id = ITEM_LEATHER_ARMOR;
    party_roster[PARTY_MEMBER_HERO].accessory_id = ITEM_CHARM;
    party_roster[PARTY_MEMBER_HERO].weapon_type = PARTY_WEAPON_SWORD;

    party_roster[PARTY_MEMBER_PRIEST].weapon_id = ITEM_SHORT_BOW;
    party_roster[PARTY_MEMBER_PRIEST].armor_id = ITEM_CLOTH_ARMOR;
    party_roster[PARTY_MEMBER_PRIEST].accessory_id = ITEM_CHARM;
    party_roster[PARTY_MEMBER_PRIEST].weapon_type = PARTY_WEAPON_BOW;

    party_roster[PARTY_MEMBER_MAGE].weapon_id = ITEM_MAGE_STAFF;
    party_roster[PARTY_MEMBER_MAGE].armor_id = ITEM_CLOTH_ARMOR;
    party_roster[PARTY_MEMBER_MAGE].accessory_id = ITEM_CHARM;
    party_roster[PARTY_MEMBER_MAGE].weapon_type = PARTY_WEAPON_STAFF;

    party_roster[PARTY_MEMBER_WARRIOR].weapon_id = ITEM_IRON_SWORD;
    party_roster[PARTY_MEMBER_WARRIOR].armor_id = ITEM_IRON_ARMOR;
    party_roster[PARTY_MEMBER_WARRIOR].accessory_id = ITEM_CHARM;
    party_roster[PARTY_MEMBER_WARRIOR].weapon_type = PARTY_WEAPON_SWORD;

    party_roster[PARTY_MEMBER_ARCHER].weapon_id = ITEM_SHORT_BOW;
    party_roster[PARTY_MEMBER_ARCHER].armor_id = ITEM_LEATHER_ARMOR;
    party_roster[PARTY_MEMBER_ARCHER].accessory_id = ITEM_FEATHER;
    party_roster[PARTY_MEMBER_ARCHER].weapon_type = PARTY_WEAPON_BOW;

    party_roster[PARTY_MEMBER_MONK].weapon_id = ITEM_GLOVES;
    party_roster[PARTY_MEMBER_MONK].armor_id = ITEM_CLOTH_ARMOR;
    party_roster[PARTY_MEMBER_MONK].accessory_id = ITEM_FEATHER;
    party_roster[PARTY_MEMBER_MONK].weapon_type = PARTY_WEAPON_GLOVE;

    {
        UINT8 m, w;
        for (m = 0u; m < PARTY_ROSTER_COUNT; m++) {
            party_roster[m].magic_mastery = 1u;
            for (w = 0u; w < PARTY_WEAPON_COUNT; w++) party_roster[m].weapon_mastery[w] = 1u;
        }
    }

    inventory_seed_defaults();

    /* Original-growth defaults. No LP: risk is expressed through morale,
     * focus, adventure sense, fatigue, formation, and derived stats.
     */
    party_roster[PARTY_MEMBER_HERO].adventure_sense = 4u;
    party_roster[PARTY_MEMBER_HERO].morale = 5u;

    party_roster[PARTY_MEMBER_PRIEST].formation_role = PARTY_FORM_BACK;
    party_roster[PARTY_MEMBER_PRIEST].learned_magic_flags = PARTY_MAGIC_FLAG_HEAL | PARTY_MAGIC_FLAG_LIGHT;
    party_roster[PARTY_MEMBER_PRIEST].element_resist_flags = PARTY_ELEM_LIGHT;
    party_roster[PARTY_MEMBER_PRIEST].focus = 2u;

    party_roster[PARTY_MEMBER_MAGE].race_type = PARTY_RACE_MUTANT;
    party_roster[PARTY_MEMBER_MAGE].formation_role = PARTY_FORM_BACK;
    party_roster[PARTY_MEMBER_MAGE].learned_magic_flags = PARTY_MAGIC_FLAG_FIRE | PARTY_MAGIC_FLAG_ICE | PARTY_MAGIC_FLAG_THUNDER;
    party_roster[PARTY_MEMBER_MAGE].element_resist_flags = PARTY_ELEM_FIRE | PARTY_ELEM_ICE;
    party_roster[PARTY_MEMBER_MAGE].element_weak_flags = PARTY_ELEM_DARK;
    party_roster[PARTY_MEMBER_MAGE].focus = 3u;

    party_roster[PARTY_MEMBER_WARRIOR].formation_role = PARTY_FORM_GUARD;
    party_roster[PARTY_MEMBER_WARRIOR].equip_weight = 5u;
    party_roster[PARTY_MEMBER_WARRIOR].morale = 7u;

    party_roster[PARTY_MEMBER_ARCHER].formation_role = PARTY_FORM_SWIFT;
    party_roster[PARTY_MEMBER_ARCHER].equip_weight = 1u;
    party_roster[PARTY_MEMBER_ARCHER].adventure_sense = 6u;

    party_roster[PARTY_MEMBER_MONK].formation_role = PARTY_FORM_FOCUS;
    party_roster[PARTY_MEMBER_MONK].equip_weight = 0u;
    party_roster[PARTY_MEMBER_MONK].morale = 6u;

    /* rpg231: learned skills are now owned by each active member, not by main.c. */
    party_add_learned_skill(0u, SKILL_POWER_STRIKE);
    party_add_learned_skill(0u, SKILL_SLASH);
    party_add_learned_skill(1u, SKILL_HEAL_SIMPLE);
    party_add_learned_skill(1u, SKILL_MAGIC_HEAL_PLUS);
    party_add_learned_skill(2u, SKILL_FIRE);
    party_add_learned_skill(2u, SKILL_MAGIC_FLAME);
}

void party_prepare_battle_members(UINT16 hero_max_hp, UINT16 hero_max_mp,
                                  UINT8 hero_attack, UINT8 hero_defense,
                                  UINT8 hero_skill_power, UINT8 hero_heal_power,
                                  UINT8 hero_agility) BANKED {
    /* rpg476 debug: party battle preparation reached. */
    field_debug_stage = 0x30u;
    field_debug_runtime_show_global();
    PartyMemberRuntime *hero;

    hero = &party_roster[PARTY_MEMBER_HERO];
    hero->max_hp = hero_max_hp;
    hero->hp = hero_max_hp;
    hero->max_mp = hero_max_mp;
    hero->mp = hero_max_mp;
    hero->attack = hero_attack;
    hero->defense = hero_defense;
    hero->skill_power = hero_skill_power;
    hero->heal_power = hero_heal_power;
    hero->agility = hero_agility;
    hero->status_flags = 0u;
    if (hero->morale < 3u) hero->morale = 3u;
}

void party_sync_hero_from_values(UINT16 max_hp, UINT16 hp,
                                 UINT16 max_mp, UINT16 mp,
                                 UINT8 attack, UINT8 defense,
                                 UINT8 skill_power, UINT8 heal_power,
                                 UINT8 agility) BANKED {
    PartyMemberRuntime *hero;

    hero = &party_roster[PARTY_MEMBER_HERO];
    hero->max_hp = max_hp;
    hero->hp = hp;
    hero->max_mp = max_mp;
    hero->mp = mp;
    hero->attack = attack;
    hero->defense = defense;
    hero->skill_power = skill_power;
    hero->heal_power = heal_power;
    hero->agility = agility;
}

UINT8 party_get_active_member_id(UINT8 active_slot) BANKED {
    if (active_slot >= PARTY_ACTIVE_COUNT) return PARTY_MEMBER_HERO;
    return party_active_slots[active_slot];
}

static PartyMemberRuntime *party_get_active_member(UINT8 active_slot) BANKED {
    UINT8 member_id;

    if (active_slot >= PARTY_ACTIVE_COUNT) return 0;

    member_id = party_active_slots[active_slot];
    if (member_id >= PARTY_ROSTER_COUNT) return 0;

    return &party_roster[member_id];
}

const char *party_get_active_name(UINT8 active_slot) BANKED {
    PartyMemberRuntime *member;

    member = party_get_active_member(active_slot);
    if (member == 0) return 0;

    return member->name;
}

void party_put_active_name_battle(UINT8 active_slot, UINT8 x, UINT8 y) BANKED {
    PartyMemberRuntime *member;

    member = party_get_active_member(active_slot);
    if (member == 0) return;

    /* rpg160: member->name points to string literals owned by this bank.
     * Draw the name while this bank is active; returning the pointer to
     * Bank 0 and drawing later can show blank/garbled text.
     */
    jp_put_bkg_text(x, y, member->name);
}

UINT16 party_get_active_hp(UINT8 active_slot) BANKED {
    PartyMemberRuntime *member;

    member = party_get_active_member(active_slot);
    if (member == 0) return 0u;

    return member->hp;
}

UINT16 party_get_active_mp(UINT8 active_slot) BANKED {
    PartyMemberRuntime *member;

    member = party_get_active_member(active_slot);
    if (member == 0) return 0u;

    return member->mp;
}



UINT8 party_debug_no_encounter_accessory_equipped(void) BANKED {
    UINT8 i;
    PartyMemberRuntime *member;

    for (i = 0u; i < PARTY_ACTIVE_COUNT; i++) {
        member = party_get_active_member(i);
        if (member != 0 && member->accessory_id == ITEM_DEBUG_NO_ENCOUNT) {
            return 1u;
        }
    }
    return 0u;
}

UINT8 party_debug_escape_accessory_equipped(void) BANKED {
    UINT8 i;
    PartyMemberRuntime *member;

    for (i = 0u; i < PARTY_ACTIVE_COUNT; i++) {
        member = party_get_active_member(i);
        if (member != 0 && member->accessory_id == ITEM_DEBUG_ESCAPE) {
            return 1u;
        }
    }
    return 0u;
}

static const char *party_equipment_name(UINT8 item_id) BANKED {
    if (!party_equipment_data_exists(item_id)) return "なし";
    return menu_dict_item_name(item_id);
}

static UINT8 party_equipped_weapon_type(PartyMemberRuntime *member) BANKED {
    UINT8 wt;
    if (member == 0) return PARTY_WEAPON_NONE;
    wt = party_equipment_data_weapon_type(member->weapon_id);
    if (wt == PARTY_WEAPON_NONE) return member->weapon_type;
    return wt;
}

static UINT8 party_equipment_attack(PartyMemberRuntime *member) BANKED {
    if (member == 0) return 0u;
    return party_equipment_data_attack(member->weapon_id);
}

static UINT8 party_equipment_defense(PartyMemberRuntime *member) BANKED {
    UINT8 v;
    if (member == 0) return 0u;
    v = party_equipment_data_defense(member->armor_id);
    v = (UINT8)(v + party_equipment_data_defense(member->accessory_id));
    return v;
}

static UINT8 party_equipment_skill(PartyMemberRuntime *member) BANKED {
    UINT8 v;
    if (member == 0) return 0u;
    v = party_equipment_data_skill(member->weapon_id);
    v = (UINT8)(v + party_equipment_data_skill(member->accessory_id));
    return v;
}

static UINT8 party_equipment_heal(PartyMemberRuntime *member) BANKED {
    UINT8 v;
    if (member == 0) return 0u;
    v = party_equipment_data_heal(member->weapon_id);
    v = (UINT8)(v + party_equipment_data_heal(member->accessory_id));
    return v;
}

static UINT8 party_equipment_agility(PartyMemberRuntime *member) BANKED {
    UINT8 v;
    if (member == 0) return 0u;
    v = party_equipment_data_agility(member->weapon_id);
    v = (UINT8)(v + party_equipment_data_agility(member->accessory_id));
    return v;
}

static UINT8 party_equipment_weight(PartyMemberRuntime *member) BANKED {
    UINT8 v;
    if (member == 0) return 0u;
    v = member->equip_weight;
    v = (UINT8)(v + party_equipment_data_weight(member->weapon_id));
    v = (UINT8)(v + party_equipment_data_weight(member->armor_id));
    v = (UINT8)(v + party_equipment_data_weight(member->accessory_id));
    return v;
}

static const char *party_weapon_type_name(UINT8 weapon_type) BANKED {
    switch (weapon_type) {
        case PARTY_WEAPON_SWORD: return "けん";
        case PARTY_WEAPON_STAFF: return "つえ";
        case PARTY_WEAPON_BOW: return "ゆみ";
        case PARTY_WEAPON_GLOVE: return "たい";
        case PARTY_WEAPON_TOOL: return "どうぐ";
        case PARTY_WEAPON_SPEAR: return "やり";
        case PARTY_WEAPON_AXE: return "おの";
        default: return "なし";
    }
}

static UINT8 party_clamp_u8(UINT16 value) BANKED {
    if (value > 255u) return 255u;
    return (UINT8)value;
}

static void party_add_capped(UINT8 *value, UINT8 add, UINT8 max) BANKED {
    UINT16 v;

    if (value == 0) return;
    v = (UINT16)(*value + add);
    if (v > max) *value = max;
    else *value = (UINT8)v;
}

static void party_decay_one(UINT8 *value) BANKED {
    if (value != 0 && *value > 0u) (*value)--;
}

static UINT8 party_mastery_bonus(PartyMemberRuntime *member) BANKED {
    UINT8 weapon_type;

    if (member == 0) return 0u;
    weapon_type = party_equipped_weapon_type(member);
    if (weapon_type >= PARTY_WEAPON_COUNT) return 0u;

    return (UINT8)(member->weapon_mastery[weapon_type] >> 3);
}

static UINT8 party_morale_bonus(PartyMemberRuntime *member) BANKED {
    if (member == 0) return 0u;
    return (UINT8)(member->morale >> 4);
}

static UINT8 party_focus_bonus(PartyMemberRuntime *member) BANKED {
    if (member == 0) return 0u;
    return (UINT8)(member->focus >> 3);
}

static UINT8 party_sense_bonus(PartyMemberRuntime *member) BANKED {
    if (member == 0) return 0u;
    return (UINT8)(member->adventure_sense >> 4);
}

static UINT8 party_fatigue_penalty(PartyMemberRuntime *member) BANKED {
    if (member == 0) return 0u;
    return (UINT8)(member->fatigue >> 3);
}

static void party_note_action(PartyMemberRuntime *member, UINT8 style) BANKED {
    if (member == 0) return;

    if (member->last_action_style == style) {
        party_add_capped(&member->focus, 2u, PARTY_FOCUS_MAX);
    } else {
        party_add_capped(&member->focus, 1u, PARTY_FOCUS_MAX);
    }
    member->last_action_style = style;

    if (style == PARTY_ACTION_DAMAGE) {
        party_add_capped(&member->morale, 3u, PARTY_MORALE_MAX);
        party_add_capped(&member->adventure_sense, 1u, PARTY_SENSE_MAX);
        party_add_capped(&member->fatigue, 2u, PARTY_FATIGUE_MAX);
    } else {
        party_add_capped(&member->adventure_sense, 1u, PARTY_SENSE_MAX);
        party_decay_one(&member->fatigue);
    }
}

static UINT8 party_effective_attack(PartyMemberRuntime *member) BANKED {
    UINT16 value;

    if (member == 0) return 0u;
    value = member->attack;
    value += party_equipment_attack(member);
    value += party_mastery_bonus(member);
    value += party_morale_bonus(member);
    if (member->learned_tech_flags & PARTY_TECH_FLAG_RANK1) value++;
    if (member->learned_tech_flags & PARTY_TECH_FLAG_RANK2) value++;
    if (member->learned_tech_flags & PARTY_TECH_FLAG_COUNTER) value++;
    if (member->formation_role == PARTY_FORM_BACK && party_equipped_weapon_type(member) != PARTY_WEAPON_BOW) {
        if (value > 1u) value--;
    }
    if (member->status_flags & PARTY_STATUS_POISON) {
        if (value > 0u) value--;
    }
    return party_clamp_u8(value);
}

static UINT8 party_effective_defense(PartyMemberRuntime *member) BANKED {
    UINT16 value;
    UINT8 penalty;

    if (member == 0) return 0u;
    value = member->defense;
    value += party_equipment_defense(member);
    penalty = party_fatigue_penalty(member);
    if (member->formation_role == PARTY_FORM_GUARD) value += 2u;
    if (member->race_type == PARTY_RACE_MECH) value += 2u;
    if (member->adventure_sense >= 32u) value++;
    if (member->status_flags & PARTY_STATUS_POISON) {
        if (value > 0u) value--;
    }
    if (value > penalty) value -= penalty;
    else value = 1u;
    return party_clamp_u8(value);
}

static UINT8 party_effective_agility(PartyMemberRuntime *member) BANKED {
    UINT16 value;
    UINT8 penalty;

    if (member == 0) return 0u;
    value = member->agility;
    value += party_equipment_agility(member);
    if (member->formation_role == PARTY_FORM_SWIFT) value += 2u;
    if (member->formation_role == PARTY_FORM_FOCUS && member->focus >= 16u) value++;
    value += party_sense_bonus(member);
    penalty = (UINT8)((party_equipment_weight(member) >> 1) + party_fatigue_penalty(member));
    if (value > penalty) value -= penalty;
    else value = 1u;
    if (member->status_flags & PARTY_STATUS_SLEEP) value = 1u;
    return party_clamp_u8(value);
}

static UINT8 party_effective_skill(PartyMemberRuntime *member) BANKED {
    UINT16 value;

    if (member == 0) return 0u;
    value = member->skill_power;
    value += party_equipment_skill(member);
    value += (UINT8)(member->magic_mastery >> 3);
    value += party_focus_bonus(member);
    if (member->race_type == PARTY_RACE_MUTANT) value++;
    if (member->learned_magic_flags & (PARTY_MAGIC_FLAG_FIRE | PARTY_MAGIC_FLAG_ICE | PARTY_MAGIC_FLAG_THUNDER)) value++;
    if (member->learned_tech_flags & PARTY_TECH_FLAG_SPARK) value++;
    if (party_equipped_weapon_type(member) == PARTY_WEAPON_TOOL && (member->learned_tech_flags & PARTY_TECH_FLAG_TOOL)) value++;
    return party_clamp_u8(value);
}

static UINT8 party_effective_heal(PartyMemberRuntime *member) BANKED {
    UINT16 value;

    if (member == 0) return 0u;
    value = member->heal_power;
    value += party_equipment_heal(member);
    if (member->learned_tech_flags & PARTY_TECH_FLAG_HEAL) value++;
    if (member->learned_magic_flags & (PARTY_MAGIC_FLAG_HEAL | PARTY_MAGIC_FLAG_LIGHT)) value++;
    if (member->race_type == PARTY_RACE_MUTANT) value++;
    value += party_focus_bonus(member);
    if (member->adventure_sense >= 24u) value++;
    return party_clamp_u8(value);
}

void party_get_active_fighter(UINT8 active_slot, PartyBattleFighter *out) BANKED {
    PartyMemberRuntime *member;

    if (out == 0) return;

    member = party_get_active_member(active_slot);
    if (member == 0) {
        out->name = 0;
        out->max_hp = 0u;
        out->hp = 0u;
        out->max_mp = 0u;
        out->mp = 0u;
        out->attack = 0u;
        out->defense = 0u;
        out->skill_power = 0u;
        out->heal_power = 0u;
        out->magic_mastery = 0u;
        out->agility = 0u;
        return;
    }

    out->name = member->name;
    out->max_hp = member->max_hp;
    out->hp = member->hp;
    out->max_mp = member->max_mp;
    out->mp = member->mp;
    out->attack = party_effective_attack(member);
    out->defense = party_effective_defense(member);
    out->skill_power = party_effective_skill(member);
    out->heal_power = party_effective_heal(member);
    out->magic_mastery = member->magic_mastery;
    out->agility = party_effective_agility(member);
}

UINT8 party_active_alive_count(void) BANKED {
    UINT8 i;
    UINT8 count;
    PartyMemberRuntime *member;

    count = 0u;
    for (i = 0u; i < PARTY_ACTIVE_COUNT; i++) {
        member = party_get_active_member(i);
        if (member != 0 && member->hp > 0u) count++;
    }
    return count;
}

UINT8 party_choose_random_alive_active_slot(UINT8 random_value) BANKED {
    UINT8 alive_count;
    UINT8 pick;
    UINT8 i;
    PartyMemberRuntime *member;

    alive_count = party_active_alive_count();
    if (alive_count == 0u) return 0u;

    pick = (UINT8)(random_value % alive_count);

    for (i = 0u; i < PARTY_ACTIVE_COUNT; i++) {
        member = party_get_active_member(i);
        if (member != 0 && member->hp > 0u) {
            if (pick == 0u) return i;
            pick--;
        }
    }

    return 0u;
}

void party_damage_active(UINT8 active_slot, UINT16 damage) BANKED {
    PartyMemberRuntime *member;
    UINT16 low_hp;

    member = party_get_active_member(active_slot);
    if (member == 0) return;

    if (damage >= member->hp) {
        member->hp = 0u;
        member->status_flags |= PARTY_STATUS_DOWN;
        party_add_capped(&member->morale, 6u, PARTY_MORALE_MAX);
        party_add_capped(&member->fatigue, 3u, PARTY_FATIGUE_MAX);
        party_note_action(member, PARTY_ACTION_DAMAGE);
        return;
    }

    member->hp = (UINT16)(member->hp - damage);
    low_hp = (UINT16)(member->max_hp >> 2);
    if (low_hp == 0u) low_hp = 1u;
    if (member->hp <= low_hp) {
        party_add_capped(&member->morale, 4u, PARTY_MORALE_MAX);
        party_add_capped(&member->focus, 1u, PARTY_FOCUS_MAX);
    }
    if (damage > (member->max_hp >> 3)) party_add_capped(&member->fatigue, 1u, PARTY_FATIGUE_MAX);
    party_note_action(member, PARTY_ACTION_DAMAGE);
}

static void party_gain_mastery(PartyMemberRuntime *member, UINT8 tech_flag) BANKED {
    UINT8 weapon_type;

    if (member == 0) return;

    weapon_type = party_equipped_weapon_type(member);
    if (weapon_type < PARTY_WEAPON_COUNT && member->weapon_mastery[weapon_type] < PARTY_MASTERY_MAX) {
        member->weapon_mastery[weapon_type]++;
        if (member->weapon_mastery[weapon_type] >= 6u) member->learned_tech_flags |= PARTY_TECH_FLAG_RANK1;
        if (member->weapon_mastery[weapon_type] >= 16u) member->learned_tech_flags |= PARTY_TECH_FLAG_RANK2;
        if (member->weapon_mastery[weapon_type] >= 28u) member->learned_tech_flags |= PARTY_TECH_FLAG_SPARK;
        if (weapon_type == PARTY_WEAPON_STAFF && member->weapon_mastery[weapon_type] >= 10u) {
            member->learned_magic_flags |= PARTY_MAGIC_FLAG_HEAL;
        }
        if (weapon_type == PARTY_WEAPON_BOW && member->weapon_mastery[weapon_type] >= 12u) {
            member->learned_magic_flags |= PARTY_MAGIC_FLAG_THUNDER;
        }
        if (weapon_type == PARTY_WEAPON_GLOVE && member->weapon_mastery[weapon_type] >= 14u) {
            member->learned_tech_flags |= PARTY_TECH_FLAG_COUNTER;
        }
        if (weapon_type == PARTY_WEAPON_TOOL && member->weapon_mastery[weapon_type] >= 8u) {
            member->learned_tech_flags |= PARTY_TECH_FLAG_TOOL;
        }
    }
    member->learned_tech_flags |= tech_flag;
}



/* rpg235: tier table replaced by prereq-aware spark edges in bank 20.
 * The starter weapon tech is granted as a fallback when no edge fires.
 */
static UINT8 party_skill_is_magic_local(UINT8 skill_id) BANKED {
    if (skill_id == SKILL_HEAL_SIMPLE || skill_id == SKILL_FIRE) return 1u;
    if (skill_id >= SKILL_MAGIC_FLAME && skill_id <= SKILL_MAGIC_METEOR) return 1u;
    if (skill_id >= SKILL_MAGIC_FREEZE && skill_id <= SKILL_MAGIC_ULTIMA) return 1u;
    if (skill_id >= SKILL_MAGIC_BLAZE && skill_id < SKILL_MAX) return 1u;
    return 0u;
}

UINT8 party_has_learned_skill(UINT8 active_slot, UINT8 skill_id) BANKED {
    UINT8 i;
    PartyMemberRuntime *member;
    if (skill_id == SKILL_NONE) return 1u;
    member = party_get_active_member(active_slot);
    if (member == 0) return 0u;
    for (i = 0u; i < PLAYER_SKILL_SLOT_COUNT; i++) {
        if (member->learned_skills[i] == skill_id) return 1u;
    }
    return 0u;
}

UINT8 party_add_learned_skill(UINT8 active_slot, UINT8 skill_id) BANKED {
    UINT8 i;
    PartyMemberRuntime *member;
    if (skill_id == SKILL_NONE) return 0u;
    if (party_has_learned_skill(active_slot, skill_id)) return 0u;
    member = party_get_active_member(active_slot);
    if (member == 0) return 0u;
    for (i = 0u; i < PLAYER_SKILL_SLOT_COUNT; i++) {
        if (member->learned_skills[i] == SKILL_NONE) {
            member->learned_skills[i] = skill_id;
            return 1u;
        }
    }
    return 0u;
}

UINT8 party_get_learned_skill_count(UINT8 active_slot, UINT8 magic_mode) BANKED {
    UINT8 i;
    UINT8 count;
    UINT8 sid;
    PartyMemberRuntime *member;
    member = party_get_active_member(active_slot);
    if (member == 0) return 0u;
    count = 0u;
    for (i = 0u; i < PLAYER_SKILL_SLOT_COUNT; i++) {
        sid = member->learned_skills[i];
        if (sid != SKILL_NONE && party_skill_is_magic_local(sid) == magic_mode) count++;
    }
    return count;
}

UINT8 party_get_learned_skill_at(UINT8 active_slot, UINT8 index, UINT8 magic_mode) BANKED {
    UINT8 i;
    UINT8 sid;
    PartyMemberRuntime *member;
    member = party_get_active_member(active_slot);
    if (member == 0) return SKILL_NONE;
    for (i = 0u; i < PLAYER_SKILL_SLOT_COUNT; i++) {
        sid = member->learned_skills[i];
        if (sid != SKILL_NONE && party_skill_is_magic_local(sid) == magic_mode) {
            if (index == 0u) return sid;
            index--;
        }
    }
    return SKILL_NONE;
}

UINT8 party_try_spark_skill(UINT8 active_slot, UINT8 random_seed, UINT8 *skill_id_out) BANKED {
    PartyMemberRuntime *member;
    UINT8 weapon_type;
    UINT8 mastery;
    UINT8 picked;

    if (skill_id_out == 0) return 0u;
    *skill_id_out = SKILL_NONE;
    member = party_get_active_member(active_slot);
    if (member == 0 || member->hp == 0u) return 0u;

    weapon_type = party_equipped_weapon_type(member);
    if (weapon_type >= PARTY_WEAPON_COUNT || weapon_type == PARTY_WEAPON_NONE) return 0u;

    if (member->weapon_mastery[weapon_type] < PARTY_MASTERY_MAX) member->weapon_mastery[weapon_type]++;
    mastery = member->weapon_mastery[weapon_type];

    picked = battle_skill_spark_pick_tech_starter(weapon_type, mastery, random_seed, member->learned_skills);
    if (picked == SKILL_NONE || picked >= SKILL_MAX) return 0u;
    if (party_skill_is_magic_local(picked)) return 0u;

    *skill_id_out = picked;
    member->learned_tech_flags |= PARTY_TECH_FLAG_SPARK;
    return 1u;
}

/* rpg242:
 * Non-starter derivations are sparked only when a technique is used.
 * The used technique becomes the edge root, so Slash can lead to its own branch,
 * Double to its own branch, and so on.
 */
UINT8 party_try_spark_skill_from(UINT8 active_slot, UINT8 trigger_skill_id, UINT8 random_seed, UINT8 *skill_id_out) BANKED {
    PartyMemberRuntime *member;
    UINT8 weapon_type;
    UINT8 mastery;
    UINT8 chance;
    UINT8 picked;

    if (skill_id_out == 0) return 0u;
    *skill_id_out = SKILL_NONE;
    member = party_get_active_member(active_slot);
    if (member == 0 || member->hp == 0u) return 0u;
    if (trigger_skill_id == SKILL_NONE || trigger_skill_id >= SKILL_MAX) return 0u;
    if (party_skill_is_magic_local(trigger_skill_id)) return 0u;

    weapon_type = party_equipped_weapon_type(member);
    if (weapon_type >= PARTY_WEAPON_COUNT || weapon_type == PARTY_WEAPON_NONE) return 0u;

    if (member->weapon_mastery[weapon_type] < PARTY_MASTERY_MAX) member->weapon_mastery[weapon_type]++;
    mastery = member->weapon_mastery[weapon_type];

    chance = (UINT8)(8u + (mastery >> 1));
    if (chance > 40u) chance = 40u;

    random_seed = (UINT8)(random_seed ^ trigger_skill_id ^ (UINT8)(mastery * 17u) ^ DIV_REG);
    if ((UINT8)(random_seed % 100u) >= chance) return 0u;

    picked = battle_skill_spark_pick_tech_from(weapon_type, trigger_skill_id, mastery, random_seed, member->learned_skills);
    if (picked == SKILL_NONE || picked >= SKILL_MAX) return 0u;
    if (party_skill_is_magic_local(picked)) return 0u;

    *skill_id_out = picked;
    member->learned_tech_flags |= PARTY_TECH_FLAG_SPARK;
    return 1u;
}

UINT8 party_try_spark_magic_from(UINT8 active_slot, UINT8 trigger_skill_id, UINT8 random_seed, UINT8 *magic_id_out) BANKED {
    PartyMemberRuntime *member;
    UINT8 mastery;
    UINT8 chance;
    UINT8 category;
    UINT8 picked;

    if (magic_id_out == 0) return 0u;
    *magic_id_out = SKILL_NONE;
    member = party_get_active_member(active_slot);
    if (member == 0 || member->hp == 0u) return 0u;
    if (!party_skill_is_magic_local(trigger_skill_id)) return 0u;

    category = battle_skill_runtime_magic_category(trigger_skill_id);
    if (category == SPARK_CAT_NONE) return 0u;

    if (member->magic_mastery < PARTY_MASTERY_MAX) member->magic_mastery++;
    mastery = member->magic_mastery;

    chance = (UINT8)(8u + (mastery >> 1));
    if (chance > 40u) chance = 40u;
    random_seed = (UINT8)(random_seed ^ (UINT8)(mastery * 19u) ^ DIV_REG);
    if ((UINT8)(random_seed % 100u) >= chance) return 0u;

    picked = battle_skill_spark_pick_magic(category, mastery, random_seed, member->learned_skills);
    if (picked == SKILL_NONE || picked >= SKILL_MAX) return 0u;
    if (!party_skill_is_magic_local(picked)) return 0u;

    *magic_id_out = picked;
    if (category == SPARK_CAT_MAGIC_FIRE)         member->learned_magic_flags |= PARTY_MAGIC_FLAG_FIRE;
    else if (category == SPARK_CAT_MAGIC_ICE)     member->learned_magic_flags |= PARTY_MAGIC_FLAG_ICE;
    else if (category == SPARK_CAT_MAGIC_THUNDER) member->learned_magic_flags |= PARTY_MAGIC_FLAG_THUNDER;
    else if (category == SPARK_CAT_MAGIC_LIGHT)   member->learned_magic_flags |= PARTY_MAGIC_FLAG_LIGHT;
    else if (category == SPARK_CAT_MAGIC_DARK)    member->learned_magic_flags |= PARTY_MAGIC_FLAG_DARK;
    else if (category == SPARK_CAT_MAGIC_HEAL)    member->learned_magic_flags |= PARTY_MAGIC_FLAG_HEAL;
    return 1u;
}

UINT8 party_try_spark_magic(UINT8 active_slot, UINT8 random_seed, UINT8 *magic_id_out) BANKED {
    /* Backwards-compatible wrapper: no trigger context, so falls back to no spark. */
    if (magic_id_out != 0) *magic_id_out = SKILL_NONE;
    (void)active_slot; (void)random_seed;
    return 0u;
}

static UINT8 party_growth_roll(UINT8 *seed) BANKED {
    *seed = (UINT8)((*seed * 17u) + 29u);
    return *seed;
}

static void party_post_battle_one_growth(PartyMemberRuntime *member, UINT8 enemy_rank, UINT8 *seed) BANKED {
    UINT8 chance;
    UINT8 roll;
    UINT8 style;
    UINT8 weapon_type;

    if (member == 0) return;
    if (member->hp == 0u) {
        party_add_capped(&member->fatigue, 1u, PARTY_FATIGUE_MAX);
        member->last_action_style = PARTY_ACTION_NONE;
        return;
    }

    if (enemy_rank == 0u) enemy_rank = 1u;
    if (enemy_rank > 5u) enemy_rank = 5u;

    style = member->last_action_style;
    chance = (UINT8)(28u + (UINT8)(enemy_rank * 5u));
    if (member->morale >= 16u) chance = (UINT8)(chance + 5u);
    if (member->focus >= 16u) chance = (UINT8)(chance + 5u);
    if (member->fatigue >= 24u && chance > 10u) chance = (UINT8)(chance - 10u);

    roll = (UINT8)(party_growth_roll(seed) % 100u);
    if (roll < chance) {
        if (style == PARTY_ACTION_DAMAGE) {
            if (member->max_hp < 199u) member->max_hp++;
            if (member->defense < 99u && (party_growth_roll(seed) & 3u) == 0u) member->defense++;
        } else if (style == PARTY_ACTION_HEAL) {
            if (member->heal_power < 99u) member->heal_power++;
            if (member->max_mp < 99u && (party_growth_roll(seed) & 1u) != 0u) member->max_mp++;
        } else if (style == PARTY_ACTION_SKILL) {
            if (member->attack < 99u && (party_growth_roll(seed) & 1u) != 0u) member->attack++;
            if (member->max_hp < 199u && (party_growth_roll(seed) & 3u) == 0u) member->max_hp++;
        } else if (style == PARTY_ACTION_MAGIC) {
            if (member->skill_power < 99u) member->skill_power++;
            if (member->magic_mastery < PARTY_MASTERY_MAX) member->magic_mastery++;
            if (member->max_mp < 99u && (party_growth_roll(seed) & 1u) != 0u) member->max_mp++;
        } else if (style == PARTY_ACTION_ATTACK) {
            if (member->attack < 99u) member->attack++;
            if (member->agility < 99u && (party_growth_roll(seed) & 3u) == 0u) member->agility++;
        } else {
            if (member->max_hp < 199u) member->max_hp++;
        }
    }

    weapon_type = party_equipped_weapon_type(member);
    if (style == PARTY_ACTION_ATTACK && weapon_type < PARTY_WEAPON_COUNT && member->weapon_mastery[weapon_type] < PARTY_MASTERY_MAX) {
        if ((party_growth_roll(seed) & 1u) != 0u) {
            party_gain_mastery(member, PARTY_TECH_FLAG_NONE);
        }
    }

    if (member->adventure_sense < PARTY_SENSE_MAX && (party_growth_roll(seed) % 100u) < (UINT8)(12u + enemy_rank)) {
        member->adventure_sense++;
    }

    if (member->fatigue > 0u && (party_growth_roll(seed) & 1u) != 0u) member->fatigue--;
    if (member->morale > 0u && member->morale < PARTY_MORALE_MAX) member->morale++;
    member->last_action_style = PARTY_ACTION_NONE;
}

void party_after_battle_growth(UINT8 enemy_rank, UINT8 random_seed) BANKED {
    UINT8 i;
    PartyMemberRuntime *member;

    for (i = 0u; i < PARTY_ACTIVE_COUNT; i++) {
        member = party_get_active_member(i);
        party_post_battle_one_growth(member, enemy_rank, &random_seed);
    }
}


UINT16 party_battle_op(UINT8 op, UINT8 active_slot, UINT16 value) BANKED {
    UINT16 after;
    PartyMemberRuntime *member;

    member = party_get_active_member(active_slot);
    if (member == 0) return 0u;

    if (op == PARTY_OP_TRY_CONSUME_MP) {
        if ((member->learned_tech_flags & PARTY_TECH_FLAG_RANK1) && value > 0u) value--;
        if ((member->focus >= 20u) && value > 0u) value--;
        if (member->mp < value) return 0u;
        member->mp = (UINT16)(member->mp - value);
        party_gain_mastery(member, PARTY_TECH_FLAG_SKILL);
        if (member->focus >= 16u) member->learned_tech_flags |= PARTY_TECH_FLAG_FOCUS;
        party_note_action(member, PARTY_ACTION_SKILL);
        return 1u;
    }

    if (op == PARTY_OP_NOTE_MAGIC) {
        if (member->magic_mastery < PARTY_MASTERY_MAX) member->magic_mastery++;
        party_note_action(member, PARTY_ACTION_MAGIC);
        return 1u;
    }

    if (op == PARTY_OP_NOTE_ATTACK) {
        party_gain_mastery(member, PARTY_TECH_FLAG_NONE);
        party_note_action(member, PARTY_ACTION_ATTACK);
        if (member->focus < PARTY_FOCUS_MAX && (member->weapon_mastery[party_equipped_weapon_type(member)] & 3u) == 0u) {
            member->focus++;
        }
        return 1u;
    }

    if (op == PARTY_OP_HEAL_ACTIVE) {
        if (member->hp == 0u) return member->hp;

        value = (UINT16)(value + (party_mastery_bonus(member) >> 1));
        value = (UINT16)(value + party_focus_bonus(member));
        if (member->race_type == PARTY_RACE_MUTANT) value++;
        if (member->adventure_sense >= 32u) value++;
        after = (UINT16)(member->hp + value);
        if (after > member->max_hp || after < member->hp) {
            after = member->max_hp;
        }
        member->hp = after;
        member->status_flags &= (UINT8)~(PARTY_STATUS_SLEEP | PARTY_STATUS_STUN | PARTY_STATUS_DOWN | PARTY_STATUS_TIRED);
        if (member->fatigue > 1u) member->fatigue = (UINT8)(member->fatigue - 2u);
        else member->fatigue = 0u;
        party_gain_mastery(member, PARTY_TECH_FLAG_HEAL);
        party_note_action(member, PARTY_ACTION_HEAL);
        return member->hp;
    }

    return 0u;
}

UINT16 party_heal_active(UINT8 active_slot, UINT16 amount) BANKED {
    UINT16 after;
    PartyMemberRuntime *member;

    member = party_get_active_member(active_slot);
    if (member == 0) return 0u;
    if (member->hp == 0u) return member->hp;

    after = (UINT16)(member->hp + amount);
    if (after > member->max_hp || after < member->hp) {
        after = member->max_hp;
    }
    member->hp = after;
    member->status_flags &= (UINT8)~(PARTY_STATUS_SLEEP | PARTY_STATUS_STUN | PARTY_STATUS_DOWN | PARTY_STATUS_TIRED);
    if (member->fatigue > 1u) member->fatigue = (UINT8)(member->fatigue - 2u);
    else member->fatigue = 0u;
    return member->hp;
}

void party_heal_all_active(void) BANKED {
    UINT8 i;
    PartyMemberRuntime *member;

    for (i = 0u; i < PARTY_ACTIVE_COUNT; i++) {
        member = party_get_active_member(i);
        if (member == 0) continue;
        member->hp = member->max_hp;
        member->mp = member->max_mp;
        member->status_flags &= (UINT8)~(PARTY_STATUS_POISON | PARTY_STATUS_SLEEP | PARTY_STATUS_STUN | PARTY_STATUS_DOWN | PARTY_STATUS_TIRED);
        if (member->fatigue > 2u) member->fatigue = (UINT8)(member->fatigue - 3u);
        else member->fatigue = 0u;
    }
}



UINT8 party_swap_active_with_reserve(UINT8 active_slot, UINT8 reserve_member_id) BANKED {
    UINT8 i;

    if (active_slot >= PARTY_ACTIVE_COUNT) return 0u;
    if (reserve_member_id >= PARTY_ROSTER_COUNT) return 0u;

    for (i = 0u; i < PARTY_ACTIVE_COUNT; i++) {
        if (party_active_slots[i] == reserve_member_id) return 0u;
    }

    party_active_slots[active_slot] = reserve_member_id;
    return 1u;
}


static void party_ui_clear(void) BANKED {
    ui_icons_load();
    jp_bkg_clear_area(0u, 0u, 20u, 18u);
    jp_draw_bkg_frame(0u, 0u, 20u, 18u);
}

static void party_put_field_text(UINT8 x, UINT8 y, UINT8 w, const char *text) BANKED {
    jp_bkg_clear_area(x, y, w, 1u);
    jp_put_bkg_text(x, y, text);
}

static void party_u8_to_dec(UINT8 value, char *out) BANKED {
    UINT8 i;
    UINT8 tens;

    i = 0u;
    if (value >= 100u) {
        out[i++] = (char)('0' + (value / 100u));
        value = (UINT8)(value % 100u);
        out[i++] = (char)('0' + (value / 10u));
    } else if (value >= 10u) {
        tens = (UINT8)(value / 10u);
        out[i++] = (char)('0' + tens);
    }
    out[i++] = (char)('0' + (value % 10u));
    out[i] = '\0';
}

static void party_u16_to_dec3(UINT16 value, char *out) BANKED {
    UINT8 i;
    UINT8 hundreds;
    UINT8 tens;

    if (value > 999u) value = 999u;
    i = 0u;
    hundreds = (UINT8)(value / 100u);
    tens = (UINT8)((value / 10u) % 10u);
    if (hundreds != 0u) {
        out[i++] = (char)('0' + hundreds);
        out[i++] = (char)('0' + tens);
    } else if (tens != 0u) {
        out[i++] = (char)('0' + tens);
    }
    out[i++] = (char)('0' + (UINT8)(value % 10u));
    out[i] = '\0';
}

static void party_put_u8(UINT8 x, UINT8 y, UINT8 value) BANKED {
    char buf[4];
    party_u8_to_dec(value, buf);
    jp_put_bkg_text(x, y, buf);
}

#define PARTY_REPEAT_DELAY 12u
#define PARTY_REPEAT_RATE   4u
#define PARTY_STATUS_ICON_TILE_BASE 32u
#define PARTY_STATUS_ICON_SPRITE_BASE 32u
#define PARTY_STATUS_PAGE_MAX 10u
#define PARTY_EQUIP_POPUP_ROWS 6u
#define PARTY_ITEM_EFFECT_NONE 0u
#define PARTY_ITEM_EFFECT_HP   1u
#define PARTY_ITEM_EFFECT_MP   2u
#define PARTY_ITEM_EFFECT_UP   3u
#define PARTY_ITEM_EFFECT_REV  4u

static UINT8 party_last_item_effect_amount;
static UINT8 party_last_item_effect_kind;


static UINT8 party_wait_menu_keys(UINT8 mask) BANKED {
    static UINT8 last_keys;
    static UINT8 repeat_count;
    UINT8 keys;
    UINT8 pressed;
    UINT8 dirs;

    while (1) {
        keys = (UINT8)(joypad() & mask);
        pressed = (UINT8)(keys & (UINT8)~last_keys);
        if (pressed & (UINT8)(J_A | J_B | J_START)) {
            last_keys = keys;
            repeat_count = 0u;
            return (UINT8)(pressed & (UINT8)(J_A | J_B | J_START));
        }
        dirs = (UINT8)(keys & (UINT8)(J_UP | J_DOWN | J_LEFT | J_RIGHT));
        if (dirs != 0u) {
            if (dirs != (UINT8)(last_keys & (UINT8)(J_UP | J_DOWN | J_LEFT | J_RIGHT))) {
                last_keys = keys;
                repeat_count = 0u;
                return dirs;
            }
            if (repeat_count < PARTY_REPEAT_DELAY) repeat_count++;
            else {
                repeat_count = (UINT8)(PARTY_REPEAT_DELAY - PARTY_REPEAT_RATE);
                last_keys = keys;
                return dirs;
            }
        } else {
            repeat_count = 0u;
        }
        last_keys = keys;
        audio_wait_vbl();
    }
}

static void party_hide_all_oam_sprites(void) BANKED {
    UINT8 i;
    for (i = 0u; i < 40u; i++) {
        move_sprite(i, 0u, 0u);
    }
}

static void party_status_hide_sprite(void) BANKED {
    move_sprite(PARTY_STATUS_ICON_SPRITE_BASE + 0u, 0u, 0u);
    move_sprite(PARTY_STATUS_ICON_SPRITE_BASE + 1u, 0u, 0u);
    move_sprite(PARTY_STATUS_ICON_SPRITE_BASE + 2u, 0u, 0u);
    move_sprite(PARTY_STATUS_ICON_SPRITE_BASE + 3u, 0u, 0u);
}

static void party_status_show_sprite(PartyMemberRuntime *member) BANKED {
    UINT8 tile;
    if (member == 0) return;
    SPRITES_8x16;
    set_banked_sprite_data(PARTY_STATUS_ICON_TILE_BASE, 12u, battle_party_display_tiles, BANK(sprite_data_bank));
    tile = (UINT8)(PARTY_STATUS_ICON_TILE_BASE + member->sprite_tile_offset);
    set_sprite_tile(PARTY_STATUS_ICON_SPRITE_BASE + 0u, tile + 0u);
    set_sprite_tile(PARTY_STATUS_ICON_SPRITE_BASE + 1u, tile + 2u);
    move_sprite(PARTY_STATUS_ICON_SPRITE_BASE + 0u, 144u, 48u);
    move_sprite(PARTY_STATUS_ICON_SPRITE_BASE + 1u, 152u, 48u);
    move_sprite(PARTY_STATUS_ICON_SPRITE_BASE + 2u, 0u, 0u);
    move_sprite(PARTY_STATUS_ICON_SPRITE_BASE + 3u, 0u, 0u);
    SHOW_SPRITES;
}

static void party_draw_page_arrows(UINT8 page, UINT8 page_count) BANKED {
    if (page > 0u) jp_put_bkg_text(18u, 2u, "▲");
    else jp_put_bkg_text(18u, 2u, " ");
    if ((UINT8)(page + 1u) < page_count) jp_put_bkg_text(18u, 14u, "▼");
    else jp_put_bkg_text(18u, 14u, " ");
}

static void party_put_mastery_icon_value(UINT8 x, UINT8 y, UINT8 icon, UINT8 value) BANKED {
    ui_put_icon(x, y, icon);
    party_put_u8((UINT8)(x + 2u), y, value);
}

static void party_put_u16(UINT8 x, UINT8 y, UINT16 value) BANKED {
    char buf[4];
    party_u16_to_dec3(value, buf);
    jp_put_bkg_text(x, y, buf);
}

UINT8 party_use_field_item_on_active(UINT8 item_id, UINT8 active_slot) BANKED {
    PartyMemberRuntime *member;

    party_last_item_effect_amount = 0u;
    party_last_item_effect_kind = PARTY_ITEM_EFFECT_NONE;

    member = party_get_active_member(active_slot);
    if (member == 0) return 0u;

    return party_item_runtime_apply(
        item_id,
        &member->hp, &member->max_hp,
        &member->mp, &member->max_mp,
        &member->status_flags,
        &member->defense,
        &member->attack,
        &member->skill_power,
        &member->heal_power,
        &member->agility,
        &member->focus,
        &member->morale,
        &party_last_item_effect_amount,
        &party_last_item_effect_kind
    );
}

UINT8 party_get_last_item_effect_amount(void) BANKED {
    return party_last_item_effect_amount;
}

UINT8 party_get_last_item_effect_kind(void) BANKED {
    return party_last_item_effect_kind;
}



static UINT8 party_count_learned_by_mode(PartyMemberRuntime *member, UINT8 magic_mode) BANKED {
    UINT8 i;
    UINT8 sid;
    UINT8 count;

    if (member == 0) return 0u;
    count = 0u;
    for (i = 0u; i < PLAYER_SKILL_SLOT_COUNT; i++) {
        sid = member->learned_skills[i];
        if (sid == SKILL_NONE) continue;
        if (party_skill_is_magic_local(sid) != magic_mode) continue;
        count++;
    }
    return count;
}

static UINT8 party_status_page_count(PartyMemberRuntime *member) BANKED {
    UINT8 tech_count;
    UINT8 magic_count;
    UINT8 pages;

    pages = 2u; /* base + mastery */
    tech_count = party_count_learned_by_mode(member, 0u);
    magic_count = party_count_learned_by_mode(member, 1u);

    if (tech_count != 0u) pages = (UINT8)(pages + (UINT8)((tech_count + 7u) >> 3));
    if (magic_count != 0u) pages = (UINT8)(pages + (UINT8)((magic_count + 7u) >> 3));
    if (pages > PARTY_STATUS_PAGE_MAX) pages = PARTY_STATUS_PAGE_MAX;
    return pages;
}

static void party_draw_status_skill_names(PartyMemberRuntime *member, UINT8 page) BANKED {
    UINT8 i;
    UINT8 sid;
    UINT8 seen;
    UINT8 start;
    UINT8 row;
    UINT8 magic_mode;
    UINT8 tech_pages;
    UINT8 tech_count;

    if (member == 0) return;

    tech_count = party_count_learned_by_mode(member, 0u);
    tech_pages = (tech_count == 0u) ? 0u : (UINT8)((tech_count + 7u) >> 3);
    if (page < (UINT8)(2u + tech_pages)) {
        magic_mode = 0u;
        start = (UINT8)((page - 2u) * 8u);
        jp_put_bkg_text(1u, 4u, "とくぎ一覧");
        party_put_u8(12u, 4u, (UINT8)(page - 1u));
    } else {
        magic_mode = 1u;
        start = (UINT8)((page - 2u - tech_pages) * 8u);
        jp_put_bkg_text(1u, 4u, "まほう一覧");
        party_put_u8(12u, 4u, (UINT8)(page - 1u - tech_pages));
    }

    seen = 0u;
    row = 0u;
    for (i = 0u; i < PLAYER_SKILL_SLOT_COUNT; i++) {
        sid = member->learned_skills[i];
        if (sid == SKILL_NONE) continue;
        if (party_skill_is_magic_local(sid) != magic_mode) continue;
        if (seen >= start && row < 8u) {
            jp_put_bkg_text(2u, (UINT8)(5u + row), "-");
            battle_skill_runtime_put_name(4u, (UINT8)(5u + row), sid);
            row++;
        }
        seen++;
    }
    if (seen == 0u) {
        jp_put_bkg_text(2u, 6u, "まだ ありません");
    }
}

static PartyBattleFighter party_status_cached_fighter;
static UINT8 party_status_cache_valid;
static UINT8 party_status_cache_slot;

#ifndef VBK_TILES
#define VBK_TILES 0u
#endif
#ifndef VBK_ATTRIBUTES
#define VBK_ATTRIBUTES 1u
#endif
#define PARTY_STATUS_SCREEN_CACHE_TILES ((UINT16)JP_BKG_BUFFER_W * (UINT16)JP_BKG_BUFFER_H)
static UINT8 party_status_screen_cache[JP_BKG_BUFFER_W * JP_BKG_BUFFER_H];
static UINT8 party_status_screen_cache_valid;
static UINT8 party_status_screen_cache_slot;
static UINT8 party_status_screen_cache_page;
static UINT8 party_status_attr_row[20u];

static void party_status_attr_rect0(UINT8 x, UINT8 y, UINT8 w, UINT8 h);
static void party_status_invalidate_screen_cache(void);
static void party_status_build_screen_cache(UINT8 active_slot, UINT8 page);

void party_status_precache_initial(void) BANKED {
    /* rpg266: lightweight only. Hidden Japanese pre-rendering can evict the
     * visible menu glyph tiles, so avoid building a tilemap while another
     * screen is shown. */
    ui_icons_load();
    party_get_active_fighter(0u, &party_status_cached_fighter);
    party_status_cache_slot = 0u;
    party_status_cache_valid = 1u;
    party_status_invalidate_screen_cache();
}

static void party_status_attr_rect0(UINT8 x, UINT8 y, UINT8 w, UINT8 h) {
    UINT8 i;
    UINT8 yy;
    if (w == 0u || h == 0u) return;
    if (w > 20u) w = 20u;
    for (i = 0u; i < w; i++) party_status_attr_row[i] = 0u;
    VBK_REG = VBK_ATTRIBUTES;
    for (yy = 0u; yy < h; yy++) {
        set_bkg_tiles(x, (UINT8)(y + yy), w, 1u, party_status_attr_row);
    }
    VBK_REG = VBK_TILES;
}

static void party_status_invalidate_screen_cache(void) {
    party_status_screen_cache_valid = 0u;
}

static void party_status_copy_backbuffer_to_cache(void) {
    UINT16 i;
    for (i = 0u; i < PARTY_STATUS_SCREEN_CACHE_TILES; i++) {
        party_status_screen_cache[i] = jp_bkg_backbuffer[i];
    }
}

static void party_status_render_to_backbuffer(UINT8 active_slot, UINT8 page, UINT8 oam_enabled) {
    PartyBattleFighter f;
    PartyMemberRuntime *member;
    UINT8 page_count;

    jp_bkg_buffer_begin();
    if (party_status_cache_valid != 0u && party_status_cache_slot == active_slot) {
        f = party_status_cached_fighter;
    } else {
        party_get_active_fighter(active_slot, &f);
    }
    party_status_cache_valid = 0u;
    member = party_get_active_member(active_slot);
    page_count = party_status_page_count(member);
    if (page >= page_count) page = (UINT8)(page_count - 1u);

    if (oam_enabled != 0u) party_hide_all_oam_sprites();
    party_ui_clear();
    jp_draw_bkg_frame(0u, 0u, 20u, 15u);
    jp_draw_bkg_frame(0u, 15u, 20u, 3u);
    jp_put_bkg_text(1u, 1u, "つよさ");
    jp_put_bkg_text(13u, 1u, "< >");
    party_draw_page_arrows(page, page_count);
    party_put_field_text(1u, 2u, 10u, f.name);

    if (page == 0u) {
        /* rpg649: show the character sprite only after the BG parameter page
         * has been committed, so it does not appear earlier than the numbers.
         */
        jp_put_bkg_text(1u, 3u, "HP"); party_put_u16(6u, 3u, f.hp); jp_put_bkg_text(9u, 3u, "/"); party_put_u16(11u, 3u, f.max_hp);
        jp_put_bkg_text(1u, 4u, "MP"); party_put_u16(6u, 4u, f.mp); jp_put_bkg_text(9u, 4u, "/"); party_put_u16(11u, 4u, f.max_mp);
        jp_put_bkg_text(1u, 5u, "ちから"); party_put_u8(12u, 5u, f.attack);
        jp_put_bkg_text(1u, 6u, "まもり"); party_put_u8(12u, 6u, f.defense);
        jp_put_bkg_text(1u, 7u, "まりょく"); party_put_u8(12u, 7u, f.skill_power);
        jp_put_bkg_text(1u, 8u, "かいふく"); party_put_u8(12u, 8u, f.heal_power);
        jp_put_bkg_text(1u, 9u, "すばやさ"); party_put_u8(12u, 9u, f.agility);
        if (member != 0) {
            jp_put_bkg_text(1u,10u, "ぶき"); ui_put_icon(6u,10u, ui_icon_tile_for_weapon_type(party_equipped_weapon_type(member))); party_put_field_text(8u,10u, 5u, party_weapon_type_name(party_equipped_weapon_type(member)));
            jp_put_bkg_text(1u,11u, "かん"); party_put_u8(7u,11u, member->adventure_sense);
            jp_put_bkg_text(10u,11u, "せんい"); party_put_u8(17u,11u, member->morale);
            jp_put_bkg_text(1u,12u, "しゅう"); party_put_u8(7u,12u, member->focus);
            jp_put_bkg_text(10u,12u, "ひろう"); party_put_u8(17u,12u, member->fatigue);
        }
    } else if (page == 1u) {
        if (oam_enabled != 0u) party_status_hide_sprite();
        jp_put_bkg_text(1u, 4u, "じゅくれん");
        if (member != 0) {
            party_put_mastery_icon_value(2u, 6u, ui_icon_tile_for_weapon_type(PARTY_WEAPON_SWORD), member->weapon_mastery[PARTY_WEAPON_SWORD]);
            party_put_mastery_icon_value(8u, 6u, ui_icon_tile_for_weapon_type(PARTY_WEAPON_SPEAR), member->weapon_mastery[PARTY_WEAPON_SPEAR]);
            party_put_mastery_icon_value(14u, 6u, ui_icon_tile_for_weapon_type(PARTY_WEAPON_AXE), member->weapon_mastery[PARTY_WEAPON_AXE]);
            party_put_mastery_icon_value(2u, 8u, ui_icon_tile_for_weapon_type(PARTY_WEAPON_STAFF), member->weapon_mastery[PARTY_WEAPON_STAFF]);
            party_put_mastery_icon_value(8u, 8u, ui_icon_tile_for_weapon_type(PARTY_WEAPON_BOW), member->weapon_mastery[PARTY_WEAPON_BOW]);
            party_put_mastery_icon_value(14u, 8u, ui_icon_tile_for_weapon_type(PARTY_WEAPON_GLOVE), member->weapon_mastery[PARTY_WEAPON_GLOVE]);
            party_put_mastery_icon_value(2u, 10u, ui_icon_tile_for_weapon_type(PARTY_WEAPON_TOOL), member->weapon_mastery[PARTY_WEAPON_TOOL]);
            party_put_mastery_icon_value(8u, 10u, ui_icon_tile_for_magic_mastery(), member->magic_mastery);
        }
    } else {
        if (oam_enabled != 0u) party_status_hide_sprite();
        party_draw_status_skill_names(member, page);
    }
    jp_put_bkg_text(1u,16u, "< >仲間 上下ページ B戻る");
}

static void party_status_build_screen_cache(UINT8 active_slot, UINT8 page) {
    UINT8 prev_active;
    UINT8 page_count;

    page_count = party_status_page_count(party_get_active_member(active_slot));
    if (page_count == 0u) return;
    if (page >= page_count) page = (UINT8)(page_count - 1u);
    prev_active = jp_bkg_buffer_active;
    party_status_render_to_backbuffer(active_slot, page, 0u);
    party_status_copy_backbuffer_to_cache();
    jp_bkg_buffer_active = prev_active;
    party_status_screen_cache_slot = active_slot;
    party_status_screen_cache_page = page;
    party_status_screen_cache_valid = 1u;
}

static UINT8 party_status_commit_screen_cache(UINT8 active_slot, UINT8 page) {
    PartyMemberRuntime *member;
    if (party_status_screen_cache_valid == 0u) return 0u;
    if (party_status_screen_cache_slot != active_slot || party_status_screen_cache_page != page) return 0u;
    /* rpg276: commit cached parameter page without blanking the LCD.
     * The whole frame is static, so avoiding DISPLAY_OFF keeps status page
     * changes closer to the quiet FF4-style menu feel. */
    set_bkg_tiles(0u, 0u, JP_BKG_BUFFER_W, JP_BKG_BUFFER_H, party_status_screen_cache);
    party_status_attr_rect0(0u, 0u, 20u, 18u);
    party_hide_all_oam_sprites();
    member = party_get_active_member(active_slot);
    if (page == 0u) party_status_show_sprite(member);
    else party_status_hide_sprite();
    return 1u;
}

static void party_status_precache_next_page(UINT8 active_slot, UINT8 page) {
    (void)active_slot;
    (void)page;
    party_status_invalidate_screen_cache();
}

static void party_draw_status_page(UINT8 active_slot, UINT8 page) BANKED {
    if (party_status_commit_screen_cache(active_slot, page) != 0u) {
        party_status_precache_next_page(active_slot, page);
        return;
    }
    party_status_render_to_backbuffer(active_slot, page, 1u);
    jp_bkg_buffer_commit();
    party_status_attr_rect0(0u, 0u, 20u, 18u);
    party_hide_all_oam_sprites();
    if (page == 0u) party_status_show_sprite(party_get_active_member(active_slot));
    else party_status_hide_sprite();
    party_status_precache_next_page(active_slot, page);
}

void party_menu_show_heal_skill_loop(void) BANKED {
    UINT8 keys;
    UINT8 target_slot;
    UINT8 caster_slot;
    UINT8 phase;
    PartyBattleFighter caster;
    PartyBattleFighter target;
    UINT16 amount;

    caster_slot = 0u;
    target_slot = 0u;
    phase = 0u;
    party_ui_clear();
    jp_draw_bkg_frame(0u, 0u, 20u, 18u);

    while (1) {
        if (phase == 0u) {
            party_get_active_fighter(caster_slot, &caster);
            jp_bkg_clear_area(1u, 1u, 18u, 15u);
            jp_put_bkg_text(1u, 1u, "だれの とくぎ");
            jp_put_bkg_text(1u, 3u, ">");
            party_put_field_text(3u, 3u, 8u, caster.name);
            jp_put_bkg_text(1u, 5u, "HP"); party_put_u16(5u, 5u, caster.hp); jp_put_bkg_text(8u,5u,"/"); party_put_u16(10u,5u,caster.max_hp);
            jp_put_bkg_text(1u, 6u, "MP"); party_put_u16(5u, 6u, caster.mp); jp_put_bkg_text(8u,6u,"/"); party_put_u16(10u,6u,caster.max_mp);
            jp_put_bkg_text(1u,16u, "上下 Aつぎ B戻る");
            keys = audio_waitpad(J_UP | J_DOWN | J_A | J_B | J_START);
            audio_waitpadup();
            if (keys & (J_B | J_START)) break;
            if (keys & J_UP) {
                if (caster_slot == 0u) caster_slot = PARTY_ACTIVE_COUNT - 1u;
                else caster_slot--;
            } else if (keys & J_DOWN) {
                caster_slot++;
                if (caster_slot >= PARTY_ACTIVE_COUNT) caster_slot = 0u;
            } else if (keys & J_A) {
                phase = 1u;
            }
        } else if (phase == 1u) {
            party_get_active_fighter(caster_slot, &caster);
            jp_bkg_clear_area(1u, 1u, 18u, 15u);
            jp_put_bkg_text(1u, 1u, "とくぎ一覧");
            jp_put_bkg_text(1u, 3u, ">");
            jp_put_bkg_text(3u, 3u, "かいふく");
            jp_put_bkg_text(1u, 5u, "つかう人");
            party_put_field_text(10u, 5u, 8u, caster.name);
            jp_put_bkg_text(1u, 7u, "MP4 味方HP回復");
            jp_put_bkg_text(1u,16u, "A対象 Bだれの");
            keys = audio_waitpad(J_A | J_B | J_START);
            audio_waitpadup();
            if (keys & J_START) break;
            if (keys & J_B) phase = 0u;
            if (keys & J_A) {
                phase = 2u;
                target_slot = 0u;
            }
        } else {
            party_get_active_fighter(target_slot, &target);
            jp_bkg_clear_area(1u, 1u, 18u, 15u);
            jp_put_bkg_text(1u, 1u, "かいふく 対象");
            jp_put_bkg_text(1u, 3u, ">");
            party_put_field_text(3u, 3u, 8u, target.name);
            jp_put_bkg_text(1u, 5u, "HP"); party_put_u16(5u, 5u, target.hp); jp_put_bkg_text(8u,5u,"/"); party_put_u16(10u,5u,target.max_hp);
            jp_put_bkg_text(1u, 7u, "MP4 で回復");
            jp_put_bkg_text(1u,16u, "上下 A使用 B一覧");

            keys = audio_waitpad(J_UP | J_DOWN | J_A | J_B | J_START);
            audio_waitpadup();
            if (keys & J_UP) {
                if (target_slot == 0u) target_slot = PARTY_ACTIVE_COUNT - 1u;
                else target_slot--;
            } else if (keys & J_DOWN) {
                target_slot++;
                if (target_slot >= PARTY_ACTIVE_COUNT) target_slot = 0u;
            } else if (keys & J_B) {
                phase = 1u;
            } else if (keys & J_START) {
                break;
            } else if (keys & J_A) {
                party_get_active_fighter(caster_slot, &caster);
                if (caster.hp == 0u || caster.mp < 4u || target.hp >= target.max_hp) {
                    jp_bkg_clear_area(1u, 12u, 18u, 1u);
                    jp_put_bkg_text(1u, 12u, "使えません");
                } else {
                    party_battle_op(PARTY_OP_TRY_CONSUME_MP, caster_slot, 4u);
                    amount = (UINT16)((UINT16)caster.heal_power * 2u + 6u);
                    party_heal_active(target_slot, amount);
                    jp_bkg_clear_area(1u, 12u, 18u, 1u);
                    jp_put_bkg_text(1u, 12u, "回復しました");
                }
            }
        }
    }
}


void party_menu_show_status_loop(void) BANKED {
    UINT8 keys;
    UINT8 slot;
    UINT8 page;

    slot = 0u;
    page = 0u;
    if (party_status_cache_valid == 0u) party_status_precache_initial();
    party_draw_status_page(slot, page);
    while (1) {
        keys = party_wait_menu_keys(J_UP | J_DOWN | J_LEFT | J_RIGHT | J_A | J_B | J_START);
        if (keys & J_LEFT) {
            if (slot == 0u) slot = PARTY_ACTIVE_COUNT - 1u;
            else slot--;
            if (page >= party_status_page_count(party_get_active_member(slot))) page = (UINT8)(party_status_page_count(party_get_active_member(slot)) - 1u);
            party_draw_status_page(slot, page);
        } else if (keys & J_RIGHT) {
            slot++;
            if (slot >= PARTY_ACTIVE_COUNT) slot = 0u;
            if (page >= party_status_page_count(party_get_active_member(slot))) page = (UINT8)(party_status_page_count(party_get_active_member(slot)) - 1u);
            party_draw_status_page(slot, page);
        } else if (keys & J_UP) {
            if (page > 0u) { page--; party_draw_status_page(slot, page); }
        } else if (keys & J_DOWN) {
            if ((UINT8)(page + 1u) < party_status_page_count(party_get_active_member(slot))) { page++; party_draw_status_page(slot, page); }
        } else {
            break;
        }
    }
    party_hide_all_oam_sprites();
    HIDE_SPRITES;
}

static UINT8 party_member_slot_item(PartyMemberRuntime *member, UINT8 slot) BANKED {
    if (member == 0) return ITEM_NONE;
    if (slot == PARTY_EQUIP_SLOT_WEAPON) return member->weapon_id;
    if (slot == PARTY_EQUIP_SLOT_ARMOR) return member->armor_id;
    return member->accessory_id;
}

static void party_member_set_slot_item(PartyMemberRuntime *member, UINT8 slot, UINT8 item_id) BANKED {
    if (member == 0) return;
    if (slot == PARTY_EQUIP_SLOT_WEAPON) member->weapon_id = item_id;
    else if (slot == PARTY_EQUIP_SLOT_ARMOR) member->armor_id = item_id;
    else member->accessory_id = item_id;
    member->weapon_type = party_equipped_weapon_type(member);
}

/* rpg252:
 * Equipment screen moved out of party_runtime.c to equip_runtime.c.
 * These small bridge APIs keep party data private while trimming Bank7.
 */
UINT8 party_equip_get_slot_item(UINT8 active_slot, UINT8 slot) BANKED {
    return party_member_slot_item(party_get_active_member(active_slot), slot);
}

void party_equip_put_active_name(UINT8 x, UINT8 y, UINT8 width, UINT8 active_slot) BANKED {
    PartyMemberRuntime *member;
    member = party_get_active_member(active_slot);
    if (member == 0) {
        party_put_field_text(x, y, width, "なし");
        return;
    }
    party_put_field_text(x, y, width, member->name);
}

void party_equip_put_weapon_type_name(UINT8 x, UINT8 y, UINT8 width, UINT8 active_slot) BANKED {
    party_put_field_text(x, y, width, party_weapon_type_name(party_equip_get_weapon_type(active_slot)));
}

UINT8 party_equip_get_current_slot_attack_value(UINT8 active_slot, UINT8 slot) BANKED {
    PartyMemberRuntime *member;
    UINT8 item_id;

    member = party_get_active_member(active_slot);
    if (member == 0) return 0u;
    item_id = party_member_slot_item(member, slot);
    if (slot == PARTY_EQUIP_SLOT_WEAPON) return party_equipment_data_attack(item_id);
    return party_equipment_attack(member);
}

UINT8 party_equip_get_current_slot_defense_value(UINT8 active_slot, UINT8 slot) BANKED {
    PartyMemberRuntime *member;
    UINT8 item_id;

    member = party_get_active_member(active_slot);
    if (member == 0) return 0u;
    item_id = party_member_slot_item(member, slot);
    if (slot == PARTY_EQUIP_SLOT_WEAPON) return party_equipment_defense(member);
    return party_equipment_data_defense(item_id);
}

UINT8 party_equip_get_current_slot_weight_value(UINT8 active_slot, UINT8 slot) BANKED {
    PartyMemberRuntime *member;
    UINT8 item_id;

    member = party_get_active_member(active_slot);
    if (member == 0) return 0u;
    item_id = party_member_slot_item(member, slot);
    return party_equipment_data_weight(item_id);
}

UINT8 party_equip_get_weapon_type(UINT8 active_slot) BANKED {
    return party_equipped_weapon_type(party_get_active_member(active_slot));
}

const char *party_equip_get_weapon_type_name(UINT8 active_slot) BANKED {
    return party_weapon_type_name(party_equip_get_weapon_type(active_slot));
}

UINT8 party_equip_get_attack_value(UINT8 active_slot) BANKED {
    return party_equipment_attack(party_get_active_member(active_slot));
}

UINT8 party_equip_get_defense_value(UINT8 active_slot) BANKED {
    return party_equipment_defense(party_get_active_member(active_slot));
}

UINT8 party_equip_get_weight_value(UINT8 active_slot) BANKED {
    return party_equipment_weight(party_get_active_member(active_slot));
}

UINT8 party_equip_build_candidates(UINT8 active_slot, UINT8 slot, UINT8 *out, UINT8 max_count) BANKED {
    PartyMemberRuntime *member;
    member = party_get_active_member(active_slot);
    return party_equipment_build_candidates(party_member_slot_item(member, slot), slot, out, max_count);
}

UINT8 party_equip_apply_choice(UINT8 active_slot, UINT8 slot, UINT8 chosen_item) BANKED {
    UINT8 old_item;
    PartyMemberRuntime *member;

    member = party_get_active_member(active_slot);
    if (member == 0) return 0u;
    old_item = party_member_slot_item(member, slot);
    if (old_item == chosen_item) return 1u;
    if (chosen_item != ITEM_NONE && inventory_has(chosen_item, 1u) == 0u) return 0u;
    if (chosen_item != ITEM_NONE) inventory_remove(chosen_item, 1u);
    if (old_item != ITEM_NONE) inventory_add(old_item, 1u);
    party_member_set_slot_item(member, slot, chosen_item);
    return 1u;
}


void party_save_copy_to(PartySaveState *dst) BANKED {
    UINT8 i;
    PartyMemberRuntime *member;

    if (dst == 0) return;

    for (i = 0u; i < PARTY_ACTIVE_COUNT; i++) {
        member = party_get_active_member(i);
        if (member == 0) {
            dst->active[i].max_hp = 0u;
            dst->active[i].hp = 0u;
            dst->active[i].max_mp = 0u;
            dst->active[i].mp = 0u;
            dst->active[i].attack = 0u;
            dst->active[i].defense = 0u;
            dst->active[i].skill_power = 0u;
            dst->active[i].heal_power = 0u;
            dst->active[i].magic_mastery = 0u;
            dst->active[i].agility = 0u;
            dst->active[i].weapon_id = ITEM_NONE;
            dst->active[i].armor_id = ITEM_NONE;
            dst->active[i].accessory_id = ITEM_NONE;
            dst->active[i].weapon_mastery[0] = 0u;
            dst->active[i].weapon_mastery[1] = 0u;
            dst->active[i].weapon_mastery[2] = 0u;
            dst->active[i].weapon_mastery[3] = 0u;
            dst->active[i].weapon_mastery[4] = 0u;
            dst->active[i].weapon_mastery[5] = 0u;
            dst->active[i].weapon_mastery[6] = 0u;
            dst->active[i].weapon_mastery[7] = 0u;
            { UINT8 ls; for (ls = 0u; ls < PLAYER_SKILL_SLOT_COUNT; ls++) dst->active[i].learned_skills[ls] = SKILL_NONE; }
            dst->active[i].learned_tech_flags = 0u;
            dst->active[i].learned_magic_flags = 0u;
            dst->active[i].morale = 0u;
            dst->active[i].focus = 0u;
            dst->active[i].adventure_sense = 0u;
            dst->active[i].fatigue = 0u;
        } else {
            dst->active[i].max_hp = member->max_hp;
            dst->active[i].hp = member->hp;
            dst->active[i].max_mp = member->max_mp;
            dst->active[i].mp = member->mp;
            dst->active[i].attack = member->attack;
            dst->active[i].defense = member->defense;
            dst->active[i].skill_power = member->skill_power;
            dst->active[i].heal_power = member->heal_power;
            dst->active[i].magic_mastery = member->magic_mastery;
            dst->active[i].agility = member->agility;
            dst->active[i].weapon_id = member->weapon_id;
            dst->active[i].armor_id = member->armor_id;
            dst->active[i].accessory_id = member->accessory_id;
            dst->active[i].weapon_mastery[0] = member->weapon_mastery[0];
            dst->active[i].weapon_mastery[1] = member->weapon_mastery[1];
            dst->active[i].weapon_mastery[2] = member->weapon_mastery[2];
            dst->active[i].weapon_mastery[3] = member->weapon_mastery[3];
            dst->active[i].weapon_mastery[4] = member->weapon_mastery[4];
            dst->active[i].weapon_mastery[5] = member->weapon_mastery[5];
            dst->active[i].weapon_mastery[6] = member->weapon_mastery[6];
            dst->active[i].weapon_mastery[7] = member->weapon_mastery[7];
            { UINT8 ls; for (ls = 0u; ls < PLAYER_SKILL_SLOT_COUNT; ls++) dst->active[i].learned_skills[ls] = member->learned_skills[ls]; }
            dst->active[i].learned_tech_flags = member->learned_tech_flags;
            dst->active[i].learned_magic_flags = member->learned_magic_flags;
            dst->active[i].morale = member->morale;
            dst->active[i].focus = member->focus;
            dst->active[i].adventure_sense = member->adventure_sense;
            dst->active[i].fatigue = member->fatigue;
        }
    }
}

void party_save_copy_from(const PartySaveState *src) BANKED {
    UINT8 i;
    UINT8 w;
    UINT8 mastery;
    PartyMemberRuntime *member;

    if (src == 0) return;

    for (i = 0u; i < PARTY_ACTIVE_COUNT; i++) {
        member = party_get_active_member(i);
        if (member == 0) continue;
        member->max_hp = src->active[i].max_hp;
        member->hp = src->active[i].hp;
        member->max_mp = src->active[i].max_mp;
        member->mp = src->active[i].mp;
        member->attack = src->active[i].attack;
        member->defense = src->active[i].defense;
        member->skill_power = src->active[i].skill_power;
        member->heal_power = src->active[i].heal_power;
        mastery = src->active[i].magic_mastery;
        if (mastery == 0u) mastery = 1u;
        if (mastery > PARTY_MASTERY_MAX) mastery = PARTY_MASTERY_MAX;
        member->magic_mastery = mastery;
        member->agility = src->active[i].agility;
        member->weapon_id = src->active[i].weapon_id;
        member->armor_id = src->active[i].armor_id;
        member->accessory_id = src->active[i].accessory_id;
        for (w = 0u; w < PARTY_WEAPON_COUNT; w++) {
            mastery = src->active[i].weapon_mastery[w];
            if (mastery == 0u) mastery = 1u;
            if (mastery > PARTY_MASTERY_MAX) mastery = PARTY_MASTERY_MAX;
            member->weapon_mastery[w] = mastery;
        }
        { UINT8 ls; for (ls = 0u; ls < PLAYER_SKILL_SLOT_COUNT; ls++) member->learned_skills[ls] = src->active[i].learned_skills[ls]; }
        member->learned_tech_flags = src->active[i].learned_tech_flags;
        member->learned_magic_flags = src->active[i].learned_magic_flags;
        member->morale = src->active[i].morale;
        member->focus = src->active[i].focus;
        member->adventure_sense = src->active[i].adventure_sense;
        member->fatigue = src->active[i].fatigue;
    }
}
