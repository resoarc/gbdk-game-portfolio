#pragma bank 62

#include <gb/gb.h>
#include <gb/hardware.h>
#include "factory_event_runtime.h"
#include "map_event_runtime.h"
#include "field_feature_runtime.h"
#include "event_script_runtime.h"
#include "messages.h"
#include "dialogue.h"
#include "revive_runtime.h"
#include "inventory.h"

BANKREF(factory_event_runtime_bank)

#define FACTORY_FLAG_INIT            (EVENT_EDITOR_FLAG_BASE + 0u)
#define FACTORY_FLAG_SELECTED0       (EVENT_EDITOR_FLAG_BASE + 1u)
#define FACTORY_FLAG_SELECTED1       (EVENT_EDITOR_FLAG_BASE + 2u)
#define FACTORY_FLAG_ORDER_BASE      (EVENT_EDITOR_FLAG_BASE + 8u)
#define FACTORY_ORDER_BITS           14u

#define FACTORY_FIELD_PHASE          0u
#define FACTORY_FIELD_PRODUCT        4u
#define FACTORY_FIELD_QUANTITY       6u
#define FACTORY_FIELD_DEADLINE       10u
#define FACTORY_PART_STOCK_BASE       64u

static UINT8 factory_seed;

static UINT8 factory_flag(UINT8 id) BANKED {
    return event_script_flag_get(id);
}

static void factory_set(UINT8 id, UINT8 value) BANKED {
    event_script_flag_set(id, value);
}

static UINT8 factory_order_bit_id(UINT8 order_index, UINT8 bit) BANKED {
    return (UINT8)(FACTORY_FLAG_ORDER_BASE + (UINT8)(order_index * FACTORY_ORDER_BITS) + bit);
}

static UINT8 factory_read_bits(UINT8 order_index, UINT8 start, UINT8 count) BANKED {
    UINT8 i;
    UINT8 value = 0u;
    for (i = 0u; i < count; i++) {
        if (factory_flag(factory_order_bit_id(order_index, (UINT8)(start + i)))) {
            value |= (UINT8)(1u << i);
        }
    }
    return value;
}

static void factory_write_bits(UINT8 order_index, UINT8 start, UINT8 count, UINT8 value) BANKED {
    UINT8 i;
    for (i = 0u; i < count; i++) {
        factory_set(factory_order_bit_id(order_index, (UINT8)(start + i)), (UINT8)((value >> i) & 1u));
    }
}


static UINT8 factory_part_stock_bit_id(UINT8 part, UINT8 bit) BANKED {
    return (UINT8)(EVENT_EDITOR_FLAG_BASE + FACTORY_PART_STOCK_BASE + (UINT8)(part * 8u) + bit);
}

UINT8 factory_event_runtime_get_part_stock(UINT8 part) BANKED {
    UINT8 i;
    UINT8 value = 0u;
    if (part >= FACTORY_PART_COUNT) return 0u;
    for (i = 0u; i < 8u; i++) {
        if (factory_flag(factory_part_stock_bit_id(part, i))) value |= (UINT8)(1u << i);
    }
    return value;
}

static void factory_set_part_stock(UINT8 part, UINT8 value) BANKED {
    UINT8 i;
    if (part >= FACTORY_PART_COUNT) return;
    for (i = 0u; i < 8u; i++) {
        factory_set(factory_part_stock_bit_id(part, i), (UINT8)((value >> i) & 1u));
    }
}

static UINT8 factory_bom_amount(UINT8 product, UINT8 quantity, UINT8 part) BANKED {
    if (product == FACTORY_PRODUCT_LIGHT) {
        if (part == FACTORY_PART_LIGHT || part == FACTORY_PART_SEAL) return quantity;
        if (part == FACTORY_PART_SCREW) return (UINT8)(quantity * 2u);
    } else if (product == FACTORY_PRODUCT_GEAR) {
        if (part == FACTORY_PART_GEAR || part == FACTORY_PART_SHAFT) return quantity;
    } else if (product == FACTORY_PRODUCT_MOTOR) {
        if (part == FACTORY_PART_MOTOR || part == FACTORY_PART_GEAR) return quantity;
        if (part == FACTORY_PART_SCREW) return (UINT8)(quantity * 2u);
    } else {
        if (part == FACTORY_PART_BODY || part == FACTORY_PART_GEAR || part == FACTORY_PART_MOTOR || part == FACTORY_PART_SEAL) return quantity;
        if (part == FACTORY_PART_TIRE || part == FACTORY_PART_SCREW) return (UINT8)(quantity * 4u);
        if (part == FACTORY_PART_SHAFT || part == FACTORY_PART_LIGHT) return (UINT8)(quantity * 2u);
    }
    return 0u;
}

