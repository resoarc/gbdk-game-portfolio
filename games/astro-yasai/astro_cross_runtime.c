#pragma bank 60

#include <gb/gb.h>
#include "astro_cross_runtime.h"
#include "astro_cross_bridge.h"
#include "astro_crop_runtime.h"
#include "astro_label_runtime.h"
#include "jpfont.h"

/* V063: crossing UI/prediction/runtime split out of Bank62.
 * Bank60 is free in PROFILE=FARM. PROFILE=RPG owns Bank60 with
 * scenario_interior.c, but FEATURE_ASTRO_APP=0 there so this module is not linked. */

static UINT8 astro_cross_text_append(char *dst, UINT8 pos, const char *src) {
    while (*src != '\0') {
        if (pos >= 62u) break;
        dst[pos++] = *src++;
    }
    dst[pos] = '\0';
    return pos;
}

static UINT8 astro_cross_text_append_u16(char *dst, UINT8 pos, UINT16 value) {
    UINT16 div=1000u; UINT8 started=0u;
    while(div){
        UINT8 digit=(UINT8)(value/div);
        if(digit || started || div==1u){ if(pos<62u)dst[pos++]=(char)('0'+digit); started=1u; }
        value=(UINT16)(value%div); div=(UINT16)(div/10u);
    }
    dst[pos]='\0'; return pos;
}

static UINT8 astro_cross_can_use_slot(UINT8 slot){return astro_cross_bridge_seed_count(slot)?1u:0u;}
static UINT8 astro_cross_first_used(void){
    UINT8 i,cap=astro_cross_bridge_seed_capacity();
    for(i=0u;i<cap;i++)if(astro_cross_can_use_slot(i))return i;
    return 0xFFu;
}
static UINT8 astro_cross_step_used(UINT8 slot,UINT8 forward){
    UINT8 i,next=slot,cap=astro_cross_bridge_seed_capacity();
    if(!cap)return slot;
    for(i=0u;i<cap;i++){
        if(forward)next=(UINT8)((next+1u)%cap);
        else next=(next==0u)?(UINT8)(cap-1u):(UINT8)(next-1u);
        if(astro_cross_can_use_slot(next))return next;
    }
    return slot;
}
static UINT8 astro_cross_default_second(UINT8 first){
    UINT8 other=astro_cross_step_used(first,1u);
    return astro_cross_can_use_slot(other)?other:first;
}
static UINT8 astro_cross_pair_available(UINT8 a,UINT8 b){
    if(!astro_cross_can_use_slot(a)||!astro_cross_can_use_slot(b))return 0u;
    if(a==b && astro_cross_bridge_seed_count(a)<2u)return 0u;
    return 1u;
}


static void astro_cross_draw_parent(UINT8 y,const char *label,UINT8 slot,UINT8 active){
    char line[64];char seed_name[64];UINT8 pos=0u;
    line[0]='\0';seed_name[0]='\0';
    pos=astro_cross_text_append(line,pos,active?">":" ");
    pos=astro_cross_text_append(line,pos,label);
    if(astro_cross_bridge_seed_count(slot)){
        astro_label_build_seed_name(astro_cross_bridge_seed_crop(slot),
                                    astro_cross_bridge_seed_genome(slot),
                                    astro_cross_bridge_seed_tier(slot),
                                    astro_cross_bridge_seed_negative(slot),seed_name);
        pos=astro_cross_text_append(line,pos,seed_name);
    }else pos=astro_cross_text_append(line,pos,"なし");
    jp_put_bkg_text(1u,y,"                  ");
    jp_put_bkg_text(1u,y,line);
}

