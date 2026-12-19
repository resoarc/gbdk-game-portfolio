#pragma bank 62

#include <gb/gb.h>
#include <gb/hardware.h>
#include "astro_app_runtime.h"
#include "jpfont.h"
#include "dialogue.h"
#include "inventory.h"
#include "shop_runtime.h"
#include "event_script_runtime.h"
#include "astro_crop_runtime.h"
#include "astro_cross_runtime.h"
#include "astro_cross_bridge.h"
#include "astro_label_runtime.h"
#include "astro_seed_manage_runtime.h"
#include "astro_farm_save_layout.h"

#define ASTRO_MENU_FARM    0u
#define ASTRO_MENU_STORAGE 1u
#define ASTRO_MENU_SHOP    2u
#define ASTRO_MENU_CROSS   3u
#define ASTRO_MENU_TRAVEL  4u
#define ASTRO_MENU_COUNT   5u

/* V064: keep harvest-time seed variation code available, but disable its
 * expression for now. Set to 1u to restore the crop specialty boosts. */
#define ASTRO_HARVEST_SEED_VARIATION_ENABLED 0u

#define ASTRO_STORAGE_VISIBLE_ROWS 5u
static UINT8 astro_storage_sort_mode;

#define HUB_MENU_X 11u
#define HUB_MENU_TOP 3u

static const UINT8 hub_menu_rows[ASTRO_MENU_COUNT] = {4u, 6u, 8u, 10u, 12u};
static const UINT8 farm_plot_x[3u] = {1u, 5u, 9u};
#define ASTRO_FARM_PLOT_COUNT 9u
#define ASTRO_FARM_COLS 3u
#define ASTRO_FARM_ROWS 3u
#define ASTRO_FARM_PLOT_W 3u
#define ASTRO_FARM_PLOT_H 3u

static const UINT8 farm_plot_y[ASTRO_FARM_ROWS] = {2u, 6u, 10u};

#ifndef VBK_TILES
#define VBK_TILES 0u
#endif
#ifndef VBK_ATTRIBUTES
#define VBK_ATTRIBUTES 1u
#endif

#define ASTRO_FARM_SOIL_TILE_BASE 160u
#define ASTRO_FARM_SOIL_TILE_COUNT 4u
#define ASTRO_FARM_SPROUT_TILE 164u
#define ASTRO_FARM_GROW_TILE   165u
#define ASTRO_FARM_MATURE_TILE 166u
#define ASTRO_FARM_DRY_PAL 6u
#define ASTRO_FARM_WET_PAL 5u
#define CGB_PAL_AUTOINC 0x80u
#define CGB_RGB5(r,g,b) ((UINT16)((r) | ((UINT16)(g) << 5) | ((UINT16)(b) << 10)))

/* Exact four-tile desert ground pattern reused from RPG world_biome_tiles.c. */
static const unsigned char astro_farm_soil_tiles[ASTRO_FARM_SOIL_TILE_COUNT * 16u] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x40,0xC3,0x00,0xC3,0x04,0x00,0x80,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x00,0xC3,0x04,0xC3,0x00,0x00,0x00,0x00,0x01,
    0x00,0x01,0x00,0x00,0x00,0x00,0x1E,0x00,0x3C,0x40,0x00,0x00,0x00,0x00,0x00,0x80,
    0x00,0x00,0x00,0x00,0x00,0x02,0x1E,0x00,0x3C,0x00,0x00,0x04,0x00,0x00,0x00,0x00
};

/* Small crop silhouettes. They deliberately use the same brown palettes as
 * the soil so the crop remains embedded in the plot rather than becoming a
 * separate OBJ sprite. */
static const unsigned char astro_farm_crop_tiles[3u * 16u] = {
    /* sprout */
    0x00,0x00, 0x00,0x00, 0x18,0x18, 0x3C,0x24,
    0x18,0x18, 0x18,0x18, 0x18,0x18, 0x00,0x00,
    /* growing */
    0x00,0x00, 0x24,0x24, 0x3C,0x18, 0x18,0x18,
    0x7E,0x42, 0x3C,0x24, 0x18,0x18, 0x18,0x18,
    /* mature */
    0x24,0x24, 0x7E,0x5A, 0xFF,0x81, 0x7E,0x42,
    0x3C,0x24, 0x3C,0x24, 0x18,0x18, 0x18,0x18
};

static const UINT16 astro_farm_wet_palette[4u] = {
    CGB_RGB5(24,18,10), CGB_RGB5(18,11,5), CGB_RGB5(11,6,2), CGB_RGB5(4,2,0)
};
static const UINT16 astro_farm_dry_palette[4u] = {
    CGB_RGB5(31,27,16), CGB_RGB5(26,20,10), CGB_RGB5(18,11,4), CGB_RGB5(7,4,1)
};

#define ASTRO_GENE_BAR_LEFT_TILE    167u
#define ASTRO_GENE_NEG_TILE         168u
#define ASTRO_GENE_NEUTRAL_TILE     169u
#define ASTRO_GENE_POS_TILE         170u
#define ASTRO_GENE_BAR_RIGHT_TILE   171u
#define ASTRO_GENE_BAR_BLANK_TILE   172u
#define ASTRO_GENE_BAR_PAL          4u

/* V048 tri-state genetics, with the last scanline left cream for a 1px gap.
 * ・ = negative, ○ = neutral, ● = positive. */
static const unsigned char astro_gene_bar_tiles[6u * 16u] = {
    /* left rounded cap */
    0x0F,0x00, 0x3F,0x00, 0x7F,0x00, 0xFF,0x00,
    0xFF,0x00, 0x7F,0x00, 0x3F,0x00, 0x00,0x00,

    /* negative: middle dot */
    0xFF,0x00, 0xFF,0x00, 0xFF,0x00, 0xFF,0x18,
    0xFF,0x18, 0xFF,0x00, 0xFF,0x00, 0x00,0x00,

    /* neutral: small hollow circle */
    0xFF,0x00, 0xFF,0x18, 0xFF,0x24, 0xFF,0x24,
    0xFF,0x18, 0xFF,0x00, 0xFF,0x00, 0x00,0x00,

    /* positive: large filled circle */
    0xFF,0x18, 0xFF,0x3C, 0xFF,0x7E, 0xFF,0xFF,
    0xFF,0x7E, 0xFF,0x3C, 0xFF,0x18, 0x00,0x00,

    /* right rounded cap */
    0xF0,0x00, 0xFC,0x00, 0xFE,0x00, 0xFF,0x00,
    0xFF,0x00, 0xFE,0x00, 0xFC,0x00, 0x00,0x00,
    /* plain green title interior, final scanline is cream gap */
    0xFF,0x00, 0xFF,0x00, 0xFF,0x00, 0xFF,0x00,
    0xFF,0x00, 0xFF,0x00, 0xFF,0x00, 0x00,0x00

};

static const UINT16 astro_gene_bar_palette[4u] = {
    CGB_RGB5(31,31,28),
    CGB_RGB5(25,31,23),
    CGB_RGB5(17,24,15),
    CGB_RGB5(2,2,2)
};

static void astro_farm_put(UINT8 x, UINT8 y, UINT8 tile, UINT8 attr) {
    UINT8 saved_vbk = VBK_REG;
    VBK_REG = VBK_TILES;
    set_bkg_tiles(x,y,1u,1u,&tile);
    VBK_REG = VBK_ATTRIBUTES;
    set_bkg_tiles(x,y,1u,1u,&attr);
    VBK_REG = saved_vbk;
}

static void astro_farm_write_palette(UINT8 pal, const UINT16 *colors) {
    UINT8 i;
    UINT16 c;
    BCPS_REG = (UINT8)(CGB_PAL_AUTOINC | (UINT8)(pal << 3u));
    for(i=0u;i<4u;i++) {
        c=colors[i];
        BCPD_REG=(UINT8)c;
        BCPD_REG=(UINT8)(c>>8u);
    }
}

static void astro_farm_tiles_load(void) {
    UINT8 saved_vbk=VBK_REG;
    VBK_REG=VBK_TILES;
    set_bkg_data(ASTRO_FARM_SOIL_TILE_BASE,ASTRO_FARM_SOIL_TILE_COUNT,astro_farm_soil_tiles);
    set_bkg_data(ASTRO_FARM_SPROUT_TILE,3u,astro_farm_crop_tiles);
    VBK_REG=saved_vbk;
    astro_farm_write_palette(ASTRO_FARM_WET_PAL,astro_farm_wet_palette);
    astro_farm_write_palette(ASTRO_FARM_DRY_PAL,astro_farm_dry_palette);
}

static void astro_farm_tiles_draw_plot(UINT8 x, UINT8 y, UINT8 w, UINT8 h, UINT8 crop, UINT8 stage, UINT8 watered) {
    UINT8 xx,yy,tile,attr;
    attr=watered?ASTRO_FARM_WET_PAL:ASTRO_FARM_DRY_PAL;
    for(yy=0u;yy<h;yy++) {
        for(xx=0u;xx<w;xx++) {
            tile=(UINT8)(ASTRO_FARM_SOIL_TILE_BASE + (UINT8)((xx + yy) & 3u));
            if(crop!=0u && xx==(UINT8)(w>>1u) && yy==(UINT8)(h>>1u)) {
                if(stage>=3u) tile=ASTRO_FARM_MATURE_TILE;
                else if(stage>=2u) tile=ASTRO_FARM_GROW_TILE;
                else tile=ASTRO_FARM_SPROUT_TILE;
            }
            astro_farm_put((UINT8)(x+xx),(UINT8)(y+yy),tile,attr);
        }
    }
}

static void astro_farm_tiles_draw_selection(UINT8 x, UINT8 y, UINT8 w, UINT8 h, UINT8 visible) {
    UINT8 xx,yy,tile;
    UINT8 left=(UINT8)(x-1u), top=(UINT8)(y-1u);
    UINT8 right=(UINT8)(x+w), bottom=(UINT8)(y+h);
    UINT8 blank=(UINT8)(JP_FRAME_BASE+0u);
    UINT8 attr=0u;

    if(!visible) {
        for(xx=left;xx<=right;xx++) { astro_farm_put(xx,top,blank,attr); astro_farm_put(xx,bottom,blank,attr); }
        for(yy=y;yy<bottom;yy++) { astro_farm_put(left,yy,blank,attr); astro_farm_put(right,yy,blank,attr); }
        return;
    }

    astro_farm_put(left,top,(UINT8)(JP_FRAME_BASE+3u),attr);
    astro_farm_put(right,top,(UINT8)(JP_FRAME_BASE+4u),attr);
    astro_farm_put(left,bottom,(UINT8)(JP_FRAME_BASE+6u),attr);
    astro_farm_put(right,bottom,(UINT8)(JP_FRAME_BASE+5u),attr);
    tile=(UINT8)(JP_FRAME_BASE+1u);
    for(xx=x;xx<right;xx++) astro_farm_put(xx,top,tile,attr);
    tile=(UINT8)(JP_FRAME_BASE+7u);
    for(xx=x;xx<right;xx++) astro_farm_put(xx,bottom,tile,attr);
    tile=(UINT8)(JP_FRAME_BASE+8u);
    for(yy=y;yy<bottom;yy++) astro_farm_put(left,yy,tile,attr);
    tile=(UINT8)(JP_FRAME_BASE+2u);
    for(yy=y;yy<bottom;yy++) astro_farm_put(right,yy,tile,attr);
}


/* FARM uses an intentionally reserved tail range of the already-saved
 * event_editor_flags[] array. No SaveSnapshot layout change is required. */
