// FUN_0208e1f4 - readable. matched: src/arm9/FUN_0208e1f4.c
/* Normalize a non-zero 2D fixed-point vector in place using inverse square root scaling. */
#include <psz_net_ext.h>

void Vec2Fx32_Normalize(Vec2Fx32 *vec)
{
    fx32 inv_len;
    fx32 norm_sq;

    if (vec->x || vec->y) {
        s64 comp_y = vec->y;
        s64 comp_x = NET_EXT_READ_VOLATILE_S32(vec->x);

        norm_sq = NET_EXT_FX_MUL_ROUND(comp_x, comp_x) + NET_EXT_FX_MUL_ROUND(comp_y, comp_y);
        Fx32_InvSqrtPtr(&inv_len, &norm_sq);
        Vec2Fx32_ScaleByPtr(vec, &inv_len);
    }
}
