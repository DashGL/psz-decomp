// FUN_0205c7ac - readable. matched: src/arm9/FUN_0205c7ac.c
/* NitroSDK VEC_DotProduct: rounded 64-bit dot product of two VecFx32 vectors. */
#include <nitro_sdk.h>

fx32 VEC_DotProduct(const VecFx32 *a, const VecFx32 *b)
{
    return (fx32)(((fx64)a->x * b->x + (fx64)a->y * b->y + (fx64)a->z * b->z + FX32_HALF) >> FX32_SHIFT);
}