static void factory_add_order_parts_to_stock(UINT8 order_index) BANKED {
    UINT8 part;
    UINT8 add;
    UINT16 total;
    UINT8 product = factory_event_runtime_get_order_product(order_index);
    UINT8 quantity = factory_event_runtime_get_order_quantity(order_index);
    for (part = 0u; part < FACTORY_PART_COUNT; part++) {
        add = factory_bom_amount(product, quantity, part);
        total = (UINT16)factory_event_runtime_get_part_stock(part) + add;
        factory_set_part_stock(part, (UINT8)(total > 255u ? 255u : total));
    }
}

static UINT8 factory_consume_order_parts(UINT8 order_index) BANKED {
    UINT8 part;
    UINT8 need;
    UINT8 product = factory_event_runtime_get_order_product(order_index);
    UINT8 quantity = factory_event_runtime_get_order_quantity(order_index);
    for (part = 0u; part < FACTORY_PART_COUNT; part++) {
        need = factory_bom_amount(product, quantity, part);
        if (factory_event_runtime_get_part_stock(part) < need) return 0u;
    }
    for (part = 0u; part < FACTORY_PART_COUNT; part++) {
        need = factory_bom_amount(product, quantity, part);
        factory_set_part_stock(part, (UINT8)(factory_event_runtime_get_part_stock(part) - need));
    }
    return 1u;
}

static UINT8 factory_random_u8(void) BANKED {
    factory_seed ^= DIV_REG;
    factory_seed = (UINT8)(factory_seed * 17u + 29u);
    return factory_seed;
}

/* MC_v052: configurable incoming quality rate.
 *
 * The old inspection path always failed the first inspection and always passed
 * after rework.  Keep reinspection deterministic, but make the first
 * inspection genuinely probabilistic without changing save data, messages,
 * VRAM, OAM, or Bank 0. */
#define FACTORY_DEFECT_RATE_PERCENT 25u

static UINT8 factory_inspection_has_defect(void) BANKED {
    return (UINT8)((factory_random_u8() % 100u) < FACTORY_DEFECT_RATE_PERCENT);
}

static UINT8 factory_prompt(UINT8 message_id) BANKED {
    UINT8 accepted;
    dialogue_message_nowait_window(message_get_buffered(message_id));
    accepted = revive_runtime_wait_choice_ab();
    dialogue_hide();
    return accepted;
}

static void factory_generate_orders(void) BANKED {
    UINT8 i;
    UINT8 product;
    UINT8 quantity;
    UINT8 deadline;
    factory_seed = (UINT8)(DIV_REG ^ LY_REG ^ 0x5Au);
    for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
        product = (UINT8)(factory_random_u8() & 3u);
        quantity = (UINT8)(3u + (factory_random_u8() % 10u));
        deadline = (UINT8)(6u + (factory_random_u8() % 10u));
        factory_write_bits(i, FACTORY_FIELD_PHASE, 4u, FACTORY_PHASE_ORDER_ACCEPTED);
        factory_write_bits(i, FACTORY_FIELD_PRODUCT, 2u, product);
        factory_write_bits(i, FACTORY_FIELD_QUANTITY, 4u, quantity);
        factory_write_bits(i, FACTORY_FIELD_DEADLINE, 4u, deadline);
    }
    factory_set(FACTORY_FLAG_SELECTED0, 0u);
    factory_set(FACTORY_FLAG_SELECTED1, 0u);
    factory_set(FACTORY_FLAG_INIT, 1u);
}

