#pragma bank 17

#include <gb/gb.h>
#include <gb/hardware.h>
#include "hub_flavor_runtime.h"
#include "hub_flavor_extra_runtime.h"
#include "hub_flavor_n_runtime.h"
#include "field_feature_runtime.h"
#include "messages.h"

/* One visit seed: comments remain stable while the player stays in an area,
 * then all objects reroll together when the visible hub changes. */
static UINT8 hub_flavor_area = 0xFFu;
static UINT8 hub_flavor_seed = 0x53u;
static char hub_flavor_extra_buffer[96u];

static const UINT8 hub_flavor_base_emotions[120u] = {
    HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_CHEERFUL, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_NEUTRAL,
    HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL,
    HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL,
    HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY,
    HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL,
    HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_TIRED,
    HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL,
    HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_CURIOUS,
    HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_EMBARRASSED, HUB_FLAVOR_EMOTION_TIRED, HUB_FLAVOR_EMOTION_ANNOYED,
    HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_UNEASY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_SAD, HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL,
    HUB_FLAVOR_EMOTION_ANNOYED, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_CURIOUS, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_NEUTRAL,
    HUB_FLAVOR_EMOTION_SLEEPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_NEUTRAL, HUB_FLAVOR_EMOTION_HAPPY, HUB_FLAVOR_EMOTION_CURIOUS,
};



static UINT8 hub_flavor_index_to_message(UINT8 index) {
    if (index < 62u) return (UINT8)(MSG_CUSTOM_TALK0 + index);
    return (UINT8)(MSG_SCENARIO_02 + (index - 62u));
}

static UINT8 hub_flavor_base_def(UINT8 event_id, UINT8 *base, UINT8 *count) {
    switch (event_id) {
        case MAP_EVENT_LAUNDRY_MACHINE0: *base = 0u; *count = 6u; break;
        case MAP_EVENT_LAUNDRY_MACHINE1: *base = 6u; *count = 6u; break;
        case MAP_EVENT_LAUNDRY_MACHINE2: *base = 12u; *count = 6u; break;
        case MAP_EVENT_LAUNDRY_MACHINE3: *base = 18u; *count = 6u; break;
        case MAP_EVENT_LAUNDRY_MACHINE4: *base = 24u; *count = 6u; break;
        case MAP_EVENT_LAUNDRY_MACHINE5: *base = 30u; *count = 6u; break;
        case MAP_EVENT_LAUNDRY_POSTER0: *base = 36u; *count = 4u; break;
        case MAP_EVENT_LAUNDRY_POSTER1: *base = 40u; *count = 4u; break;
        case MAP_EVENT_LAUNDRY_PLANT: *base = 44u; *count = 4u; break;
        case MAP_EVENT_LAUNDRY_CHAIR: *base = 48u; *count = 4u; break;
        case MAP_EVENT_LAUNDRY_TABLE0: *base = 52u; *count = 4u; break;
        case MAP_EVENT_LAUNDRY_TABLE1: *base = 56u; *count = 4u; break;
        case MAP_EVENT_LAUNDRY_MAT: *base = 60u; *count = 4u; break;
        case MAP_EVENT_LAUNDRY_BACKDOOR: *base = 64u; *count = 4u; break;
        case MAP_EVENT_ROOM_POSTER0: *base = 68u; *count = 4u; break;
        case MAP_EVENT_ROOM_POSTER1: *base = 72u; *count = 4u; break;
        case MAP_EVENT_ROOM_PLANT: *base = 76u; *count = 4u; break;
        case MAP_EVENT_ROOM_SHELF: *base = 80u; *count = 4u; break;
        case MAP_EVENT_ROOM_VANITY: *base = 84u; *count = 4u; break;
        case MAP_EVENT_ROOM_DESK: *base = 88u; *count = 4u; break;
        case MAP_EVENT_ROOM_CHAIR: *base = 92u; *count = 4u; break;
        case MAP_EVENT_ROOM_STOOL: *base = 96u; *count = 4u; break;
        case MAP_EVENT_ROOM_DRESSER: *base = 100u; *count = 4u; break;
        case MAP_EVENT_ROOM_BEAR: *base = 104u; *count = 4u; break;
        case MAP_EVENT_ROOM_BED: *base = 108u; *count = 4u; break;
        case MAP_EVENT_ROOM_RUG: *base = 112u; *count = 4u; break;
        case MAP_EVENT_ROOM_BACKDOOR: *base = 116u; *count = 4u; break;
        default: return 0u;
    }
    return 1u;
}

static UINT8 hub_flavor_selection(UINT8 event_id, UINT8 *base_out, UINT8 *base_count_out) {
    UINT8 base;
    UINT8 base_count;
    UINT8 extra_count;
    UINT8 total;
    UINT8 roll;
    if (!hub_flavor_base_def(event_id, &base, &base_count)) return 0xFFu;
    extra_count = hub_flavor_extra_count(event_id);
    total = (UINT8)(base_count + extra_count + hub_flavor_n_count(event_id));
    roll = (UINT8)(hub_flavor_seed ^ (UINT8)(event_id * 37u));
    roll = (UINT8)(roll * 17u + (UINT8)(event_id * 11u) + 7u);
    *base_out = base;
    *base_count_out = base_count;
    return (UINT8)(roll % total);
}

