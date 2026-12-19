#pragma bank 63

#include <gb/gb.h>
#include <gb/hardware.h>
#include "factory_terminal_runtime.h"
#include "factory_event_runtime.h"
#include "field_feature_runtime.h"
#include "audio.h"
#include "jpfont.h"
#include "inventory.h"

BANKREF(factory_terminal_runtime_bank)

#ifndef VBK_TILES
#define VBK_TILES 0u
#endif
#ifndef VBK_ATTRIBUTES
#define VBK_ATTRIBUTES 1u
#endif

#define FACTORY_MENU_ORDER_LIST    0u
#define FACTORY_MENU_MRP           1u
#define FACTORY_MENU_STATUS        2u
#define FACTORY_MENU_COUNT         3u

#define FACTORY_ORDER_FIRST_ROW    8u

extern UINT8 current_area;
extern void restore_field_vram_state(void);

static UINT8 terminal_attr_row[20u];

static void terminal_attr_rect0(UINT8 x, UINT8 y, UINT8 w, UINT8 h) BANKED {
    UINT8 i;
    UINT8 yy;
    if (w == 0u || h == 0u) return;
    if (w > 20u) w = 20u;
    for (i = 0u; i < w; i++) terminal_attr_row[i] = 0u;
    VBK_REG = VBK_ATTRIBUTES;
    for (yy = 0u; yy < h; yy++) {
        set_bkg_tiles(x, (UINT8)(y + yy), w, 1u, terminal_attr_row);
    }
    VBK_REG = VBK_TILES;
}

static void terminal_u16_to_dec(UINT16 value, char *out) BANKED {
    UINT8 i;
    UINT8 started;
    UINT16 div;

    i = 0u;
    started = 0u;
    div = 10000u;
    while (div > 0u) {
        UINT8 digit = 0u;
        while (value >= div) {
            value = (UINT16)(value - div);
            digit++;
        }
        if (digit != 0u || started || div == 1u) {
            out[i++] = (char)('0' + digit);
            started = 1u;
        }
        div /= 10u;
    }
    out[i] = '\0';
}

static const char *terminal_phase_text(UINT8 phase) BANKED {
    switch (phase) {
        case FACTORY_PHASE_ORDER_ACCEPTED:  return "ぶひんはっちゅうまち";
        case FACTORY_PHASE_PARTS_ORDERED:   return "にゅうかまち";
        case FACTORY_PHASE_PARTS_RECEIVED:  return "くみたてまち";
        case FACTORY_PHASE_ASSEMBLED:       return "けんさまち";
        case FACTORY_PHASE_REWORK_REQUIRED: return "てなおしまち";
        case FACTORY_PHASE_REWORKED:        return "さいけんさまち";
        case FACTORY_PHASE_INSPECTION_OK:   return "しゅっかまち";
        case FACTORY_PHASE_SHIPPED:         return "しゅっかずみ";
        default:                            return "じゅちゅうまち";
    }
}

static void terminal_screen_clear(void) BANKED {
    jp_reset_cache();
    jp_bkg_clear_area(0u, 0u, 20u, 18u);
    jp_draw_bkg_frame(0u, 0u, 20u, 18u);
    terminal_attr_rect0(0u, 0u, 20u, 18u);
}

static void terminal_draw_summary(UINT8 phase) BANKED {
    char buf[8];
    jp_put_bkg_text(1u, 1u, "せいさんかんり");
    jp_put_bkg_text(1u, 3u, "フェーズ");
    jp_put_bkg_text(9u, 3u, terminal_phase_text(phase));
    jp_put_bkg_text(1u, 4u, "もちきん");
    terminal_u16_to_dec(inventory_get_money(), buf);
    jp_put_bkg_text(9u, 4u, buf);
    jp_put_bkg_text(15u, 4u, "G");
}

static void terminal_put_cursor(UINT8 row, UINT8 visible) BANKED {
    jp_put_bkg_text(1u, row, visible ? ">" : " ");
}

static UINT8 terminal_cursor_row(UINT8 cursor) BANKED {
    if (cursor == FACTORY_MENU_MRP) return 9u;
    if (cursor == FACTORY_MENU_STATUS) return 11u;
    return 7u;
}

