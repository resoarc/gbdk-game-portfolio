#pragma bank 25

#include <gb/gb.h>
#include <gb/hardware.h>
#include "cgb_fx_runtime.h"
#include "field_debug_runtime.h"
#include "audio.h"
#include "battle_data.h"

BANKREF(cgb_fx_runtime_bank)

#define CGB_PAL_AUTOINC 0x80u
#define CGB_RGB5(r, g, b) ((UINT16)((r) | ((UINT16)(g) << 5) | ((UINT16)(b) << 10)))

static const UINT16 cgb_battle_bg_palette_sets[BATTLE_PALSET_COUNT][8u * 4u] = {
    /* PALSET:DEFAULT / fallback. BG0 is UI fixed; BG1..BG4 are variant slots. */
    {
        /* 0 UI fixed */
        CGB_RGB5(31,31,28), CGB_RGB5(23,22,18), CGB_RGB5(13,13,12), CGB_RGB5(2,2,2),
        /* 1 variant 1 */
        CGB_RGB5(31,31,28), CGB_RGB5(16,21,10), CGB_RGB5(4,15,0), CGB_RGB5(1,6,0),
        /* 2 variant 2 */
        CGB_RGB5(31,31,28), CGB_RGB5(0,7,12), CGB_RGB5(0,7,18), CGB_RGB5(0,8,23),
        /* 3 variant 3 */
        CGB_RGB5(31,31,28), CGB_RGB5(8,0,0), CGB_RGB5(14,0,0), CGB_RGB5(21,0,0),
        /* 4 variant 4 */
        CGB_RGB5(31,31,28), CGB_RGB5(15,0,23), CGB_RGB5(20,0,24), CGB_RGB5(7,0,9),
        /* 5 extra 1 */
        CGB_RGB5(31,31,28), CGB_RGB5(28,26,19), CGB_RGB5(24,13,0), CGB_RGB5(10,5,0),
        /* 6 extra 2 */
        CGB_RGB5(31,31,28), CGB_RGB5(31,29,25), CGB_RGB5(22,15,0), CGB_RGB5(13,6,0),
        /* 7 extra 3 */
        CGB_RGB5(31,31,28), CGB_RGB5(28,26,19), CGB_RGB5(0,22,1), CGB_RGB5(9,6,2)
    },
    /* PALSET:FIELD_S_M / normal small and medium field enemies. */
    {
        CGB_RGB5(31,31,28), CGB_RGB5(23,22,18), CGB_RGB5(13,13,12), CGB_RGB5(2,2,2),
        CGB_RGB5(31,31,28), CGB_RGB5(13,18,18), CGB_RGB5(5,10,15), CGB_RGB5(1,4,8),
        CGB_RGB5(31,31,28), CGB_RGB5(24,18,12), CGB_RGB5(15,9,4), CGB_RGB5(5,3,1),
        CGB_RGB5(31,31,28), CGB_RGB5(19,19,18), CGB_RGB5(10,10,11), CGB_RGB5(2,2,3),
        CGB_RGB5(31,31,28), CGB_RGB5(22,19,8), CGB_RGB5(16,11,1), CGB_RGB5(7,4,0),
        CGB_RGB5(31,31,28), CGB_RGB5(28,26,19), CGB_RGB5(20,13,5), CGB_RGB5(8,5,2),
        CGB_RGB5(31,31,28), CGB_RGB5(31,27,12), CGB_RGB5(23,15,1), CGB_RGB5(10,6,0),
        CGB_RGB5(31,31,28), CGB_RGB5(12,11,10), CGB_RGB5(6,5,5), CGB_RGB5(0,0,0)
    },
    /* PALSET:CAVE_S_M / skeleton, mimic, cave small and medium enemies. */
    {
        CGB_RGB5(31,31,28), CGB_RGB5(23,22,18), CGB_RGB5(13,13,12), CGB_RGB5(2,2,2),
        CGB_RGB5(31,31,28), CGB_RGB5(27,25,20), CGB_RGB5(17,16,14), CGB_RGB5(5,5,5),
        CGB_RGB5(31,31,28), CGB_RGB5(28,20,10), CGB_RGB5(18,9,2), CGB_RGB5(6,2,0),
        CGB_RGB5(31,31,28), CGB_RGB5(17,17,21), CGB_RGB5(8,8,13), CGB_RGB5(2,2,5),
        CGB_RGB5(31,31,28), CGB_RGB5(20,12,20), CGB_RGB5(12,4,13), CGB_RGB5(3,0,5),
        CGB_RGB5(31,31,28), CGB_RGB5(24,17,10), CGB_RGB5(13,7,3), CGB_RGB5(4,2,0),
        CGB_RGB5(31,31,28), CGB_RGB5(31,25,8), CGB_RGB5(22,13,0), CGB_RGB5(8,4,0),
        CGB_RGB5(31,31,28), CGB_RGB5(10,9,10), CGB_RGB5(5,4,6), CGB_RGB5(0,0,0)
    },
    /* PALSET:PLANT_S_M / plant and eye family. */
    {
        CGB_RGB5(31,31,28), CGB_RGB5(23,22,18), CGB_RGB5(13,13,12), CGB_RGB5(2,2,2),
        CGB_RGB5(31,31,28), CGB_RGB5(16,21,10), CGB_RGB5(4,15,0), CGB_RGB5(1,6,0),
        CGB_RGB5(31,31,28), CGB_RGB5(15,0,23), CGB_RGB5(20,0,24), CGB_RGB5(7,0,9),
        CGB_RGB5(31,31,28), CGB_RGB5(0,7,12), CGB_RGB5(0,7,18), CGB_RGB5(0,8,23),
        CGB_RGB5(31,31,28), CGB_RGB5(18,9,24), CGB_RGB5(10,1,18), CGB_RGB5(3,0,8),
        CGB_RGB5(31,31,28), CGB_RGB5(28,26,19), CGB_RGB5(24,13,0), CGB_RGB5(10,5,0),
        CGB_RGB5(31,31,28), CGB_RGB5(31,29,25), CGB_RGB5(22,15,0), CGB_RGB5(13,6,0),
        CGB_RGB5(31,31,28), CGB_RGB5(28,26,19), CGB_RGB5(0,22,1), CGB_RGB5(9,6,2)
    },
    /* PALSET:DRAGON_L / L dragons. BG1..BG4 are red, blue, green, dark variants. */
    {
        CGB_RGB5(31,31,28), CGB_RGB5(23,22,18), CGB_RGB5(13,13,12), CGB_RGB5(2,2,2),
        CGB_RGB5(31,31,28), CGB_RGB5(8,0,0), CGB_RGB5(14,0,0), CGB_RGB5(21,0,0),
        CGB_RGB5(31,31,28), CGB_RGB5(0,7,12), CGB_RGB5(0,7,18), CGB_RGB5(0,8,23),
        CGB_RGB5(31,31,28), CGB_RGB5(0,12,4), CGB_RGB5(0,18,7), CGB_RGB5(0,6,2),
        CGB_RGB5(31,31,28), CGB_RGB5(7,0,11), CGB_RGB5(12,0,18), CGB_RGB5(2,0,5),
        CGB_RGB5(31,31,28), CGB_RGB5(22,13,8), CGB_RGB5(14,7,3), CGB_RGB5(5,2,1),
        CGB_RGB5(31,31,28), CGB_RGB5(30,26,19), CGB_RGB5(22,16,8), CGB_RGB5(10,6,2),
        CGB_RGB5(31,31,28), CGB_RGB5(28,15,5), CGB_RGB5(22,6,1), CGB_RGB5(8,1,0)
    },
    /* PALSET:GOLEM_L / independent L golem species: yellow ochre stone. */
    {
        CGB_RGB5(31,31,28), CGB_RGB5(23,22,18), CGB_RGB5(13,13,12), CGB_RGB5(2,2,2),
        CGB_RGB5(31,31,28), CGB_RGB5(31,27,10), CGB_RGB5(23,17,2), CGB_RGB5(8,5,0),
        CGB_RGB5(31,31,28), CGB_RGB5(28,24,12), CGB_RGB5(18,13,3), CGB_RGB5(6,4,0),
        CGB_RGB5(31,31,28), CGB_RGB5(31,22,7), CGB_RGB5(22,12,0), CGB_RGB5(7,3,0),
        CGB_RGB5(31,31,28), CGB_RGB5(25,23,13), CGB_RGB5(15,13,5), CGB_RGB5(4,3,0),
        CGB_RGB5(31,31,28), CGB_RGB5(23,18,8), CGB_RGB5(12,8,2), CGB_RGB5(3,2,0),
        CGB_RGB5(31,31,28), CGB_RGB5(31,25,8), CGB_RGB5(22,14,0), CGB_RGB5(8,4,0),
        CGB_RGB5(31,31,28), CGB_RGB5(10,8,3), CGB_RGB5(5,4,1), CGB_RGB5(0,0,0)
    },
    /* PALSET:WARMACHINE_L / independent L warmachine species. */
    {
        CGB_RGB5(31,31,28), CGB_RGB5(23,22,18), CGB_RGB5(13,13,12), CGB_RGB5(2,2,2),
        CGB_RGB5(31,31,28), CGB_RGB5(21,21,22), CGB_RGB5(10,11,13), CGB_RGB5(2,2,4),
        CGB_RGB5(31,31,28), CGB_RGB5(14,18,22), CGB_RGB5(6,10,17), CGB_RGB5(1,3,8),
        CGB_RGB5(31,31,28), CGB_RGB5(23,10,5), CGB_RGB5(15,4,1), CGB_RGB5(5,1,0),
        CGB_RGB5(31,31,28), CGB_RGB5(26,20,9), CGB_RGB5(17,11,2), CGB_RGB5(6,3,0),
        CGB_RGB5(31,31,28), CGB_RGB5(13,13,15), CGB_RGB5(6,6,8), CGB_RGB5(1,1,2),
        CGB_RGB5(31,31,28), CGB_RGB5(27,25,18), CGB_RGB5(20,14,4), CGB_RGB5(7,4,0),
        CGB_RGB5(31,31,28), CGB_RGB5(8,8,10), CGB_RGB5(3,3,5), CGB_RGB5(0,0,0)
    },
    /* PALSET:CAVE_LORD_L / independent L cave lord species. */
    {
        CGB_RGB5(31,31,28), CGB_RGB5(23,22,18), CGB_RGB5(13,13,12), CGB_RGB5(2,2,2),
        CGB_RGB5(31,31,28), CGB_RGB5(18,16,14), CGB_RGB5(10,9,8), CGB_RGB5(2,2,2),
        CGB_RGB5(31,31,28), CGB_RGB5(12,9,18), CGB_RGB5(7,3,13), CGB_RGB5(2,0,5),
        CGB_RGB5(31,31,28), CGB_RGB5(22,3,3), CGB_RGB5(14,0,0), CGB_RGB5(5,0,0),
        CGB_RGB5(31,31,28), CGB_RGB5(16,5,22), CGB_RGB5(9,1,15), CGB_RGB5(2,0,6),
        CGB_RGB5(31,31,28), CGB_RGB5(24,21,16), CGB_RGB5(14,11,8), CGB_RGB5(4,3,2),
        CGB_RGB5(31,31,28), CGB_RGB5(31,23,9), CGB_RGB5(22,12,1), CGB_RGB5(8,3,0),
        CGB_RGB5(31,31,28), CGB_RGB5(9,8,9), CGB_RGB5(4,3,4), CGB_RGB5(0,0,0)
    },
    /* PALSET:TOWER_L / tall tower monster: warm brown masonry. */
    {
        CGB_RGB5(31,31,28), CGB_RGB5(23,22,18), CGB_RGB5(13,13,12), CGB_RGB5(2,2,2),
        CGB_RGB5(31,31,28), CGB_RGB5(25,17,9), CGB_RGB5(15,8,3), CGB_RGB5(5,2,0),
        CGB_RGB5(31,31,28), CGB_RGB5(22,14,7), CGB_RGB5(12,6,2), CGB_RGB5(3,1,0),
        CGB_RGB5(31,31,28), CGB_RGB5(28,20,12), CGB_RGB5(18,9,3), CGB_RGB5(6,2,0),
        CGB_RGB5(31,31,28), CGB_RGB5(18,13,9), CGB_RGB5(10,6,4), CGB_RGB5(2,1,1),
        CGB_RGB5(31,31,28), CGB_RGB5(30,24,16), CGB_RGB5(18,12,6), CGB_RGB5(5,3,1),
        CGB_RGB5(31,31,28), CGB_RGB5(31,24,10), CGB_RGB5(20,11,2), CGB_RGB5(7,3,0),
        CGB_RGB5(31,31,28), CGB_RGB5(9,6,4), CGB_RGB5(4,2,1), CGB_RGB5(0,0,0)
    }
};

