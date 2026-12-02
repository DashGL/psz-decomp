// FUN_02034b8c - readable. matched: src/arm9/FUN_02034b8c.c
/* Query the active stage ground collision context at a 3D position with a filter mask. */
#include <psz_stage_v2.h>

void *StageGround_QueryAtPos(const VecFx32 *pos, u32 mask)
{
    void *ground_ctx = StageGround_GetContext();
    if (ground_ctx)
        return StageGround_QueryCtx(ground_ctx, pos, mask);
    return 0;
}
