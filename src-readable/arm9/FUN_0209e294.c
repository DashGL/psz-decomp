// FUN_0209e294 - readable. matched: src/arm9/FUN_0209e294.c
/* Resolve a string pointer through a two-level u16 offset table inside TextTable. */
#include <psz_world_fx.h>

void *TextTable_LookupEntry(TextTable *table, u32 group_idx, u32 entry_idx)
{
    u16 *grp_offsets = table->group_offsets;

    if (grp_offsets) {
        char *str_pool = table->string_pool;
        u16 *ent_offsets = table->entry_offsets;
        u32 base_idx = grp_offsets[group_idx];

        return str_pool + ent_offsets[base_idx + entry_idx];
    }
    return 0;
}
