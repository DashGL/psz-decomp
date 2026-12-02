// FUN_02038154 - readable. matched: src/arm9/FUN_02038154.c
/* Detach and destroy the active 3D model owned by a PlayerActor. */
#include <psz_player.h>

extern void *g_ResMgr;

void PlayerBase_ReleaseModel(PlayerActor *actor)
{
    void *res_mgr = g_ResMgr;

    if (res_mgr && actor->model) {
        ResMgr_ReleaseModelSlot(res_mgr, actor->mdl_handle);
        Model3D_DetachAnim(actor->model, 0);
        ResMgr_DestroyModel(res_mgr, actor->model);
        actor->model = 0;
    }
}
