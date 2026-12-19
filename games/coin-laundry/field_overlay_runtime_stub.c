#pragma bank 5

#include <gb/gb.h>
#include "field_overlay_runtime.h"

BANKREF(field_overlay_runtime)

void field_overlay_runtime_show(UINT8 area, UINT8 player_tx, UINT8 player_ty, UINT8 camera_px, UINT8 camera_py) BANKED {
    (void)area;
    (void)player_tx;
    (void)player_ty;
    (void)camera_px;
    (void)camera_py;
}