static const UINT16 cgb_normal_obj_palettes[8u * 4u] = {
    /* 0: skeleton neutral gray */
    CGB_RGB5(31,31,31), CGB_RGB5(24,23,21), CGB_RGB5(12,11,10), CGB_RGB5(0,0,0),
    /* 1: skeleton red cape */
    CGB_RGB5(31,31,31), CGB_RGB5(29,14,14), CGB_RGB5(19,5,6), CGB_RGB5(7,0,1),
    /* 2: PLANT_GAZE leaf purple */
    CGB_RGB5(31,31,31), CGB_RGB5(16,0,24), CGB_RGB5(20,0,24), CGB_RGB5(6,0,8),
    /* 3: PLANT_EYE root brown */
    CGB_RGB5(31,31,31), CGB_RGB5(28,26,19), CGB_RGB5(18,13,7), CGB_RGB5(8,5,2),
    /* 4: PLANT_EYE leaf green */
    CGB_RGB5(31,31,31), CGB_RGB5(15,23,9), CGB_RGB5(4,15,0), CGB_RGB5(1,7,1),
    /* 5: PLANT_GAZE root brown */
    CGB_RGB5(31,31,31), CGB_RGB5(28,26,19), CGB_RGB5(18,13,7), CGB_RGB5(8,5,2),
    /* 6: dragon pale orange OBJ overlay */
    CGB_RGB5(31,31,31), CGB_RGB5(19,11,5), CGB_RGB5(27,18,11), CGB_RGB5(30,27,23), /* 6: dragon pale orange OBJ overlay */
    /* 7: dragon orange OBJ overlay */
    CGB_RGB5(31,31,31), CGB_RGB5(16,8,4), CGB_RGB5(25,15,8), CGB_RGB5(29,25,22), /* 7: dragon orange OBJ overlay */
};

