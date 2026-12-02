// FUN_02036384 - readable. matched: src/arm9/FUN_02036384.c
/* Query floor collision at target_pos using the actor's step height; copy full vector on hit, else Y only. */
#include <psz_stage_col.h>

void StageActor_SnapToFloor(StageActor *actor, VecFx32 *target_pos)
{
    s32 step_height = !StageActor_GetStepMode(actor) ? STAGE_STEP_HEIGHT_NORMAL : STAGE_STEP_HEIGHT_TALL;
    if (SceneCol_QueryFloor(target_pos, step_height))
        actor->pos = *target_pos;
    else
        actor->pos.y = target_pos->y;
}
