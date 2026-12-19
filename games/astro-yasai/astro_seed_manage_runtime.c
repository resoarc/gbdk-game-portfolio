#pragma bank 18

#include <gb/gb.h>
#include "astro_seed_manage_runtime.h"
#include "astro_cross_bridge.h"
#include "astro_crop_runtime.h"
#include "astro_label_runtime.h"
#include "astro_farm_save_layout.h"
#include "inventory.h"
#include "jpfont.h"

BANKREF(astro_seed_manage_runtime_bank)

/* V069 keeps the 60-entry presentation order outside Bank62.  These are
 * transient UI caches only; seed data itself remains in the saved FARM state. */
static UINT8 seed_sort_order[ASTRO_FARM_SEED_STACK_CAPACITY];
static UINT8 seed_sort_quality[ASTRO_FARM_SEED_STACK_CAPACITY];
static UINT8 seed_sort_order_count;
static UINT8 seed_sort_mode;

static UINT8 seed_sort_before(UINT8 a, UINT8 b) {
    UINT8 ac,bc,aq,bq;
    if(seed_sort_mode==ASTRO_SEED_SORT_ACQUIRED)return (a<b)?1u:0u;
    ac=astro_cross_bridge_seed_crop(a);
    bc=astro_cross_bridge_seed_crop(b);
    if(seed_sort_mode==ASTRO_SEED_SORT_SPECIES){
        if(ac!=bc)return (ac<bc)?1u:0u;
        aq=seed_sort_quality[a];bq=seed_sort_quality[b];
        if(aq!=bq)return (aq>bq)?1u:0u;
        return (a<b)?1u:0u;
    }
    aq=seed_sort_quality[a];bq=seed_sort_quality[b];
    if(aq!=bq)return (aq>bq)?1u:0u;
    if(ac!=bc)return (ac<bc)?1u:0u;
    return (a<b)?1u:0u;
}

void astro_seed_manage_sort_rebuild(UINT8 mode) BANKED {
    UINT8 slot,i,j,key;
    UINT8 cap=astro_cross_bridge_seed_capacity();
    if(cap>ASTRO_FARM_SEED_STACK_CAPACITY)cap=ASTRO_FARM_SEED_STACK_CAPACITY;
    seed_sort_mode=(mode<ASTRO_SEED_SORT_COUNT)?mode:ASTRO_SEED_SORT_ACQUIRED;
    seed_sort_order_count=0u;
    for(slot=0u;slot<cap;slot++){
        if(astro_cross_bridge_seed_count(slot)){
            seed_sort_quality[slot]=astro_crop_quality_advanced(astro_cross_bridge_seed_crop(slot),
                                                                astro_cross_bridge_seed_genome(slot),
                                                                astro_cross_bridge_seed_tier(slot),
                                                                astro_cross_bridge_seed_negative(slot));
            seed_sort_order[seed_sort_order_count++]=slot;
        }
    }
    if(seed_sort_mode==ASTRO_SEED_SORT_ACQUIRED)return;
    for(i=1u;i<seed_sort_order_count;i++){
        key=seed_sort_order[i];j=i;
        while(j>0u && seed_sort_before(key,seed_sort_order[(UINT8)(j-1u)])){
            seed_sort_order[j]=seed_sort_order[(UINT8)(j-1u)];
            j--;
        }
        seed_sort_order[j]=key;
    }
}

UINT8 astro_seed_manage_sort_count(void) BANKED { return seed_sort_order_count; }
UINT8 astro_seed_manage_sort_slot(UINT8 index) BANKED {
    if(index>=seed_sort_order_count)return 0xFFu;
    return seed_sort_order[index];
}

static UINT8 seed_manage_append(char *dst,UINT8 pos,const char *src){
    while(src && *src && pos<62u)dst[pos++]=*src++;
    dst[pos]='\0';
    return pos;
}

static UINT8 seed_manage_append_u8(char *dst,UINT8 pos,UINT8 value){
    if(value>=100u){
        if(pos<62u)dst[pos++]=(char)('0'+(value/100u));
        value=(UINT8)(value%100u);
        if(pos<62u)dst[pos++]=(char)('0'+(value/10u));
        if(pos<62u)dst[pos++]=(char)('0'+(value%10u));
    }else if(value>=10u){
        if(pos<62u)dst[pos++]=(char)('0'+(value/10u));
        if(pos<62u)dst[pos++]=(char)('0'+(value%10u));
    }else if(pos<62u)dst[pos++]=(char)('0'+value);
    dst[pos]='\0';
    return pos;
}

static UINT8 seed_manage_append_u16(char *dst,UINT8 pos,UINT16 value){
    UINT16 div=1000u;
    UINT8 started=0u;
    while(div){
        UINT8 d=(UINT8)(value/div);
        if(d||started||div==1u){if(pos<62u)dst[pos++]=(char)('0'+d);started=1u;}
        value=(UINT16)(value%div);
        div=(UINT16)(div/10u);
    }
    dst[pos]='\0';
    return pos;
}

