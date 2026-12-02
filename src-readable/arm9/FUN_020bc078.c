// FUN_020bc078 - readable. matched: src/arm9/FUN_020bc078.c
/* Linearly interpolate between two VecFx32 vectors using Q20.12 weight in *weight. */
#include <psz_engine.h>

void VecFx32_Lerp(VecFx32 *out_vec, VecFx32 *vec_a, VecFx32 *vec_b, fx32 *weight)
{
    VecFx32 scaled_a;
    VecFx32 scaled_b;
    fx32 inv_weight;

    VecFx32_Scale(&scaled_b, weight, vec_b);
    inv_weight = FX32_ONE - *weight;
    VecFx32_Scale(&scaled_a, &inv_weight, vec_a);
    {
        fx32 sum_z = scaled_a.z + scaled_b.z;
        fx32 sum_y = scaled_a.y + scaled_b.y;
        fx32 sum_x = scaled_a.x + scaled_b.x;

        out_vec->x = sum_x;
        out_vec->y = sum_y;
        out_vec->z = sum_z;
    }
}
