#ifndef FACTORY_EVENT_RUNTIME_H
#define FACTORY_EVENT_RUNTIME_H

#include <gb/gb.h>

#define FACTORY_ORDER_COUNT             4u
#define FACTORY_PRODUCT_MINICAR          0u
#define FACTORY_PRODUCT_LIGHT            1u
#define FACTORY_PRODUCT_GEAR             2u
#define FACTORY_PRODUCT_MOTOR            3u

#define FACTORY_PART_BODY                 0u
#define FACTORY_PART_TIRE                 1u
#define FACTORY_PART_SHAFT                2u
#define FACTORY_PART_SCREW                3u
#define FACTORY_PART_GEAR                 4u
#define FACTORY_PART_MOTOR                5u
#define FACTORY_PART_LIGHT                6u
#define FACTORY_PART_SEAL                 7u
#define FACTORY_PART_COUNT                8u

#define FACTORY_PHASE_NONE               0u
#define FACTORY_PHASE_ORDER_ACCEPTED     1u
#define FACTORY_PHASE_PARTS_ORDERED      2u
#define FACTORY_PHASE_PARTS_RECEIVED     3u
#define FACTORY_PHASE_ASSEMBLED          4u
#define FACTORY_PHASE_REWORK_REQUIRED    5u
#define FACTORY_PHASE_REWORKED           6u
#define FACTORY_PHASE_INSPECTION_OK      7u
#define FACTORY_PHASE_SHIPPED            8u

BANKREF_EXTERN(factory_event_runtime_bank)

UINT8 factory_event_runtime_handle(UINT8 event_id, UINT8 current_area) BANKED;
UINT8 factory_event_runtime_has_orders(void) BANKED;
UINT8 factory_event_runtime_get_phase(void) BANKED;
UINT8 factory_event_runtime_get_selected_order(void) BANKED;
void factory_event_runtime_select_order(UINT8 order_index) BANKED;
UINT8 factory_event_runtime_get_order_phase(UINT8 order_index) BANKED;
UINT8 factory_event_runtime_get_order_product(UINT8 order_index) BANKED;
UINT8 factory_event_runtime_get_order_quantity(UINT8 order_index) BANKED;
UINT8 factory_event_runtime_get_order_deadline(UINT8 order_index) BANKED;
UINT16 factory_event_runtime_get_order_reward(UINT8 order_index) BANKED;
UINT16 factory_event_runtime_get_order_cost(UINT8 order_index) BANKED;
UINT8 factory_event_runtime_get_part_stock(UINT8 part) BANKED;
void factory_event_runtime_show_status(void) BANKED;
void factory_event_runtime_show_help(void) BANKED;

#endif
