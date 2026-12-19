#ifndef ASTRO_CROSS_BRIDGE_H
#define ASTRO_CROSS_BRIDGE_H

#include <gb/gb.h>
#include "astro_farm_save_layout.h"

/* Narrow bridge into FARM state/UI helpers that remain owned by Bank62.
 * Cross runtime never receives pointers to Bank62 string literals; the append
 * helpers copy those strings into caller WRAM while Bank62 is selected. */
UINT8 astro_cross_bridge_wait_press(void) BANKED;
void astro_cross_bridge_wait_release(void) BANKED;
void astro_cross_bridge_screen_begin(void) BANKED;
void astro_cross_bridge_screen_end(void) BANKED;

UINT8 astro_cross_bridge_day_get(void) BANKED;
UINT8 astro_cross_bridge_seed_capacity(void) BANKED;
UINT8 astro_cross_bridge_seed_count(UINT8 slot) BANKED;
UINT8 astro_cross_bridge_seed_crop(UINT8 slot) BANKED;
UINT8 astro_cross_bridge_seed_tier(UINT8 slot) BANKED;
UINT8 astro_cross_bridge_seed_negative(UINT8 slot) BANKED;
UINT8 astro_cross_bridge_seed_genome(UINT8 slot) BANKED;
void astro_cross_bridge_seed_set_count(UINT8 slot, UINT8 count) BANKED;
void astro_cross_bridge_seed_set(UINT8 slot, UINT8 crop, UINT8 tier, UINT8 negative, UINT8 genome, UINT8 count) BANKED;
UINT8 astro_cross_bridge_seed_add(UINT8 crop, UINT8 tier, UINT8 negative, UINT8 genome, UINT8 amount) BANKED;
void astro_cross_bridge_discover(UINT8 crop) BANKED;

INT16 astro_cross_bridge_gene_value(UINT8 genome, UINT8 tier, UINT8 negative, UINT8 attr) BANKED;
UINT8 astro_cross_bridge_apply_crop_seed_boost(UINT8 crop, UINT8 genome, UINT8 which, UINT8 salt) BANKED;
UINT8 astro_cross_bridge_append_attr_short(char *dst, UINT8 pos, UINT8 attr) BANKED;
UINT8 astro_cross_bridge_append_param_grade(char *dst, UINT8 pos, UINT8 attr, INT16 value) BANKED;
void astro_cross_bridge_draw_gene_overview(UINT8 genome, UINT8 tier, UINT8 negative) BANKED;

#endif
