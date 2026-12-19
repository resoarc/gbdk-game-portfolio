#pragma bank 17

#include <gb/gb.h>
#include "event_script_runtime.h"
#include "field_feature_runtime.h"
#include "messages.h"
#include "audio.h"
#include "inventory.h"
#include "battle_data.h"
#include "shop_runtime.h"
#include "save_runtime.h"
#include "save_bridge_runtime.h"

BANKREF(event_script_runtime_bank)

#define EVENT_SCRIPT_MAX_STEPS 32u

typedef struct EventScriptCmd {
    UINT8 op;
    UINT8 a;
    UINT8 b;
    UINT8 c;
    UINT8 d;
    UINT8 e;
    UINT8 f;
    UINT8 g;
} EventScriptCmd;

void change_area_marker(UINT8 before_msg, UINT8 area, UINT8 music, UINT8 tx, UINT8 ty, UINT8 dir, UINT8 after_msg);
void begin_special_battle_marker(UINT8 special_area);
extern UINT8 event_flags[];
UINT8 event_editor_flags[EVENT_EDITOR_FLAG_COUNT];
extern SaveSnapshot save_snapshot_work;

UINT8 event_script_flag_get(UINT8 flag_id) BANKED {
    if (flag_id < SAVE_EVENT_FLAG_COUNT) return event_flags[flag_id] ? 1u : 0u;
    if (flag_id >= EVENT_EDITOR_FLAG_BASE) {
        flag_id = (UINT8)(flag_id - EVENT_EDITOR_FLAG_BASE);
        if (flag_id < EVENT_EDITOR_FLAG_COUNT) return event_editor_flags[flag_id] ? 1u : 0u;
    }
    return 0u;
}

void event_script_flag_set(UINT8 flag_id, UINT8 value) BANKED {
    if (flag_id < SAVE_EVENT_FLAG_COUNT) {
        event_flags[flag_id] = value ? 1u : 0u;
        return;
    }
    if (flag_id >= EVENT_EDITOR_FLAG_BASE) {
        flag_id = (UINT8)(flag_id - EVENT_EDITOR_FLAG_BASE);
        if (flag_id < EVENT_EDITOR_FLAG_COUNT) event_editor_flags[flag_id] = value ? 1u : 0u;
    }
}