static void astro_cross_make_preview(UINT8 a_slot,UINT8 b_slot,UINT8 salt,
                                     UINT8 *child,UINT8 *genome,UINT8 *tier,
                                     UINT8 *negative,UINT8 *mutated){
    UINT8 a,b,fixed_now=0u,m=0u,c=0u,g=0u,t=0u,n=0u;
    if(!astro_cross_pair_available(a_slot,b_slot)){
        if(child)*child=0u;if(genome)*genome=0u;if(tier)*tier=0u;
        if(negative)*negative=0u;if(mutated)*mutated=0u;return;
    }
    a=astro_cross_bridge_seed_crop(a_slot);b=astro_cross_bridge_seed_crop(b_slot);
    c=astro_crop_cross(a,b,astro_cross_bridge_day_get(),salt,&m);
    astro_crop_cross_gene_state(
        astro_cross_bridge_seed_genome(a_slot),astro_cross_bridge_seed_tier(a_slot),astro_cross_bridge_seed_negative(a_slot),
        astro_cross_bridge_seed_genome(b_slot),astro_cross_bridge_seed_tier(b_slot),astro_cross_bridge_seed_negative(b_slot),
        astro_cross_bridge_day_get(),(UINT8)(salt+17u),&g,&t,&n,&fixed_now);

    /* The preview includes the child's specialty mutation too. SELECT later
     * consumes exactly this same salt, so preview and result stay identical. */
    g=astro_cross_bridge_apply_crop_seed_boost(c,g,0u,(UINT8)(salt+31u));
    if(astro_crop_boost_attr(c,1u)!=0xFFu)
        g=astro_cross_bridge_apply_crop_seed_boost(c,g,1u,(UINT8)(salt+47u));

    if(child)*child=c;if(genome)*genome=g;if(tier)*tier=t;
    if(negative)*negative=n;if(mutated)*mutated=m;
}

static void astro_cross_draw_prediction(UINT8 a_slot,UINT8 b_slot,UINT8 salt){
    UINT8 child,genome,tier,negative,mutated;
    UINT8 attr,pick,k,row=9u,limit;
    UINT16 used=0u,mag,best_mag;
    INT16 v;
    char line[32];UINT8 pos;

    jp_put_bkg_text(1u,9u,"                  ");
    jp_put_bkg_text(1u,10u,"                  ");
    jp_put_bkg_text(1u,11u,"                  ");

    if(!astro_cross_pair_available(a_slot,b_slot)){
        jp_put_bkg_text(1u,9u,"よそう:たねぶそく");
        return;
    }

    astro_cross_make_preview(a_slot,b_slot,salt,&child,&genome,&tier,&negative,&mutated);

    if(mutated){
        pos=0u;line[0]='\0';
        pos=astro_cross_text_append(line,pos,"へんい:");
        pos=astro_cross_text_append(line,pos,astro_crop_name(child));
        jp_put_bkg_text(1u,row++,line);
    }

    limit=(UINT8)(12u-row);
    for(k=0u;k<limit;k++){
        pick=0xFFu;best_mag=0u;
        for(attr=0u;attr<10u;attr++){
            if(used&((UINT16)1u<<attr))continue;
            v=astro_cross_bridge_gene_value(genome,tier,negative,attr);
            mag=(v<0)?(UINT16)(-v):(UINT16)v;
            if(mag>best_mag){best_mag=mag;pick=attr;}
        }
        if(pick==0xFFu||best_mag==0u)break;
        used|=((UINT16)1u<<pick);
        v=astro_cross_bridge_gene_value(genome,tier,negative,pick);
        pos=0u;line[0]='\0';
        pos=astro_cross_bridge_append_attr_short(line,pos,pick);
        pos=astro_cross_text_append(line,pos,":");
        {
            UINT8 grade_pos=pos;
            pos=astro_cross_bridge_append_param_grade(line,pos,pick,v);
            if(pos==grade_pos){
                if(v<0){pos=astro_cross_text_append(line,pos,"-");v=-v;}
                else pos=astro_cross_text_append(line,pos,"+");
                pos=astro_cross_text_append_u16(line,pos,(UINT16)v);
            }
        }
        jp_put_bkg_text(1u,row++,line);
    }
    if(row==9u)jp_put_bkg_text(1u,9u,"おおきなへんかなし");
}