static UINT8 factory_all_shipped(void) BANKED {
    UINT8 i;
    if (!factory_flag(FACTORY_FLAG_INIT)) return 0u;
    for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
        if (factory_event_runtime_get_order_phase(i) != FACTORY_PHASE_SHIPPED) return 0u;
    }
    return 1u;
}

UINT8 factory_event_runtime_has_orders(void) BANKED {
    return factory_flag(FACTORY_FLAG_INIT);
}

UINT8 factory_event_runtime_get_selected_order(void) BANKED {
    return (UINT8)(factory_flag(FACTORY_FLAG_SELECTED0) | (UINT8)(factory_flag(FACTORY_FLAG_SELECTED1) << 1u));
}

void factory_event_runtime_select_order(UINT8 order_index) BANKED {
    if (order_index >= FACTORY_ORDER_COUNT) order_index = 0u;
    factory_set(FACTORY_FLAG_SELECTED0, (UINT8)(order_index & 1u));
    factory_set(FACTORY_FLAG_SELECTED1, (UINT8)((order_index >> 1u) & 1u));
}

UINT8 factory_event_runtime_get_order_phase(UINT8 order_index) BANKED {
    if (!factory_flag(FACTORY_FLAG_INIT) || order_index >= FACTORY_ORDER_COUNT) return FACTORY_PHASE_NONE;
    return factory_read_bits(order_index, FACTORY_FIELD_PHASE, 4u);
}

UINT8 factory_event_runtime_get_order_product(UINT8 order_index) BANKED {
    return factory_read_bits(order_index, FACTORY_FIELD_PRODUCT, 2u);
}

UINT8 factory_event_runtime_get_order_quantity(UINT8 order_index) BANKED {
    return factory_read_bits(order_index, FACTORY_FIELD_QUANTITY, 4u);
}

UINT8 factory_event_runtime_get_order_deadline(UINT8 order_index) BANKED {
    return factory_read_bits(order_index, FACTORY_FIELD_DEADLINE, 4u);
}

UINT16 factory_event_runtime_get_order_reward(UINT8 order_index) BANKED {
    static const UINT8 unit_price[4] = { 120u, 60u, 30u, 90u };
    UINT8 product = factory_event_runtime_get_order_product(order_index);
    UINT8 quantity = factory_event_runtime_get_order_quantity(order_index);
    return (UINT16)((UINT16)unit_price[product] * quantity);
}

UINT16 factory_event_runtime_get_order_cost(UINT8 order_index) BANKED {
    UINT16 reward = factory_event_runtime_get_order_reward(order_index);
    return (UINT16)(reward / 4u);
}

UINT8 factory_event_runtime_get_phase(void) BANKED {
    return factory_event_runtime_get_order_phase(factory_event_runtime_get_selected_order());
}

/* MC_v050: identify the selected order in field status messages.
 *
 * MC_v042 attempted a similar change before dialogue tiles had their own VRAM
 * workspace.  MC_v048/049 now isolate dialogue and quick-order glyphs in CGB
 * VRAM bank 1, so a short WRAM-built message no longer feeds the shared field
 * JP cache.  Keep this change inside ROM bank 62 and within the existing 18x2
 * dialogue page to avoid touching Bank 0 or the window renderer. */
#define FACTORY_STATUS_BUFFER_LEN 64u
static char factory_status_buffer[FACTORY_STATUS_BUFFER_LEN];

static UINT8 factory_status_append(UINT8 pos, const char *text) BANKED {
    while (*text != '\0' && pos < (UINT8)(FACTORY_STATUS_BUFFER_LEN - 1u)) {
        factory_status_buffer[pos++] = *text++;
    }
    factory_status_buffer[pos] = '\0';
    return pos;
}

static UINT8 factory_status_append_u8(UINT8 pos, UINT8 value) BANKED {
    UINT8 hundreds = 0u;
    UINT8 tens = 0u;

    /* Avoid pulling a division helper into a fixed/home section. */
    while (value >= 100u) {
        value = (UINT8)(value - 100u);
        hundreds++;
    }
    while (value >= 10u) {
        value = (UINT8)(value - 10u);
        tens++;
    }

    if (hundreds != 0u && pos < (UINT8)(FACTORY_STATUS_BUFFER_LEN - 1u)) {
        factory_status_buffer[pos++] = (char)('0' + hundreds);
    }
    if ((hundreds != 0u || tens != 0u) && pos < (UINT8)(FACTORY_STATUS_BUFFER_LEN - 1u)) {
        factory_status_buffer[pos++] = (char)('0' + tens);
    }
    if (pos < (UINT8)(FACTORY_STATUS_BUFFER_LEN - 1u)) {
        factory_status_buffer[pos++] = (char)('0' + value);
    }
    factory_status_buffer[pos] = '\0';
    return pos;
}

