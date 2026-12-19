#pragma bank 17

#include <gb/gb.h>
#include "event_script_runtime.h"
#include "messages.h"
#include "audio.h"
#include "inventory.h"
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

/* Keep the first eight editor scripts useful for generic village/NPC projects. */
static const EventScriptCmd script0[] = {{EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK0,0,0,0,0,0,0},{EVSCRIPT_OP_END,0,0,0,0,0,0,0}};
static const EventScriptCmd script1[] = {{EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK1,0,0,0,0,0,0},{EVSCRIPT_OP_END,0,0,0,0,0,0,0}};
static const EventScriptCmd script2[] = {{EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK2,0,0,0,0,0,0},{EVSCRIPT_OP_END,0,0,0,0,0,0,0}};
static const EventScriptCmd script3[] = {{EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK3,0,0,0,0,0,0},{EVSCRIPT_OP_END,0,0,0,0,0,0,0}};
static const EventScriptCmd script4[] = {{EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK4,0,0,0,0,0,0},{EVSCRIPT_OP_END,0,0,0,0,0,0,0}};
static const EventScriptCmd script5[] = {{EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK5,0,0,0,0,0,0},{EVSCRIPT_OP_END,0,0,0,0,0,0,0}};
static const EventScriptCmd script6[] = {{EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK6,0,0,0,0,0,0},{EVSCRIPT_OP_END,0,0,0,0,0,0,0}};
static const EventScriptCmd script7[] = {{EVSCRIPT_OP_MESSAGE, MSG_CUSTOM_TALK7,0,0,0,0,0,0},{EVSCRIPT_OP_END,0,0,0,0,0,0,0}};
static const EventScriptCmd script_empty[] = {{EVSCRIPT_OP_END,0,0,0,0,0,0,0}};

static const EventScriptCmd *event_script_core_for_slot(UINT8 slot) {
    switch (slot) {
        case 0u: return script0; case 1u: return script1; case 2u: return script2; case 3u: return script3;
        case 4u: return script4; case 5u: return script5; case 6u: return script6; case 7u: return script7;
        default: return script_empty;
    }
}

UINT8 event_script_runtime_run(UINT8 event_id, UINT8 current_area) BANKED {
    UINT8 slot, ip, action;
    const EventScriptCmd *script;
    const EventScriptCmd *cmd;
    (void)current_area;

    if (event_id < MAP_EVENT_SCRIPT0 || event_id > MAP_EVENT_SCRIPT63) return MAP_EVENT_ACTION_NONE;
    slot = (UINT8)(event_id - MAP_EVENT_SCRIPT0);
    script = event_script_core_for_slot(slot);
    ip = 0u;
    action = MAP_EVENT_ACTION_HANDLED;

    while (ip < EVENT_SCRIPT_MAX_STEPS) {
        cmd = &script[ip];
        switch (cmd->op) {
            case EVSCRIPT_OP_END: return action;
            case EVSCRIPT_OP_MESSAGE: message_show(cmd->a); break;
            case EVSCRIPT_OP_SET_FLAG: event_script_flag_set(cmd->a, 1u); break;
            case EVSCRIPT_OP_CLEAR_FLAG: event_script_flag_set(cmd->a, 0u); break;
            case EVSCRIPT_OP_IF_FLAG_GOTO:
                if (event_script_flag_get(cmd->a)) { ip = cmd->b; continue; }
                break;
            case EVSCRIPT_OP_IF_NOT_FLAG_GOTO:
                if (!event_script_flag_get(cmd->a)) { ip = cmd->b; continue; }
                break;
            case EVSCRIPT_OP_GIVE_ITEM:
                if (cmd->a != ITEM_NONE && cmd->b) inventory_add(cmd->a, cmd->b);
                break;
            case EVSCRIPT_OP_TAKE_ITEM:
                if (cmd->a != ITEM_NONE && cmd->b) inventory_remove(cmd->a, cmd->b);
                break;
            case EVSCRIPT_OP_IF_ITEM_GOTO:
                if (inventory_has(cmd->a, cmd->b)) { ip = cmd->c; continue; }
                break;
            case EVSCRIPT_OP_GIVE_MONEY:
                inventory_add_money((UINT16)cmd->a | ((UINT16)cmd->b << 8));
                break;
            case EVSCRIPT_OP_TAKE_MONEY:
                inventory_spend_money((UINT16)cmd->a | ((UINT16)cmd->b << 8));
                break;
            case EVSCRIPT_OP_IF_MONEY_GOTO:
                if (inventory_get_money() >= ((UINT16)cmd->a | ((UINT16)cmd->b << 8))) { ip = cmd->c; continue; }
                break;
            case EVSCRIPT_OP_SHOP:
                if (shop_runtime_handle_event(cmd->a)) action = MAP_EVENT_ACTION_RESTORE_FIELD;
                break;
            case EVSCRIPT_OP_SAVE:
                save_bridge_build_snapshot(&save_snapshot_work);
                save_runtime_save_select(&save_snapshot_work);
                action = MAP_EVENT_ACTION_RESTORE_FIELD;
                break;
            case EVSCRIPT_OP_PLAY_MUSIC: audio_play_music(cmd->a); break;
            case EVSCRIPT_OP_WAIT: {
                UINT8 w;
                for (w = 0u; w < cmd->a; w++) audio_wait_vbl();
                break;
            }
            case EVSCRIPT_OP_REFRESH: action = MAP_EVENT_ACTION_FIELD_REFRESH; break;
            case EVSCRIPT_OP_RESTORE_FIELD: action = MAP_EVENT_ACTION_RESTORE_FIELD; break;
            /* RPG-only commands are intentionally inert in the reusable core. */
            case EVSCRIPT_OP_CHANGE_AREA:
            case EVSCRIPT_OP_BATTLE:
            case EVSCRIPT_OP_CHEST_ITEM:
            case EVSCRIPT_OP_CALL_EVENT:
            case EVSCRIPT_OP_HEAL:
            default:
                break;
        }
        ip++;
    }
    return action;
}
