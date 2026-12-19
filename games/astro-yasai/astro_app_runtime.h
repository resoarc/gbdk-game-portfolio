#ifndef ASTRO_APP_RUNTIME_H
#define ASTRO_APP_RUNTIME_H

#include <gb/gb.h>

/* FARM application shell.
 * Runs after the proven template title/save/init sequence.
 * Returns only when the player chooses the future field/travel mode.
 */
void astro_app_runtime_run(void) BANKED;

#endif
