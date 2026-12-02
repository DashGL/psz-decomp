// FUN_0205cc08 - readable. matched: src/arm9/FUN_0205cc08.c
/* Binary-search the NitroSDK cosine table to compute the 16-bit FX_AcosIdx angle. */
#include <psz_nns_g3d.h>

u16 FX_AcosIdx(s32 cos_val)
{
    s32 low_idx, high_idx, mid_idx;
    s16 target_cos;

    if (cos_val >= 0) {
        low_idx = 0;
        high_idx = FX_ACOS_MID_INDEX;
    } else {
        low_idx = FX_ACOS_MID_INDEX;
        high_idx = FX_ACOS_MAX_INDEX;
    }
    target_cos = cos_val;
    while (low_idx <= high_idx) {
        mid_idx = (low_idx + high_idx) / 2;
        if (target_cos == g_FxSinCosTable[mid_idx].cos_val)
            break;
        if (g_FxSinCosTable[mid_idx].cos_val < target_cos)
            high_idx = mid_idx - 1;
        else
            low_idx = mid_idx + 1;
    }
    return NNS3D_U16_VAL((((mid_idx << 1) + 1) << 16) / FX_ACOS_SCALE_DIVISOR);
}
