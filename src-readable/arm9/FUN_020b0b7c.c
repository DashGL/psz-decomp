// FUN_020b0b7c - readable. matched: src/arm9/FUN_020b0b7c.c
/* Destroy the stage model actor's loaded 3D model through the global resource manager. */
#include <psz_ui_v3.h>

void StageModelActor_DestroyModel(StageModelActor *actor)
{
    void *res_mgr = g_ResMgr;

    if (res_mgr && actor->model_handle) {
        ResMgr_DestroyModel(res_mgr, actor->model_handle);
        actor->model_handle = 0;
    }
}
