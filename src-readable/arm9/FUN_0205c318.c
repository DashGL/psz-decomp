// FUN_0205c318 - readable. matched: src/arm9/FUN_0205c318.c
/* NitroSDK MTX_OrthoW: build a 4x4 orthographic projection matrix scaled by scaleW. */
#include <nitro_sdk.h>

void MTX_OrthoW(fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW, MtxFx44 *mtx)
{
    fx64c inv_w;
    fx64c inv_h;
    fx64c inv_d;

    FX_InvAsync(r - l);
    mtx->m[0][1] = 0;
    mtx->m[0][2] = 0;
    mtx->m[0][3] = 0;
    mtx->m[1][0] = 0;
    mtx->m[1][2] = 0;
    mtx->m[1][3] = 0;
    mtx->m[2][0] = 0;
    mtx->m[2][1] = 0;
    mtx->m[2][3] = 0;
    mtx->m[3][3] = scaleW;

    inv_w = FX_GetDivResultFx64c();
    {
        u32 height = t - b;
        REG_DIV_NUMER = FX_INV_NUMER;
        REG_DIV_DENOM_U64 = height;
    }
    if (scaleW != FX32_ONE)
        inv_w = (inv_w * scaleW) / FX32_ONE;
    mtx->m[0][0] = (fx32)(((inv_w << 13) + FX_DIV_ROUND_32) >> 32);

    inv_h = FX_GetDivResultFx64c();
    {
        u32 depth = n - f;
        REG_DIV_NUMER = FX_INV_NUMER;
        REG_DIV_DENOM_U64 = depth;
    }
    if (scaleW != FX32_ONE)
        inv_h = (inv_h * scaleW) / FX32_ONE;
    mtx->m[1][1] = (fx32)(((inv_h << 13) + FX_DIV_ROUND_32) >> 32);

    inv_d = FX_GetDivResultFx64c();
    if (scaleW != FX32_ONE)
        inv_d = (inv_d * scaleW) / FX32_ONE;
    mtx->m[2][2] = (fx32)(((inv_d << 13) + FX_DIV_ROUND_32) >> 32);
    mtx->m[3][0] = (fx32)((inv_w * -(r + l) + FX_DIV_ROUND_32) >> 32);
    mtx->m[3][1] = (fx32)((inv_h * -(t + b) + FX_DIV_ROUND_32) >> 32);
    mtx->m[3][2] = (fx32)((inv_d * (f + n) + FX_DIV_ROUND_32) >> 32);
}