#define ASTRO_FARM_FLAG_PLOT_BASE 96u
#define ASTRO_FARM_FLAG_DAY       105u
#define ASTRO_FARM_FLAG_GENE_SIGN 106u
#define ASTRO_FARM_FLAG_SEEDS     107u
#define ASTRO_FARM_FLAG_MAGIC     108u
#define ASTRO_FARM_MAGIC_VALUE    0xA5u
#define ASTRO_FARM_FLAG_GENOME_BASE 109u
#define ASTRO_FARM_FLAG_SEED_CROP   118u
#define ASTRO_FARM_FLAG_SEED_GENOME 119u
#define ASTRO_FARM_FLAG_DISCOVERED  120u
#define ASTRO_FARM_FLAG_HARVEST_BASE 121u
#define ASTRO_FARM_HARVEST_SLOTS     3u
/* FARM V028: harvested vegetables keep genetics independently from seeds.
 * Four vegetable slots are kept. Their 8-bit genomes are stored as two
 * 4-bit nibbles in unused saved Inventory IDs 116..123, so normal Inventory
 * stack clamping (99) cannot alter the genetics on load. ID124 stores sign
 * bits. FARM never exposes these reserved IDs through its custom storage UI. */
#define ASTRO_FARM_INV_VEG_GENE_BASE 116u
#define ASTRO_FARM_INV_VEG_SIGN_BITS 122u
#define ASTRO_FARM_INV_VEG_COUNT_BASE 123u
#define ASTRO_FARM_FLAG_SEED2_META    124u
#define ASTRO_FARM_FLAG_SEED2_GENOME  125u
#define ASTRO_FARM_FLAG_SEED2_COUNT   126u
#define ASTRO_FARM_EXT_PLOT_SPECIES_BASE 0u
#define ASTRO_FARM_EXT_SEED_SPECIES_BASE 9u
#define ASTRO_FARM_EXT_HARVEST_SPECIES_BASE 11u
#define ASTRO_FARM_EXT_DISCOVERED_BASE 14u
#define ASTRO_FARM_EXT_MAGIC 19u
#define ASTRO_FARM_EXT_MAGIC_VALUE 0x52u

#define ASTRO_PLOT_CROP_MASK      0x07u
#define ASTRO_PLOT_STAGE_MASK     0x18u
#define ASTRO_PLOT_STAGE_SHIFT    3u
#define ASTRO_PLOT_WATERED        0x20u
#define ASTRO_PLOT_TIER_MASK       0xC0u
#define ASTRO_PLOT_TIER_SHIFT      6u

#define ASTRO_STAGE_MATURE        3u

extern UINT8 event_editor_flags[];
extern UINT8 astro_farm_ext[];

static void astro_wait_release(void) {
    while (joypad()) {
        wait_vbl_done();
    }
}

static UINT8 astro_wait_press(void) {
    UINT8 keys;
    do {
        wait_vbl_done();
        keys = joypad();
    } while (!keys);
    return keys;
}

static void astro_clear_bkg_attributes(void) {
    UINT8 saved_vbk=VBK_REG;
    UINT8 y;
    UINT8 x;
    UINT8 attrs[20u];
    for(x=0u;x<20u;x++) attrs[x]=0u;
    VBK_REG=VBK_ATTRIBUTES;
    for(y=0u;y<18u;y++) set_bkg_tiles(0u,y,20u,1u,attrs);
    VBK_REG=saved_vbk;
}

static void astro_screen_begin(void) {
    if (LCDC_REG & 0x80u) {
        DISPLAY_OFF;
    }
    HIDE_WIN;
    HIDE_SPRITES;
    SHOW_BKG;
    move_bkg(0u, 0u);
    jp_init();
    jp_bkg_clear_area(0u, 0u, 20u, 18u);
    astro_clear_bkg_attributes();
}

static void astro_screen_end(void) {
    DISPLAY_ON;
}

static void astro_draw_backdrop(void) {
    jp_put_bkg_text(0u, 0u,  "*       .");
    jp_put_bkg_text(1u, 2u,  ".   *");
    jp_put_bkg_text(1u, 5u,  "ASTRO");
    jp_put_bkg_text(1u, 7u,  "BASE");
    jp_put_bkg_text(0u, 10u, "  *    .");
    jp_put_bkg_text(1u, 13u, ".    *");
    jp_put_bkg_text(0u, 16u, "*       .");
}

static void astro_hub_draw_cursor(UINT8 cursor, UINT8 visible) {
    jp_put_bkg_text(12u, hub_menu_rows[cursor], visible ? ">" : " ");
}

static void astro_draw_hub_static(void) {
    astro_screen_begin();
    astro_draw_backdrop();

    /* RPG menu-style BG window. */
    jp_draw_bkg_frame(10u, 2u, 10u, 13u);
    jp_put_bkg_text(12u, 3u, "MENU");
    jp_put_bkg_text(13u, 4u, "はたけ");
    jp_put_bkg_text(13u, 6u, "そうこ");
    jp_put_bkg_text(13u, 8u, "みせ");
    jp_put_bkg_text(13u,10u, "こうはい");
    jp_put_bkg_text(13u,12u, "いどう");

    jp_put_bkg_text(1u, 17u, "A:けってい");
    astro_screen_end();
}

static void astro_hub_move_cursor(UINT8 old_cursor, UINT8 new_cursor) {
    astro_hub_draw_cursor(old_cursor, 0u);
    astro_hub_draw_cursor(new_cursor, 1u);
}

static void astro_farm_draw_cursor(UINT8 plot, UINT8 visible) {
    UINT8 col = (UINT8)(plot % ASTRO_FARM_COLS);
    UINT8 row = (UINT8)(plot / ASTRO_FARM_COLS);
    astro_farm_tiles_draw_selection(farm_plot_x[col], farm_plot_y[row], ASTRO_FARM_PLOT_W, ASTRO_FARM_PLOT_H, visible);
}


static UINT8 astro_text_append(char *dst, UINT8 pos, const char *src) {
    while (*src != '\0') {
        if (pos >= 62u) break;
        dst[pos++] = *src++;
    }
    dst[pos] = '\0';
    return pos;
}

static UINT8 astro_text_append_u8(char *dst, UINT8 pos, UINT8 value) {
    if (value >= 100u) {
        if (pos < 62u) dst[pos++] = (char)('0' + (value / 100u));
        value = (UINT8)(value % 100u);
        if (pos < 62u) dst[pos++] = (char)('0' + (value / 10u));
        if (pos < 62u) dst[pos++] = (char)('0' + (value % 10u));
    } else if (value >= 10u) {
        if (pos < 62u) dst[pos++] = (char)('0' + (value / 10u));
        if (pos < 62u) dst[pos++] = (char)('0' + (value % 10u));
    } else {
        if (pos < 62u) dst[pos++] = (char)('0' + value);
    }
    dst[pos] = '\0';
    return pos;
}

static UINT8 astro_text_append_u16(char *dst, UINT8 pos, UINT16 value) {
    UINT16 div=1000u; UINT8 started=0u;
    while(div){
        UINT8 digit=(UINT8)(value/div);
        if(digit || started || div==1u){ if(pos<62u)dst[pos++]=(char)('0'+digit); started=1u; }
        value=(UINT16)(value%div); div=(UINT16)(div/10u);
    }
    dst[pos]='\0'; return pos;
}

static UINT8 astro_plot_get(UINT8 plot) {
    if (plot < ASTRO_FARM_PLOT_COUNT) return event_editor_flags[(UINT8)(ASTRO_FARM_FLAG_PLOT_BASE + plot)];
    return 0u;
}

static void astro_plot_set(UINT8 plot, UINT8 value) {
    if (plot < ASTRO_FARM_PLOT_COUNT) event_editor_flags[(UINT8)(ASTRO_FARM_FLAG_PLOT_BASE + plot)] = value;
}

static UINT8 astro_plot_crop_at(UINT8 plot, UINT8 value) {
    UINT8 crop;
    if(plot>=ASTRO_FARM_PLOT_COUNT)return 0u;
    crop=astro_farm_ext[(UINT8)(ASTRO_FARM_EXT_PLOT_SPECIES_BASE+plot)];
    if(crop==0u)crop=(UINT8)(value&ASTRO_PLOT_CROP_MASK);
    return crop;
}
static void astro_plot_species_set(UINT8 plot,UINT8 crop){
    if(plot<ASTRO_FARM_PLOT_COUNT)astro_farm_ext[(UINT8)(ASTRO_FARM_EXT_PLOT_SPECIES_BASE+plot)]=crop;
}

static UINT8 astro_plot_stage(UINT8 value) {
    return (UINT8)((value & ASTRO_PLOT_STAGE_MASK) >> ASTRO_PLOT_STAGE_SHIFT);
}

static UINT8 astro_plot_tier(UINT8 value) { return (UINT8)((value & ASTRO_PLOT_TIER_MASK) >> ASTRO_PLOT_TIER_SHIFT); }

static UINT8 astro_plot_pack(UINT8 crop, UINT8 stage, UINT8 watered, UINT8 tier) {
    return (UINT8)((crop & ASTRO_PLOT_CROP_MASK) |
                   ((stage << ASTRO_PLOT_STAGE_SHIFT) & ASTRO_PLOT_STAGE_MASK) |
                   (watered ? ASTRO_PLOT_WATERED : 0u) |
                   ((tier << ASTRO_PLOT_TIER_SHIFT) & ASTRO_PLOT_TIER_MASK));
}

static void astro_farm_draw_plot_visual(UINT8 plot) {
    UINT8 col;
    UINT8 row;
    UINT8 value;
    UINT8 crop;
    UINT8 stage;
    UINT8 watered;

    col=(UINT8)(plot%ASTRO_FARM_COLS);
    row=(UINT8)(plot/ASTRO_FARM_COLS);
    value=astro_plot_get(plot);
    crop=astro_plot_crop_at(plot,value);
    stage=astro_plot_stage(value);
    /* V069: watering state is inert; always render the normal soil palette. */
    watered=0u;

    astro_farm_tiles_draw_plot(farm_plot_x[col], farm_plot_y[row], ASTRO_FARM_PLOT_W, ASTRO_FARM_PLOT_H, crop, stage, watered);
}


static void astro_farm_draw_all_plots(void) {
    UINT8 i;
    for(i=0u;i<ASTRO_FARM_PLOT_COUNT;i++) astro_farm_draw_plot_visual(i);
}



static UINT8 astro_genome_get(UINT8 plot) {
    if (plot < ASTRO_FARM_PLOT_COUNT) return event_editor_flags[(UINT8)(ASTRO_FARM_FLAG_GENOME_BASE + plot)];
    return 0u;
}
static void astro_genome_set(UINT8 plot, UINT8 genome) {
    if (plot < ASTRO_FARM_PLOT_COUNT) event_editor_flags[(UINT8)(ASTRO_FARM_FLAG_GENOME_BASE + plot)] = genome;
}
static UINT8 astro_day_get(void) { return (UINT8)(event_editor_flags[ASTRO_FARM_FLAG_DAY] & 0x7Fu); }
static void astro_day_set(UINT8 day) { event_editor_flags[ASTRO_FARM_FLAG_DAY]=(UINT8)((event_editor_flags[ASTRO_FARM_FLAG_DAY]&0x80u)|(day&0x7Fu)); }
static UINT8 astro_plot_negative(UINT8 plot) {
    if(plot<8u) return (event_editor_flags[ASTRO_FARM_FLAG_GENE_SIGN]&(UINT8)(1u<<plot))?1u:0u;
    if(plot==8u) return (event_editor_flags[ASTRO_FARM_FLAG_DAY]&0x80u)?1u:0u;
    return 0u;
}
static void astro_plot_set_negative(UINT8 plot, UINT8 negative) {
    UINT8 bit;
    if(plot<8u){ bit=(UINT8)(1u<<plot); if(negative)event_editor_flags[ASTRO_FARM_FLAG_GENE_SIGN]|=bit; else event_editor_flags[ASTRO_FARM_FLAG_GENE_SIGN]&=(UINT8)~bit; return; }
    if(plot==8u){ if(negative)event_editor_flags[ASTRO_FARM_FLAG_DAY]|=0x80u; else event_editor_flags[ASTRO_FARM_FLAG_DAY]&=0x7Fu; }
}
static UINT8 astro_seed_crop(void) {
    UINT8 c=astro_farm_ext[ASTRO_FARM_EXT_SEED_SPECIES_BASE];
    return c?c:(UINT8)(event_editor_flags[ASTRO_FARM_FLAG_SEED_CROP]&0x07u);
}
static UINT8 astro_seed_tier(void) { return (UINT8)((event_editor_flags[ASTRO_FARM_FLAG_SEED_CROP]>>3u)&0x03u); }
static UINT8 astro_seed_negative(void) { return (event_editor_flags[ASTRO_FARM_FLAG_SEED_CROP]&0x20u)?1u:0u; }
static void astro_seed_pack(UINT8 crop, UINT8 tier, UINT8 negative) { UINT8 keep=(UINT8)(event_editor_flags[ASTRO_FARM_FLAG_SEED_CROP]&0xC0u); event_editor_flags[ASTRO_FARM_FLAG_SEED_CROP]=(UINT8)(keep|(crop&0x07u)|((tier&0x03u)<<3u)|(negative?0x20u:0u)); }

