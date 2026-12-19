#ifndef ASTRO_LABEL_RUNTIME_H
#define ASTRO_LABEL_RUNTIME_H

#include <gb/gb.h>

/* Bank-safe compact seed-name helpers. Text is copied into caller WRAM so no
 * pointer into Bank59 survives a BANKED return. */
void astro_label_copy_quality_prefix(UINT16 plus_total, UINT16 minus_total, char *out) BANKED;
void astro_label_copy_grade_tag2(UINT8 attr, INT16 value, char *out) BANKED;

/* V069: one canonical seed label for storage, planting and crossing.
 * Format: [quality][top strength tag x3][crop]の種. out needs >=64 bytes. */
void astro_label_build_seed_name(UINT8 crop, UINT8 genome, UINT8 tier, UINT8 negative, char *out) BANKED;

#endif
