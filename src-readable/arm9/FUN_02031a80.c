// FUN_02031a80 - readable. matched: src/arm9/FUN_02031a80.c
/* Construct the stage map manager, allocate pools and tracks, load map data, and register singleton. */
#include <psz_stage_v5.h>

StageMapMgrV5 *StageMapMgr_CtorV5(StageMapMgrV5 *mgr)
{
    s32 slot_idx;
    void *alloc_ptr;
    u32 file_size;

    mgr->_unk08 = 0;
    mgr->table_hdr = 0;
    mgr->raw_file = 0;
    mgr->tracks[0] = 0;
    mgr->tracks[1] = 0;
    StageMapSub_InitV5(mgr->sub_obj);
    mgr->active_id = STAGE_V5_SENTINEL_NONE;
    mgr->reserved_id = STAGE_V5_SENTINEL_NONE;
    mgr->tower_tbl = 0;
    mgr->_unk50 = 0;

    for (slot_idx = 0; slot_idx < 2; slot_idx++) {
        mgr->slot_a[slot_idx] = 0;
        mgr->slot_b[slot_idx] = 0;
        mgr->handle_a[slot_idx] = STAGE_V5_SENTINEL_NONE;
        mgr->handle_b[slot_idx] = STAGE_V5_SENTINEL_NONE;
    }

    alloc_ptr = psz_new(STAGE_MAP_POOL_SIZE);
    if (alloc_ptr)
        alloc_ptr = StageMapPool_CtorV5(alloc_ptr, STAGE_MAP_POOL_CAP_A);
    mgr->pools[0] = alloc_ptr;

    alloc_ptr = psz_new(STAGE_MAP_POOL_SIZE);
    if (alloc_ptr)
        alloc_ptr = StageMapPool_CtorV5(alloc_ptr, STAGE_MAP_POOL_CAP_B);
    mgr->pools[1] = alloc_ptr;

    alloc_ptr = psz_new(STAGE_MAP_TRACK_SIZE);
    if (alloc_ptr)
        alloc_ptr = StageMapTrack_CtorV5(alloc_ptr, STAGE_MAP_TRACK_CAP_A, 1);
    mgr->tracks[0] = alloc_ptr;

    alloc_ptr = psz_new(STAGE_MAP_TRACK_SIZE);
    if (alloc_ptr)
        alloc_ptr = StageMapTrack_CtorV5(alloc_ptr, STAGE_MAP_TRACK_CAP_B, 0);
    mgr->tracks[1] = alloc_ptr;

    file_size = 0;
    mgr->raw_file = StageFile_LoadAlignedV5(g_StageMapDataPathV5, &file_size, STAGE_MAP_FILE_ALIGN);
    mgr->table_hdr = StageFile_ParseHeaderV5(mgr->raw_file);
    g_StageMapMgrV5 = mgr;
    return mgr;
}