static void cgb_write_all_bg(UINT16 color) {
    UINT8 i;
    BCPS_REG = CGB_PAL_AUTOINC;
    for (i = 0u; i < 32u; i++) {
        BCPD_REG = (UINT8)(color & 0xFFu);
        BCPD_REG = (UINT8)(color >> 8u);
    }
}

void cgb_fx_apply_battle_palette_set(UINT8 palette_set) BANKED {
    UINT8 i;
    UINT16 c;

    if (palette_set >= BATTLE_PALSET_COUNT) palette_set = BATTLE_PALSET_DEFAULT;

    BCPS_REG = CGB_PAL_AUTOINC;
    for (i = 0u; i < 32u; i++) {
        c = cgb_battle_bg_palette_sets[palette_set][i];
        BCPD_REG = (UINT8)(c & 0xFFu);
        BCPD_REG = (UINT8)(c >> 8u);
    }
}

static void cgb_restore_bg_palettes(void) {
    cgb_fx_apply_battle_palette_set(battle_palette_set_current);
}

static void cgb_restore_obj_palettes(void) {
    UINT8 i;
    UINT16 c;
    OCPS_REG = CGB_PAL_AUTOINC;
    for (i = 0u; i < 32u; i++) {
        c = cgb_normal_obj_palettes[i];
        OCPD_REG = (UINT8)(c & 0xFFu);
        OCPD_REG = (UINT8)(c >> 8u);
    }
}

