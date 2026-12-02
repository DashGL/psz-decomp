// FUN_02036b24 - readable. matched: src/arm9/FUN_02036b24.c
/* Store a new fixed-point scale factor on the stage actor and refresh its derived scale state. */
#include <psz_stage_col.h>

void StageActor_SetScaleAndRefresh(StageActor *actor, fx32 new_scale)
{
    actor->scale_factor = new_scale;
    StageActor_RefreshScale(actor);
}