static void astro_cross_draw_info(UINT8 a_slot,UINT8 b_slot,UINT8 focus,UINT8 salt){
    char line[32];UINT8 pos;
    UINT8 a=astro_cross_bridge_seed_crop(a_slot),b=astro_cross_bridge_seed_crop(b_slot);
    UINT16 ma=astro_crop_mendel(a),mb=astro_crop_mendel(b),sum=(UINT16)(ma+mb);
    astro_cross_draw_parent(4u,"A",a_slot,(focus==0u));
    astro_cross_draw_parent(6u,"B",b_slot,(focus==1u));
    jp_put_bkg_text(1u,8u,"                  ");
    pos=0u;line[0]='\0';
    pos=astro_cross_text_append(line,pos,"M ");
    pos=astro_cross_text_append_u16(line,pos,ma);
    pos=astro_cross_text_append(line,pos,"+");
    pos=astro_cross_text_append_u16(line,pos,mb);
    pos=astro_cross_text_append(line,pos,"=");
    pos=astro_cross_text_append_u16(line,pos,sum);
    jp_put_bkg_text(1u,8u,line);
    astro_cross_draw_prediction(a_slot,b_slot,salt);
    jp_put_bkg_text(1u,13u,"A:いでんし START:よそう");
    jp_put_bkg_text(1u,15u,"SELECT:こうはい B:もどる");
}

static void astro_cross_draw_screen(UINT8 a_slot,UINT8 b_slot,UINT8 focus,UINT8 salt){
    astro_cross_bridge_screen_begin();
    jp_draw_bkg_frame(0u,0u,20u,18u);
    jp_put_bkg_text(6u,1u,"たねこうはい");
    astro_cross_draw_info(a_slot,b_slot,focus,salt);
    astro_cross_bridge_screen_end();
}

static void astro_cross_draw_seed_gene(UINT8 slot,const char *label){
    char line[64];char seed_name[64];UINT8 pos=0u;
    astro_cross_bridge_screen_begin();
    jp_draw_bkg_frame(0u,0u,20u,18u);
    astro_label_build_seed_name(astro_cross_bridge_seed_crop(slot),
                                astro_cross_bridge_seed_genome(slot),
                                astro_cross_bridge_seed_tier(slot),
                                astro_cross_bridge_seed_negative(slot),seed_name);
    line[0]='\0';
    pos=astro_cross_text_append(line,pos,label);
    pos=astro_cross_text_append(line,pos,":");
    pos=astro_cross_text_append(line,pos,seed_name);
    jp_put_bkg_text(1u,1u,line);
    astro_cross_bridge_draw_gene_overview(
        astro_cross_bridge_seed_genome(slot),
        astro_cross_bridge_seed_tier(slot),
        astro_cross_bridge_seed_negative(slot));
    jp_put_bkg_text(1u,15u,"B:もどる");
    astro_cross_bridge_screen_end();
}

static UINT8 astro_cross_result_matches_slot(UINT8 slot,UINT8 child,UINT8 tier,UINT8 negative,UINT8 genome){
    if(!astro_cross_bridge_seed_count(slot))return 0u;
    return (astro_cross_bridge_seed_crop(slot)==child &&
            astro_cross_bridge_seed_tier(slot)==tier &&
            astro_cross_bridge_seed_negative(slot)==negative &&
            astro_cross_bridge_seed_genome(slot)==genome)?1u:0u;
}
static UINT8 astro_cross_result_can_store(UINT8 a_slot,UINT8 b_slot,
                                          UINT8 child,UINT8 tier,UINT8 negative,UINT8 genome){
    UINT8 i,cap=astro_cross_bridge_seed_capacity();
    for(i=0u;i<cap;i++){
        if(astro_cross_result_matches_slot(i,child,tier,negative,genome))return 1u;
    }
    for(i=0u;i<cap;i++)if(!astro_cross_bridge_seed_count(i))return 1u;
    /* Even when all 24 stacks are occupied, consuming the last parent seed
     * can free the slot needed by a new child genotype. */
    if(a_slot==b_slot)return (astro_cross_bridge_seed_count(a_slot)<=2u)?1u:0u;
    if(astro_cross_bridge_seed_count(a_slot)<=1u||astro_cross_bridge_seed_count(b_slot)<=1u)return 1u;
    return 0u;
}

