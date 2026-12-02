// FUN_02034790 - readable. matched: src/arm9/FUN_02034790.c
/* Unregister both handles in a collider pair from the global stage scene manager. */
#include <psz_stage_v2.h>

void StageColPair_ReleaseBoth(StageColPair *col_pair)
{
    void *scene_mgr = g_StageSceneMgr;
    if (scene_mgr) {
        s32 slot_idx;
        for (slot_idx = 0; slot_idx < STAGE_COL_PAIR_COUNT; slot_idx++) {
            StageScene_UnregCol(scene_mgr, col_pair->handles[slot_idx]);
            col_pair->handles[slot_idx] = 0;
        }
    }
}
