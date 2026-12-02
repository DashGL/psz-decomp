// FUN_0205c7e8 - readable. matched: src/arm9/FUN_0205c7e8.c
/* NitroSDK VEC_CrossProduct: rounded 3D cross product of two VecFx32 vectors. */
#include <nitro_sdk.h>

void VEC_CrossProduct(const VecFx32 *a, const VecFx32 *b, VecFx32 *axb)
{
    fx32 x = (fx32)(((fx64)a->y * b->z - (fx64)a->z * b->y + FX32_HALF) >> FX32_SHIFT);
    fx32 y = (fx32)(((fx64)a->z * b->x - (fx64)a->x * b->z + FX32_HALF) >> FX32_SHIFT);
    fx32 z = (fx32)(((fx64)a->x * b->y - (fx64)a->y * b->x + FX32_HALF) >> FX32_SHIFT);

    axb->x = x;
    axb->y = y;
    axb->z = z;
}
