// FUN_020352c0 - readable. matched: src/arm9/FUN_020352c0.c
/* Return the entity entry if non-null and marked active, otherwise null. */
#include <psz_stage_v2.h>

EntityEntryV2 *EntityTable_FilterActive(EntityEntryV2 *entry)
{
    if (entry) {
        u32 is_active = STAGE_V2_BOOL(entry->flags & ENTITY_FLAG_ACTIVE);
        if (is_active)
            return entry;
    }
    return 0;
}
