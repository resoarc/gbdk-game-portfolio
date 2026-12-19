#pragma bank 61
#include <gb/gb.h>
#include "astro_crop_runtime.h"
#include "menu_text_dict.h"

BANKREF(astro_crop_runtime_bank)

typedef struct AstroCropBase {
    UINT8 sweet, size, vigor, rare;
    UINT16 base_price;
    UINT8 family;
    UINT16 mendel;
    UINT8 growth_interval;
    UINT8 boost_attr1;
    INT8 boost_pos1;
    INT8 boost_neg1;
    UINT8 boost_attr2;
    INT8 boost_pos2;
    INT8 boost_neg2;
} AstroCropBase;

/* Each attribute uses eight binary loci.  The weights intentionally sum to
 * exactly 100, so filling every locus reaches the next 100-point fixation.
 * This makes "which dot do I gain/lose?" matter instead of only popcount. */
static const UINT8 gene_weights[ASTRO_GENE_LOCUS_COUNT] = {20u, 8u, 3u, 15u, 30u, 5u, 12u, 7u};


static const AstroCropBase crop_base[ASTRO_CROP_COUNT + 1u] = {
    {0u,0u,0u,0u,0u,0u,0u,1u,0xFFu,0,0,0xFFu,0,0},
    {6u,8u,11u,1u,12u,1u,2u,1u,4u,1,-1,255u,0,0},
    {9u,3u,9u,1u,12u,1u,4u,1u,1u,1,-1,255u,0,0},
    {12u,8u,7u,2u,12u,2u,5u,1u,2u,1,-1,255u,0,0},
    {5u,3u,5u,2u,12u,1u,6u,1u,8u,1,-1,255u,0,0},
    {8u,8u,12u,2u,12u,0u,7u,1u,8u,1,-1,255u,0,0},
    {11u,3u,10u,3u,12u,1u,8u,2u,2u,1,-1,255u,0,0},
    {4u,8u,8u,3u,12u,0u,9u,2u,2u,2,-1,255u,0,0},
    {7u,3u,6u,3u,12u,2u,9u,1u,3u,1,-1,255u,0,0},
    {10u,8u,4u,4u,12u,1u,10u,2u,1u,2,-1,255u,0,0},
    {3u,3u,11u,4u,12u,0u,11u,1u,0u,1,-1,255u,0,0},
    {6u,8u,9u,4u,12u,2u,11u,1u,2u,1,-1,255u,0,0},
    {9u,3u,7u,5u,13u,1u,12u,3u,4u,2,-1,255u,0,0},
    {12u,8u,5u,5u,13u,0u,13u,2u,8u,1,-1,255u,0,0},
    {5u,3u,12u,5u,13u,2u,13u,3u,0u,1,-1,255u,0,0},
    {8u,8u,10u,6u,13u,1u,14u,1u,1u,1,-1,255u,0,0},
    {11u,3u,8u,6u,13u,2u,14u,1u,6u,1,-1,255u,0,0},
    {4u,8u,6u,6u,13u,0u,15u,2u,1u,1,-1,255u,0,0},
    {7u,3u,4u,7u,13u,2u,15u,2u,3u,1,-1,255u,0,0},
    {10u,8u,11u,7u,14u,1u,30u,2u,8u,2,-2,255u,0,0},
    {3u,3u,9u,7u,15u,0u,45u,3u,3u,2,-2,255u,0,0},
    {6u,8u,7u,8u,15u,2u,45u,2u,6u,2,-2,255u,0,0},
    {9u,3u,5u,8u,17u,0u,60u,3u,0u,1,-1,255u,0,0},
    {12u,8u,12u,8u,17u,2u,60u,2u,0u,1,-1,255u,0,0},
    {5u,3u,10u,9u,19u,0u,90u,2u,5u,2,-2,255u,0,0},
    {8u,8u,8u,9u,19u,1u,90u,2u,6u,2,-2,255u,0,0},
    {11u,3u,6u,9u,19u,2u,90u,6u,1u,3,-2,7u,2,-2},
    {4u,8u,4u,10u,22u,1u,120u,4u,4u,3,-2,5u,2,-2},
    {7u,3u,11u,10u,24u,0u,150u,2u,0u,2,-2,255u,0,0},
    {10u,8u,9u,10u,24u,2u,150u,3u,0u,3,-2,7u,2,-2},
    {3u,3u,7u,11u,37u,1u,300u,2u,8u,3,-2,3u,2,-2},
    {6u,8u,5u,11u,49u,0u,450u,4u,5u,2,-2,255u,0,0},
    {9u,3u,12u,11u,49u,2u,450u,3u,2u,3,-2,6u,2,-2},
    {12u,8u,10u,12u,62u,0u,600u,4u,7u,2,-2,255u,0,0},
    {5u,3u,8u,12u,62u,1u,600u,6u,0u,2,-2,5u,2,-2},
    {8u,8u,6u,12u,99u,0u,1050u,2u,0u,2,-2,6u,2,-2},
    {11u,3u,4u,13u,149u,2u,1650u,6u,0u,2,-2,7u,2,-2}
};

