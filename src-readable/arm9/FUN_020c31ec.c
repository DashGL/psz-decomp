// FUN_020c31ec - readable. matched: src/arm9/FUN_020c31ec.c
/* Begin a sprite frame, set all 128 sub-screen OAM priorities to lowest, and commit sprite lists. */
#include <psz_engine_v3.h>

void SpriteMgr_ResetSubOamPriorities(void)
{
    OamAttrEntry *oam_entries;

    OamMgr_BeginFrame();
    oam_entries = OamMgr_GetBuffer(1);
    if (oam_entries) {
        s32 oam_idx;
        for (oam_idx = 0; oam_idx < OAM_ENTRY_COUNT; oam_idx++) {
            oam_entries->attr2 = (oam_entries->attr2 & ~OAM_PRIORITY_MASK) | OAM_PRIORITY_LOWEST;
            oam_entries++;
        }
    }
    SpriteMgr_CommitActiveLists();
}