static const char *factory_status_product_text(UINT8 product) BANKED {
    switch (product) {
        case FACTORY_PRODUCT_LIGHT: return "ライト";
        case FACTORY_PRODUCT_GEAR:  return "ギア";
        case FACTORY_PRODUCT_MOTOR: return "モーター";
        default:                    return "ミニカー";
    }
}

static const char *factory_status_phase_text(UINT8 phase) BANKED {
    switch (phase) {
        case FACTORY_PHASE_ORDER_ACCEPTED:  return "発注待ち";
        case FACTORY_PHASE_PARTS_ORDERED:   return "入荷待ち";
        case FACTORY_PHASE_PARTS_RECEIVED:  return "組立待ち";
        case FACTORY_PHASE_ASSEMBLED:       return "検査待ち";
        case FACTORY_PHASE_REWORK_REQUIRED: return "手直し待ち";
        case FACTORY_PHASE_REWORKED:        return "再検査待ち";
        case FACTORY_PHASE_INSPECTION_OK:   return "出荷待ち";
        case FACTORY_PHASE_SHIPPED:         return "出荷済み";
        default:                            return "受注なし";
    }
}

void factory_event_runtime_show_status(void) BANKED {
    UINT8 pos = 0u;
    UINT8 selected;
    UINT8 phase;

    if (!factory_event_runtime_has_orders()) {
        message_show(MSG_FACTORY_NO_ORDER);
        return;
    }

    selected = factory_event_runtime_get_selected_order();
    phase = factory_event_runtime_get_order_phase(selected);
    factory_status_buffer[0] = '\0';

    /* Line 1: selected order identity. */
    pos = factory_status_append(pos, "受注");
    pos = factory_status_append_u8(pos, (UINT8)(selected + 1u));
    pos = factory_status_append(pos, " ");
    pos = factory_status_append(pos, factory_status_product_text(factory_event_runtime_get_order_product(selected)));
    pos = factory_status_append_u8(pos, factory_event_runtime_get_order_quantity(selected));
    pos = factory_status_append(pos, "台\n");

    /* Line 2: current phase and remaining deadline. */
    pos = factory_status_append(pos, factory_status_phase_text(phase));
    if (phase == FACTORY_PHASE_SHIPPED) {
        factory_status_append(pos, " 処理済み");
    } else {
        pos = factory_status_append(pos, " 納期");
        pos = factory_status_append_u8(pos, factory_event_runtime_get_order_deadline(selected));
        factory_status_append(pos, "日");
    }

    dialogue_message(factory_status_buffer);
}

void factory_event_runtime_show_help(void) BANKED { message_show(MSG_FACTORY_HELP); }

static void factory_handle_office(void) BANKED {
    if (factory_all_shipped()) {
        if (factory_prompt(MSG_FACTORY_NEXT_ORDER_PROMPT)) {
            factory_generate_orders();
            message_show(MSG_FACTORY_ORDER_ACCEPTED);
        } else message_show(MSG_FACTORY_CANCELLED);
        return;
    }
    if (factory_event_runtime_has_orders()) { factory_event_runtime_show_status(); return; }
    if (factory_prompt(MSG_FACTORY_ORDER_PROMPT)) {
        factory_generate_orders();
        message_show(MSG_FACTORY_ORDER_ACCEPTED);
    } else message_show(MSG_FACTORY_CANCELLED);
}

static void factory_set_order_phase(UINT8 order_index, UINT8 phase) BANKED {
    factory_write_bits(order_index, FACTORY_FIELD_PHASE, 4u, phase);
}

static void factory_set_selected_phase(UINT8 phase) BANKED {
    factory_set_order_phase(factory_event_runtime_get_selected_order(), phase);
}

