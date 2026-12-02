// FUN_02032578 - readable. matched: src/arm9/FUN_02032578.c
/* Reset AreaManager coordinates, active key/transition, stage fog flag, and warp state. */
#include <psz_scene.h>

extern StageFogState *g_StageFogState;

void AreaManager_ResetState(AreaManagerState *mgr)
{
    AreaCoord_Reset(&mgr->coord_a);
    AreaCoord_Reset(AreaMgr_CurrCoordPtr(mgr));
    AreaCoord_Reset(&mgr->coord_b);
    AreaCoord_Reset(&mgr->prev_coord);
    AreaKey_Reset(&mgr->curr_key);
    AreaTrans_Reset(&mgr->curr_trans);
    mgr->active_portal_idx = -1;
    mgr->active_spawn_idx = -1;
    g_StageFogState->reset_flag = 0;
    mgr->warp._unk00 = 0;
    AreaWarpState_Reset(&mgr->warp);
}
