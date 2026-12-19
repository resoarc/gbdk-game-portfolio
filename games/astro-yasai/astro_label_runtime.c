#pragma bank 59

#include <gb/gb.h>
#include "astro_label_runtime.h"
#include "astro_crop_runtime.h"

BANKREF(astro_label_runtime_bank)

static void astro_label_copy_literal(char *out, const char *src) {
    UINT8 i=0u;
    if(!out)return;
    if(!src){out[0]='\0';return;}
    while(src[i] && i<15u){out[i]=src[i];i++;}
    out[i]='\0';
}

void astro_label_copy_quality_prefix(UINT16 plus_total, UINT16 minus_total, char *out) BANKED {
    UINT8 p=(UINT8)(plus_total/200u);
    UINT8 m=(UINT8)(minus_total/200u);
    const char *src="";
    if(p>=m){
        if(p>=5u)src="究極";
        else if(p>=4u)src="極上";
        else if(p>=3u)src="上質";
        else if(p>=2u)src="優秀";
        else if(p>=1u)src="良質";
    }else{
        if(m>=5u)src="はめつ";
        else if(m>=4u)src="さいあく";
        else if(m>=3u)src="そあく";
        else if(m>=2u)src="れつあく";
        else if(m>=1u)src="あくしつ";
    }
    astro_label_copy_literal(out,src);
}

void astro_label_copy_grade_tag2(UINT8 attr, INT16 value, char *out) BANKED {
    UINT8 lv;
    const char *src="";
    if(value<=0){astro_label_copy_literal(out,src);return;}
    lv=(UINT8)(((UINT16)value)/50u);
    if(lv>6u)lv=6u;
    if(lv==0u){astro_label_copy_literal(out,src);return;}
    switch(attr){
        case 0u:
            if(lv>=6u)src="極甘"; else if(lv>=4u)src="甘々"; else if(lv>=2u)src="甘い"; else src="ほの"; break;
        case 1u:
            if(lv>=6u)src="ちょ"; else if(lv>=4u)src="きょ"; else if(lv>=2u)src="大き"; else src="大ぶ"; break;
        case 2u:
            if(lv>=6u)src="ちょ"; else if(lv>=4u)src="高栄"; else if(lv>=2u)src="栄養"; else src="元気"; break;
        case 3u:
            if(lv>=6u)src="極上"; else if(lv>=4u)src="なめ"; else if(lv>=2u)src="良食"; else src="やわ"; break;
        case 4u:
            if(lv>=6u)src="極重"; else if(lv>=4u)src="激重"; else if(lv>=2u)src="重い"; else src="ずっ"; break;
        case 5u:
            if(lv>=6u)src="神秘"; else if(lv>=4u)src="きけ"; else if(lv>=2u)src="特別"; else src="整い"; break;
        case 6u:
            if(lv>=6u)src="天香"; else if(lv>=4u)src="ほう"; else if(lv>=2u)src="香る"; else src="ほの"; break;
        case 7u:
            if(lv>=6u)src="天音"; else if(lv>=4u)src="美音"; else if(lv>=2u)src="良音"; else src="軽や"; break;
        case 8u:
            if(lv>=6u)src="幻色"; else if(lv>=4u)src="あざ"; else if(lv>=2u)src="濃色"; else src="色づ"; break;
        default:
            if(lv>=4u)src="みず"; else if(lv>=2u)src="うる"; else src="しっ"; break;
    }
    astro_label_copy_literal(out,src);
}


static UINT8 astro_label_append(char *dst, UINT8 pos, const char *src) {
    if(!dst||!src)return pos;
    while(*src && pos<62u)dst[pos++]=*src++;
    dst[pos]='\0';
    return pos;
}

static UINT8 astro_label_gene_rot(UINT8 g,UINT8 n){
    UINT8 k=(UINT8)(n&7u);
    if(!k)return g;
    return (UINT8)((g<<k)|(g>>(8u-k)));
}

static UINT8 astro_label_gene_neg_mask(UINT8 g,UINT8 attr,UINT8 negative){
    UINT8 n;
    n=astro_label_gene_rot((UINT8)(g^((attr&1u)?0xA5u:0x5Au)),(UINT8)(attr+3u));
    n=(UINT8)(n & (UINT8)~g & 0x55u);
    if(negative){
        UINT8 t=g;
        g=n;
        n=(UINT8)(t & (UINT8)~g);
    }
    return n;
}

static INT16 astro_label_gene_value(UINT8 genome,UINT8 tier,UINT8 negative,UINT8 attr){
    UINT8 g,n,locus;
    INT16 v;
    if(genome==0u && tier==0u && !negative)return 0;
    g=astro_label_gene_rot(genome,attr);
    v=(INT16)((negative?-(INT16)tier:(INT16)tier)*100);
    if(attr==8u)g^=0x55u;
    else if(attr==9u)g^=0xAAu;
    n=astro_label_gene_neg_mask(g,attr,negative);
    for(locus=0u;locus<8u;locus++){
        UINT8 w=astro_crop_gene_weight(locus);
        UINT8 bit=(UINT8)(1u<<locus);
        if(g&bit)v=(INT16)(v+(INT16)w);
        else if(n&bit)v=(INT16)(v-(INT16)w);
    }
    if(v>300)v=300;
    if(v<-300)v=-300;
    return v;
}

void astro_label_build_seed_name(UINT8 crop, UINT8 genome, UINT8 tier, UINT8 negative, char *out) BANKED {
    UINT8 a,k;
    UINT8 top_attr[3u]={0u,0u,0u};
    INT16 top_value[3u]={-301,-301,-301};
    UINT16 plus_total=0u,minus_total=0u;
    UINT8 pos=0u;
    char tmp[16];

    if(!out)return;
    out[0]='\0';
    for(a=0u;a<10u;a++){
        INT16 v=astro_label_gene_value(genome,tier,negative,a);
        if(v>0)plus_total=(UINT16)(plus_total+(UINT16)v);
        else if(v<0)minus_total=(UINT16)(minus_total+(UINT16)(-v));
        if(v<=0)continue;
        for(k=0u;k<3u;k++){
            if(v>top_value[k]){
                UINT8 m;
                for(m=2u;m>k;m--){
                    top_value[m]=top_value[(UINT8)(m-1u)];
                    top_attr[m]=top_attr[(UINT8)(m-1u)];
                }
                top_value[k]=v;
                top_attr[k]=a;
                break;
            }
        }
    }

    astro_label_copy_quality_prefix(plus_total,minus_total,tmp);
    if(tmp[0])pos=astro_label_append(out,pos,tmp);
    for(k=0u;k<3u;k++){
        if(top_value[k]>0){
            astro_label_copy_grade_tag2(top_attr[k],top_value[k],tmp);
            if(tmp[0])pos=astro_label_append(out,pos,tmp);
        }
    }
    pos=astro_label_append(out,pos,astro_crop_name(crop));
    (void)astro_label_append(out,pos,"の種");
}