static UINT8 mix8(UINT8 a, UINT8 b) {
    UINT8 x=(UINT8)(a*37u+b*73u+0x5Bu);
    x^=(UINT8)(x<<3);
    x^=(UINT8)(x>>5);
    return x;
}

static UINT8 clamp_stat(INT16 v) {
    if (v < 1) return 1u;
    if (v > 15) return 15u;
    return (UINT8)v;
}

static UINT8 gene_sum(UINT8 genome) {
    UINT8 i, sum=0u;
    for(i=0u;i<ASTRO_GENE_LOCUS_COUNT;i++) if(genome & (UINT8)(1u<<i)) sum=(UINT8)(sum+gene_weights[i]);
    return sum;
}

const char *astro_crop_name(UINT8 crop_id) BANKED {
    if(crop_id>ASTRO_CROP_COUNT)crop_id=0u;
    return menu_dict_astro_crop_name(crop_id);
}

const char *astro_crop_trait_name(UINT8 crop_id) BANKED {
    if(crop_id==0u||crop_id>ASTRO_CROP_COUNT)return menu_dict_message(MENU_DICT_MSG_ASTRO_CROP_NONE);
    switch(crop_base[crop_id].boost_attr1){
        case 0u:return menu_dict_message(MENU_DICT_MSG_ASTRO_TRAIT_SWEET);
        case 1u:return menu_dict_message(MENU_DICT_MSG_ASTRO_TRAIT_SIZE);
        case 2u:return menu_dict_message(MENU_DICT_MSG_ASTRO_TRAIT_VIGOR);
        default:return menu_dict_message(MENU_DICT_MSG_ASTRO_TRAIT_RARE);
    }
}

void astro_crop_base_stats(UINT8 crop_id, UINT8 *sweet, UINT8 *size, UINT8 *vigor, UINT8 *rare) BANKED {
    if (crop_id > ASTRO_CROP_COUNT) crop_id=0u;
    if (sweet) *sweet=crop_base[crop_id].sweet;
    if (size) *size=crop_base[crop_id].size;
    if (vigor) *vigor=crop_base[crop_id].vigor;
    if (rare) *rare=crop_base[crop_id].rare;
}

UINT8 astro_crop_gene_weight(UINT8 locus) BANKED {
    if(locus>=ASTRO_GENE_LOCUS_COUNT)return 0u;
    return gene_weights[locus];
}

INT16 astro_crop_gene_value(UINT8 genome, UINT8 fixed_tier, UINT8 negative) BANKED {
    INT16 value;
    UINT16 magnitude=(UINT16)fixed_tier*100u+(UINT16)gene_sum(genome);
    if(negative){
        if(magnitude>200u)magnitude=200u;
        value=-(INT16)magnitude;
        if(value<ASTRO_GENE_NEGATIVE_MIN)value=ASTRO_GENE_NEGATIVE_MIN;
    }else{
        if(magnitude>300u)magnitude=300u;
        value=(INT16)magnitude;
        if(value>ASTRO_GENE_POSITIVE_MAX)value=ASTRO_GENE_POSITIVE_MAX;
    }
    return value;
}

UINT8 astro_crop_gene_rank_level(INT16 value) BANKED {
    if(value>=300)return 12u;      /* FINAL */
    if(value>=262)return 11u;      /* +8 */
    if(value>=232)return 10u;      /* +7 */
    if(value>=203)return 9u;       /* +6 */
    if(value>=200)return 8u;       /* GREAT */
    if(value>=162)return 7u;       /* +5 */
    if(value>=132)return 6u;       /* +4 */
    if(value>=103)return 5u;       /* +3 */
    if(value>=100)return 4u;       /* GOOD */
    if(value>=73)return 3u;        /* +2 */
    if(value>=43)return 2u;        /* +1 */
    if(value>=3)return 1u;
    if(value<=-200)return 20u;     /* T.END */
    if(value<=-160)return 19u;     /* -7 */
    if(value<=-130)return 18u;     /* -6 */
    if(value<=-103)return 17u;     /* -5 */
    if(value<=-100)return 16u;     /* DEVIL */
    if(value<=-60)return 15u;      /* -4 */
    if(value<=-30)return 14u;      /* -3 */
    if(value<=-3)return 13u;       /* -2 */
    return 0u;                     /* BAD/neutral */
}

