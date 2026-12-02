// FUN_0204a9bc - readable. matched: src/arm9/FUN_0204a9bc.c
/* Copy the signed target X and Y angle halfwords from an FX heading context. */
#include <psz_stage_ext.h>

void FxHeading_GetTargets(FxHeadingCtx *heading_ctx, s16 *out_x, s16 *out_y)
{
    *out_x = heading_ctx->target_x;
    *out_y = heading_ctx->target_y;
}
