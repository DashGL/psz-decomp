// FUN_0205bb68 - readable. matched: src/arm9/FUN_0205bb68.c
/* NitroSDK MTX_Concat44: multiply two 4x4 fixed-point matrices (ab = a * b). */
#include <nitro_sdk.h>

void MTX_Concat44(const MtxFx44 *a, const MtxFx44 *b, MtxFx44 *ab)
{
    MtxFx44 tmp;
    MtxFx44 *p = (ab == b) ? &tmp : ab;
    fx32 x, y, z, w, xx, yy, zz, ww;

    x = a->m[0][0]; y = a->m[0][1]; z = a->m[0][2]; w = a->m[0][3];
    p->m[0][0] = (fx32)(((fx64)x * b->m[0][0] + (fx64)y * b->m[1][0] + (fx64)z * b->m[2][0] + (fx64)w * b->m[3][0]) >> FX32_SHIFT);
    p->m[0][1] = (fx32)(((fx64)x * b->m[0][1] + (fx64)y * b->m[1][1] + (fx64)z * b->m[2][1] + (fx64)w * b->m[3][1]) >> FX32_SHIFT);
    p->m[0][3] = (fx32)(((fx64)x * b->m[0][3] + (fx64)y * b->m[1][3] + (fx64)z * b->m[2][3] + (fx64)w * b->m[3][3]) >> FX32_SHIFT);
    xx = b->m[0][2]; yy = b->m[1][2]; zz = b->m[2][2]; ww = b->m[3][2];
    p->m[0][2] = (fx32)(((fx64)x * xx + (fx64)y * yy + (fx64)z * zz + (fx64)w * ww) >> FX32_SHIFT);

    x = a->m[1][0]; y = a->m[1][1]; z = a->m[1][2]; w = a->m[1][3];
    p->m[1][2] = (fx32)(((fx64)x * xx + (fx64)y * yy + (fx64)z * zz + (fx64)w * ww) >> FX32_SHIFT);
    p->m[1][1] = (fx32)(((fx64)x * b->m[0][1] + (fx64)y * b->m[1][1] + (fx64)z * b->m[2][1] + (fx64)w * b->m[3][1]) >> FX32_SHIFT);
    p->m[1][3] = (fx32)(((fx64)x * b->m[0][3] + (fx64)y * b->m[1][3] + (fx64)z * b->m[2][3] + (fx64)w * b->m[3][3]) >> FX32_SHIFT);
    xx = b->m[0][0]; yy = b->m[1][0]; zz = b->m[2][0]; ww = b->m[3][0];
    p->m[1][0] = (fx32)(((fx64)x * xx + (fx64)y * yy + (fx64)z * zz + (fx64)w * ww) >> FX32_SHIFT);

    x = a->m[2][0]; y = a->m[2][1]; z = a->m[2][2]; w = a->m[2][3];
    p->m[2][0] = (fx32)(((fx64)x * xx + (fx64)y * yy + (fx64)z * zz + (fx64)w * ww) >> FX32_SHIFT);
    p->m[2][1] = (fx32)(((fx64)x * b->m[0][1] + (fx64)y * b->m[1][1] + (fx64)z * b->m[2][1] + (fx64)w * b->m[3][1]) >> FX32_SHIFT);
    p->m[2][3] = (fx32)(((fx64)x * b->m[0][3] + (fx64)y * b->m[1][3] + (fx64)z * b->m[2][3] + (fx64)w * b->m[3][3]) >> FX32_SHIFT);
    xx = b->m[0][2]; yy = b->m[1][2]; zz = b->m[2][2]; ww = b->m[3][2];
    p->m[2][2] = (fx32)(((fx64)x * xx + (fx64)y * yy + (fx64)z * zz + (fx64)w * ww) >> FX32_SHIFT);

    x = a->m[3][0]; y = a->m[3][1]; z = a->m[3][2]; w = a->m[3][3];
    p->m[3][2] = (fx32)(((fx64)x * xx + (fx64)y * yy + (fx64)z * zz + (fx64)w * ww) >> FX32_SHIFT);
    p->m[3][1] = (fx32)(((fx64)x * b->m[0][1] + (fx64)y * b->m[1][1] + (fx64)z * b->m[2][1] + (fx64)w * b->m[3][1]) >> FX32_SHIFT);
    p->m[3][0] = (fx32)(((fx64)x * b->m[0][0] + (fx64)y * b->m[1][0] + (fx64)z * b->m[2][0] + (fx64)w * b->m[3][0]) >> FX32_SHIFT);
    p->m[3][3] = (fx32)(((fx64)x * b->m[0][3] + (fx64)y * b->m[1][3] + (fx64)z * b->m[2][3] + (fx64)w * b->m[3][3]) >> FX32_SHIFT);

    if (p == &tmp)
        *ab = tmp;
}