const char *astro_crop_gene_rank_name(INT16 value) BANKED {
    static const UINT8 rank_msg[21] = {
        MENU_DICT_MSG_ASTRO_RANK_BAD, MENU_DICT_MSG_ASTRO_RANK_P0, MENU_DICT_MSG_ASTRO_RANK_P1,
        MENU_DICT_MSG_ASTRO_RANK_P2, MENU_DICT_MSG_ASTRO_RANK_GOOD, MENU_DICT_MSG_ASTRO_RANK_P3,
        MENU_DICT_MSG_ASTRO_RANK_P4, MENU_DICT_MSG_ASTRO_RANK_P5, MENU_DICT_MSG_ASTRO_RANK_GREAT,
        MENU_DICT_MSG_ASTRO_RANK_P6, MENU_DICT_MSG_ASTRO_RANK_P7, MENU_DICT_MSG_ASTRO_RANK_P8,
        MENU_DICT_MSG_ASTRO_RANK_FINAL, MENU_DICT_MSG_ASTRO_RANK_M2, MENU_DICT_MSG_ASTRO_RANK_M3,
        MENU_DICT_MSG_ASTRO_RANK_M4, MENU_DICT_MSG_ASTRO_RANK_DEVIL, MENU_DICT_MSG_ASTRO_RANK_M5,
        MENU_DICT_MSG_ASTRO_RANK_M6, MENU_DICT_MSG_ASTRO_RANK_M7, MENU_DICT_MSG_ASTRO_RANK_TEND
    };
    UINT8 r=astro_crop_gene_rank_level(value);
    if(r>=21u)r=0u;
    return menu_dict_message(rank_msg[r]);
}

UINT8 astro_crop_make_genome(UINT8 crop_id, UINT8 day, UINT8 salt) BANKED {
    UINT8 r=mix8((UINT8)(crop_id+day),salt), out=0u;
    /* Shop/initial seeds start sparse.  Their low information content makes
     * early breeding readable and leaves room for deliberate locus gains. */
    out |= (UINT8)(1u << (r & 7u));
    if((r & 0x18u)==0x18u) out |= (UINT8)(1u << ((r>>3u)&7u));
    return out;
}

void astro_crop_decode_genome(UINT8 crop_id, UINT8 genome, UINT8 *sweet, UINT8 *size, UINT8 *vigor, UINT8 *rare) BANKED {
    UINT8 s,z,v,r;
    INT16 delta;
    if (crop_id==0u || crop_id>ASTRO_CROP_COUNT) {
        if(sweet)*sweet=0u;if(size)*size=0u;if(vigor)*vigor=0u;if(rare)*rare=0u;return;
    }
    s=crop_base[crop_id].sweet; z=crop_base[crop_id].size; v=crop_base[crop_id].vigor; r=crop_base[crop_id].rare;
    delta=(INT16)gene_sum(genome)/20;
    switch(crop_base[crop_id].boost_attr1){
        case 0u:s=clamp_stat((INT16)s+delta);break;
        case 1u:z=clamp_stat((INT16)z+delta);break;
        case 2u:v=clamp_stat((INT16)v+delta);break;
        default:r=clamp_stat((INT16)r+delta);break;
    }
    if(sweet)*sweet=s;if(size)*size=z;if(vigor)*vigor=v;if(rare)*rare=r;
}

UINT8 astro_crop_quality_advanced(UINT8 crop_id, UINT8 genome, UINT8 fixed_tier, UINT8 negative) BANKED {
    INT16 attr=astro_crop_gene_value(genome,fixed_tier,negative);
    INT16 score=attr;
    if(score<0)score=-score;
    if(score>=260)return ASTRO_QUALITY_S;
    if(score>=200)return ASTRO_QUALITY_A;
    if(score>=130)return ASTRO_QUALITY_B;
    if(score>=70)return ASTRO_QUALITY_C;
    return ASTRO_QUALITY_D;
}

UINT8 astro_crop_quality(UINT8 crop_id, UINT8 genome) BANKED {
    return astro_crop_quality_advanced(crop_id,genome,0u,0u);
}

const char *astro_crop_quality_name(UINT8 q) BANKED {
    static const UINT8 quality_msg[ASTRO_QUALITY_COUNT] = {
        MENU_DICT_MSG_ASTRO_QUALITY_D, MENU_DICT_MSG_ASTRO_QUALITY_C, MENU_DICT_MSG_ASTRO_QUALITY_B,
        MENU_DICT_MSG_ASTRO_QUALITY_A, MENU_DICT_MSG_ASTRO_QUALITY_S
    };
    if(q>=ASTRO_QUALITY_COUNT)q=0u;
    return menu_dict_message(quality_msg[q]);
}