static UINT8 astro_seed_count_get(void) { return (UINT8)(event_editor_flags[ASTRO_FARM_FLAG_SEEDS] & 0x7Fu); }
static void astro_seed_count_set(UINT8 count) { event_editor_flags[ASTRO_FARM_FLAG_SEEDS]=(UINT8)((event_editor_flags[ASTRO_FARM_FLAG_SEEDS]&0x80u)|(count&0x7Fu)); }
static UINT8 astro_seed2_count_get(void){return event_editor_flags[ASTRO_FARM_FLAG_SEED2_COUNT];}
static UINT8 astro_seed_extra_index(UINT8 slot,UINT8 field){
    return (UINT8)(ASTRO_FARM_EXT_SEED_EXTRA_BASE +
                   (UINT8)((slot-ASTRO_FARM_SEED_LEGACY_STACKS)*ASTRO_FARM_EXT_SEED_EXTRA_STRIDE) + field);
}
static UINT8 astro_seed_stack_count(UINT8 slot){
    if(slot>=ASTRO_FARM_SEED_STACK_CAPACITY)return 0u;
    if(slot==0u)return astro_seed_count_get();
    if(slot==1u)return astro_seed2_count_get();
    return astro_farm_ext[astro_seed_extra_index(slot,3u)];
}
static UINT16 astro_seed_total_count(void){
    UINT8 i; UINT16 n=0u;
    for(i=0u;i<ASTRO_FARM_SEED_STACK_CAPACITY;i++)n=(UINT16)(n+(UINT16)astro_seed_stack_count(i));
    return n;
}
static UINT8 astro_seed_stack_crop(UINT8 slot){
    UINT8 c;
    if(slot>=ASTRO_FARM_SEED_STACK_CAPACITY)return 0u;
    if(slot>=ASTRO_FARM_SEED_LEGACY_STACKS)return astro_farm_ext[astro_seed_extra_index(slot,0u)];
    c=astro_farm_ext[(UINT8)(ASTRO_FARM_EXT_SEED_SPECIES_BASE+slot)];
    if(c)return c;
    return slot?(UINT8)(event_editor_flags[ASTRO_FARM_FLAG_SEED2_META]&7u):astro_seed_crop();
}
static UINT8 astro_seed_stack_tier(UINT8 slot){
    if(slot>=ASTRO_FARM_SEED_STACK_CAPACITY)return 0u;
    if(slot>=ASTRO_FARM_SEED_LEGACY_STACKS)return (UINT8)((astro_farm_ext[astro_seed_extra_index(slot,1u)]>>3u)&3u);
    return slot?(UINT8)((event_editor_flags[ASTRO_FARM_FLAG_SEED2_META]>>3u)&3u):astro_seed_tier();
}
static UINT8 astro_seed_stack_negative(UINT8 slot){
    if(slot>=ASTRO_FARM_SEED_STACK_CAPACITY)return 0u;
    if(slot>=ASTRO_FARM_SEED_LEGACY_STACKS)return (astro_farm_ext[astro_seed_extra_index(slot,1u)]&0x20u)?1u:0u;
    return slot?(event_editor_flags[ASTRO_FARM_FLAG_SEED2_META]&0x20u?1u:0u):astro_seed_negative();
}
static UINT8 astro_seed_stack_genome(UINT8 slot){
    if(slot>=ASTRO_FARM_SEED_STACK_CAPACITY)return 0u;
    if(slot>=ASTRO_FARM_SEED_LEGACY_STACKS)return astro_farm_ext[astro_seed_extra_index(slot,2u)];
    return slot?event_editor_flags[ASTRO_FARM_FLAG_SEED2_GENOME]:event_editor_flags[ASTRO_FARM_FLAG_SEED_GENOME];
}
static void astro_seed_stack_set_count(UINT8 slot,UINT8 count){
    if(slot>=ASTRO_FARM_SEED_STACK_CAPACITY)return;
    if(count>99u)count=99u;
    if(slot==0u)astro_seed_count_set(count);
    else if(slot==1u)event_editor_flags[ASTRO_FARM_FLAG_SEED2_COUNT]=count;
    else astro_farm_ext[astro_seed_extra_index(slot,3u)]=count;
}
static void astro_seed_stack_set(UINT8 slot,UINT8 crop,UINT8 tier,UINT8 negative,UINT8 genome,UINT8 count){
    UINT8 meta;
    if(slot>=ASTRO_FARM_SEED_STACK_CAPACITY)return;
    if(count>99u)count=99u;
    meta=(UINT8)((crop&7u)|((tier&3u)<<3u)|(negative?0x20u:0u));
    if(slot>=ASTRO_FARM_SEED_LEGACY_STACKS){
        astro_farm_ext[astro_seed_extra_index(slot,0u)]=crop;
        astro_farm_ext[astro_seed_extra_index(slot,1u)]=meta;
        astro_farm_ext[astro_seed_extra_index(slot,2u)]=genome;
        astro_farm_ext[astro_seed_extra_index(slot,3u)]=count;
        return;
    }
    astro_farm_ext[(UINT8)(ASTRO_FARM_EXT_SEED_SPECIES_BASE+slot)]=crop;
    if(slot){event_editor_flags[ASTRO_FARM_FLAG_SEED2_META]=meta;event_editor_flags[ASTRO_FARM_FLAG_SEED2_GENOME]=genome;event_editor_flags[ASTRO_FARM_FLAG_SEED2_COUNT]=count;}
    else{astro_seed_pack(crop,tier,negative);event_editor_flags[ASTRO_FARM_FLAG_SEED_GENOME]=genome;astro_seed_count_set(count);}
}
static UINT8 astro_seed_stack_add(UINT8 crop,UINT8 tier,UINT8 negative,UINT8 genome,UINT8 amount){
    UINT8 i,n;
    for(i=0u;i<ASTRO_FARM_SEED_STACK_CAPACITY;i++){
        n=astro_seed_stack_count(i);if(!n)continue;
        if(astro_seed_stack_crop(i)==crop&&astro_seed_stack_tier(i)==tier&&
           astro_seed_stack_negative(i)==negative&&astro_seed_stack_genome(i)==genome){
            astro_seed_stack_set_count(i,(n>(UINT8)(99u-amount))?99u:(UINT8)(n+amount));return 1u;
        }
    }
    for(i=0u;i<ASTRO_FARM_SEED_STACK_CAPACITY;i++){
        if(!astro_seed_stack_count(i)){astro_seed_stack_set(i,crop,tier,negative,genome,amount);return 1u;}
    }
    return 0u;
}
static UINT8 astro_seed_first_used(void){
    UINT8 i;for(i=0u;i<ASTRO_FARM_SEED_STACK_CAPACITY;i++)if(astro_seed_stack_count(i))return i;return 0xFFu;
}
static UINT8 astro_seed_step_used(UINT8 slot,UINT8 forward){
    UINT8 i,next=slot;
    for(i=0u;i<ASTRO_FARM_SEED_STACK_CAPACITY;i++){
        if(forward)next=(UINT8)((next+1u)%ASTRO_FARM_SEED_STACK_CAPACITY);
        else next=(next==0u)?(ASTRO_FARM_SEED_STACK_CAPACITY-1u):(UINT8)(next-1u);
        if(astro_seed_stack_count(next))return next;
    }
    return slot;
}
static void astro_discover(UINT8 crop) {
    UINT8 idx,bit;
    if(crop<1u||crop>ASTRO_CROP_COUNT)return;
    crop--;
    idx=(UINT8)(crop>>3u); bit=(UINT8)(1u<<(crop&7u));
    astro_farm_ext[(UINT8)(ASTRO_FARM_EXT_DISCOVERED_BASE+idx)]|=bit;
}static UINT8 astro_hidden_get(UINT8 id) { return inventory_get_count(id); }
static void astro_hidden_set(UINT8 id, UINT8 value) {
    UINT8 old=inventory_get_count(id);
    if(old)inventory_remove(id,old);
    if(value)inventory_add(id,value);
}
static void astro_harvest_gene_set(UINT8 slot, UINT8 genome, UINT8 negative) {
    UINT8 bits;
    UINT8 mask;
    UINT8 lo_id;
    if(slot>=ASTRO_FARM_HARVEST_SLOTS)return;
    lo_id=(UINT8)(ASTRO_FARM_INV_VEG_GENE_BASE+(slot<<1u));
    astro_hidden_set(lo_id,(UINT8)(genome&0x0Fu));
    astro_hidden_set((UINT8)(lo_id+1u),(UINT8)((genome>>4u)&0x0Fu));
    bits=astro_hidden_get(ASTRO_FARM_INV_VEG_SIGN_BITS);
    mask=(UINT8)(1u<<slot);
    if(negative)bits|=mask; else bits&=(UINT8)~mask;
    astro_hidden_set(ASTRO_FARM_INV_VEG_SIGN_BITS,bits);
}
static UINT8 astro_harvest_gene_get(UINT8 slot, UINT8 *negative) {
    UINT8 bits;
    UINT8 lo_id;
    UINT8 genome;
    if(slot>=ASTRO_FARM_HARVEST_SLOTS){if(negative)*negative=0u;return 0u;}
    lo_id=(UINT8)(ASTRO_FARM_INV_VEG_GENE_BASE+(slot<<1u));
    genome=(UINT8)(astro_hidden_get(lo_id)|(UINT8)(astro_hidden_get((UINT8)(lo_id+1u))<<4u));
    bits=astro_hidden_get(ASTRO_FARM_INV_VEG_SIGN_BITS);
    if(negative)*negative=(bits&(UINT8)(1u<<slot))?1u:0u;
    return genome;
}
static UINT8 astro_harvest_stack_count(UINT8 slot) {
    if(slot>=ASTRO_FARM_HARVEST_SLOTS)return 0u;
    return astro_hidden_get((UINT8)(ASTRO_FARM_INV_VEG_COUNT_BASE+slot));
}
static void astro_harvest_stack_count_set(UINT8 slot, UINT8 count) {
    if(slot>=ASTRO_FARM_HARVEST_SLOTS)return;
    if(count>49u)count=49u;
    astro_hidden_set((UINT8)(ASTRO_FARM_INV_VEG_COUNT_BASE+slot),count);
}
static UINT8 astro_harvest_count(void) { UINT8 i,n=0u; for(i=0u;i<ASTRO_FARM_HARVEST_SLOTS;i++) n=(UINT8)(n+astro_harvest_stack_count(i)); return n; }
static UINT8 astro_harvest_add(UINT8 crop, UINT8 quality, UINT8 genome, UINT8 tier, UINT8 negative) {
    UINT8 i,free_slot=0xFFu,v,g,n; UINT8 neg;
    for(i=0u;i<ASTRO_FARM_HARVEST_SLOTS;i++){
        v=event_editor_flags[(UINT8)(ASTRO_FARM_FLAG_HARVEST_BASE+i)];
        n=astro_harvest_stack_count(i);
        if(!v || !n){if(free_slot==0xFFu)free_slot=i;continue;}
        if(astro_farm_ext[(UINT8)(ASTRO_FARM_EXT_HARVEST_SPECIES_BASE+i)]!=crop ||
           (UINT8)((v>>3u)&7u)!=quality || (UINT8)((v>>6u)&3u)!=tier)continue;
        g=astro_harvest_gene_get(i,&neg);
        if(g==genome && neg==negative){if(n<49u)astro_harvest_stack_count_set(i,(UINT8)(n+1u));return 1u;}
    }
    if(free_slot==0xFFu)return 0u;
    event_editor_flags[(UINT8)(ASTRO_FARM_FLAG_HARVEST_BASE+free_slot)]=(UINT8)((crop&7u)|((quality&7u)<<3u)|((tier&3u)<<6u));
    astro_farm_ext[(UINT8)(ASTRO_FARM_EXT_HARVEST_SPECIES_BASE+free_slot)]=crop;
    astro_harvest_gene_set(free_slot,genome,negative);
    astro_harvest_stack_count_set(free_slot,1u);
    return 1u;
}
static UINT8 astro_harvest_peek_full(UINT8 *crop, UINT8 *quality, UINT8 *genome, UINT8 *tier, UINT8 *negative) {
    UINT8 i,v;
    for(i=0u;i<ASTRO_FARM_HARVEST_SLOTS;i++){
        v=event_editor_flags[(UINT8)(ASTRO_FARM_FLAG_HARVEST_BASE+i)];
        if(v && astro_harvest_stack_count(i)){
            if(crop)*crop=astro_farm_ext[(UINT8)(ASTRO_FARM_EXT_HARVEST_SPECIES_BASE+i)];
            if(quality)*quality=(UINT8)((v>>3u)&7u);
            if(tier)*tier=(UINT8)((v>>6u)&3u);
            if(genome)*genome=astro_harvest_gene_get(i,negative); else astro_harvest_gene_get(i,negative);
            return i;
        }
    }
    return 0xFFu;
}
static UINT8 astro_harvest_peek(UINT8 *crop, UINT8 *quality) { return astro_harvest_peek_full(crop,quality,0,0,0); }
static UINT8 astro_harvest_remove_first(UINT8 *crop, UINT8 *quality) {
    UINT8 slot=astro_harvest_peek(crop,quality),n;
    if(slot==0xFFu)return 0u;
    n=astro_harvest_stack_count(slot);
    if(n>1u){astro_harvest_stack_count_set(slot,(UINT8)(n-1u));return 1u;}
    event_editor_flags[(UINT8)(ASTRO_FARM_FLAG_HARVEST_BASE+slot)]=0u;
    astro_farm_ext[(UINT8)(ASTRO_FARM_EXT_HARVEST_SPECIES_BASE+slot)]=0u;
    astro_harvest_gene_set(slot,0u,0u);
    astro_harvest_stack_count_set(slot,0u);
    return 1u;
}
static UINT8 astro_find_cross_partner(UINT8 plot) { static const INT8 dx[4]={-1,1,0,0}; static const INT8 dy[4]={0,0,-1,1}; UINT8 k; INT8 x=(INT8)(plot%ASTRO_FARM_COLS), y=(INT8)(plot/ASTRO_FARM_COLS); for(k=0u;k<4u;k++){ INT8 nx=(INT8)(x+dx[k]), ny=(INT8)(y+dy[k]); UINT8 p,v; if(nx<0||nx>=ASTRO_FARM_COLS||ny<0||ny>=ASTRO_FARM_ROWS)continue; p=(UINT8)(ny*ASTRO_FARM_COLS+nx); v=astro_plot_get(p); if(astro_plot_crop_at(p,v)!=ASTRO_CROP_NONE && astro_plot_stage(v)>=ASTRO_STAGE_MATURE)return p; } return 0xFFu; }
static UINT8 astro_gene_rot(UINT8 g, UINT8 n);
static UINT8 astro_apply_crop_seed_boost(UINT8 crop,UINT8 genome,UINT8 which,UINT8 salt){
    UINT8 attr=astro_crop_boost_attr(crop,which);
    INT8 pmax=astro_crop_boost_pos(crop,which);
    INT8 nmin=astro_crop_boost_neg(crop,which);
    INT8 delta;
    UINT8 r,locus,k,g;
    if(attr==0xFFu || (pmax==0 && nmin==0))return genome;
    r=(UINT8)(crop*29u+astro_day_get()*11u+salt*17u+which*37u);
    delta=(INT8)(nmin+(INT8)(r%(UINT8)((INT8)(pmax-nmin)+1)));
    if(delta==0)return genome;

    g=astro_gene_rot(genome,attr);
    if(attr==8u)g^=0x55u;
    else if(attr==9u)g^=0xAAu;

    for(k=0u;k<(UINT8)((delta<0)?-delta:delta);k++){
        locus=(UINT8)((r+(UINT8)(k*3u))&7u);
        if(delta>0)g|=(UINT8)(1u<<locus);
        else g&=(UINT8)~(UINT8)(1u<<locus);
    }
    if(attr==8u)g^=0x55u;
    else if(attr==9u)g^=0xAAu;
    if((attr&7u)!=0u){
        UINT8 shift=(UINT8)(attr&7u);
        g=(UINT8)((g>>shift)|(g<<(8u-shift)));
    }
    return g;
}

