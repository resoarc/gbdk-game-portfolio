#pragma bank 28

#include <gb/gb.h>
#include "itil_title_logo_bank.h"
#include "jpfont.h"

BANKREF(itil_title_logo_bank)

/*
 * Keep the proven title/save screen ABI.  Only the title provider changes for
 * the derived puzzle application.
 */
void itil_title_logo_draw(void) BANKED {
    jp_put_bkg_text(3u, 2u, "RISING BLOCKS");
    jp_put_bkg_text(4u, 5u, "SLIDE & DROP");
    jp_put_bkg_text(3u, 8u, "1 LINE = CLEAR");
}
