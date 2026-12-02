// FUN_020369c0 - readable. matched: src/arm9/FUN_020369c0.c
/* Write fixed-point unit scale (FX32_ONE = 4096) into out_scale and return it. */
#include <psz_stage_col.h>

fx32 StageActor_GetDefaultScale(void *actor_ctx, void *query_ctx, fx32 *out_scale)
{
    *out_scale = FX32_ONE;
    return FX32_ONE;
}