static UINT8 astro_do_cross(UINT8 plot) {
    UINT8 partner=astro_find_cross_partner(plot), a,b,m=0u,child,genome,tier,negative,fixed_now=0u;
    UINT8 va,vb;
    if(partner==0xFFu)return 0u;
    va=astro_plot_get(plot); vb=astro_plot_get(partner); a=astro_plot_crop_at(plot,va); b=astro_plot_crop_at(partner,vb);
    child=astro_crop_cross(a,b,astro_day_get(),(UINT8)(plot*13u+partner),&m);
    astro_crop_cross_gene_state(astro_genome_get(plot),astro_plot_tier(va),astro_plot_negative(plot),
                                astro_genome_get(partner),astro_plot_tier(vb),astro_plot_negative(partner),
                                astro_day_get(),(UINT8)(plot+partner*7u),&genome,&tier,&negative,&fixed_now);
    if(m) genome^=(UINT8)(1u<<((plot+partner)&7u));
    if(!astro_seed_stack_add(child,tier,negative,genome,1u))return 0u;
    astro_discover(child); return child;
}

static void astro_farm_init_state(void) {
    UINT8 i;
    if (event_editor_flags[ASTRO_FARM_FLAG_MAGIC] != ASTRO_FARM_MAGIC_VALUE ||
        astro_farm_ext[ASTRO_FARM_EXT_MAGIC] != ASTRO_FARM_EXT_MAGIC_VALUE) {
        for(i=0u;i<ASTRO_FARM_EXT_COUNT;i++)astro_farm_ext[i]=0u;
        astro_farm_ext[ASTRO_FARM_EXT_MAGIC]=ASTRO_FARM_EXT_MAGIC_VALUE;
        for (i=0u;i<ASTRO_FARM_PLOT_COUNT;i++) { astro_plot_set(i,0u); astro_plot_species_set(i,0u); astro_genome_set(i,0u); astro_plot_set_negative(i,0u); }
        for (i=0u;i<ASTRO_FARM_HARVEST_SLOTS;i++) {
            event_editor_flags[(UINT8)(ASTRO_FARM_FLAG_HARVEST_BASE+i)]=0u;
            astro_hidden_set((UINT8)(ASTRO_FARM_INV_VEG_GENE_BASE+(i<<1u)),0u);
            astro_hidden_set((UINT8)(ASTRO_FARM_INV_VEG_GENE_BASE+(i<<1u)+1u),0u);
        }
        astro_hidden_set(ASTRO_FARM_INV_VEG_SIGN_BITS,0u);
        for(i=0u;i<ASTRO_FARM_HARVEST_SLOTS;i++)astro_harvest_stack_count_set(i,0u);
        event_editor_flags[ASTRO_FARM_FLAG_SEED2_META]=0u; event_editor_flags[ASTRO_FARM_FLAG_SEED2_GENOME]=0u; event_editor_flags[ASTRO_FARM_FLAG_SEED2_COUNT]=0u;
        event_editor_flags[ASTRO_FARM_FLAG_DAY]=1u; event_editor_flags[ASTRO_FARM_FLAG_GENE_SIGN]=0u;
        event_editor_flags[ASTRO_FARM_FLAG_MAGIC]=ASTRO_FARM_MAGIC_VALUE;
        /* V069 starter stock is always neutral-genome Maru Daikon. */
        astro_seed_stack_set(0u,ASTRO_CROP_BEAN,0u,0u,0u,3u);
    }
    if (astro_seed_crop() < 1u || astro_seed_crop() > ASTRO_CROP_COUNT) {
        astro_seed_pack(ASTRO_CROP_BEAN,0u,0u); astro_farm_ext[ASTRO_FARM_EXT_SEED_SPECIES_BASE]=ASTRO_CROP_BEAN;
        event_editor_flags[ASTRO_FARM_FLAG_SEED_GENOME]=0u;
    }
    astro_discover(ASTRO_CROP_BEAN);
    }

static void astro_farm_next_day(void) {
    UINT8 i;
    UINT8 value;
    UINT8 crop;
    UINT8 stage;

    if (astro_day_get() < 120u) astro_day_set((UINT8)(astro_day_get()+1u)); else astro_day_set(1u);

    for (i = 0u; i < ASTRO_FARM_PLOT_COUNT; ++i) {
        value = astro_plot_get(i);
        crop = astro_plot_crop_at(i,value);
        if (crop == ASTRO_CROP_NONE) continue;
        stage = astro_plot_stage(value);
        if (stage < ASTRO_STAGE_MATURE) {
            UINT8 gi=astro_crop_growth_interval(crop);
            if(gi==0u)gi=1u;
            if((astro_day_get()%gi)==0u)stage++;
        }
        astro_plot_set(i, astro_plot_pack(crop, stage, 0u, astro_plot_tier(value)));
    }
}

static UINT8 astro_farm_choose_seed(void) {
    UINT8 slot=astro_seed_first_used();
    UINT8 keys;
    char text[64];
    UINT8 pos;
    if(slot==0xFFu)return 0xFFu;
    astro_wait_release();
    while(1){
        char seed_name[64];
        astro_label_build_seed_name(astro_seed_stack_crop(slot),astro_seed_stack_genome(slot),
                                    astro_seed_stack_tier(slot),astro_seed_stack_negative(slot),seed_name);
        pos=0u;text[0]='\0';
        pos=astro_text_append(text,pos,"種\n>");
        pos=astro_text_append(text,pos,seed_name);
        pos=astro_text_append(text,pos," x");
        pos=astro_text_append_u8(text,pos,astro_seed_stack_count(slot));
        dialogue_message_nowait_window(text);
        keys=astro_wait_press();
        if(keys&J_B){astro_wait_release();return 0xFFu;}
        if(keys&(J_RIGHT|J_DOWN))slot=astro_seed_step_used(slot,1u);
        else if(keys&(J_LEFT|J_UP))slot=astro_seed_step_used(slot,0u);
        else if(keys&J_A){astro_wait_release();return slot;}
        astro_wait_release();
    }
}

static void astro_farm_action(UINT8 plot) {
    UINT8 value=astro_plot_get(plot), crop=astro_plot_crop_at(plot,value), stage=astro_plot_stage(value);
    if(crop==ASTRO_CROP_NONE){
        UINT8 seed_slot;
        UINT8 sc;
        UINT8 genome;
        UINT8 tier;
        UINT8 negative;
        UINT8 seed_count;
        if(!astro_seed_total_count())return;
        seed_slot=astro_farm_choose_seed();
        if(seed_slot==0xFFu)return;
        sc=astro_seed_stack_crop(seed_slot);
        genome=astro_seed_stack_genome(seed_slot);
        tier=astro_seed_stack_tier(seed_slot);
        negative=astro_seed_stack_negative(seed_slot);
        seed_count=astro_seed_stack_count(seed_slot);
        if(seed_count)astro_seed_stack_set_count(seed_slot,(UINT8)(seed_count-1u));
        astro_plot_set(plot,astro_plot_pack(sc,1u,0u,tier)); astro_plot_species_set(plot,sc);
        astro_genome_set(plot,genome);
        astro_plot_set_negative(plot,negative);
        astro_discover(sc);
        return;
    }
    if(stage>=ASTRO_STAGE_MATURE){
        UINT8 genome=astro_genome_get(plot);
        UINT8 tier=astro_plot_tier(value);
        UINT8 negative=astro_plot_negative(plot);
        UINT8 q=astro_crop_quality_advanced(crop,genome,tier,negative);
        if(astro_harvest_add(crop,q,genome,tier,negative)){
            /* V064: harvest-time variation is intentionally dormant.
             * Keep the strengthening code behind a switch so it can be
             * restored later without changing seed/save representation. */
            {
                UINT8 sg=genome;
                if(ASTRO_HARVEST_SEED_VARIATION_ENABLED){
                    sg=astro_apply_crop_seed_boost(crop,genome,0u,plot);
                    if(astro_crop_boost_attr(crop,1u)!=0xFFu)
                        sg=astro_apply_crop_seed_boost(crop,sg,1u,(UINT8)(plot+7u));
                }
                astro_seed_stack_add(crop,tier,negative,sg,3u);
            }
            astro_plot_set(plot,0u);
            astro_plot_species_set(plot,0u);
            astro_genome_set(plot,0u);
            astro_plot_set_negative(plot,0u);
        }
        return;
    }
    /* V069: crops grow by day progression alone. Watering is intentionally
     * not an action; the saved watered bit is retained only for ABI safety. */
}

