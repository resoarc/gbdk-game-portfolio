#pragma bank 26
#include <gb/gb.h>
#include "party_runtime.h"
#include "item_ids.h"
BANKREF(party_runtime_bank)
static PartySaveState core_state;
static char core_name[] = "PLAYER";
static void zero_member(PartySaveMember *m) BANKED { UINT8 i; m->max_hp=m->hp=m->max_mp=m->mp=0u; m->attack=m->defense=m->skill_power=m->heal_power=m->agility=0u; m->weapon_id=m->armor_id=m->accessory_id=ITEM_NONE; for(i=0u;i<PARTY_WEAPON_COUNT;i++)m->weapon_mastery[i]=0u; m->magic_mastery=m->learned_tech_flags=m->learned_magic_flags=0u; for(i=0u;i<PLAYER_SKILL_SLOT_COUNT;i++)m->learned_skills[i]=SKILL_NONE; m->morale=m->focus=m->adventure_sense=m->fatigue=0u; }
void party_init_roster_defaults(void) BANKED { UINT8 i; for(i=0;i<PARTY_ACTIVE_COUNT;i++) zero_member(&core_state.active[i]); }
void party_prepare_battle_members(UINT16 hp,UINT16 mp,UINT8 a,UINT8 d,UINT8 s,UINT8 h,UINT8 ag) BANKED { party_sync_hero_from_values(hp,hp,mp,mp,a,d,s,h,ag); }
void party_sync_hero_from_values(UINT16 mh,UINT16 hp,UINT16 mm,UINT16 mp,UINT8 a,UINT8 d,UINT8 s,UINT8 h,UINT8 ag) BANKED { PartySaveMember *m=&core_state.active[0]; m->max_hp=mh;m->hp=hp;m->max_mp=mm;m->mp=mp;m->attack=a;m->defense=d;m->skill_power=s;m->heal_power=h;m->agility=ag; }
UINT8 party_get_active_member_id(UINT8 s) BANKED { return s<PARTY_ACTIVE_COUNT?s:0u; }
const char *party_get_active_name(UINT8 s) BANKED { (void)s; return core_name; }
void party_put_active_name_battle(UINT8 s,UINT8 x,UINT8 y) BANKED {(void)s;(void)x;(void)y;}
UINT16 party_get_active_hp(UINT8 s) BANKED { return s<PARTY_ACTIVE_COUNT?core_state.active[s].hp:0u; }
UINT16 party_get_active_mp(UINT8 s) BANKED { return s<PARTY_ACTIVE_COUNT?core_state.active[s].mp:0u; }
void party_get_active_fighter(UINT8 s,PartyBattleFighter *o) BANKED { if(!o)return; o->name=core_name;o->max_hp=o->hp=o->max_mp=o->mp=0;o->attack=o->defense=o->skill_power=o->heal_power=o->magic_mastery=o->agility=0; if(s<PARTY_ACTIVE_COUNT){PartySaveMember*m=&core_state.active[s];o->max_hp=m->max_hp;o->hp=m->hp;o->max_mp=m->max_mp;o->mp=m->mp;o->attack=m->attack;o->defense=m->defense;o->skill_power=m->skill_power;o->heal_power=m->heal_power;o->agility=m->agility;} }
UINT8 party_active_alive_count(void) BANKED { return core_state.active[0].hp?1u:0u; }
UINT8 party_choose_random_alive_active_slot(UINT8 r) BANKED {(void)r;return 0u;}
void party_damage_active(UINT8 s,UINT16 d) BANKED { if(s<PARTY_ACTIVE_COUNT){UINT16 h=core_state.active[s].hp;core_state.active[s].hp=(d>=h)?0u:h-d;} }
UINT16 party_battle_op(UINT8 o,UINT8 s,UINT16 v) BANKED {(void)o;(void)s;(void)v;return 0u;}
UINT16 party_heal_active(UINT8 s,UINT16 a) BANKED { if(s>=PARTY_ACTIVE_COUNT)return 0u; PartySaveMember*m=&core_state.active[s]; UINT16 old=m->hp; UINT16 n=old+a; if(n<m->max_hp && n>=old)m->hp=n; else m->hp=m->max_hp; return m->hp-old; }
void party_heal_all_active(void) BANKED {UINT8 i;for(i=0;i<PARTY_ACTIVE_COUNT;i++)core_state.active[i].hp=core_state.active[i].max_hp;}
void party_menu_show_heal_skill_loop(void) BANKED {}
void party_after_battle_growth(UINT8 a,UINT8 b) BANKED {(void)a;(void)b;}
#define RET0_3(name,t1,t2,t3) UINT8 name(t1 a,t2 b,t3 c) BANKED {(void)a;(void)b;if(c)*c=0u;return 0u;}
RET0_3(party_try_spark_skill,UINT8,UINT8,UINT8*)
UINT8 party_try_spark_skill_from(UINT8 a,UINT8 b,UINT8 c,UINT8*d) BANKED {(void)a;(void)b;(void)c;if(d)*d=0;return 0;}
RET0_3(party_try_spark_magic,UINT8,UINT8,UINT8*)
UINT8 party_try_spark_magic_from(UINT8 a,UINT8 b,UINT8 c,UINT8*d) BANKED {(void)a;(void)b;(void)c;if(d)*d=0;return 0;}
UINT8 party_get_learned_skill_count(UINT8 a,UINT8 b) BANKED {(void)a;(void)b;return 0;} UINT8 party_get_learned_skill_at(UINT8 a,UINT8 b,UINT8 c) BANKED {(void)a;(void)b;(void)c;return 0;} UINT8 party_has_learned_skill(UINT8 a,UINT8 b) BANKED {(void)a;(void)b;return 0;} UINT8 party_add_learned_skill(UINT8 a,UINT8 b) BANKED {(void)a;(void)b;return 0;}
UINT8 party_swap_active_with_reserve(UINT8 a,UINT8 b) BANKED {(void)a;(void)b;return 0;} void party_status_precache_initial(void) BANKED {} void party_menu_show_status_loop(void) BANKED {}
/* Equipment metadata/name APIs are owned by party_equipment_runtime[_stub].c.
 * Party Core deliberately does not define them, preventing duplicate public ABI
 * symbols when FEATURE_PARTY_RPG=0 and FEATURE_EQUIPMENT=0 are combined. */
