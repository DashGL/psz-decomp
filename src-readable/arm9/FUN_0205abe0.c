// FUN_0205abe0 - readable. matched: src/arm9/FUN_0205abe0.c
/* NitroSDK MTX_Inverse33: invert a 3x3 fixed-point matrix via cofactors and FX_InvAsync. */
#include <nitro_sdk.h>

s32 MTX_Inverse33(const MtxFx33 *pSrc, MtxFx33 *pDst)
{
    MtxFx33 tmp;
    MtxFx33 *p = (pSrc == pDst) ? &tmp : pDst;
    fx32 det00 = (fx32)(((fx64)pSrc->m[1][1] * pSrc->m[2][2] - (fx64)pSrc->m[1][2] * pSrc->m[2][1] + FX32_HALF) >> FX32_SHIFT);
    fx32 det10 = (fx32)(((fx64)pSrc->m[1][0] * pSrc->m[2][2] - (fx64)pSrc->m[1][2] * pSrc->m[2][0] + FX32_HALF) >> FX32_SHIFT);
    fx32 det20 = (fx32)(((fx64)pSrc->m[1][0] * pSrc->m[2][1] - (fx64)pSrc->m[1][1] * pSrc->m[2][0] + FX32_HALF) >> FX32_SHIFT);
    fx32 det = (fx32)(((fx64)pSrc->m[0][0] * det00 - (fx64)pSrc->m[0][1] * det10 + (fx64)pSrc->m[0][2] * det20 + FX32_HALF) >> FX32_SHIFT);
    fx32 tmp01, tmp02, tmp11, tmp12, inv_det;

    if (!det)
        return -1;
    FX_InvAsync(det);
    tmp01 = (fx32)(((fx64)pSrc->m[0][1] * pSrc->m[2][2] - (fx64)pSrc->m[2][1] * pSrc->m[0][2]) >> FX32_SHIFT);
    tmp02 = (fx32)(((fx64)pSrc->m[0][1] * pSrc->m[1][2] - (fx64)pSrc->m[1][1] * pSrc->m[0][2]) >> FX32_SHIFT);
    tmp11 = (fx32)(((fx64)pSrc->m[0][0] * pSrc->m[2][2] - (fx64)pSrc->m[2][0] * pSrc->m[0][2]) >> FX32_SHIFT);
    tmp12 = (fx32)(((fx64)pSrc->m[0][0] * pSrc->m[1][2] - (fx64)pSrc->m[1][0] * pSrc->m[0][2]) >> FX32_SHIFT);
    inv_det = FX_GetDivResult();
    p->m[0][0] = (fx32)(((fx64)inv_det * det00) >> FX32_SHIFT);
    p->m[0][1] = -(fx32)(((fx64)inv_det * tmp01) >> FX32_SHIFT);
    p->m[0][2] = (fx32)(((fx64)inv_det * tmp02) >> FX32_SHIFT);
    p->m[1][0] = -(fx32)(((fx64)inv_det * det10) >> FX32_SHIFT);
    p->m[1][1] = (fx32)(((fx64)inv_det * tmp11) >> FX32_SHIFT);
    p->m[1][2] = -(fx32)(((fx64)inv_det * tmp12) >> FX32_SHIFT);
    p->m[2][0] = (fx32)(((fx64)inv_det * det20) >> FX32_SHIFT);
    p->m[2][1] = -(fx32)(((fx64)inv_det * (fx32)(((fx64)pSrc->m[0][0] * pSrc->m[2][1] - (fx64)pSrc->m[2][0] * pSrc->m[0][1]) >> FX32_SHIFT)) >> FX32_SHIFT);
    p->m[2][2] = (fx32)(((fx64)inv_det * (fx32)(((fx64)pSrc->m[0][0] * pSrc->m[1][1] - (fx64)pSrc->m[1][0] * pSrc->m[0][1]) >> FX32_SHIFT)) >> FX32_SHIFT);
    if (p == &tmp)
        MI_Copy36B(&tmp, pDst);
    return 0;
}