UINT16 astro_crop_mendel(UINT8 crop_id) BANKED { if(crop_id==0u||crop_id>ASTRO_CROP_COUNT)return 0u; return crop_base[crop_id].mendel; }
UINT8 astro_crop_family(UINT8 crop_id) BANKED { if(crop_id==0u||crop_id>ASTRO_CROP_COUNT)return 0u; return crop_base[crop_id].family; }
UINT8 astro_crop_growth_interval(UINT8 crop_id) BANKED { if(crop_id==0u||crop_id>ASTRO_CROP_COUNT)return 1u; return crop_base[crop_id].growth_interval; }
UINT8 astro_crop_boost_attr(UINT8 crop_id, UINT8 which) BANKED { if(crop_id==0u||crop_id>ASTRO_CROP_COUNT)return 0xFFu; return which?crop_base[crop_id].boost_attr2:crop_base[crop_id].boost_attr1; }
INT8 astro_crop_boost_pos(UINT8 crop_id, UINT8 which) BANKED { if(crop_id==0u||crop_id>ASTRO_CROP_COUNT)return 0; return which?crop_base[crop_id].boost_pos2:crop_base[crop_id].boost_pos1; }
INT8 astro_crop_boost_neg(UINT8 crop_id, UINT8 which) BANKED { if(crop_id==0u||crop_id>ASTRO_CROP_COUNT)return 0; return which?crop_base[crop_id].boost_neg2:crop_base[crop_id].boost_neg1; }

UINT16 astro_crop_sell_price(UINT8 crop_id, UINT8 q) BANKED {
    static const UINT8 pct[ASTRO_QUALITY_COUNT]={55u,80u,100u,145u,220u};
    UINT16 v;
    if(crop_id==0u||crop_id>ASTRO_CROP_COUNT)return 0u;
    if(q>=ASTRO_QUALITY_COUNT)q=0u;
    v=(UINT16)(crop_base[crop_id].base_price*pct[q]);
    v=(UINT16)((v+50u)/100u);
    /* A harvested vegetable is always worth a little more than the 10G
     * starter seed, even at D quality. */
    if(v<12u)v=12u;
    return v;
}

UINT8 astro_crop_cross(UINT8 a, UINT8 b, UINT8 day, UINT8 salt, UINT8 *mutated) BANKED {
    UINT8 r=mix8((UINT8)(a*11u+b*17u+day),salt);
    UINT16 target;
    UINT8 i,count=0u,pick=0u,out;
    if(mutated)*mutated=0u;
    if(a==0u||a>ASTRO_CROP_COUNT||b==0u||b>ASTRO_CROP_COUNT)return a?a:b;

    target=(UINT16)(crop_base[a].mendel+crop_base[b].mendel);
    /* MENDEL mutation: exact sum, 25% trigger. */
    if((r&3u)==0u){
        for(i=1u;i<=ASTRO_CROP_COUNT;i++)if(crop_base[i].mendel==target)count++;
        if(count){
            pick=(UINT8)((r>>2u)%count);
            count=0u;
            for(i=1u;i<=ASTRO_CROP_COUNT;i++){
                if(crop_base[i].mendel!=target)continue;
                if(count==pick){if(mutated)*mutated=1u;return i;}
                count++;
            }
        }
    }
    if(a==b)return a;
    /* No MENDEL mutation: family match slightly favors the higher-MENDEL parent. */
    if(crop_base[a].family==crop_base[b].family)
        out=(crop_base[a].mendel>=crop_base[b].mendel)?a:b;
    else out=(r&1u)?a:b;
    return out;
}

UINT8 astro_crop_cross_genome(UINT8 a, UINT8 b, UINT8 day, UINT8 salt) BANKED {
    UINT8 r=mix8(day,salt);
    UINT8 out=0u;
    UINT8 i,bit;
    for(i=0u;i<8u;i++){
        bit=(UINT8)(1u<<i);
        if(r&bit)out=(UINT8)(out|(b&bit));
        else out=(UINT8)(out|(a&bit));
    }
    return out;
}

void astro_crop_cross_gene_state(UINT8 genome_a, UINT8 tier_a, UINT8 negative_a,
                                 UINT8 genome_b, UINT8 tier_b, UINT8 negative_b,
                                 UINT8 day, UINT8 salt,
                                 UINT8 *out_genome, UINT8 *out_tier, UINT8 *out_negative,
                                 UINT8 *fixed_now) BANKED {
    UINT8 genome;
    (void)tier_a; (void)negative_a; (void)tier_b; (void)negative_b;
    if(fixed_now)*fixed_now=0u;
    genome=astro_crop_cross_genome(genome_a,genome_b,day,salt);
    if(out_genome)*out_genome=genome;
    if(out_tier)*out_tier=0u;
    if(out_negative)*out_negative=0u;
}
