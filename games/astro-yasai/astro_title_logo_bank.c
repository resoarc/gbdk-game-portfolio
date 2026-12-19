#pragma bank 28

#include <gb/gb.h>
#include "itil_title_logo_bank.h"
#include "jpfont.h"

BANKREF(itil_title_logo_bank)

/*
 * ASTRO YASAI safe title provider.
 *
 * IMPORTANT:
 * This file intentionally implements the existing itil_title_logo_draw() ABI.
 * save_runtime.c, LCD startup, font startup, title input and save selection are
 * untouched. Only the visual provider used by the proven title flow changes.
 */
void itil_title_logo_draw(void) BANKED {
    jp_put_bkg_text(4u, 2u, "アストロやさい");
    jp_put_bkg_text(5u, 5u, "ASTRO FARM");
    jp_put_bkg_text(3u, 8u, "うちゅう のうえん");
}
