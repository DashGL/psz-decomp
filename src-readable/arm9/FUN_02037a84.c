// FUN_02037a84 - readable. matched: src/arm9/FUN_02037a84.c
/* Destroy the land model owned by a LandModelHolder through g_ResMgr and clear it. */
#include <psz_resmgr.h>

extern ResMgr *g_ResMgr;

void LandModelHolder_Release(LandModelHolder *holder)
{
    ResMgr *res_mgr = g_ResMgr;

    if (res_mgr) {
        ResMgr_DestroyModel(res_mgr, holder->model);
        holder->model = 0;
    }
}
