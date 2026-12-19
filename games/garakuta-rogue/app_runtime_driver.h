#ifndef APP_RUNTIME_DRIVER_H
#define APP_RUNTIME_DRIVER_H

#ifndef APP_RUNTIME_KIND
#define APP_RUNTIME_KIND 0
#endif

/*
 * Template V041 top-level application boundary.
 * main.c calls this once after title/save/init/restore.  The Makefile selects
 * NONE, ASTRO reference, or CUSTOM without making main.c know game details.
 */
void app_runtime_driver_run(void);

#endif
