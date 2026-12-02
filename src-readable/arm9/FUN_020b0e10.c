// FUN_020b0e10 - readable. matched: src/arm9/FUN_020b0e10.c
/* Release the stage model actor's collider handle if valid and reset the handle field to sentinel. */
#include <psz_ui_v3.h>

void StageModelActor_ReleaseCollider(StageModelActor *actor)
{
    u32 handle = actor->collider_handle;

    if (handle != STAGE_MODEL_COLLIDER_NONE) {
        ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), handle);
        actor->collider_handle = STAGE_MODEL_COLLIDER_NONE;
    }
}
