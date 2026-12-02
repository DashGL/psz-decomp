// FUN_020b435c - readable. matched: src/arm9/FUN_020b435c.c
/* Find the first zone table entry matching both coord_desc and category, or return NULL. */
#include <psz_shop_ui.h>

void *ZoneTable_FindByCoordAndKind(void *unused_ctx, void *coord_desc, int category)
{
    void *found = 0;
    int entry_idx;

    if (g_ZoneMgrState.entry_count > 0) {
        for (entry_idx = 0; entry_idx < g_ZoneMgrState.entry_count; entry_idx++) {
            ZoneTableEntry *entry = &g_ZoneTableEntries[entry_idx];

            if (AreaCoord_Equals(entry->coord_tag, coord_desc) && category == entry->category) {
                found = entry->obj;
                break;
            }
        }
    }
    return found;
}