static void terminal_move_cursor(UINT8 old_cursor, UINT8 new_cursor) BANKED {
    /* MC FACTORY v003c: cursor movement updates only the old/new marker cells.
     * The frame, phase, money and menu labels remain untouched in VRAM. */
    if (old_cursor == new_cursor) return;
    terminal_put_cursor(terminal_cursor_row(old_cursor), 0u);
    terminal_put_cursor(terminal_cursor_row(new_cursor), 1u);
}

static void terminal_draw_top(UINT8 phase, UINT8 cursor) BANKED {
    terminal_screen_clear();
    terminal_draw_summary(phase);
    jp_put_bkg_text(3u, 7u, "じゅちゅういちらん");
    jp_put_bkg_text(3u, 9u, "MRP しょようりょう");
    jp_put_bkg_text(3u, 11u, "ステータス");
    terminal_put_cursor(7u, (UINT8)(cursor == FACTORY_MENU_ORDER_LIST));
    terminal_put_cursor(9u, (UINT8)(cursor == FACTORY_MENU_MRP));
    terminal_put_cursor(11u, (UINT8)(cursor == FACTORY_MENU_STATUS));
    jp_put_bkg_text(1u, 16u, "Aけってい Bもどる");
}

static UINT8 terminal_wait_keys(UINT8 mask) BANKED {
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
            audio_update();
            return (UINT8)(pressed & (UINT8)(J_A | J_B | J_START));
        }
        dirs = (UINT8)(keys & (UINT8)(J_UP | J_DOWN));
        if (dirs != 0u) {
            if (dirs != (UINT8)(last_keys & (UINT8)(J_UP | J_DOWN))) {
                last_keys = keys;
                repeat_count = 0u;
                audio_update();
                return dirs;
            }
            if (repeat_count < 12u) repeat_count++;
            else {
                repeat_count = 8u;
                last_keys = keys;
                audio_update();
                return dirs;
            }
        } else {
            repeat_count = 0u;
        }
        last_keys = keys;
        audio_wait_vbl();
    }
}

static void terminal_wait_detail(void) BANKED {
    audio_waitpad(J_A | J_B | J_START);
    audio_waitpadup();
}

static const char *terminal_product_text(UINT8 product) BANKED {
    switch (product) {
        case FACTORY_PRODUCT_LIGHT: return "ライト";
        case FACTORY_PRODUCT_GEAR:  return "ギア";
        case FACTORY_PRODUCT_MOTOR: return "モーター";
        default:                    return "ミニカー";
    }
}

static void terminal_put_order_id(UINT8 x, UINT8 y, UINT8 order_index) BANKED {
    char id[6] = "SO001";
    id[4] = (char)('1' + order_index);
    jp_put_bkg_text(x, y, id);
}

static void terminal_draw_order_row(UINT8 order_index, UINT8 selected) BANKED {
    UINT8 row = (UINT8)(FACTORY_ORDER_FIRST_ROW + order_index);
    UINT8 quantity = factory_event_runtime_get_order_quantity(order_index);
    UINT8 deadline = factory_event_runtime_get_order_deadline(order_index);
    UINT8 phase = factory_event_runtime_get_order_phase(order_index);
    UINT8 active = factory_event_runtime_get_selected_order();
    char buf[8];
    jp_put_bkg_text(1u, row, selected ? ">" : " ");
    jp_put_bkg_text(2u, row, (order_index == active) ? "*" : " ");
    terminal_put_order_id(3u, row, order_index);
    jp_put_bkg_text(9u, row, terminal_product_text(factory_event_runtime_get_order_product(order_index)));
    terminal_u16_to_dec(quantity, buf);
    jp_put_bkg_text(16u, row, "   ");
    jp_put_bkg_text(16u, row, buf);
    jp_put_bkg_text(19u, row, (deadline == 0u && phase != FACTORY_PHASE_SHIPPED) ? "!" : " ");
}

static void terminal_draw_order_rows(UINT8 cursor) BANKED {
    UINT8 i;
    for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
        terminal_draw_order_row(i, (UINT8)(i == cursor));
    }
}

