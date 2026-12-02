// FUN_0204ac1c - readable. matched: src/arm9/FUN_0204ac1c.c
/* Store the 3D translation offset vector at +0x44..+0x4c of an FX heading context. */
#include <psz_stage_ext.h>

void FxHeading_SetOffset(FxHeadingCtx *heading_ctx, s32 off_x, s32 off_y, s32 off_z)
{
    heading_ctx->offset_x = off_x;
    heading_ctx->offset_y = off_y;
    heading_ctx->offset_z = off_z;
}
