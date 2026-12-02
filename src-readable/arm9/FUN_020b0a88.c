// FUN_020b0a88 - readable. matched: src/arm9/FUN_020b0a88.c
/* Update a stage model actor's 16-bit yaw angle and forward it to its 3D model handle if loaded. */
#include <psz_ui_v3.h>

void StageModelActor_SetYaw(StageModelActor *actor, u32 yaw)
{
    actor->yaw = yaw;
    if (actor->model_handle)
        PlayerModel_SetYaw(actor->model_handle, actor->yaw);
}