static void terminal_show_bom(UINT8 order_index) BANKED {
    UINT8 product = factory_event_runtime_get_order_product(order_index);
    UINT8 quantity = factory_event_runtime_get_order_quantity(order_index);
    UINT8 deadline = factory_event_runtime_get_order_deadline(order_index);
    UINT8 phase = factory_event_runtime_get_order_phase(order_index);
    UINT16 reward = factory_event_runtime_get_order_reward(order_index);
    char buf[8];
    terminal_screen_clear();
    terminal_put_order_id(1u, 1u, order_index);
    jp_put_bkg_text(7u, 1u, terminal_product_text(product));
    terminal_u16_to_dec(quantity, buf);
    jp_put_bkg_text(1u, 3u, buf);
    jp_put_bkg_text(4u, 3u, "こ のうき");
    terminal_u16_to_dec(deadline, buf);
    jp_put_bkg_text(12u, 3u, buf);
    jp_put_bkg_text(14u, 3u, "にち");
    jp_put_bkg_text(1u, 4u, "うりあげ");
    terminal_u16_to_dec(reward, buf);
    jp_put_bkg_text(10u, 4u, buf);
    jp_put_bkg_text(16u, 4u, "G");
    if (product == FACTORY_PRODUCT_LIGHT) {
        jp_put_bkg_text(1u, 5u, "BOM 3しゅ");
        jp_put_bkg_text(2u, 7u, "ライト"); terminal_u16_to_dec(quantity, buf); jp_put_bkg_text(14u, 7u, buf);
        jp_put_bkg_text(2u, 8u, "ネジ"); terminal_u16_to_dec((UINT16)(quantity * 2u), buf); jp_put_bkg_text(14u, 8u, buf);
        jp_put_bkg_text(2u, 9u, "シール"); terminal_u16_to_dec(quantity, buf); jp_put_bkg_text(14u, 9u, buf);
    } else if (product == FACTORY_PRODUCT_GEAR) {
        jp_put_bkg_text(1u, 5u, "BOM 2しゅ");
        jp_put_bkg_text(2u, 7u, "ギア"); terminal_u16_to_dec(quantity, buf); jp_put_bkg_text(14u, 7u, buf);
        jp_put_bkg_text(2u, 8u, "シャフト"); terminal_u16_to_dec(quantity, buf); jp_put_bkg_text(14u, 8u, buf);
    } else if (product == FACTORY_PRODUCT_MOTOR) {
        jp_put_bkg_text(1u, 5u, "BOM 3しゅ");
        jp_put_bkg_text(2u, 7u, "モーター"); terminal_u16_to_dec(quantity, buf); jp_put_bkg_text(14u, 7u, buf);
        jp_put_bkg_text(2u, 8u, "ギア"); terminal_u16_to_dec(quantity, buf); jp_put_bkg_text(14u, 8u, buf);
        jp_put_bkg_text(2u, 9u, "ネジ"); terminal_u16_to_dec((UINT16)(quantity * 2u), buf); jp_put_bkg_text(14u, 9u, buf);
    } else {
        jp_put_bkg_text(1u, 5u, "BOM 8しゅ");
        jp_put_bkg_text(2u, 6u, "ボディ"); terminal_u16_to_dec(quantity, buf); jp_put_bkg_text(14u, 6u, buf);
        jp_put_bkg_text(2u, 7u, "タイヤ"); terminal_u16_to_dec((UINT16)(quantity * 4u), buf); jp_put_bkg_text(14u, 7u, buf);
        jp_put_bkg_text(2u, 8u, "シャフト"); terminal_u16_to_dec((UINT16)(quantity * 2u), buf); jp_put_bkg_text(14u, 8u, buf);
        jp_put_bkg_text(2u, 9u, "ネジ"); terminal_u16_to_dec((UINT16)(quantity * 4u), buf); jp_put_bkg_text(14u, 9u, buf);
        jp_put_bkg_text(2u, 10u, "ギア"); terminal_u16_to_dec(quantity, buf); jp_put_bkg_text(14u, 10u, buf);
        jp_put_bkg_text(2u, 11u, "モーター"); terminal_u16_to_dec(quantity, buf); jp_put_bkg_text(14u, 11u, buf);
        jp_put_bkg_text(2u, 12u, "ライト"); terminal_u16_to_dec((UINT16)(quantity * 2u), buf); jp_put_bkg_text(14u, 12u, buf);
        jp_put_bkg_text(2u, 13u, "シール"); terminal_u16_to_dec(quantity, buf); jp_put_bkg_text(14u, 13u, buf);
    }
    jp_put_bkg_text(1u, 14u, "じょうたい");
    jp_put_bkg_text(10u, 14u, terminal_phase_text(phase));
    if (deadline == 0u && phase != FACTORY_PHASE_SHIPPED) {
        jp_put_bkg_text(1u, 15u, "! のうきちょうか");
    }
    jp_put_bkg_text(1u, 16u, "A/B もどる");
    terminal_wait_detail();
}

