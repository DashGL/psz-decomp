// FUN_0204a9ac - readable. matched: src/arm9/FUN_0204a9ac.c
/* Copy the signed X and Y heading angle halfwords from an FX heading context. */
#include <psz_stage_ext.h>

void FxHeading_GetAngles(FxHeadingCtx *heading_ctx, s16 *out_x, s16 *out_y)
{
    *out_x = heading_ctx->angle_x;
    *out_y = heading_ctx->angle_y;
}
