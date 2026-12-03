// FUN_0201edb0 - readable. matched: src/arm9/FUN_0201edb0.c
/* Decode an NNS_G3d joint animation rotation entry from either the pivot table or 5-halfword packed table. */
#include "psz_sdk_arm_v4.h"

s32 NNSi_G3dAnmDecodePivotOrPackedRot(s32 *out_mtx, const s16 *pivot_tbl, const s16 *packed_tbl, u32 selector)
{
    if (selector & NNS_V4_G3D_PIVOT_FLAG) {
        const s16 *entry = pivot_tbl + (selector & NNS_V4_G3D_ROT_IDX_MASK) * 3;
        s32 ctrl, elem_a, elem_b, pivot_idx;

        out_mtx[8] = 0;
        out_mtx[7] = 0;
        out_mtx[6] = 0;
        out_mtx[5] = 0;
        out_mtx[4] = 0;
        out_mtx[3] = 0;
        out_mtx[2] = 0;
        out_mtx[1] = 0;
        out_mtx[0] = 0;
        ctrl = entry[0];
        elem_a = entry[1];
        elem_b = entry[2];
        pivot_idx = ctrl & 0xf;
        out_mtx[pivot_idx] = (ctrl & 0x10) ? -NNS_V4_G3D_FX32_ONE : NNS_V4_G3D_FX32_ONE;
        out_mtx[g_NnsV4G3dPivotIdxTable[pivot_idx].a] = elem_a;
        out_mtx[g_NnsV4G3dPivotIdxTable[pivot_idx].b] = elem_b;
        out_mtx[g_NnsV4G3dPivotIdxTable[pivot_idx].c] = (entry[0] & 0x20) ? -elem_b : elem_b;
        out_mtx[g_NnsV4G3dPivotIdxTable[pivot_idx].d] = (entry[0] & 0x40) ? -elem_a : elem_a;
        return 0;
    } else {
        const s16 *entry = packed_tbl + (selector & NNS_V4_G3D_ROT_IDX_MASK) * 5;
        s16 accum;
        s32 word;

        word = entry[4];
        out_mtx[4] = word >> 3;
        accum = SDK_V4_S16(word & 7);
        word = entry[0];
        out_mtx[0] = word >> 3;
        accum = SDK_V4_S16((accum << 3) | (word & 7));
        word = entry[1];
        out_mtx[1] = word >> 3;
        accum = SDK_V4_S16((accum << 3) | (word & 7));
        word = entry[2];
        out_mtx[2] = word >> 3;
        accum = SDK_V4_S16((accum << 3) | (word & 7));
        word = entry[3];
        accum = SDK_V4_S16((accum << 3) | (word & 7));
        out_mtx[3] = word >> 3;
        out_mtx[5] = (SDK_V4_S32(accum) << 19) >> 19;
        return 1;
    }
}
