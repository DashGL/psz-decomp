// FUN_02095ecc - readable. matched: src/arm9/FUN_02095ecc.c
/* Destroy the preview 3D model via the global ResMgr and clear the model pointer. */
#include <psz_msg_ui.h>

void PreviewModelMgr_Release(PreviewModelMgr *mgr)
{
    void *res_mgr = g_ResMgr;

    if (res_mgr) {
        ResMgr_DestroyModel(res_mgr, mgr->model);
        mgr->model = 0;
    }
}