static void astro_farm_draw_date(void) {
    char line[16];
    UINT8 pos=0u;
    UINT8 day=astro_day_get();
    UINT8 month;
    UINT8 dom;
    if(day==0u)day=1u;
    month=(UINT8)(((day-1u)/30u)+1u);
    dom=(UINT8)(((day-1u)%30u)+1u);
    line[0]='\0';
    pos=astro_text_append_u8(line,pos,month);
    pos=astro_text_append(line,pos,"月");
    pos=astro_text_append_u8(line,pos,dom);
    pos=astro_text_append(line,pos,"日");
    jp_put_bkg_text(1u,0u,line);
}


#define ASTRO_FARM_DETAIL_X 13u
#define ASTRO_FARM_DETAIL_Y 1u
#define ASTRO_FARM_DETAIL_W 7u
#define ASTRO_FARM_DETAIL_H 13u

static void astro_farm_clear_detail_lines(void) {
    UINT8 y;
    for(y=2u;y<=12u;y++) jp_put_bkg_text(14u,y,"     ");
}

static void astro_farm_draw_detail_panel(UINT8 plot) {
    char line[32];
    UINT8 pos;
    UINT8 value=astro_plot_get(plot);
    UINT8 crop=astro_plot_crop_at(plot,value);
    UINT8 stage=astro_plot_stage(value);
    UINT8 genome=astro_genome_get(plot);
    UINT8 q;
    UINT8 remain;
    INT16 gv;
    UINT8 i;

    jp_draw_bkg_frame(ASTRO_FARM_DETAIL_X, ASTRO_FARM_DETAIL_Y, ASTRO_FARM_DETAIL_W, ASTRO_FARM_DETAIL_H);
    astro_farm_clear_detail_lines();
    jp_put_bkg_text(14u,2u,"しょうさい");

    if(crop==ASTRO_CROP_NONE) {
        jp_put_bkg_text(14u,5u,"からの");
        jp_put_bkg_text(14u,6u,"はたけ");
        jp_put_bkg_text(14u,9u,"A:たね");
        return;
    }

    jp_put_bkg_text(14u,3u,astro_crop_name(crop));

    pos=0u; line[0]='\0';
    pos=astro_text_append_u8(line,pos,stage);
    pos=astro_text_append(line,pos,"/3");
    jp_put_bkg_text(14u,4u,line);

    jp_put_bkg_text(14u,5u,"みず不要");

    if(stage>=ASTRO_STAGE_MATURE) jp_put_bkg_text(14u,6u,"しゅうかく");
    else {
        remain=(UINT8)(ASTRO_STAGE_MATURE-stage);
        pos=0u; line[0]='\0';
        pos=astro_text_append(line,pos,"あと");
        pos=astro_text_append_u8(line,pos,remain);
        pos=astro_text_append(line,pos,"にち");
        jp_put_bkg_text(14u,6u,line);
    }

    q=astro_crop_quality_advanced(crop,genome,astro_plot_tier(value),astro_plot_negative(plot));
    pos=0u; line[0]='\0';
    pos=astro_text_append(line,pos,"しつ:");
    pos=astro_text_append(line,pos,astro_crop_quality_name(q));
    jp_put_bkg_text(14u,7u,line);

    jp_put_bkg_text(14u,8u,astro_crop_trait_name(crop));
    gv=astro_crop_gene_value(genome,astro_plot_tier(value),astro_plot_negative(plot));
    pos=0u; line[0]='\0';
    if(gv<0){ pos=astro_text_append(line,pos,"-"); gv=-gv; }
    else pos=astro_text_append(line,pos,"+");
    pos=astro_text_append_u16(line,pos,(UINT16)gv);
    jp_put_bkg_text(14u,9u,line);

    pos=0u; line[0]='\0';
    pos=astro_text_append(line,pos,"G:");
    for(i=0u;i<3u;i++) pos=astro_text_append(line,pos,(genome&(UINT8)(1u<<i))?"O":".");
    jp_put_bkg_text(14u,10u,line);
    pos=0u; line[0]='\0';
    for(i=3u;i<8u;i++) pos=astro_text_append(line,pos,(genome&(UINT8)(1u<<i))?"O":".");
    jp_put_bkg_text(14u,11u,line);

    if(stage>=ASTRO_STAGE_MATURE) jp_put_bkg_text(14u,12u,"A:とる");
    else jp_put_bkg_text(14u,12u,"まつ");
}

static void astro_farm_draw_status_panel(void) {
    jp_draw_bkg_frame(0u, 14u, 20u, 4u);
}

static void astro_farm_show_details(UINT8 plot) {
    char line1[64];
    char line2[64];
    UINT8 pos;
    UINT8 value=astro_plot_get(plot);
    UINT8 crop=astro_plot_crop_at(plot,value);
    UINT8 stage=astro_plot_stage(value);

    astro_farm_draw_detail_panel(plot);
    jp_put_bkg_text(1u,15u,"                  ");
    jp_put_bkg_text(1u,16u,"                  ");
    line1[0]='\0'; line2[0]='\0';

    pos=0u;
    if(crop==ASTRO_CROP_NONE) {
        pos=astro_text_append(line1,pos,"A:たねをえらぶ");
    } else if(stage>=ASTRO_STAGE_MATURE) {
        pos=astro_text_append(line1,pos,"A:しゅうかく");
        pos=astro_text_append(line1,pos," SELECT:こうはい");
    } else {
        pos=astro_text_append(line1,pos,"せいちょうちゅう");
    }

    pos=0u;
    pos=astro_text_append(line2,pos,"START:つぎのひ B:もどる");
    jp_put_bkg_text(1u,15u,line1);
    jp_put_bkg_text(1u,16u,line2);
}

static void astro_draw_farm_static(void) {
    astro_screen_begin();
    astro_farm_tiles_load();
    astro_farm_draw_date();
    astro_farm_draw_all_plots();
    jp_draw_bkg_frame(ASTRO_FARM_DETAIL_X, ASTRO_FARM_DETAIL_Y, ASTRO_FARM_DETAIL_W, ASTRO_FARM_DETAIL_H);
    astro_farm_draw_status_panel();
    astro_screen_end();
}

static void astro_run_farm(void) {
    UINT8 selected = 0u;
    UINT8 next;
    UINT8 row;
    UINT8 col;
    UINT8 keys;

    astro_draw_farm_static();
    astro_farm_draw_cursor(selected, 1u);
    astro_farm_show_details(selected);
    astro_wait_release();

    while (1) {
        keys = astro_wait_press();
        next = selected;
        row = (UINT8)(selected / ASTRO_FARM_COLS);
        col = (UINT8)(selected % ASTRO_FARM_COLS);

        if (keys & J_LEFT) {
            col = (col == 0u) ? (ASTRO_FARM_COLS-1u) : (UINT8)(col - 1u);
            next = (UINT8)(row * ASTRO_FARM_COLS + col);
        } else if (keys & J_RIGHT) {
            col = (UINT8)((col + 1u) % ASTRO_FARM_COLS);
            next = (UINT8)(row * ASTRO_FARM_COLS + col);
        } else if (keys & J_UP) {
            row = (row == 0u) ? (ASTRO_FARM_ROWS-1u) : (UINT8)(row - 1u);
            next = (UINT8)(row * ASTRO_FARM_COLS + col);
        } else if (keys & J_DOWN) {
            row = (UINT8)((row + 1u) % ASTRO_FARM_ROWS);
            next = (UINT8)(row * ASTRO_FARM_COLS + col);
        } else if (keys & J_B) {
            dialogue_hide();
            astro_wait_release();
            return;
        } else if (keys & J_A) {
            astro_farm_action(selected);
            astro_farm_draw_plot_visual(selected);
            astro_farm_draw_status_panel();
            astro_farm_draw_date();
            astro_farm_show_details(selected);
        } else if (keys & J_SELECT) {
            if (astro_plot_crop_at(selected,astro_plot_get(selected)) != ASTRO_CROP_NONE && astro_plot_stage(astro_plot_get(selected)) >= ASTRO_STAGE_MATURE) {
                astro_do_cross(selected);
                astro_farm_draw_status_panel();
                astro_farm_show_details(selected);
            }
        } else if (keys & J_START) {
            astro_farm_next_day();
            astro_farm_draw_all_plots();
            astro_farm_draw_date();
            astro_farm_draw_status_panel();
            astro_farm_show_details(selected);
        }

        if (next != selected) {
            astro_farm_draw_cursor(selected, 0u);
            selected = next;
            astro_farm_draw_cursor(selected, 1u);
            astro_farm_show_details(selected);
        }
        astro_wait_release();
    }
}

static UINT8 astro_storage_count(void) {
    UINT8 i,n=0u;
    for(i=0u;i<ASTRO_FARM_SEED_STACK_CAPACITY;i++)if(astro_seed_stack_count(i))n++;
    for(i=0u;i<ASTRO_FARM_HARVEST_SLOTS;i++)if(astro_harvest_stack_count(i))n++;
    return n;
}


static UINT8 astro_storage_get_entry(UINT8 cursor, UINT8 *kind, UINT8 *slot) {
    UINT8 i,n,seed_slot;
    n=astro_seed_manage_sort_count();
    if(cursor<n){
        seed_slot=astro_seed_manage_sort_slot(cursor);
        if(seed_slot==0xFFu)return 0u;
        if(kind)*kind=0u;
        if(slot)*slot=seed_slot;
        return 1u;
    }
    for(i=0u;i<ASTRO_FARM_HARVEST_SLOTS;i++){
        if(!astro_harvest_stack_count(i))continue;
        if(n==cursor){if(kind)*kind=1u;if(slot)*slot=i;return 1u;}n++;
    }
    return 0u;
}

static UINT8 astro_storage_page_start(UINT8 cursor) {
    return (UINT8)((cursor/ASTRO_STORAGE_VISIBLE_ROWS)*ASTRO_STORAGE_VISIBLE_ROWS);
}
static UINT8 astro_storage_row_on_page(UINT8 cursor,UINT8 page_start) {
    return (UINT8)(5u + (UINT8)((cursor-page_start)<<1u));
}

/* V067 forward declarations for compact seed labels.  The storage list is
 * drawn before the full genetics detail helper definitions in this bank. */
static INT16 astro_gene_tri_value(UINT8 genome,UINT8 tier,UINT8 negative,UINT8 attr);
static void astro_gene_totals(UINT8 genome,UINT8 tier,UINT8 negative,UINT16 *plus_total,UINT16 *minus_total);

