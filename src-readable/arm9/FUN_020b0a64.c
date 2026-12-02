// FUN_020b0a64 - readable. matched: src/arm9/FUN_020b0a64.c
/* Store both current and previous world positions on a stage model actor and sync its 3D model. */
#include <psz_ui_v3.h>

void StageModelActor_SetPosition(StageModelActor *actor, u32 pos_x, u32 pos_y, u32 pos_z)
{
    actor->curr_pos.x = pos_x;
    actor->prev_pos.x = pos_x;
    actor->curr_pos.y = pos_y;
    actor->prev_pos.y = pos_y;
    actor->curr_pos.z = pos_z;
    actor->prev_pos.z = pos_z;
    if (actor->model_handle)
        PlayerBase_SetPos(actor->model_handle, actor->curr_pos.x, actor->curr_pos.y, actor->curr_pos.z);
}
