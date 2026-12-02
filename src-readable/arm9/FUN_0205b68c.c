// FUN_0205b68c - readable. matched: src/arm9/FUN_0205b68c.c
/* NitroSDK MTX_Concat43: multiply two 4x3 affine fixed-point matrices (ab = a * b). */
#include <nitro_sdk.h>

void MTX_Concat43(const MtxFx43 *a, const MtxFx43 *b, MtxFx43 *ab)
{
    MtxFx43 tmp;
    MtxFx43 *p = (ab == b) ? &tmp : ab;
    fx32 x, y, z, xx, yy, zz;

    x = a->m[0][0]; y = a->m[0][1]; z = a->m[0][2];
    p->m[0][0] = (fx32)(((fx64)x * b->m[0][0] + (fx64)y * b->m[1][0] + (fx64)z * b->m[2][0]) >> FX32_SHIFT);
    p->m[0][1] = (fx32)(((fx64)x * b->m[0][1] + (fx64)y * b->m[1][1] + (fx64)z * b->m[2][1]) >> FX32_SHIFT);
    xx = b->m[0][2]; yy = b->m[1][2]; zz = b->m[2][2];
    p->m[0][2] = (fx32)(((fx64)x * xx + (fx64)y * yy + (fx64)z * zz) >> FX32_SHIFT);

    x = a->m[1][0]; y = a->m[1][1]; z = a->m[1][2];
    p->m[1][2] = (fx32)(((fx64)x * xx + (fx64)y * yy + (fx64)z * zz) >> FX32_SHIFT);
    p->m[1][1] = (fx32)(((fx64)x * b->m[0][1] + (fx64)y * b->m[1][1] + (fx64)z * b->m[2][1]) >> FX32_SHIFT);
    xx = b->m[0][0]; yy = b->m[1][0]; zz = b->m[2][0];
    p->m[1][0] = (fx32)(((fx64)x * xx + (fx64)y * yy + (fx64)z * zz) >> FX32_SHIFT);

    x = a->m[2][0]; y = a->m[2][1]; z = a->m[2][2];
    p->m[2][0] = (fx32)(((fx64)x * xx + (fx64)y * yy + (fx64)z * zz) >> FX32_SHIFT);
    p->m[2][1] = (fx32)(((fx64)x * b->m[0][1] + (fx64)y * b->m[1][1] + (fx64)z * b->m[2][1]) >> FX32_SHIFT);
    xx = b->m[0][2]; yy = b->m[1][2]; zz = b->m[2][2];
    p->m[2][2] = (fx32)(((fx64)x * xx + (fx64)y * yy + (fx64)z * zz) >> FX32_SHIFT);

    x = a->m[3][0]; y = a->m[3][1]; z = a->m[3][2];
    p->m[3][2] = (fx32)((((fx64)x * xx + (fx64)y * yy + (fx64)z * zz) >> FX32_SHIFT) + b->m[3][2]);
    p->m[3][1] = (fx32)((((fx64)x * b->m[0][1] + (fx64)y * b->m[1][1] + (fx64)z * b->m[2][1]) >> FX32_SHIFT) + b->m[3][1]);
    p->m[3][0] = (fx32)((((fx64)x * b->m[0][0] + (fx64)y * b->m[1][0] + (fx64)z * b->m[2][0]) >> FX32_SHIFT) + b->m[3][0]);

    if (p == &tmp)
        *ab = tmp;
}