static UINT16 seed_manage_sell_price(UINT8 slot){
    UINT8 q;
    UINT16 vegetable_price;
    if(!astro_cross_bridge_seed_count(slot))return 0u;
    q=astro_crop_quality_advanced(astro_cross_bridge_seed_crop(slot),
                                  astro_cross_bridge_seed_genome(slot),
                                  astro_cross_bridge_seed_tier(slot),
                                  astro_cross_bridge_seed_negative(slot));
    vegetable_price=astro_crop_sell_price(astro_cross_bridge_seed_crop(slot),q);
    if(vegetable_price>4u)return (UINT16)(vegetable_price-4u);
    return 1u;
}

static void seed_manage_draw(UINT8 slot,UINT8 cursor){
    static const UINT8 rows[5u]={5u,7u,9u,11u,13u};
    UINT8 i,pos=0u;
    UINT16 price=seed_manage_sell_price(slot);
    char line[64];

    astro_cross_bridge_screen_begin();
    jp_draw_bkg_frame(0u,0u,20u,18u);
    jp_put_bkg_text(7u,1u,"種操作");
    astro_label_build_seed_name(astro_cross_bridge_seed_crop(slot),
                                astro_cross_bridge_seed_genome(slot),
                                astro_cross_bridge_seed_tier(slot),
                                astro_cross_bridge_seed_negative(slot),line);
    jp_put_bkg_text(1u,2u,line);
    pos=0u;line[0]='\0';
    pos=seed_manage_append(line,pos,"x");
    pos=seed_manage_append_u8(line,pos,astro_cross_bridge_seed_count(slot));
    pos=seed_manage_append(line,pos,"  1こ");
    pos=seed_manage_append_u16(line,pos,price);
    pos=seed_manage_append(line,pos,"G");
    jp_put_bkg_text(1u,3u,line);

    for(i=0u;i<5u;i++)jp_put_bkg_text(1u,rows[i],(cursor==i)?">":" ");
    jp_put_bkg_text(2u,5u,"1こ売る");
    jp_put_bkg_text(2u,7u,"全部売る");
    jp_put_bkg_text(2u,9u,"1こ捨てる");
    jp_put_bkg_text(2u,11u,"全部捨てる");
    jp_put_bkg_text(2u,13u,"ずかん");
    jp_put_bkg_text(1u,15u,"A:決定 B:戻る");
    astro_cross_bridge_screen_end();
}

UINT8 astro_seed_manage_runtime_run(UINT8 slot) BANKED {
    UINT8 keys,cursor=0u,count;
    UINT16 price,total;
    if(!astro_cross_bridge_seed_count(slot))return ASTRO_SEED_MANAGE_CANCEL;
    seed_manage_draw(slot,cursor);
    astro_cross_bridge_wait_release();
    while(1){
        keys=astro_cross_bridge_wait_press();
        if(keys&J_B){astro_cross_bridge_wait_release();return ASTRO_SEED_MANAGE_CANCEL;}
        if(keys&J_UP){
            cursor=(cursor==0u)?4u:(UINT8)(cursor-1u);
            seed_manage_draw(slot,cursor);
        }else if(keys&J_DOWN){
            cursor=(UINT8)((cursor+1u)%5u);
            seed_manage_draw(slot,cursor);
        }else if(keys&J_A){
            count=astro_cross_bridge_seed_count(slot);
            if(cursor==4u){astro_cross_bridge_wait_release();return ASTRO_SEED_MANAGE_BOOK;}
            if(!count){astro_cross_bridge_wait_release();return ASTRO_SEED_MANAGE_CANCEL;}
            if(cursor==0u){
                price=seed_manage_sell_price(slot);
                inventory_add_money(price);
                count--;
                if(count)astro_cross_bridge_seed_set_count(slot,count);
                else astro_cross_bridge_seed_set(slot,0u,0u,0u,0u,0u);
            }else if(cursor==1u){
                price=seed_manage_sell_price(slot);
                /* Money itself caps at 9999G. Clamp before multiplying so
                 * a 99-stack of a late high-price crop cannot wrap UINT16. */
                if(price && (UINT16)count>(UINT16)(9999u/price))total=9999u;
                else total=(UINT16)(price*(UINT16)count);
                inventory_add_money(total);
                astro_cross_bridge_seed_set(slot,0u,0u,0u,0u,0u);
            }else if(cursor==2u){
                count--;
                if(count)astro_cross_bridge_seed_set_count(slot,count);
                else astro_cross_bridge_seed_set(slot,0u,0u,0u,0u,0u);
            }else{
                astro_cross_bridge_seed_set(slot,0u,0u,0u,0u,0u);
            }
            astro_cross_bridge_wait_release();
            return ASTRO_SEED_MANAGE_CHANGED;
        }
        astro_cross_bridge_wait_release();
    }
}
