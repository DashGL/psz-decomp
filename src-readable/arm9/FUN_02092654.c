// FUN_02092654 - readable. matched: src/arm9/FUN_02092654.c
/* Scale a 3D fixed-point vector in place by an fx32 scalar with half-LSB rounding. */
#include <psz_ui_v4.h>

void CurveSpline_ScaleVec3InPlace(VecFx32 *vec, const fx32 *scale_ptr)
{
    fx32 mult = *scale_ptr;

    vec->x = Ui_Fx32Mul(vec->x, mult);
    vec->y = Ui_Fx32Mul(vec->y, mult);
    vec->z = Ui_Fx32Mul(vec->z, mult);
}
