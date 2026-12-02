// FUN_0208e25c - readable. matched: src/arm9/FUN_0208e25c.c
/* Scale both fx32 components of a 2D vector by a pointed fixed-point factor with rounding. */
#include <psz_net.h>

void FxVec2_Scale(FxVec2 *vec, fx32 *scale_ptr)
{
    fx32 scale_val = *scale_ptr;

    vec->x = NET_FX_MUL_ROUND(vec->x, scale_val);
    vec->y = NET_FX_MUL_ROUND(vec->y, scale_val);
}