void cgb_fx_battle_start_flash(void) BANKED {
    UINT8 i;

    field_debug_stage = 0x50u; /* flash enter */
    field_debug_runtime_show_global();

    /* rpg479:
     * D51 freeze indicates the first full CGB palette blast or the following
     * audio_wait_vbl() is unsafe after battle BGM starts.
     *
     * Keep the battle-entry order unchanged, but replace the flash body with a
     * safe stepped wait:
     * - no cgb_write_all_bg() full palette fill during debug stepping
     * - no audio_wait_vbl() while inside flash
     *
     * If this reaches D59/D5A/D5B, the old flash loop was the failing block.
     */
    for (i = 0u; i < 3u; i++) {
        field_debug_stage = (UINT8)(0x51u + i); /* old white-flash point */
        field_debug_runtime_show_global();
        wait_vbl_done();
        wait_vbl_done();

        field_debug_stage = (UINT8)(0x55u + i); /* old dark-flash point */
        field_debug_runtime_show_global();
        wait_vbl_done();
        wait_vbl_done();
    }

    field_debug_stage = 0x59u; /* before restoring battle BG palettes */
    field_debug_runtime_show_global();
    cgb_restore_bg_palettes();

    field_debug_stage = 0x5Au; /* before restoring battle OBJ palettes */
    field_debug_runtime_show_global();
    cgb_restore_obj_palettes();

    field_debug_stage = 0x5Bu; /* flash section finished */
    field_debug_runtime_show_global();
}
