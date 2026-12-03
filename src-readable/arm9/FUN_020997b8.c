// FUN_020997b8 - readable. matched: src/arm9/FUN_020997b8.c
//
// Reloads the 5-class character stat and trait tables for a given level
// (1..100) from the character stats .zarc archive into heap-allocated tables.

#include "psz_arm9_final_c.h"

#pragma always_inline on

#ifdef __cplusplus
extern "C" {
#endif

void CharStatMgr_LoadLevelTables(FcCharStatMgr *mgr, int level)
{
    int class_idx;
    FcZarcDeletable *archive;

    if (level < 1 || level > 100)
        return;
    FC_StatMgrFreeTable(mgr, mgr->stats);
    FC_StatMgrFreeTable(mgr, mgr->traits);
    mgr->stats = FC_AS_CHAR_STATS(FC_HeapAllocAligned16(mgr->heap, 120, 16));
    mgr->traits = FC_AS_CHAR_TRAITS(FC_HeapAllocAligned16(mgr->heap, 40, 16));
    archive = FC_AS_ZARC_DELETABLE(psz_new(88));
    if (archive)
        archive = FC_AS_ZARC_DELETABLE(ZARC_Open(archive, FC_StatArchivePathPtr));
    for (class_idx = 0; class_idx < 5; class_idx++) {
        FcStatArchiveDesc desc;
        int entry_id, size;
        FC_WifiBufReset(desc.a);
        FC_WifiBufReset(desc.b);
        FC_StatMgrBuildName(mgr, &desc, class_idx);
        entry_id = FC_StatDescLookupId(&desc);
        size = ZARC_GetEntrySize(archive, entry_id);
        if (size > 0) {
            void *stat_buf = FC_NewArray(size);
            FC_ZARC_READ_SYNC(archive, entry_id, stat_buf);
            FcCharLevelStats *stat_tbl = FC_AS_CHAR_STATS(FC_RelResolvePayload(stat_buf));
            mgr->stats[class_idx] = stat_tbl[level - 1];
            if (stat_buf)
                FC_DeleteArray(stat_buf);
        }
        size = ZARC_GetEntrySize(archive, 14);
        if (size > 0) {
            void *trait_buf = FC_NewArray(size);
            FC_ZARC_READ_SYNC(archive, 14, trait_buf);
            FcCharTraits *trait_tbl = FC_AS_CHAR_TRAITS(FC_RelResolvePayload(trait_buf));
            mgr->traits[class_idx] = trait_tbl[entry_id];
            if (trait_buf)
                FC_DeleteArray(trait_buf);
        }
    }
    if (archive)
        delete archive;
}

#ifdef __cplusplus
}
#endif