static void astro_storage_draw_entry_at(UINT8 cursor, UINT8 selected,UINT8 row) {
    UINT8 kind,slot,crop,q,v;
    UINT8 genome,tier,neg;
    char line[64]; UINT8 pos=0u;

    jp_put_bkg_text(1u,row,  "                  ");
    jp_put_bkg_text(1u,(UINT8)(row+1u),"                  ");
    if(!astro_storage_get_entry(cursor,&kind,&slot)) return;
    jp_put_bkg_text(1u,row,selected?">":" ");
    line[0]='\0';

    if(kind==0u) {
        crop=astro_seed_stack_crop(slot);
        genome=astro_seed_stack_genome(slot);
        tier=astro_seed_stack_tier(slot);
        neg=astro_seed_stack_negative(slot);
        astro_label_build_seed_name(crop,genome,tier,neg,line);
        jp_put_bkg_text(2u,row,line);

        pos=0u;line[0]='\0';
        pos=astro_text_append(line,pos,"x");
        pos=astro_text_append_u8(line,pos,astro_seed_stack_count(slot));
        jp_put_bkg_text(15u,(UINT8)(row+1u),line);
    } else {
        v=event_editor_flags[(UINT8)(ASTRO_FARM_FLAG_HARVEST_BASE+slot)];
        crop=astro_farm_ext[(UINT8)(ASTRO_FARM_EXT_HARVEST_SPECIES_BASE+slot)]; q=(UINT8)((v>>3u)&7u);
        pos=astro_text_append(line,pos,astro_crop_name(crop));
        pos=astro_text_append(line,pos," ");
        pos=astro_text_append(line,pos,astro_crop_quality_name(q));
        jp_put_bkg_text(2u,row,line);
        pos=0u;line[0]='\0';
        pos=astro_text_append(line,pos,"x");
        pos=astro_text_append_u8(line,pos,astro_harvest_stack_count(slot));
        jp_put_bkg_text(15u,(UINT8)(row+1u),line);
    }
}

static void astro_storage_draw_list_body(UINT8 cursor) {
    UINT8 i,count,y,start;
    jp_put_bkg_text(1u,3u,"                  ");
    if(astro_storage_sort_mode==ASTRO_SEED_SORT_SPECIES)jp_put_bkg_text(2u,3u,"順:品種 ST:種操作");
    else if(astro_storage_sort_mode==ASTRO_SEED_SORT_QUALITY)jp_put_bkg_text(2u,3u,"順:品質 ST:種操作");
    else jp_put_bkg_text(2u,3u,"順:入手 ST:種操作");
    for(y=4u;y<=14u;y++) jp_put_bkg_text(1u,y,"                  ");
    count=astro_storage_count();
    if(!count) jp_put_bkg_text(2u,6u,"なにもない");
    else {
        if(cursor>=count)cursor=0u;
        start=astro_storage_page_start(cursor);
        for(i=0u;i<ASTRO_STORAGE_VISIBLE_ROWS && (UINT8)(start+i)<count;i++)
            astro_storage_draw_entry_at((UINT8)(start+i),(UINT8)((start+i)==cursor),
                                        (UINT8)(5u+(i<<1u)));
    }
    jp_put_bkg_text(1u,15u,"A:くわしく SEL:順 B:戻");
}

static void astro_draw_storage_list_static(UINT8 cursor) {
    astro_screen_begin(); astro_draw_backdrop();
    /* V065: use the complete 20-tile Game Boy width. */
    jp_draw_bkg_frame(0u,1u,20u,16u);
    jp_put_bkg_text(8u,2u,"そうこ");
    astro_storage_draw_list_body(cursor);
    astro_screen_end();
}

/* Cursor movement only rewrites the two affected rows while both entries are
 * on the same page. Crossing a page boundary redraws only the list body. */
static void astro_storage_move_cursor(UINT8 old_cursor, UINT8 new_cursor) {
    UINT8 old_start=astro_storage_page_start(old_cursor);
    UINT8 new_start=astro_storage_page_start(new_cursor);
    if(old_start!=new_start){astro_storage_draw_list_body(new_cursor);return;}
    astro_storage_draw_entry_at(old_cursor,0u,astro_storage_row_on_page(old_cursor,old_start));
    astro_storage_draw_entry_at(new_cursor,1u,astro_storage_row_on_page(new_cursor,new_start));
}

static void astro_storage_clear_detail_body(void) {
    UINT8 y;
    for(y=4u;y<=14u;y++) jp_put_bkg_text(6u,y,"             ");
}

static UINT8 astro_gene_rot(UINT8 g,UINT8 n){UINT8 k=(UINT8)(n&7u);if(!k)return g;return (UINT8)((g<<k)|(g>>(8u-k)));}
static UINT8 astro_gene_neg_mask(UINT8 g,UINT8 attr,UINT8 negative){
    UINT8 n;
    /* A second inherited-looking pattern supplies negative loci without
     * changing the saved 8-bit genome ABI. It never overlaps positive loci. */
    n=astro_gene_rot((UINT8)(g^((attr&1u)?0xA5u:0x5Au)),(UINT8)(attr+3u));
    n=(UINT8)(n & (UINT8)~g & 0x55u);
    if(negative){
        UINT8 t=g;
        g=n;
        n=(UINT8)(t & (UINT8)~g);
    }
    return n;
}

