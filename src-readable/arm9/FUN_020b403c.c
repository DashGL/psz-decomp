// FUN_020b403c - readable. matched: src/arm9/FUN_020b403c.c
/* Insert an entry into the global zone table only when no active entry matches the coordinate and tag. */
#include <psz_ui_v3.h>

void ZoneTable_InsertUnique(void *unused_ctx, s32 param_a, s32 param_b, void *area_coord, s32 tag)
{
    s32 exists = 0;
    s32 entry_idx;

    for (entry_idx = 0; entry_idx < g_ZoneMgrStateUnk.entry_count; entry_idx++) {
        if (AreaCoord_Matches(area_coord, g_ZoneTableUnk[entry_idx].area_coord) && g_ZoneTableUnk[entry_idx].tag == tag) {
            exists = 1;
            break;
        }
    }
    if (!exists)
        ZoneTable_AddEntry(ZoneMgr_GetInstance(), param_a, param_b, area_coord, tag, -1);
}