UINT8 party_equip_get_slot_item(UINT8 a,UINT8 b) BANKED {(void)a;(void)b;return ITEM_NONE;}
void party_equip_put_active_name(UINT8 a,UINT8 b,UINT8 c,UINT8 d) BANKED {(void)a;(void)b;(void)c;(void)d;}
void party_equip_put_weapon_type_name(UINT8 a,UINT8 b,UINT8 c,UINT8 d) BANKED {(void)a;(void)b;(void)c;(void)d;}
#define Z1(n) UINT8 n(UINT8 a) BANKED {(void)a;return 0u;}
#define Z2(n) UINT8 n(UINT8 a,UINT8 b) BANKED {(void)a;(void)b;return 0u;}
Z2(party_equip_get_current_slot_attack_value) Z2(party_equip_get_current_slot_defense_value) Z2(party_equip_get_current_slot_weight_value) Z1(party_equip_get_weapon_type)
const char*party_equip_get_weapon_type_name(UINT8 a) BANKED {(void)a;return core_name;} Z1(party_equip_get_attack_value) Z1(party_equip_get_defense_value) Z1(party_equip_get_weight_value)
UINT8 party_equip_build_candidates(UINT8 a,UINT8 b,UINT8*c,UINT8 d) BANKED {(void)a;(void)b;(void)c;(void)d;return 0;} UINT8 party_equip_apply_choice(UINT8 a,UINT8 b,UINT8 c) BANKED {(void)a;(void)b;(void)c;return 0;} Z2(party_use_field_item_on_active) UINT8 party_get_last_item_effect_amount(void) BANKED{return 0;} UINT8 party_get_last_item_effect_kind(void) BANKED{return 0;} UINT8 party_debug_no_encounter_accessory_equipped(void) BANKED{return 0;} UINT8 party_debug_escape_accessory_equipped(void) BANKED{return 0;}
void party_save_copy_to(PartySaveState *d) BANKED {UINT8 i;if(!d)return;for(i=0;i<PARTY_ACTIVE_COUNT;i++)d->active[i]=core_state.active[i];} void party_save_copy_from(const PartySaveState*s) BANKED {UINT8 i;if(!s)return;for(i=0;i<PARTY_ACTIVE_COUNT;i++)core_state.active[i]=s->active[i];}