static INT16 astro_gene_tri_value(UINT8 genome,UINT8 tier,UINT8 negative,UINT8 attr){
    UINT8 g,n,locus;
    INT16 v;
    if(genome==0u && tier==0u && !negative)return 0;
    g=astro_gene_rot(genome,attr);
    v=(INT16)((negative?-(INT16)tier:(INT16)tier)*100);
    if(attr==8u)g^=0x55u;
    else if(attr==9u)g^=0xAAu;
    n=astro_gene_neg_mask(g,attr,negative);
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

static void astro_gene_totals(UINT8 genome,UINT8 tier,UINT8 negative,UINT16 *plus_total,UINT16 *minus_total){
    UINT8 a;
    UINT16 p=0u,m=0u;
    INT16 v;
    for(a=0u;a<10u;a++){
        v=astro_gene_tri_value(genome,tier,negative,a);
        if(v>0)p=(UINT16)(p+(UINT16)v);
        else if(v<0)m=(UINT16)(m+(UINT16)(-v));
    }
    if(plus_total)*plus_total=p;
    if(minus_total)*minus_total=m;
}

static const char *astro_gene_param_grade(UINT8 attr,INT16 value){
    UINT16 mag=(value<0)?(UINT16)(-value):(UINT16)value;
    UINT8 lv=(UINT8)(mag/50u);
    if(lv>6u)lv=6u;
    if(lv==0u)return "";

    if(value>=0){
        switch(attr){
            case 0u: /* sweet */ if(lv>=6u)return "ごくあま"; if(lv>=4u)return "あまあま"; if(lv>=2u)return "あまい"; return "ほのあま";
            case 1u: /* size */ if(lv>=6u)return "ちょうきょだい"; if(lv>=4u)return "きょだい"; if(lv>=2u)return "おおきい"; return "おおぶり";
            case 2u: if(lv>=6u)return "ちょうえいよう"; if(lv>=4u)return "こうえいよう"; if(lv>=2u)return "えいよう"; return "げんき";
            case 3u: if(lv>=6u)return "ごくじょうしょく"; if(lv>=4u)return "なめらか"; if(lv>=2u)return "よいしょく"; return "やわらか";
            case 4u: if(lv>=6u)return "ちょうじゅう"; if(lv>=4u)return "ちょうおも"; if(lv>=2u)return "おもい"; return "ずっしり";
            case 5u: if(lv>=6u)return "しんぴけい"; if(lv>=4u)return "きけい"; if(lv>=2u)return "とくしゅ"; return "ととのい";
            case 6u: if(lv>=6u)return "てんじょうか"; if(lv>=4u)return "ほうじゅん"; if(lv>=2u)return "かおる"; return "ほのか";
            case 7u: if(lv>=6u)return "てんじょうね"; if(lv>=4u)return "びおん"; if(lv>=2u)return "よいね"; return "かろやか";
            case 8u: if(lv>=6u)return "げんそうしょく"; if(lv>=4u)return "あざやか"; if(lv>=2u)return "こいいろ"; return "いろづき";
            default: if(lv>=6u)return "みずみずMAX"; if(lv>=4u)return "みずみず"; if(lv>=2u)return "うるおい"; return "しっとり";
        }
    }else{
        switch(attr){
            case 0u: if(lv>=5u)return "むあま"; if(lv>=3u)return "にがい"; return "あまひかえ";
            case 1u: if(lv>=5u)return "ごくしょう"; if(lv>=3u)return "ちいさい"; return "こぶり";
            case 2u: if(lv>=5u)return "からっぽ"; if(lv>=3u)return "ていえいよう"; return "えいよううす";
            case 3u: if(lv>=5u)return "ごわごわ"; if(lv>=3u)return "かたい"; return "ざらつき";
            case 4u: if(lv>=5u)return "むじゅう"; if(lv>=3u)return "かるい"; return "かろい";
            case 5u: if(lv>=5u)return "くずれ"; if(lv>=3u)return "いびつ"; return "ふぞろい";
            case 6u: if(lv>=5u)return "むしゅう"; if(lv>=3u)return "くさい"; return "かおりうす";
            case 7u: if(lv>=5u)return "むおん"; if(lv>=3u)return "ざつおん"; return "にぶいね";
            case 8u: if(lv>=5u)return "むしょく"; if(lv>=3u)return "くすみ"; return "うすいろ";
            default: if(lv>=5u)return "からから"; if(lv>=3u)return "かわき"; return "みずけうす";
        }
    }
}

static INT16 astro_gene_attr_value(UINT8 genome,UINT8 tier,UINT8 negative,UINT8 attr){return astro_gene_tri_value(genome,tier,negative,attr);}
static const char *astro_gene_attr_name(UINT8 attr){switch(attr){case 0u:return "あまさ";case 1u:return "おおきさ";case 2u:return "えいよう";case 3u:return "しょっかん";case 4u:return "おもさ";case 5u:return "かたち";case 6u:return "かおり";case 7u:return "ねいろ";case 8u:return "いろ";default:return "すいぶん";}}
/* V035 Astro-Noka-style genetics viewer.
 * All ten abilities fit on one page. Each row shows its 8 loci and the
 * signed total at the right. No paging means the player can compare genes
 * and totals at a glance. */
static const char *astro_gene_attr_short(UINT8 attr){switch(attr){case 0u:return "あまさ";case 1u:return "おおきさ";case 2u:return "えいよう";case 3u:return "しょく";case 4u:return "おもさ";case 5u:return "かたち";case 6u:return "かおり";case 7u:return "ねいろ";case 8u:return "いろ";default:return "すいぶん";}}

/* V067 compact storage naming.
 * The two-glyph tag describes the STRENGTH GRADE of the dominant parameter,
 * not the parameter name itself.  It mirrors astro_gene_param_grade()'s
 * 50-point bands, but uses a fixed two-glyph abbreviation so the storage
 * row remains compact.  Existing kanji glyphs are preferred when readable.
 * Example: quality + "極甘" / "巨大"-class prefix + ... + crop name. */

/* V038 safe one-page genetics table.
 * Ten abilities, one row each.
 * Keep the name/loci and numeric total in separate writes so neither string
 * can cross the 20-tile BG boundary. */
/* V039: full-width fixed-column one-page genetics table.
 * Detail screen uses a full-width frame so labels never spill outside.
 * Columns:
 *   x=1  ability label (kanji)
 *   x=5  8 loci
 *   x=15 signed total
 * All writes stay inside the 20x18 BG. */
/* V048 tri-state gene-only bars.
 * ・ negative / ○ neutral / ● positive.
 * Each parameter is clamped to -300..+300 and the 1px row gap is retained. */
static void astro_gene_bar_prepare(void){
    UINT8 saved_vbk=VBK_REG;
    VBK_REG=VBK_TILES;
    set_bkg_data(ASTRO_GENE_BAR_LEFT_TILE,6u,astro_gene_bar_tiles);
    VBK_REG=saved_vbk;
    astro_farm_write_palette(ASTRO_GENE_BAR_PAL,astro_gene_bar_palette);
}

static void astro_storage_draw_total_value(UINT8 genome,UINT8 tier,UINT8 negative){
    UINT16 p,m;
    INT16 net;
    char line[16];
    UINT8 pos=0u;
    astro_gene_totals(genome,tier,negative,&p,&m);
    net=(INT16)p-(INT16)m;
    line[0]='\0';
    pos=astro_text_append(line,pos,"けい ");
    if(net<0){pos=astro_text_append(line,pos,"-");net=-net;}
    else pos=astro_text_append(line,pos,"+");
    pos=astro_text_append_u16(line,pos,(UINT16)net);
    /* V064: clear the full numeric field first. Shorter updated values must
     * not inherit trailing digits from the previous page/value. */
    jp_put_bkg_text(11u,14u,"         ");
    jp_put_bkg_text(11u,14u,line);
}

static void astro_storage_draw_gene_overview_safe(UINT8 genome,UINT8 tier,UINT8 negative){
    UINT8 attr,locus,row,g,n,saved_vbk;
    UINT8 gene_tiles[10u];
    UINT8 gene_attrs[10u];
    char total_line[8];
    UINT8 pos;
    INT16 total;

    astro_gene_bar_prepare();
    for(locus=0u;locus<10u;locus++)gene_attrs[locus]=ASTRO_GENE_BAR_PAL;
    saved_vbk=VBK_REG;

    for(attr=0u;attr<10u;attr++){
        row=(UINT8)(4u+attr);
        g=astro_gene_rot(genome,attr);
        if(attr==8u)g^=0x55u;
        else if(attr==9u)g^=0xAAu;
        n=astro_gene_neg_mask(g,attr,negative);

        gene_tiles[0]=ASTRO_GENE_BAR_LEFT_TILE;
        for(locus=0u;locus<8u;locus++){
            UINT8 bit=(UINT8)(1u<<locus);
            if(g&bit)gene_tiles[(UINT8)(locus+1u)]=ASTRO_GENE_POS_TILE;
            else if(n&bit)gene_tiles[(UINT8)(locus+1u)]=ASTRO_GENE_NEG_TILE;
            else gene_tiles[(UINT8)(locus+1u)]=ASTRO_GENE_NEUTRAL_TILE;
        }
        gene_tiles[9]=ASTRO_GENE_BAR_RIGHT_TILE;

        VBK_REG=VBK_TILES;
        set_bkg_tiles(5u,row,10u,1u,gene_tiles);
        VBK_REG=VBK_ATTRIBUTES;
        set_bkg_tiles(5u,row,10u,1u,gene_attrs);

        VBK_REG=VBK_TILES;
        jp_put_bkg_text(1u,row,astro_gene_attr_short(attr));

        pos=0u;
        total_line[0]='\0';
        total=astro_gene_tri_value(genome,tier,negative,attr);
        if(total<0){
            pos=astro_text_append(total_line,pos,"-");
            total=-total;
        }else{
            pos=astro_text_append(total_line,pos,"+");
        }
        pos=astro_text_append_u16(total_line,pos,(UINT16)total);
        jp_put_bkg_text(15u,row,"     ");
        jp_put_bkg_text(15u,row,total_line);
    }
    VBK_REG=VBK_TILES;
    astro_storage_draw_total_value(genome,tier,negative);
    VBK_REG=saved_vbk;
}

/* V063 cross-runtime bridge.
 * Keep FARM save/state ownership in Bank62 while allowing the crossing UI and
 * preview flow to live in a separate bank.  String-returning helpers are not
 * exposed directly: the append bridge consumes Bank62 literals while this bank
 * is active and copies the bytes into caller WRAM. */
UINT8 astro_cross_bridge_wait_press(void) BANKED { return astro_wait_press(); }
void astro_cross_bridge_wait_release(void) BANKED { astro_wait_release(); }
void astro_cross_bridge_screen_begin(void) BANKED { astro_screen_begin(); }
void astro_cross_bridge_screen_end(void) BANKED { astro_screen_end(); }

UINT8 astro_cross_bridge_day_get(void) BANKED { return astro_day_get(); }
UINT8 astro_cross_bridge_seed_capacity(void) BANKED { return ASTRO_FARM_SEED_STACK_CAPACITY; }
UINT8 astro_cross_bridge_seed_count(UINT8 slot) BANKED { return astro_seed_stack_count(slot); }
UINT8 astro_cross_bridge_seed_crop(UINT8 slot) BANKED { return astro_seed_stack_crop(slot); }
UINT8 astro_cross_bridge_seed_tier(UINT8 slot) BANKED { return astro_seed_stack_tier(slot); }
UINT8 astro_cross_bridge_seed_negative(UINT8 slot) BANKED { return astro_seed_stack_negative(slot); }
UINT8 astro_cross_bridge_seed_genome(UINT8 slot) BANKED { return astro_seed_stack_genome(slot); }
void astro_cross_bridge_seed_set_count(UINT8 slot,UINT8 count) BANKED { astro_seed_stack_set_count(slot,count); }
void astro_cross_bridge_seed_set(UINT8 slot,UINT8 crop,UINT8 tier,UINT8 negative,UINT8 genome,UINT8 count) BANKED {
    astro_seed_stack_set(slot,crop,tier,negative,genome,count);
}
UINT8 astro_cross_bridge_seed_add(UINT8 crop,UINT8 tier,UINT8 negative,UINT8 genome,UINT8 amount) BANKED {
    return astro_seed_stack_add(crop,tier,negative,genome,amount);
}
void astro_cross_bridge_discover(UINT8 crop) BANKED { astro_discover(crop); }

INT16 astro_cross_bridge_gene_value(UINT8 genome,UINT8 tier,UINT8 negative,UINT8 attr) BANKED {
    return astro_gene_tri_value(genome,tier,negative,attr);
}
UINT8 astro_cross_bridge_apply_crop_seed_boost(UINT8 crop,UINT8 genome,UINT8 which,UINT8 salt) BANKED {
    return astro_apply_crop_seed_boost(crop,genome,which,salt);
}
UINT8 astro_cross_bridge_append_attr_short(char *dst,UINT8 pos,UINT8 attr) BANKED {
    return astro_text_append(dst,pos,astro_gene_attr_short(attr));
}
UINT8 astro_cross_bridge_append_param_grade(char *dst,UINT8 pos,UINT8 attr,INT16 value) BANKED {
    return astro_text_append(dst,pos,astro_gene_param_grade(attr,value));
}
void astro_cross_bridge_draw_gene_overview(UINT8 genome,UINT8 tier,UINT8 negative) BANKED {
    astro_storage_draw_gene_overview_safe(genome,tier,negative);
}

static void astro_storage_draw_title_overview(UINT8 genome,UINT8 tier,UINT8 negative){
    UINT8 attr,locus,row,saved_vbk;
    UINT8 title_tiles[10u];
    UINT8 title_attrs[10u];
    char total_line[8];
    UINT8 pos;
    INT16 total;
    const char *title;

    astro_gene_bar_prepare();
    for(locus=0u;locus<10u;locus++)title_attrs[locus]=ASTRO_GENE_BAR_PAL;

    title_tiles[0]=ASTRO_GENE_BAR_LEFT_TILE;
    for(locus=1u;locus<9u;locus++)title_tiles[locus]=ASTRO_GENE_BAR_BLANK_TILE;
    title_tiles[9]=ASTRO_GENE_BAR_RIGHT_TILE;

    saved_vbk=VBK_REG;
    for(attr=0u;attr<10u;attr++){
        row=(UINT8)(4u+attr);
        total=astro_gene_tri_value(genome,tier,negative,attr);
        title=astro_gene_param_grade(attr,total);

        VBK_REG=VBK_TILES;
        set_bkg_tiles(5u,row,10u,1u,title_tiles);
        VBK_REG=VBK_ATTRIBUTES;
        set_bkg_tiles(5u,row,10u,1u,title_attrs);

        VBK_REG=VBK_TILES;
        jp_put_bkg_text(1u,row,astro_gene_attr_short(attr));
        jp_put_bkg_text(6u,row,title[0]?title:"なし");

        pos=0u; total_line[0]='\0';
        if(total<0){pos=astro_text_append(total_line,pos,"-"); total=-total;}
        else pos=astro_text_append(total_line,pos,"+");
        pos=astro_text_append_u16(total_line,pos,(UINT16)total);
        jp_put_bkg_text(15u,row,"     ");
        jp_put_bkg_text(15u,row,total_line);
    }
    VBK_REG=VBK_TILES;
    astro_storage_draw_total_value(genome,tier,negative);
    VBK_REG=saved_vbk;
}

static void astro_draw_storage_detail(UINT8 cursor,UINT8 page) {
    VBK_REG=VBK_TILES;

    /* Dedicated full-width detail canvas. Draw once on entry. */
    astro_screen_begin();
    jp_draw_bkg_frame(0u,0u,20u,18u);

    UINT8 kind,slot,crop,tier,neg,genome,q=0u,v;
    UINT8 a,best_attr=0u,second_attr=0u;
    UINT16 plus_total,minus_total,best_abs=0u,second_abs=0u;
    INT16 av;
    char line[32];
    UINT8 pos;
    if(!astro_storage_get_entry(cursor,&kind,&slot))return;
    if(kind==0u){
        crop=astro_seed_stack_crop(slot);
        tier=astro_seed_stack_tier(slot);
        neg=astro_seed_stack_negative(slot);
        genome=astro_seed_stack_genome(slot);
    }else{
        v=event_editor_flags[(UINT8)(ASTRO_FARM_FLAG_HARVEST_BASE+slot)];
        crop=(UINT8)(v&7u);
        q=(UINT8)((v>>3u)&7u);
        tier=(UINT8)((v>>6u)&3u);
        genome=astro_harvest_gene_get(slot,&neg);
    }

    /* Header and frame are intentionally not rebuilt on attribute changes. */
    /* Keep the V029 detail contract labels while V032 renders the
     * weighted loci beneath them. Header changes only when entering detail. */
    jp_put_bkg_text(6u,1u,kind?"やさい しょうさい":"たね しょうさい");
    astro_gene_totals(genome,tier,neg,&plus_total,&minus_total);
    for(a=0u;a<10u;a++){
        UINT16 mag;
        av=astro_gene_tri_value(genome,tier,neg,a);
        mag=(av<0)?(UINT16)(-av):(UINT16)av;
        if(mag>best_abs){
            second_abs=best_abs; second_attr=best_attr;
            best_abs=mag; best_attr=a;
        }else if(mag>second_abs){
            second_abs=mag; second_attr=a;
        }
    }
    pos=0u;line[0]='\0';
    {
        char prefix[16];
        astro_label_copy_quality_prefix(plus_total,minus_total,prefix);
        if(prefix[0]){
            pos=astro_text_append(line,pos,prefix);
        pos=astro_text_append(line,pos," ");
        }
    }
    if(astro_gene_param_grade(best_attr,astro_gene_tri_value(genome,tier,neg,best_attr))[0]){
        pos=astro_text_append(line,pos,astro_gene_param_grade(best_attr,astro_gene_tri_value(genome,tier,neg,best_attr)));
        pos=astro_text_append(line,pos," ");
    }
    if(second_abs>=50u && second_attr!=best_attr &&
       astro_gene_param_grade(second_attr,astro_gene_tri_value(genome,tier,neg,second_attr))[0]){
        pos=astro_text_append(line,pos,astro_gene_param_grade(second_attr,astro_gene_tri_value(genome,tier,neg,second_attr)));
        pos=astro_text_append(line,pos," ");
    }
    pos=astro_text_append(line,pos,astro_crop_name(crop));
    jp_put_bkg_text(1u,2u,line);
    if(kind==0u){
        pos=0u;line[0]='\0';
        pos=astro_text_append(line,pos,"x");
        pos=astro_text_append_u8(line,pos,astro_seed_stack_count(slot));
        jp_put_bkg_text(15u,2u,line);
    }else{
        pos=0u;line[0]='\0';
        pos=astro_text_append(line,pos,astro_crop_quality_name(q));
        pos=astro_text_append(line,pos," x");
        pos=astro_text_append_u8(line,pos,astro_harvest_stack_count(slot));
        jp_put_bkg_text(14u,2u,line);
    }
    if(page==0u)astro_storage_draw_gene_overview_safe(genome,tier,neg);
    else astro_storage_draw_title_overview(genome,tier,neg);
    VBK_REG=VBK_TILES;
    jp_put_bkg_text(1u,15u,"←→:ひょうじ B:もどる");
    astro_screen_end();
}

static void astro_storage_detail_switch_page(UINT8 cursor,UINT8 page){
    UINT8 kind,slot,crop,tier,neg,genome,q,v;
    if(!astro_storage_get_entry(cursor,&kind,&slot))return;
    if(kind==0u){
        crop=astro_seed_stack_crop(slot);
        tier=astro_seed_stack_tier(slot);
        neg=astro_seed_stack_negative(slot);
        genome=astro_seed_stack_genome(slot);
    }else{
        v=event_editor_flags[(UINT8)(ASTRO_FARM_FLAG_HARVEST_BASE+slot)];
        crop=astro_farm_ext[(UINT8)(ASTRO_FARM_EXT_HARVEST_SPECIES_BASE+slot)]; q=(UINT8)((v>>3u)&7u);
        tier=(UINT8)((v>>6u)&3u);
        genome=astro_harvest_gene_get(slot,&neg);
    }
    (void)crop; (void)q;
    if(page==0u)astro_storage_draw_gene_overview_safe(genome,tier,neg);
    else astro_storage_draw_title_overview(genome,tier,neg);
}

static UINT8 astro_is_discovered(UINT8 crop){
    UINT8 idx,bit;
    if(crop<1u||crop>ASTRO_CROP_COUNT)return 0u;
    crop--; idx=(UINT8)(crop>>3u); bit=(UINT8)(1u<<(crop&7u));
    return (astro_farm_ext[(UINT8)(ASTRO_FARM_EXT_DISCOVERED_BASE+idx)]&bit)?1u:0u;
}

static void astro_draw_encyclopedia(UINT8 page) {
    UINT8 i,row=3u,start=(UINT8)(page*6u+1u);
    char line[32]; UINT8 pos;
    astro_screen_begin();
    jp_draw_bkg_frame(0u,0u,20u,18u);
    jp_put_bkg_text(5u,1u,"ひんしゅずかん");
    for(i=0u;i<6u;i++){
        UINT8 crop=(UINT8)(start+i);
        if(crop>ASTRO_CROP_COUNT)break;
        if(astro_is_discovered(crop)){
            pos=0u;line[0]='\0';
            pos=astro_text_append(line,pos,astro_crop_name(crop));
            jp_put_bkg_text(1u,row,line);
            pos=0u;line[0]='\0';
            pos=astro_text_append(line,pos,"M:");
            pos=astro_text_append_u16(line,pos,astro_crop_mendel(crop));
            jp_put_bkg_text(15u,row,line);
        }else jp_put_bkg_text(1u,row,"みはっけん");
        row=(UINT8)(row+2u);
    }
    pos=0u;line[0]='\0';pos=astro_text_append(line,pos,"ページ ");pos=astro_text_append_u8(line,pos,(UINT8)(page+1u));pos=astro_text_append(line,pos,"/6");
    jp_put_bkg_text(1u,15u,line);
    jp_put_bkg_text(10u,15u,"←→ B:もどる");
    astro_screen_end();
}


static void astro_storage_run_encyclopedia(void){
    UINT8 keys,ep=0u;
    astro_draw_encyclopedia(ep);astro_wait_release();
    while(1){
        keys=astro_wait_press();
        if(keys&J_B)break;
        if(keys&J_LEFT){ep=(ep==0u)?5u:(UINT8)(ep-1u);astro_draw_encyclopedia(ep);}
        else if(keys&J_RIGHT){ep=(ep>=5u)?0u:(UINT8)(ep+1u);astro_draw_encyclopedia(ep);}
        astro_wait_release();
    }
    astro_wait_release();
}


static void astro_run_storage(void) {
    UINT8 keys,cursor=0u,count,next,kind,slot;
    if(astro_storage_sort_mode>=ASTRO_SEED_SORT_COUNT)astro_storage_sort_mode=ASTRO_SEED_SORT_ACQUIRED;
    astro_seed_manage_sort_rebuild(astro_storage_sort_mode);
    astro_draw_storage_list_static(cursor);
    astro_wait_release();
    while(1) {
        keys=astro_wait_press(); count=astro_storage_count(); next=cursor;
        if(keys&J_B) { astro_wait_release(); return; }
        if(count && (keys&J_UP)) next=(cursor==0u)?(UINT8)(count-1u):(UINT8)(cursor-1u);
        else if(count && (keys&J_DOWN)) next=(UINT8)((cursor+1u)%count);
        else if(count && (keys&J_A)) {
            { UINT8 detail_page=0u;
            astro_draw_storage_detail(cursor,detail_page);
            astro_wait_release();
            while(1) {
                keys=astro_wait_press();
                if(keys&J_B)break;
                if(keys&(J_LEFT|J_RIGHT)){
                    detail_page^=1u;
                    astro_storage_detail_switch_page(cursor,detail_page);
                }
                astro_wait_release();
            }
            astro_wait_release(); }
            astro_draw_storage_list_static(cursor);
            astro_wait_release();
            continue;
        } else if(keys&J_SELECT) {
            astro_storage_sort_mode=(UINT8)((astro_storage_sort_mode+1u)%ASTRO_SEED_SORT_COUNT);
            astro_seed_manage_sort_rebuild(astro_storage_sort_mode);cursor=0u;
            astro_draw_storage_list_static(cursor);astro_wait_release();continue;
        } else if(keys&J_START) {
            if(count && astro_storage_get_entry(cursor,&kind,&slot) && kind==0u){
                UINT8 action=astro_seed_manage_runtime_run(slot);
                if(action==ASTRO_SEED_MANAGE_CHANGED){
                    astro_seed_manage_sort_rebuild(astro_storage_sort_mode);count=astro_storage_count();
                    if(!count)cursor=0u;else if(cursor>=count)cursor=(UINT8)(count-1u);
                }else if(action==ASTRO_SEED_MANAGE_BOOK){
                    astro_storage_run_encyclopedia();
                }
            }else{
                astro_storage_run_encyclopedia();
            }
            astro_draw_storage_list_static(cursor);astro_wait_release();continue;
        }
        if(next!=cursor) { astro_storage_move_cursor(cursor,next); cursor=next; }
        astro_wait_release();
    }
}

static void astro_draw_shop(UINT8 mode) {
    char line[32]; UINT8 pos,crop=0u,q=0u; UINT16 money=inventory_get_money(), price=0u;
    astro_screen_begin(); astro_draw_backdrop(); jp_draw_bkg_frame(7u,2u,13u,13u); jp_put_bkg_text(11u,3u,"みせ");
    if(mode==0u){ jp_put_bkg_text(9u,5u,">かう"); jp_put_bkg_text(9u,6u," うる"); jp_put_bkg_text(9u,9u,"A:けってい"); }
    else if(mode==1u){ jp_put_bkg_text(9u,5u,"丸ダイコンの種"); jp_put_bkg_text(9u,7u,"10G"); pos=0u;line[0]='\0';pos=astro_text_append(line,pos,"たね:");pos=astro_text_append_u16(line,pos,astro_seed_total_count());jp_put_bkg_text(9u,9u,line);jp_put_bkg_text(9u,13u,"A:かう B:もどる"); }
    else {
        if(astro_harvest_peek(&crop,&q)!=0xFFu){ price=astro_crop_sell_price(crop,q); pos=0u;line[0]='\0';pos=astro_text_append(line,pos,astro_crop_name(crop));pos=astro_text_append(line,pos," ");pos=astro_text_append(line,pos,astro_crop_quality_name(q));jp_put_bkg_text(9u,5u,line); pos=0u;line[0]='\0';pos=astro_text_append_u8(line,pos,(UINT8)((price>255u)?255u:price));pos=astro_text_append(line,pos,"G");jp_put_bkg_text(9u,7u,line); } else jp_put_bkg_text(9u,5u,"やさいなし");
        pos=0u;line[0]='\0';pos=astro_text_append(line,pos,"そうこ:");pos=astro_text_append_u8(line,pos,astro_harvest_count());jp_put_bkg_text(9u,9u,line);jp_put_bkg_text(9u,13u,"A:1こ売る B:もどる");
    }
    pos=0u;line[0]='\0';pos=astro_text_append(line,pos,"G:"); if(money>9999u)money=9999u; if(money>=1000u)line[pos++]=(char)('0'+(UINT8)(money/1000u)); if(money>=100u)line[pos++]=(char)('0'+(UINT8)((money/100u)%10u)); if(money>=10u)line[pos++]=(char)('0'+(UINT8)((money/10u)%10u)); line[pos++]=(char)('0'+(UINT8)(money%10u));line[pos]='\0';jp_put_bkg_text(9u,11u,line); astro_screen_end();
}

static void astro_run_shop(void) {
    UINT8 keys;
    UINT8 cursor = 0u;
    UINT8 mode = 0u;
    astro_draw_shop(mode);
    astro_wait_release();
    while (1) {
        keys = astro_wait_press();
        if (mode == 0u) {
            if (keys & J_B) { astro_wait_release(); return; }
            if (keys & (J_UP | J_DOWN)) {
                cursor ^= 1u;
                astro_screen_begin();
                astro_draw_backdrop();
                jp_draw_bkg_frame(7u, 2u, 13u, 13u);
                jp_put_bkg_text(11u, 3u, "みせ");
                jp_put_bkg_text(9u, 5u, cursor == 0u ? ">かう" : " かう");
                jp_put_bkg_text(9u, 6u, cursor == 1u ? ">うる" : " うる");
                jp_put_bkg_text(9u, 9u, "A:けってい");
                astro_screen_end();
            } else if (keys & J_A) {
                mode = (UINT8)(cursor + 1u);
                astro_draw_shop(mode);
            }
        } else {
            if (keys & J_B) {
                mode = 0u;
                astro_draw_shop(mode);
            } else if (keys & J_A) {
                if (mode == 1u) {
                    if (inventory_spend_money(10u)) {
                        if (!astro_seed_stack_add(ASTRO_CROP_BEAN,0u,0u,0u,1u)) {
                            inventory_add_money(10u);
                        }
                    }
                } else {
                    UINT8 crop,q; if(astro_harvest_peek(&crop,&q)!=0xFFu){ UINT16 price=astro_crop_sell_price(crop,q); if(astro_harvest_remove_first(&crop,&q)) inventory_add_money(price); }
                }
                astro_draw_shop(mode);
            }
        }
        astro_wait_release();
    }
}

static void astro_wait_back(void) {
    UINT8 keys;
    astro_wait_release();
    while (1) {
        keys = astro_wait_press();
        if (keys & J_B) {
            astro_wait_release();
            return;
        }
        astro_wait_release();
    }
}

void astro_app_runtime_run(void) BANKED {
    UINT8 cursor = ASTRO_MENU_FARM;
    UINT8 next;
    UINT8 keys;

    astro_farm_init_state();
    astro_wait_release();
    astro_draw_hub_static();
    astro_hub_draw_cursor(cursor, 1u);

    while (1) {
        keys = astro_wait_press();
        next = cursor;

        if (keys & J_UP) {
            next = (cursor == 0u) ? (ASTRO_MENU_COUNT - 1u) : (UINT8)(cursor - 1u);
        } else if (keys & J_DOWN) {
            next = (UINT8)((cursor + 1u) % ASTRO_MENU_COUNT);
        } else if (keys & (J_A | J_START)) {
            astro_wait_release();
            if (cursor == ASTRO_MENU_FARM) {
                astro_run_farm();
                dialogue_hide();
                astro_draw_hub_static();
                astro_hub_draw_cursor(cursor, 1u);
            } else if (cursor == ASTRO_MENU_STORAGE) {
                astro_run_storage();
                astro_draw_hub_static();
                astro_hub_draw_cursor(cursor, 1u);
            } else if (cursor == ASTRO_MENU_SHOP) {
                astro_run_shop();
                astro_draw_hub_static();
                astro_hub_draw_cursor(cursor, 1u);
            } else if (cursor == ASTRO_MENU_CROSS) {
                astro_cross_runtime_run();
                astro_draw_hub_static();
                astro_hub_draw_cursor(cursor, 1u);
            } else {
                if (LCDC_REG & 0x80u) {
                    DISPLAY_OFF;
                }
                return;
            }
            continue;
        }

        if (next != cursor) {
            astro_hub_move_cursor(cursor, next);
            cursor = next;
        }
        astro_wait_release();
    }
}
