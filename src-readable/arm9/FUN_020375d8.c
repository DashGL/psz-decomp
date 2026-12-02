// FUN_020375d8 - readable. matched: src/arm9/FUN_020375d8.c
/* Return the actor's floor step height: 384 when step_mode == 1, else 256. */
#include <psz_stage_col.h>

u32 StageActor_GetFloorStepHeight(StageActor *actor)
{
    if (StageActor_GetStepMode(actor) == 1)
        return STAGE_STEP_HEIGHT_TALL;
    return STAGE_STEP_HEIGHT_NORMAL;
}