/* MC_v051: hold B and press A at a facility to process every order with
 * the same product and the same current phase as the selected order.
 * SELECT is reserved for the quick-order window, so B+A avoids the input
 * conflict that made the older SELECT batch operation difficult to invoke.
 * The result is captured before the confirmation window opens. */
static UINT8 factory_batch_requested(void) BANKED {
    return (UINT8)((joypad() & J_B) != 0u);
}

static UINT8 factory_batch_matches(UINT8 order_index, UINT8 product, UINT8 phase) BANKED {
    return (UINT8)(factory_event_runtime_get_order_product(order_index) == product &&
                   factory_event_runtime_get_order_phase(order_index) == phase);
}

static UINT8 factory_batch_quantity(UINT8 product, UINT8 phase) BANKED {
    UINT8 i;
    UINT8 total = 0u;
    for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
        if (factory_batch_matches(i, product, phase)) {
            total = (UINT8)(total + factory_event_runtime_get_order_quantity(i));
        }
    }
    return total;
}

static UINT8 factory_consume_batch_parts(UINT8 product, UINT8 phase) BANKED {
    UINT8 part;
    UINT8 need;
    UINT8 quantity = factory_batch_quantity(product, phase);
    for (part = 0u; part < FACTORY_PART_COUNT; part++) {
        need = factory_bom_amount(product, quantity, part);
        if (factory_event_runtime_get_part_stock(part) < need) return 0u;
    }
    for (part = 0u; part < FACTORY_PART_COUNT; part++) {
        need = factory_bom_amount(product, quantity, part);
        factory_set_part_stock(part, (UINT8)(factory_event_runtime_get_part_stock(part) - need));
    }
    return 1u;
}

/* MC_v004: one completed operation advances the factory clock by one day.
 * Every unfinished order owns its own remaining deadline, so parallel orders age
 * independently while shipped orders stay frozen. */
static void factory_advance_day(void) BANKED {
    UINT8 i;
    UINT8 phase;
    UINT8 deadline;
    if (!factory_event_runtime_has_orders()) return;
    for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
        phase = factory_event_runtime_get_order_phase(i);
        if (phase == FACTORY_PHASE_NONE || phase == FACTORY_PHASE_SHIPPED) continue;
        deadline = factory_event_runtime_get_order_deadline(i);
        if (deadline > 0u) {
            factory_write_bits(i, FACTORY_FIELD_DEADLINE, 4u, (UINT8)(deadline - 1u));
        }
    }
}

static void factory_handle_purchase(void) BANKED {
    UINT8 i;
    UINT8 phase;
    UINT8 product;
    UINT8 batch;
    UINT8 selected = factory_event_runtime_get_selected_order();
    UINT16 cost = 0u;
    if (!factory_event_runtime_has_orders()) { message_show(MSG_FACTORY_NO_ORDER); return; }
    phase = factory_event_runtime_get_order_phase(selected);
    if (phase != FACTORY_PHASE_ORDER_ACCEPTED) { factory_event_runtime_show_status(); return; }
    batch = factory_batch_requested();
    product = factory_event_runtime_get_order_product(selected);
    if (!factory_prompt(MSG_FACTORY_PURCHASE_PROMPT)) { message_show(MSG_FACTORY_CANCELLED); return; }
    if (batch) {
        for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
            if (factory_batch_matches(i, product, phase)) cost = (UINT16)(cost + factory_event_runtime_get_order_cost(i));
        }
    } else cost = factory_event_runtime_get_order_cost(selected);
    if (!inventory_spend_money(cost)) { message_show(MSG_FACTORY_MONEY_SHORT); return; }
    if (batch) {
        for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
            if (factory_batch_matches(i, product, phase)) factory_set_order_phase(i, FACTORY_PHASE_PARTS_ORDERED);
        }
    } else factory_set_selected_phase(FACTORY_PHASE_PARTS_ORDERED);
    factory_advance_day();
    message_show(MSG_FACTORY_PURCHASED);
}