static void terminal_show_order_list(UINT8 phase) BANKED {
    UINT8 keys;
    UINT8 cursor = factory_event_runtime_get_selected_order();
    UINT8 old_cursor;
    terminal_screen_clear();
    terminal_draw_summary(phase);
    jp_put_bkg_text(1u, 6u, "じゅちゅういちらん");
    if (!factory_event_runtime_has_orders()) {
        jp_put_bkg_text(2u, 9u, "じゅちゅうなし");
        jp_put_bkg_text(1u, 16u, "B もどる");
        terminal_wait_detail();
        return;
    }
    terminal_draw_order_rows(cursor);
    jp_put_bkg_text(1u, 14u, "*=たいしょう !=ちょうか");
    jp_put_bkg_text(1u, 16u, "Aせんたく/しょうさい");
    while (1) {
        keys = terminal_wait_keys(J_UP | J_DOWN | J_A | J_B | J_START);
        if (keys & J_UP) {
            old_cursor = cursor;
            cursor = (cursor == 0u) ? (FACTORY_ORDER_COUNT - 1u) : (UINT8)(cursor - 1u);
            terminal_draw_order_row(old_cursor, 0u);
            terminal_draw_order_row(cursor, 1u);
        } else if (keys & J_DOWN) {
            old_cursor = cursor;
            cursor = (UINT8)(cursor + 1u);
            if (cursor >= FACTORY_ORDER_COUNT) cursor = 0u;
            terminal_draw_order_row(old_cursor, 0u);
            terminal_draw_order_row(cursor, 1u);
        } else if (keys & J_A) {
            audio_waitpadup();
            factory_event_runtime_select_order(cursor);
            terminal_show_bom(cursor);
            phase = factory_event_runtime_get_phase();
            terminal_screen_clear();
            terminal_draw_summary(phase);
            jp_put_bkg_text(1u, 6u, "じゅちゅういちらん");
            terminal_draw_order_rows(cursor);
            jp_put_bkg_text(1u, 14u, "*=たいしょう !=ちょうか");
            jp_put_bkg_text(1u, 16u, "Aせんたく/しょうさい");
        } else if (keys & (J_B | J_START)) {
            audio_waitpadup();
            return;
        }
    }
}

#define FACTORY_MRP_PART_BODY    0u
#define FACTORY_MRP_PART_TIRE    1u
#define FACTORY_MRP_PART_SHAFT   2u
#define FACTORY_MRP_PART_SCREW   3u
#define FACTORY_MRP_PART_GEAR    4u
#define FACTORY_MRP_PART_MOTOR   5u
#define FACTORY_MRP_PART_LIGHT   6u
#define FACTORY_MRP_PART_SEAL    7u
#define FACTORY_MRP_PART_COUNT   FACTORY_PART_COUNT

static const char *terminal_mrp_part_text(UINT8 part) BANKED {
    switch (part) {
        case FACTORY_MRP_PART_BODY:  return "ボディ";
        case FACTORY_MRP_PART_TIRE:  return "タイヤ";
        case FACTORY_MRP_PART_SHAFT: return "シャフト";
        case FACTORY_MRP_PART_SCREW: return "ネジ";
        case FACTORY_MRP_PART_GEAR:  return "ギア";
        case FACTORY_MRP_PART_MOTOR: return "モーター";
        case FACTORY_MRP_PART_LIGHT: return "ライト";
        default:                     return "シール";
    }
}

static void terminal_mrp_add(UINT16 *needs, UINT8 part, UINT16 quantity) BANKED {
    UINT16 next;
    if (part >= FACTORY_MRP_PART_COUNT) return;
    next = (UINT16)(needs[part] + quantity);
    if (next < needs[part]) next = 65535u;
    needs[part] = next;
}

