#ifndef PUZZLE_APP_RUNTIME_H
#define PUZZLE_APP_RUNTIME_H

#include <gb/gb.h>

/*
 * Rising-block puzzle application.
 * Runs after the template title/init flow and owns the screen forever.
 */
void puzzle_app_runtime_run(void) BANKED;

#endif
