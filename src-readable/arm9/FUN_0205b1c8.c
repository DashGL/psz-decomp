// FUN_0205b1c8 - readable. matched: src/arm9/FUN_0205b1c8.c
/* NitroSDK MTX_TransApply43: apply local translation (x, y, z) to a 4x3 matrix. */
#include <nitro_sdk.h>

void MTX_TransApply43(const MtxFx43 *pSrc, MtxFx43 *pDst, fx32 x, fx32 y, fx32 z)
{
    if (pSrc != pDst)
        MI_Copy36B(pSrc, pDst);
    pDst->m[3][0] = pSrc->m[3][0] + (fx32)(((fx64)x * pSrc->m[0][0] + (fx64)y * pSrc->m[1][0] + (fx64)z * pSrc->m[2][0]) >> FX32_SHIFT);
    pDst->m[3][1] = pSrc->m[3][1] + (fx32)(((fx64)x * pSrc->m[0][1] + (fx64)y * pSrc->m[1][1] + (fx64)z * pSrc->m[2][1]) >> FX32_SHIFT);
    pDst->m[3][2] = pSrc->m[3][2] + (fx32)(((fx64)x * pSrc->m[0][2] + (fx64)y * pSrc->m[1][2] + (fx64)z * pSrc->m[2][2]) >> FX32_SHIFT);
}