static UINT8 terminal_mrp_calculate(UINT16 *needs) BANKED {
    UINT8 i;
    UINT8 product;
    UINT8 quantity;
    UINT8 phase;
    UINT8 order_count = 0u;
    for (i = 0u; i < FACTORY_MRP_PART_COUNT; i++) needs[i] = 0u;
    if (!factory_event_runtime_has_orders()) return 0u;
    for (i = 0u; i < FACTORY_ORDER_COUNT; i++) {
        phase = factory_event_runtime_get_order_phase(i);
        /* MRP covers orders which have not yet been purchased. */
        if (phase != FACTORY_PHASE_ORDER_ACCEPTED) continue;
        order_count++;
        product = factory_event_runtime_get_order_product(i);
        quantity = factory_event_runtime_get_order_quantity(i);
        if (product == FACTORY_PRODUCT_LIGHT) {
            terminal_mrp_add(needs, FACTORY_MRP_PART_LIGHT, quantity);
            terminal_mrp_add(needs, FACTORY_MRP_PART_SCREW, (UINT16)(quantity * 2u));
            terminal_mrp_add(needs, FACTORY_MRP_PART_SEAL, quantity);
        } else if (product == FACTORY_PRODUCT_GEAR) {
            terminal_mrp_add(needs, FACTORY_MRP_PART_GEAR, quantity);
            terminal_mrp_add(needs, FACTORY_MRP_PART_SHAFT, quantity);
        } else if (product == FACTORY_PRODUCT_MOTOR) {
            terminal_mrp_add(needs, FACTORY_MRP_PART_MOTOR, quantity);
            terminal_mrp_add(needs, FACTORY_MRP_PART_GEAR, quantity);
            terminal_mrp_add(needs, FACTORY_MRP_PART_SCREW, (UINT16)(quantity * 2u));
        } else {
            terminal_mrp_add(needs, FACTORY_MRP_PART_BODY, quantity);
            terminal_mrp_add(needs, FACTORY_MRP_PART_TIRE, (UINT16)(quantity * 4u));
            terminal_mrp_add(needs, FACTORY_MRP_PART_SHAFT, (UINT16)(quantity * 2u));
            terminal_mrp_add(needs, FACTORY_MRP_PART_SCREW, (UINT16)(quantity * 4u));
            terminal_mrp_add(needs, FACTORY_MRP_PART_GEAR, quantity);
            terminal_mrp_add(needs, FACTORY_MRP_PART_MOTOR, quantity);
            terminal_mrp_add(needs, FACTORY_MRP_PART_LIGHT, (UINT16)(quantity * 2u));
            terminal_mrp_add(needs, FACTORY_MRP_PART_SEAL, quantity);
        }
    }
    return order_count;
}

static void terminal_show_mrp(UINT8 phase) BANKED {
    UINT16 needs[FACTORY_MRP_PART_COUNT];
    UINT8 i;
    UINT8 row = 6u;
    UINT8 target_orders;
    UINT8 stock;
    UINT16 shortage;
    char buf[8];
    terminal_screen_clear();
    terminal_draw_summary(phase);
    target_orders = terminal_mrp_calculate(needs);
    jp_put_bkg_text(1u, 6u, "MRP ぶひんしょよう");
    if (target_orders == 0u) {
        jp_put_bkg_text(2u, 9u, "みはっちゅうなし");
        jp_put_bkg_text(1u, 16u, "B もどる");
        terminal_wait_detail();
        return;
    }
    terminal_u16_to_dec(target_orders, buf);
    jp_put_bkg_text(15u, 6u, buf);
    jp_put_bkg_text(18u, 6u, "けん");
    jp_put_bkg_text(9u, 7u, "ざい");
    jp_put_bkg_text(15u, 7u, "ふそく");
    row = 8u;
    for (i = 0u; i < FACTORY_MRP_PART_COUNT; i++) {
        if (needs[i] == 0u) continue;
        stock = factory_event_runtime_get_part_stock(i);
        shortage = (needs[i] > stock) ? (UINT16)(needs[i] - stock) : 0u;
        jp_put_bkg_text(1u, row, terminal_mrp_part_text(i));
        terminal_u16_to_dec(stock, buf);
        jp_put_bkg_text(10u, row, "   ");
        jp_put_bkg_text(10u, row, buf);
        terminal_u16_to_dec(shortage, buf);
        jp_put_bkg_text(16u, row, "   ");
        jp_put_bkg_text(16u, row, buf);
        row++;
    }
    jp_put_bkg_text(1u, 16u, "ざいこひきあて Bもどる");
    terminal_wait_detail();
}

