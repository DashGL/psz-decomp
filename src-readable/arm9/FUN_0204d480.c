// FUN_0204d480 - readable. matched: src/arm9/FUN_0204d480.c
/* Compute the 2D fixed-point Euclidean length sqrt((x^2 + y^2) >> 12) using FX_Sqrt. */
#include <psz_stage_ext.h>

fx32 FxVec2D_Length(const VecFx2D *vec)
{
    s64 comp_y = vec->y;
    s64 comp_x = vec->x;
    u32 sq_sum = STAGE_EXT_FX_SQR(comp_x) + STAGE_EXT_FX_SQR(comp_y);
    return FX_Sqrt(STAGE_EXT_TO_S32(sq_sum));
}
