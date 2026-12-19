#ifndef ASTRO_FARM_SAVE_LAYOUT_H
#define ASTRO_FARM_SAVE_LAYOUT_H

/* V069 FARM persistent extension layout.
 *
 * Slots 0 and 1 intentionally keep the V063 legacy representation in
 * event_editor_flags[] + farm_ext[9..10]. This preserves existing saves.
 * Slots 2..59 live in the expanded farm_ext tail, four bytes per stack:
 *   +0 species, +1 tier/sign meta, +2 genome, +3 count.
 *
 * V064 used 24 stacks and farm_ext[108]. V069 grows this to 60 stacks while
 * keeping the final extension index below 256, so the existing UINT8 indexed
 * FARM runtime can remain compact on SM83. The V10 -> V11 save migrator
 * copies the first 108 extension bytes and zero-fills the new tail.
 */
#define ASTRO_FARM_LEGACY_EXT_COUNT       24u
#define ASTRO_FARM_V10_EXT_COUNT         108u
#define ASTRO_FARM_SEED_STACK_CAPACITY    60u
#define ASTRO_FARM_SEED_LEGACY_STACKS      2u
#define ASTRO_FARM_EXT_SEED_EXTRA_BASE    20u
#define ASTRO_FARM_EXT_SEED_EXTRA_STRIDE   4u
#define ASTRO_FARM_EXT_COUNT             252u

#endif