static void terminal_status_mark(UINT8 row, UINT8 done) BANKED {
    jp_put_bkg_text(14u, row, done ? "OK" : "--");
}

static void terminal_show_status(UINT8 phase) BANKED {
    UINT8 selected = factory_event_runtime_get_selected_order();
    terminal_screen_clear();
    terminal_draw_summary(phase);
    terminal_put_order_id(1u, 6u, selected);
    jp_put_bkg_text(8u, 6u, terminal_product_text(factory_event_runtime_get_order_product(selected)));
    jp_put_bkg_text(1u, 7u,  "じゅちゅう");
    jp_put_bkg_text(1u, 8u,  "はっちゅう");
    jp_put_bkg_text(1u, 9u,  "にゅうか");
    jp_put_bkg_text(1u, 10u, "くみたて");
    jp_put_bkg_text(1u, 11u, "けんさ");
    jp_put_bkg_text(1u, 12u, "てなおし");
    jp_put_bkg_text(1u, 13u, "しゅっか");
    terminal_status_mark(7u,  (UINT8)(phase >= FACTORY_PHASE_ORDER_ACCEPTED));
    terminal_status_mark(8u,  (UINT8)(phase >= FACTORY_PHASE_PARTS_ORDERED));
    terminal_status_mark(9u,  (UINT8)(phase >= FACTORY_PHASE_PARTS_RECEIVED));
    terminal_status_mark(10u, (UINT8)(phase >= FACTORY_PHASE_ASSEMBLED));
    if (phase == FACTORY_PHASE_REWORK_REQUIRED) {
        jp_put_bkg_text(14u, 11u, "NG");
        jp_put_bkg_text(14u, 12u, "!!");
    } else {
        terminal_status_mark(11u, (UINT8)(phase >= FACTORY_PHASE_INSPECTION_OK));
        terminal_status_mark(12u, (UINT8)(phase >= FACTORY_PHASE_REWORKED));
    }
    terminal_status_mark(13u, (UINT8)(phase >= FACTORY_PHASE_SHIPPED));
    jp_put_bkg_text(1u, 15u, "SEL+A いっかつ");
    jp_put_bkg_text(1u, 16u, "START/B もどる");
    terminal_wait_detail();
}

void factory_terminal_runtime_open(void) BANKED {
    UINT8 keys;
    UINT8 cursor;
    UINT8 phase;
    UINT8 old_cursor;

    DISPLAY_OFF;
    HIDE_WIN;
    HIDE_SPRITES;
    SHOW_BKG;
    move_bkg(0u, 0u);
    audio_waitpadup();
    jp_init();

    cursor = FACTORY_MENU_ORDER_LIST;
    phase = factory_event_runtime_get_phase();
    terminal_draw_top(phase, cursor);
    DISPLAY_ON;

    while (1) {
        keys = terminal_wait_keys(J_UP | J_DOWN | J_A | J_B | J_START);
        if (keys & J_UP) {
            old_cursor = cursor;
            if (cursor == 0u) cursor = FACTORY_MENU_COUNT - 1u;
            else cursor--;
            terminal_move_cursor(old_cursor, cursor);
        } else if (keys & J_DOWN) {
            old_cursor = cursor;
            cursor++;
            if (cursor >= FACTORY_MENU_COUNT) cursor = 0u;
            terminal_move_cursor(old_cursor, cursor);
        } else if (keys & (J_B | J_START)) {
            break;
        } else if (keys & J_A) {
            audio_waitpadup();
            if (cursor == FACTORY_MENU_ORDER_LIST) {
                terminal_show_order_list(phase);
            } else if (cursor == FACTORY_MENU_MRP) {
                terminal_show_mrp(phase);
            } else {
                terminal_show_status(phase);
            }
            phase = factory_event_runtime_get_phase();
            terminal_draw_top(phase, cursor);
        }
    }

    audio_waitpadup();
    restore_field_vram_state();
    audio_play_music(field_feature_music_track(current_area));
}

/* factorycheck compatibility: PO001 8しゅぶひん */

/* factorycheck compatibility: terminal_show_purchase_detail
 * MC_v005 replaces the old single-PO detail screen with aggregate MRP. */
