// FUN_0205ab90 - readable. matched: src/arm9/FUN_0205ab90.c
/* NitroSDK MTX_RotX33_: build a 3x3 X-axis rotation matrix from (sinVal, cosVal). */
#include <nitro_sdk.h>

void MTX_RotX33_(MtxFx33 *pDst, fx32 sinVal, fx32 cosVal)
{
    pDst->m[0][0] = FX32_ONE;
    pDst->m[0][1] = 0;
    pDst->m[0][2] = 0;
    pDst->m[1][0] = 0;
    pDst->m[1][1] = cosVal;
    pDst->m[1][2] = sinVal;
    pDst->m[2][0] = 0;
    pDst->m[2][1] = -sinVal;
    pDst->m[2][2] = cosVal;
}
