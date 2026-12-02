// FUN_020b4324 - readable. matched: src/arm9/FUN_020b4324.c
/* Find the first zone table entry whose tag matches query->tag, or return NULL. */
#include <psz_shop_ui.h>

void *ZoneTable_FindByTag(const ZoneMgrObj *query)
{
    void *found = 0;
    int entry_idx = 0;
    int entry_cnt = g_ZoneMgrState.entry_count;

    for (; entry_idx < entry_cnt; entry_idx++) {
        if (query->tag == g_ZoneTableEntries[entry_idx].tag) {
            found = g_ZoneTableEntries[entry_idx].obj;
            break;
        }
    }
    return found;
}
