// FUN_0204022c - readable. matched: src/arm9/FUN_0204022c.c
/* Clean up the stage sub-manager and allocate a field-sized heap controller for the current area. */
#include <psz_stage_ext.h>

void StageSubMgr_InitAreaHeap(StageSubMgrExt *sub_mgr)
{
    u32 area_key[5];
    s32 heap_bytes;
    StageExt_SubMgrCleanup(sub_mgr);
    StageExt_AreaGetCurrentKey(area_key, g_StageAreaMgr);
    heap_bytes = 0;
    if (StageExt_AreaKeyIsField(area_key)) {
        if (StageExt_AreaKeyIsReturn(area_key))
            heap_bytes = STAGE_SUBMGR_HEAP_LARGE;
        else
            heap_bytes = STAGE_SUBMGR_HEAP_NORMAL;
    }
    if (heap_bytes) {
        void *heap_ctrl = psz_new(STAGE_SUBMGR_ALLOC_SIZE);
        if (heap_ctrl)
            heap_ctrl = StageExt_HeapCtrlCtor(heap_ctrl, heap_bytes);
        sub_mgr->heap_ctrl = heap_ctrl;
    }
}