static void factory_handle_receiving(void) BANKED {
    UINT8 i;
    UINT8 phase;
    UINT8 product;
    UINT8 batch;
    UINT8 selected = factory_event_runtime_get_selected_order();
    if (!factory_event_runtime_has_orders()) { message_show(MSG_FACTORY_NO_ORDER); return; }
    phase = factory_event_runtime_get_order_phase(selected);
    if (phase != FACTORY_PHASE_PARTS_ORDERED) { message_show(phase > FACTORY_PHASE_PARTS_ORDERED ? MSG_FACTORY_ALREADY_DONE : MSG_FACTORY_NOT_READY); return; }
    batch = factory_batch_requested();
    product = factory_event_runtime_get_order_product(selected);
    if (!factory_prompt(MSG_FACTORY_RECEIVE_PROMPT)) { message_show(MSG_FACTORY_CANCELLED); return; }
    if (batch) {
        for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
            if (factory_batch_matches(i, product, phase)) {
                factory_add_order_parts_to_stock(i);
                factory_set_order_phase(i, FACTORY_PHASE_PARTS_RECEIVED);
            }
        }
    } else {
        factory_add_order_parts_to_stock(selected);
        factory_set_selected_phase(FACTORY_PHASE_PARTS_RECEIVED);
    }
    factory_advance_day();
    message_show(MSG_FACTORY_RECEIVED);
}

static void factory_handle_assembly(void) BANKED {
    UINT8 i;
    UINT8 phase;
    UINT8 product;
    UINT8 batch;
    UINT8 selected = factory_event_runtime_get_selected_order();
    if (!factory_event_runtime_has_orders()) { message_show(MSG_FACTORY_NO_ORDER); return; }
    phase = factory_event_runtime_get_order_phase(selected);
    batch = factory_batch_requested();
    product = factory_event_runtime_get_order_product(selected);
    if (phase == FACTORY_PHASE_REWORK_REQUIRED) {
        if (!factory_prompt(MSG_FACTORY_REWORK_PROMPT)) { message_show(MSG_FACTORY_CANCELLED); return; }
        if (batch) {
            for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
                if (factory_batch_matches(i, product, phase)) factory_set_order_phase(i, FACTORY_PHASE_REWORKED);
            }
        } else factory_set_selected_phase(FACTORY_PHASE_REWORKED);
        factory_advance_day();
        message_show(MSG_FACTORY_REWORKED);
        return;
    }
    if (phase != FACTORY_PHASE_PARTS_RECEIVED) { message_show(phase > FACTORY_PHASE_PARTS_RECEIVED ? MSG_FACTORY_ALREADY_DONE : MSG_FACTORY_NOT_READY); return; }
    if (!factory_prompt(MSG_FACTORY_ASSEMBLY_PROMPT)) { message_show(MSG_FACTORY_CANCELLED); return; }
    if (batch) {
        if (!factory_consume_batch_parts(product, phase)) { message_show(MSG_FACTORY_NOT_READY); return; }
        for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
            if (factory_batch_matches(i, product, phase)) factory_set_order_phase(i, FACTORY_PHASE_ASSEMBLED);
        }
    } else {
        if (!factory_consume_order_parts(selected)) { message_show(MSG_FACTORY_NOT_READY); return; }
        factory_set_selected_phase(FACTORY_PHASE_ASSEMBLED);
    }
    factory_advance_day();
    message_show(MSG_FACTORY_ASSEMBLED);
}