/* EVENT_SCRIPT_TABLE_BEGIN */
static const EventScriptCmd event_script0[] = {
    { EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK0, 0u, 0u, 0u, 0u, 0u, 0u },
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script1[] = {
    { EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK1, 0u, 0u, 0u, 0u, 0u, 0u },
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script2[] = {
    { EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK2, 0u, 0u, 0u, 0u, 0u, 0u },
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script3[] = {
    { EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK3, 0u, 0u, 0u, 0u, 0u, 0u },
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script4[] = {
    { EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK4, 0u, 0u, 0u, 0u, 0u, 0u },
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script5[] = {
    { EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK5, 0u, 0u, 0u, 0u, 0u, 0u },
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script6[] = {
    { EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK6, 0u, 0u, 0u, 0u, 0u, 0u },
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script7[] = {
    { EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK7, 0u, 0u, 0u, 0u, 0u, 0u },
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script8[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script9[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script10[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script11[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script12[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script13[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script14[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script15[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script16[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script17[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script18[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script19[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script20[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script21[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script22[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script23[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script24[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script25[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script26[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script27[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script28[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script29[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script30[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script31[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script32[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script33[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script34[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script35[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script36[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script37[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script38[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script39[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script40[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script41[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script42[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script43[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script44[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script45[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script46[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script47[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script48[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script49[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script50[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script51[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script52[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script53[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script54[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script55[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script56[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script57[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script58[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script59[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script60[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script61[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script62[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};
static const EventScriptCmd event_script63[] = {
    { EVSCRIPT_OP_END, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
};

static const EventScriptCmd * const event_script_table[MAP_EVENT_SCRIPT_COUNT] = {
    event_script0, event_script1, event_script2, event_script3,
    event_script4, event_script5, event_script6, event_script7,
    event_script8, event_script9, event_script10, event_script11,
    event_script12, event_script13, event_script14, event_script15,
    event_script16, event_script17, event_script18, event_script19,
    event_script20, event_script21, event_script22, event_script23,
    event_script24, event_script25, event_script26, event_script27,
    event_script28, event_script29, event_script30, event_script31,
    event_script32, event_script33, event_script34, event_script35,
    event_script36, event_script37, event_script38, event_script39,
    event_script40, event_script41, event_script42, event_script43,
    event_script44, event_script45, event_script46, event_script47,
    event_script48, event_script49, event_script50, event_script51,
    event_script52, event_script53, event_script54, event_script55,
    event_script56, event_script57, event_script58, event_script59,
    event_script60, event_script61, event_script62, event_script63
};
/* EVENT_SCRIPT_TABLE_END */

static UINT8 event_script_slot_for_event(UINT8 event_id) BANKED {
    if (event_id >= MAP_EVENT_SCRIPT0 && event_id <= MAP_EVENT_SCRIPT15) {
        return (UINT8)(event_id - MAP_EVENT_SCRIPT0);
    }
    return 0xFFu;
}

UINT8 event_script_runtime_run(UINT8 event_id, UINT8 current_area) BANKED {
    UINT8 slot;
    UINT8 ip;
    UINT8 action;
    const EventScriptCmd *script;
    const EventScriptCmd *cmd;

    (void)current_area;

    slot = event_script_slot_for_event(event_id);
    if (slot >= MAP_EVENT_SCRIPT_COUNT) return MAP_EVENT_ACTION_NONE;

    script = event_script_table[slot];
    ip = 0u;
    action = MAP_EVENT_ACTION_HANDLED;

    while (ip < EVENT_SCRIPT_MAX_STEPS) {
        cmd = &script[ip];
        switch (cmd->op) {
            case EVSCRIPT_OP_END:
                return action;

            case EVSCRIPT_OP_MESSAGE:
                message_show(cmd->a);
                break;

            case EVSCRIPT_OP_SET_FLAG:
                event_script_flag_set(cmd->a, 1u);
                break;

            case EVSCRIPT_OP_CLEAR_FLAG:
                event_script_flag_set(cmd->a, 0u);
                break;

            case EVSCRIPT_OP_IF_FLAG_GOTO:
                if (event_script_flag_get(cmd->a)) {
                    ip = cmd->b;
                    continue;
                }
                break;

            case EVSCRIPT_OP_GIVE_ITEM:
                if (cmd->a != ITEM_NONE && cmd->b != 0u) inventory_add(cmd->a, cmd->b);
                break;

            case EVSCRIPT_OP_GIVE_MONEY:
                inventory_add_money((UINT16)cmd->a | ((UINT16)cmd->b << 8));
                break;

            case EVSCRIPT_OP_TAKE_ITEM:
                if (cmd->a != ITEM_NONE && cmd->b != 0u) inventory_remove(cmd->a, cmd->b);
                break;

            case EVSCRIPT_OP_IF_NOT_FLAG_GOTO:
                if (!event_script_flag_get(cmd->a)) {
                    ip = cmd->b;
                    continue;
                }
                break;

            case EVSCRIPT_OP_IF_ITEM_GOTO:
                if (inventory_has(cmd->a, cmd->b)) {
                    ip = cmd->c;
                    continue;
                }
                break;

            case EVSCRIPT_OP_TAKE_MONEY:
                inventory_spend_money((UINT16)cmd->a | ((UINT16)cmd->b << 8));
                break;

            case EVSCRIPT_OP_IF_MONEY_GOTO:
                if (inventory_get_money() >= ((UINT16)cmd->a | ((UINT16)cmd->b << 8))) {
                    ip = cmd->c;
                    continue;
                }
                break;

            case EVSCRIPT_OP_PLAY_MUSIC:
                audio_play_music(cmd->a);
                break;

            case EVSCRIPT_OP_CHEST_ITEM:
                if (event_script_flag_get(cmd->a)) {
                    message_show((cmd->e != MSG_NONE) ? cmd->e : MSG_TREASURE_EMPTY);
                } else {
                    event_script_flag_set(cmd->a, 1u);
                    if (cmd->b != ITEM_NONE && cmd->c != 0u) inventory_add(cmd->b, cmd->c);
                    if ((cmd->d == MSG_NONE || cmd->d == MSG_TREASURE_FOUND) && cmd->b != ITEM_NONE) {
                        message_show_treasure_item(cmd->b);
                    } else {
                        message_show(cmd->d);
                    }
                    action = MAP_EVENT_ACTION_TILE_REFRESH;
                }
                break;

            case EVSCRIPT_OP_WAIT:
                {
                    UINT8 _w;
                    for (_w = 0u; _w < cmd->a; _w++) audio_wait_vbl();
                }
                break;

            case EVSCRIPT_OP_CALL_EVENT:
                /* Call an existing non-script event after custom script commands.
                 * Do not call MAP_EVENT_SCRIPT* here to avoid script recursion.
                 */
                if (cmd->a < MAP_EVENT_SCRIPT0 || cmd->a > MAP_EVENT_SCRIPT63) {
                    if (map_event_runtime_apply_transition(cmd->a, current_area)) return MAP_EVENT_ACTION_HANDLED;
                    if (map_event_runtime_apply_special_event(cmd->a, current_area)) return MAP_EVENT_ACTION_HANDLED;
                    if (shop_runtime_handle_event(cmd->a)) return MAP_EVENT_ACTION_RESTORE_FIELD;
                }
                break;

            case EVSCRIPT_OP_CHANGE_AREA:
                change_area_marker(cmd->a, cmd->b, cmd->c, cmd->d, cmd->e, cmd->f, cmd->g);
                return MAP_EVENT_ACTION_HANDLED;

            case EVSCRIPT_OP_BATTLE:
                begin_special_battle_marker(cmd->a);
                return MAP_EVENT_ACTION_HANDLED;

            case EVSCRIPT_OP_SHOP:
                if (shop_runtime_handle_event(cmd->a)) action = MAP_EVENT_ACTION_RESTORE_FIELD;
                break;

            case EVSCRIPT_OP_SAVE:
                save_bridge_build_snapshot(&save_snapshot_work);
                save_runtime_save_select(&save_snapshot_work);
                action = MAP_EVENT_ACTION_RESTORE_FIELD;
                break;

            case EVSCRIPT_OP_HEAL:
                /* Reuse the existing heal spring implementation to avoid growing Bank0. */
                field_feature_activate_heal_spring_runtime();
                action = MAP_EVENT_ACTION_FIELD_REFRESH;
                break;

            case EVSCRIPT_OP_REFRESH:
                action = MAP_EVENT_ACTION_FIELD_REFRESH;
                break;

            case EVSCRIPT_OP_RESTORE_FIELD:
                action = MAP_EVENT_ACTION_RESTORE_FIELD;
                break;

            default:
                break;
        }
        ip++;
    }
    return action;
}
