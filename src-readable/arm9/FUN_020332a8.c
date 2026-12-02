// FUN_020332a8 - readable. matched: src/arm9/FUN_020332a8.c
/* Initialize all five stage flag nodes, clear the active count, and publish the global manager. */
#include <psz_stage_ext.h>

StageFlagMgr *StageFlagMgr_InitAll(StageFlagMgr *flag_mgr)
{
    StageFlagNode *cursor = flag_mgr->nodes;
    StageFlagNode *limit = flag_mgr->nodes + STAGE_FLAG_ENTRY_COUNT;
    do {
        StageFlagNode_Init(cursor);
        cursor++;
    } while (cursor < limit);
    flag_mgr->active_count = 0;
    g_StageFlagMgr = flag_mgr;
    return flag_mgr;
}