static void factory_handle_inspection(void) BANKED {
    UINT8 i;
    UINT8 phase;
    UINT8 product;
    UINT8 batch;
    UINT8 next_phase;
    UINT8 any_defect = 0u;
    UINT8 selected = factory_event_runtime_get_selected_order();
    if (!factory_event_runtime_has_orders()) { message_show(MSG_FACTORY_NO_ORDER); return; }
    phase = factory_event_runtime_get_order_phase(selected);
    if (phase != FACTORY_PHASE_ASSEMBLED && phase != FACTORY_PHASE_REWORKED) {
        if (phase == FACTORY_PHASE_REWORK_REQUIRED) message_show(MSG_FACTORY_STATUS_REWORK);
        else message_show(phase > FACTORY_PHASE_ASSEMBLED ? MSG_FACTORY_ALREADY_DONE : MSG_FACTORY_NOT_READY);
        return;
    }
    batch = factory_batch_requested();
    product = factory_event_runtime_get_order_product(selected);
    if (!factory_prompt(MSG_FACTORY_INSPECT_PROMPT)) { message_show(MSG_FACTORY_CANCELLED); return; }

    if (batch) {
        for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
            if (!factory_batch_matches(i, product, phase)) continue;
            if (phase == FACTORY_PHASE_REWORKED || !factory_inspection_has_defect()) {
                factory_set_order_phase(i, FACTORY_PHASE_INSPECTION_OK);
            } else {
                factory_set_order_phase(i, FACTORY_PHASE_REWORK_REQUIRED);
                any_defect = 1u;
            }
        }
        next_phase = any_defect ? FACTORY_PHASE_REWORK_REQUIRED : FACTORY_PHASE_INSPECTION_OK;
    } else {
        if (phase == FACTORY_PHASE_REWORKED || !factory_inspection_has_defect()) {
            next_phase = FACTORY_PHASE_INSPECTION_OK;
        } else {
            next_phase = FACTORY_PHASE_REWORK_REQUIRED;
        }
        factory_set_selected_phase(next_phase);
    }

    factory_advance_day();
    message_show(next_phase == FACTORY_PHASE_INSPECTION_OK ? MSG_FACTORY_PASSED : MSG_FACTORY_DEFECT_FOUND);
}

static void factory_handle_shipping(void) BANKED {
    UINT8 i;
    UINT8 phase;
    UINT8 product;
    UINT8 batch;
    UINT8 selected = factory_event_runtime_get_selected_order();
    UINT16 reward = 0u;
    if (!factory_event_runtime_has_orders()) { message_show(MSG_FACTORY_NO_ORDER); return; }
    phase = factory_event_runtime_get_order_phase(selected);
    if (phase != FACTORY_PHASE_INSPECTION_OK) { message_show(phase == FACTORY_PHASE_SHIPPED ? MSG_FACTORY_ALREADY_DONE : MSG_FACTORY_NOT_READY); return; }
    batch = factory_batch_requested();
    product = factory_event_runtime_get_order_product(selected);
    if (!factory_prompt(MSG_FACTORY_SHIP_PROMPT)) { message_show(MSG_FACTORY_CANCELLED); return; }
    if (batch) {
        for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
            if (factory_batch_matches(i, product, phase)) {
                reward = (UINT16)(reward + factory_event_runtime_get_order_reward(i));
                factory_set_order_phase(i, FACTORY_PHASE_SHIPPED);
            }
        }
    } else {
        reward = factory_event_runtime_get_order_reward(selected);
        factory_set_selected_phase(FACTORY_PHASE_SHIPPED);
    }
    factory_advance_day();
    inventory_add_money(reward);
    message_show(MSG_FACTORY_SHIPPED);
}

UINT8 factory_event_runtime_handle(UINT8 event_id, UINT8 current_area) BANKED {
    if (current_area != AREA_TOWN && current_area != AREA_PORT) return MAP_EVENT_ACTION_NONE;
    switch (event_id) {
        case MAP_EVENT_SCRIPT0: factory_handle_office(); return MAP_EVENT_ACTION_HANDLED;
        case MAP_EVENT_SCRIPT1: factory_event_runtime_show_status(); return MAP_EVENT_ACTION_HANDLED;
        case MAP_EVENT_SCRIPT2: factory_handle_purchase(); return MAP_EVENT_ACTION_HANDLED;
        case MAP_EVENT_SCRIPT3: factory_handle_receiving(); return MAP_EVENT_ACTION_HANDLED;
        case MAP_EVENT_SCRIPT4: factory_handle_assembly(); return MAP_EVENT_ACTION_HANDLED;
        case MAP_EVENT_SCRIPT5: factory_handle_inspection(); return MAP_EVENT_ACTION_HANDLED;
        case MAP_EVENT_SCRIPT6: factory_handle_shipping(); return MAP_EVENT_ACTION_HANDLED;
        case MAP_EVENT_SCRIPT7: factory_event_runtime_show_help(); return MAP_EVENT_ACTION_HANDLED;
        default: break;
    }
    return MAP_EVENT_ACTION_NONE;
}
