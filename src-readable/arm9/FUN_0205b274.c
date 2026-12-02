// FUN_0205b274 - readable. matched: src/arm9/FUN_0205b274.c
/* NitroSDK MTX_ScaleApply43: scale the 3x3 basis of a 4x3 matrix and preserve translation. */
#include <nitro_sdk.h>

void MTX_ScaleApply43(const MtxFx43 *pSrc, MtxFx43 *pDst, fx32 x, fx32 y, fx32 z)
{
    MTX_ScaleApply33((const MtxFx33 *)pSrc, (MtxFx33 *)pDst, x, y, z);
    pDst->m[3][0] = pSrc->m[3][0];
    pDst->m[3][1] = pSrc->m[3][1];
    pDst->m[3][2] = pSrc->m[3][2];
}
