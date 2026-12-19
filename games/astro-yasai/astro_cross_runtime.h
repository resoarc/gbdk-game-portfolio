#ifndef ASTRO_CROSS_RUNTIME_H
#define ASTRO_CROSS_RUNTIME_H

#include <gb/gb.h>

/* Seed crossing UI + deterministic preview/commit flow.
 * Split from astro_app_runtime.c in V063 to keep Bank62 within 16 KiB. */
void astro_cross_runtime_run(void) BANKED;

#endif