void hub_flavor_prepare_area(UINT8 area, UINT8 entropy) BANKED {
    UINT8 mixed;
    if (area == hub_flavor_area) return;
    mixed = (UINT8)(hub_flavor_seed * 17u + 29u);
    mixed ^= (UINT8)(entropy + (UINT8)(area * 23u) + DIV_REG);
    if (mixed == 0u) mixed = 0x5Du;
    hub_flavor_seed = mixed;
    hub_flavor_area = area;
}

UINT8 hub_flavor_message_id(UINT8 event_id) BANKED {
    UINT8 base;
    UINT8 base_count;
    UINT8 sel;
    sel = hub_flavor_selection(event_id, &base, &base_count);
    if (sel == 0xFFu || sel >= base_count) return HUB_FLAVOR_MSG_NONE;
    return hub_flavor_index_to_message((UINT8)(base + sel));
}

const char *hub_flavor_text(UINT8 event_id) BANKED {
    UINT8 base;
    UINT8 base_count;
    UINT8 sel;
    UINT8 msg;
    sel = hub_flavor_selection(event_id, &base, &base_count);
    if (sel == 0xFFu) return 0;
    if (sel < base_count) {
        msg = hub_flavor_index_to_message((UINT8)(base + sel));
        return message_get_buffered(msg);
    }
    if (sel < (UINT8)(base_count + hub_flavor_extra_count(event_id))) {
        hub_flavor_extra_copy(event_id, (UINT8)(sel - base_count), hub_flavor_extra_buffer, 96u);
    } else {
        hub_flavor_n_copy(event_id, (UINT8)(sel - base_count - hub_flavor_extra_count(event_id)),
                          hub_flavor_extra_buffer, 96u);
    }
    return hub_flavor_extra_buffer;
}

UINT8 hub_flavor_emotion_id(UINT8 event_id) BANKED {
    UINT8 base;
    UINT8 base_count;
    UINT8 sel;
    sel = hub_flavor_selection(event_id, &base, &base_count);
    if (sel == 0xFFu) return HUB_FLAVOR_EMOTION_NEUTRAL;
    if (sel < base_count) return hub_flavor_base_emotions[(UINT8)(base + sel)];
    if (sel < (UINT8)(base_count + hub_flavor_extra_count(event_id)))
        return hub_flavor_extra_emotion(event_id, (UINT8)(sel - base_count));
    return hub_flavor_n_emotion(event_id, (UINT8)(sel - base_count - hub_flavor_extra_count(event_id)));
}

UINT8 hub_flavor_face_id(UINT8 event_id) BANKED {
    UINT8 base;
    UINT8 base_count;
    UINT8 sel;
    UINT8 emotion;
    sel = hub_flavor_selection(event_id, &base, &base_count);
    if (sel == 0xFFu) return 1u;
    emotion = hub_flavor_emotion_id(event_id);
    if (emotion == HUB_FLAVOR_EMOTION_SURPRISED) return 12u;
    if (emotion == HUB_FLAVOR_EMOTION_EMBARRASSED) return 4u;
    if (emotion == HUB_FLAVOR_EMOTION_SAD) return 11u;
    if (emotion == HUB_FLAVOR_EMOTION_ANNOYED) return 8u;
    if (emotion == HUB_FLAVOR_EMOTION_CHEERFUL) return 13u;
    if (emotion == HUB_FLAVOR_EMOTION_CURIOUS) return 14u;
    if (emotion == HUB_FLAVOR_EMOTION_UNEASY || emotion == HUB_FLAVOR_EMOTION_AWKWARD ||
        emotion == HUB_FLAVOR_EMOTION_COLD) return 10u;
    if (emotion == HUB_FLAVOR_EMOTION_TIRED || emotion == HUB_FLAVOR_EMOTION_SLEEPY) return 9u;
    if (emotion == HUB_FLAVOR_EMOTION_HAPPY) {
        return (UINT8)(((hub_flavor_seed ^ event_id ^ sel) & 1u) ? 7u : 13u);
    }
    return (UINT8)(((hub_flavor_seed ^ event_id ^ sel) & 1u) ? 0u : 1u);
}

UINT8 hub_flavor_apply_effect(UINT8 event_id) BANKED {
    UINT8 base;
    UINT8 base_count;
    UINT8 sel;
    sel = hub_flavor_selection(event_id, &base, &base_count);
    if (sel == 0xFFu || sel < base_count) return 0u;
    /* N dialogue has no parameter reward; original once-only effects remain. */
    if (sel >= (UINT8)(base_count + hub_flavor_extra_count(event_id))) return 0u;
    return hub_flavor_extra_apply_effect(event_id, (UINT8)(sel - base_count));
}
