// FUN_0205aad0 - readable. matched: src/arm9/FUN_0205aad0.c
/* NitroSDK MTX_ScaleApply33: scale the 3 rows of a 3x3 fixed-point matrix by (x, y, z). */
#include <nitro_sdk.h>

void MTX_ScaleApply33(const MtxFx33 *pSrc, MtxFx33 *pDst, fx32 x, fx32 y, fx32 z)
{
    pDst->m[0][0] = (fx32)(((fx64)x * pSrc->m[0][0]) >> FX32_SHIFT);
    pDst->m[0][1] = (fx32)(((fx64)x * pSrc->m[0][1]) >> FX32_SHIFT);
    pDst->m[0][2] = (fx32)(((fx64)x * pSrc->m[0][2]) >> FX32_SHIFT);
    pDst->m[1][0] = (fx32)(((fx64)y * pSrc->m[1][0]) >> FX32_SHIFT);
    pDst->m[1][1] = (fx32)(((fx64)y * pSrc->m[1][1]) >> FX32_SHIFT);
    pDst->m[1][2] = (fx32)(((fx64)y * pSrc->m[1][2]) >> FX32_SHIFT);
    pDst->m[2][0] = (fx32)(((fx64)z * pSrc->m[2][0]) >> FX32_SHIFT);
    pDst->m[2][1] = (fx32)(((fx64)z * pSrc->m[2][1]) >> FX32_SHIFT);
    pDst->m[2][2] = (fx32)(((fx64)z * pSrc->m[2][2]) >> FX32_SHIFT);
}
