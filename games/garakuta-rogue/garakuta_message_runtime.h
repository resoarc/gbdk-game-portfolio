#ifndef GARAKUTA_MESSAGE_RUNTIME_H
#define GARAKUTA_MESSAGE_RUNTIME_H

#include <gb/gb.h>

/* Garakuta-only dynamic battle text lives outside Bank 0. */
void garakuta_message_show_damage(UINT8 id, UINT8 damage) BANKED;

#endif
