// FUN_0205c1cc - readable. matched: src/arm9/FUN_0205c1cc.c
/* NitroSDK MTX_PerspectiveW: build a 4x4 perspective projection matrix scaled by scaleW. */
#include <nitro_sdk.h>

void MTX_PerspectiveW(fx32 fovySin, fx32 fovyCos, fx32 aspect, fx32 n, fx32 f, fx32 scaleW, MtxFx44 *mtx)
{
    fx32 one_tan = FX_Div(fovyCos, fovySin);
    u32 depth_span = n - f;
    u32 uaspect = aspect;
    fx64c inv_depth;

    REG_DIV_NUMER = FX_INV_NUMER;
    REG_DIV_DENOM_U64 = depth_span;
    if (scaleW != FX32_ONE)
        one_tan = (one_tan * scaleW) / FX32_ONE;
    mtx->m[0][1] = 0;
    mtx->m[0][2] = 0;
    mtx->m[0][3] = 0;
    mtx->m[1][0] = 0;
    mtx->m[1][1] = one_tan;
    mtx->m[1][2] = 0;
    mtx->m[1][3] = 0;
    mtx->m[2][0] = 0;
    mtx->m[2][1] = 0;
    mtx->m[2][3] = -scaleW;
    mtx->m[3][0] = 0;
    mtx->m[3][1] = 0;
    mtx->m[3][3] = 0;
    inv_depth = FX_GetDivResultFx64c();
    {
        u64 numer = one_tan;
        REG_DIV_NUMER_NV = numer << 32;
    }
    REG_DIV_DENOM_U64 = uaspect;
    if (scaleW != FX32_ONE)
        inv_depth = (inv_depth * scaleW) / FX32_ONE;
    mtx->m[2][2] = (fx32)((inv_depth * (f + n) + FX_DIV_ROUND_32) >> 32);
    mtx->m[3][2] = (fx32)((inv_depth * (fx32)(((fx64)(n << 1) * f + FX32_HALF) >> FX32_SHIFT) + FX_DIV_ROUND_32) >> 32);
    mtx->m[0][0] = FX_GetDivResult();
}
