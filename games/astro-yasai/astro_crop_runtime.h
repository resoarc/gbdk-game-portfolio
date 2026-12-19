#ifndef ASTRO_CROP_RUNTIME_H
#define ASTRO_CROP_RUNTIME_H
#include <gb/gb.h>

#define ASTRO_CROP_NONE       0u
#define ASTRO_CROP_SHIMAIMO    1u
#define ASTRO_CROP_BEAN        ASTRO_CROP_SHIMAIMO
#define ASTRO_CROP_COUNT       36u

#define ASTRO_QUALITY_D 0u
#define ASTRO_QUALITY_C 1u
#define ASTRO_QUALITY_B 2u
#define ASTRO_QUALITY_A 3u
#define ASTRO_QUALITY_S 4u
#define ASTRO_QUALITY_COUNT 5u

#define ASTRO_GENE_LOCUS_COUNT 8u
#define ASTRO_GENE_POSITIVE_MAX 300
#define ASTRO_GENE_NEGATIVE_MIN -200

const char *astro_crop_name(UINT8 crop_id) BANKED;
const char *astro_crop_trait_name(UINT8 crop_id) BANKED;
void astro_crop_base_stats(UINT8 crop_id, UINT8 *sweet, UINT8 *size, UINT8 *vigor, UINT8 *rare) BANKED;
UINT8 astro_crop_make_genome(UINT8 crop_id, UINT8 day, UINT8 salt) BANKED;
void astro_crop_decode_genome(UINT8 crop_id, UINT8 genome, UINT8 *sweet, UINT8 *size, UINT8 *vigor, UINT8 *rare) BANKED;
UINT8 astro_crop_gene_weight(UINT8 locus) BANKED;
INT16 astro_crop_gene_value(UINT8 genome, UINT8 fixed_tier, UINT8 negative) BANKED;
const char *astro_crop_gene_rank_name(INT16 value) BANKED;
UINT8 astro_crop_gene_rank_level(INT16 value) BANKED;
UINT8 astro_crop_quality(UINT8 crop_id, UINT8 genome) BANKED;
UINT8 astro_crop_quality_advanced(UINT8 crop_id, UINT8 genome, UINT8 fixed_tier, UINT8 negative) BANKED;
const char *astro_crop_quality_name(UINT8 quality) BANKED;
UINT16 astro_crop_sell_price(UINT8 crop_id, UINT8 quality) BANKED;
UINT16 astro_crop_mendel(UINT8 crop_id) BANKED;
UINT8 astro_crop_family(UINT8 crop_id) BANKED;
UINT8 astro_crop_growth_interval(UINT8 crop_id) BANKED;
UINT8 astro_crop_boost_attr(UINT8 crop_id, UINT8 which) BANKED;
INT8 astro_crop_boost_pos(UINT8 crop_id, UINT8 which) BANKED;
INT8 astro_crop_boost_neg(UINT8 crop_id, UINT8 which) BANKED;
UINT8 astro_crop_cross(UINT8 crop_a, UINT8 crop_b, UINT8 day, UINT8 salt, UINT8 *mutated) BANKED;
UINT8 astro_crop_cross_genome(UINT8 genome_a, UINT8 genome_b, UINT8 day, UINT8 salt) BANKED;
void astro_crop_cross_gene_state(UINT8 genome_a, UINT8 tier_a, UINT8 negative_a,
                                 UINT8 genome_b, UINT8 tier_b, UINT8 negative_b,
                                 UINT8 day, UINT8 salt,
                                 UINT8 *out_genome, UINT8 *out_tier, UINT8 *out_negative,
                                 UINT8 *fixed_now) BANKED;

#endif
