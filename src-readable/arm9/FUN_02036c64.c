// FUN_02036c64 - readable. matched: src/arm9/FUN_02036c64.c
/* Compute the rounded Q20.12 product of the actor's scale_factor (+0x48) and base_scale (+0x30). */
#include <psz_stage_col.h>

fx32 StageActor_GetCombinedScale(const StageActor *actor)
{
    return StageFx_MulRound(actor->scale_factor, actor->base_scale);
}
