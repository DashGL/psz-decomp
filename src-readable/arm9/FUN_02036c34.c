// FUN_02036c34 - readable. matched: src/arm9/FUN_02036c34.c
/* Compute the rounded Q20.12 product of the actor's combined scale and its extra scale modifier. */
#include <psz_stage_col.h>

fx32 StageActor_GetEffectiveScale(StageActor *actor)
{
    fx32 combined = StageActor_GetCombinedScale(actor);
    fx32 extra = StageActor_GetExtraScale(actor->extra_scale_ctx);
    return StageFx_MulRound(combined, extra);
}