static UINT8 astro_cross_execute(UINT8 a_slot,UINT8 b_slot,UINT8 salt){
    UINT8 child,genome,tier,negative,mutated,ca,cb;
    if(!astro_cross_pair_available(a_slot,b_slot))return 0u;

    /* Exact same preview seed as currently displayed. */
    astro_cross_make_preview(a_slot,b_slot,salt,&child,&genome,&tier,&negative,&mutated);
    if(!astro_cross_result_can_store(a_slot,b_slot,child,tier,negative,genome))return 0u;

    ca=astro_cross_bridge_seed_count(a_slot);cb=astro_cross_bridge_seed_count(b_slot);
    if(a_slot==b_slot){
        astro_cross_bridge_seed_set_count(a_slot,(UINT8)(ca-2u));
        if(ca==2u)astro_cross_bridge_seed_set(a_slot,0u,0u,0u,0u,0u);
    }else{
        astro_cross_bridge_seed_set_count(a_slot,(UINT8)(ca-1u));
        astro_cross_bridge_seed_set_count(b_slot,(UINT8)(cb-1u));
        if(ca==1u)astro_cross_bridge_seed_set(a_slot,0u,0u,0u,0u,0u);
        if(cb==1u)astro_cross_bridge_seed_set(b_slot,0u,0u,0u,0u,0u);
    }
    if(!astro_cross_bridge_seed_add(child,tier,negative,genome,1u))return 0u;
    astro_cross_bridge_discover(child);
    return child;
}

void astro_cross_runtime_run(void) BANKED {
    UINT8 keys,focus=0u,a_slot,b_slot,preview_salt=0u,result,detail_slot,first;
    first=astro_cross_first_used();
    a_slot=(first==0xFFu)?0u:first;
    b_slot=astro_cross_default_second(a_slot);
    astro_cross_draw_screen(a_slot,b_slot,focus,preview_salt);
    astro_cross_bridge_wait_release();

    while(1){
        keys=astro_cross_bridge_wait_press();
        if(keys&J_B){astro_cross_bridge_wait_release();return;}

        if(keys&(J_UP|J_DOWN)){
            focus^=1u;
            astro_cross_draw_info(a_slot,b_slot,focus,preview_salt);
        }else if(keys&(J_LEFT|J_RIGHT)){
            if(focus==0u)a_slot=astro_cross_step_used(a_slot,(keys&J_RIGHT)?1u:0u);
            else b_slot=astro_cross_step_used(b_slot,(keys&J_RIGHT)?1u:0u);
            preview_salt++;
            astro_cross_draw_info(a_slot,b_slot,focus,preview_salt);
        }else if(keys&J_A){
            detail_slot=focus?b_slot:a_slot;
            if(astro_cross_can_use_slot(detail_slot)){
                astro_cross_draw_seed_gene(detail_slot,focus?"B":"A");
                astro_cross_bridge_wait_release();
                while(1){
                    keys=astro_cross_bridge_wait_press();
                    if(keys&J_B)break;
                    astro_cross_bridge_wait_release();
                }
                astro_cross_bridge_wait_release();
                astro_cross_draw_screen(a_slot,b_slot,focus,preview_salt);
            }
        }else if(keys&J_START){
            preview_salt++;
            astro_cross_draw_prediction(a_slot,b_slot,preview_salt);
        }else if(keys&J_SELECT){
            result=astro_cross_execute(a_slot,b_slot,preview_salt);
            jp_put_bkg_text(1u,12u,"                  ");
            if(result){
                char line[32];UINT8 pos=0u;line[0]='\0';
                pos=astro_cross_text_append(line,pos,"できた:");
                pos=astro_cross_text_append(line,pos,astro_crop_name(result));
                jp_put_bkg_text(1u,12u,line);
                preview_salt++;
            }else jp_put_bkg_text(1u,12u,"こうはいできない");

            if(!astro_cross_can_use_slot(a_slot)){
                first=astro_cross_first_used();
                a_slot=(first==0xFFu)?0u:first;
            }
            if(!astro_cross_can_use_slot(b_slot))b_slot=astro_cross_default_second(a_slot);
            astro_cross_draw_info(a_slot,b_slot,focus,preview_salt);
        }
        astro_cross_bridge_wait_release();
    }
}

