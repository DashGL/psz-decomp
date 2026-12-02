// FUN_02031b34 - readable. matched: src/arm9/FUN_02031b34.c
/* Destroy the stage map manager singleton, freeing owned tracks, pools, raw file, and sub-object. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

StageMapMgrCppV5 *StageMapMgr_DtorV5(StageMapMgrCppV5 *mgr)
{
    s32 pool_idx;

    g_StageMapMgrV5 = 0;
    StageMapMgr_ClearActiveV5(mgr);
    StageMapMgr_ReleaseAreasV5(mgr);
    if (mgr->track_b) {
        delete mgr->track_b;
        mgr->track_b = 0;
    }
    if (mgr->track_a) {
        delete mgr->track_a;
        mgr->track_a = 0;
    }
    for (pool_idx = 0; pool_idx < 2; pool_idx++) {
        if (mgr->pools[pool_idx]) {
            delete mgr->pools[pool_idx];
            mgr->pools[pool_idx] = 0;
        }
    }
    StageMapMgr_ResetTablesV5(mgr);
    mgr->table_hdr = 0;
    if (mgr->raw_file) {
        psz_delete_array(mgr->raw_file);
        mgr->raw_file = 0;
    }
    StageMapSub_DtorV5(&mgr->sub_obj);
    return mgr;
}

#ifdef __cplusplus
}
#endif
