// FUN_0201cab8 - readable. matched: src/arm9/FUN_0201cab8.c
/* Flush the GE buffer and read out the current clip matrix and/or directional vector matrix. */
#include "psz_sdk_arm_v4.h"

u32 NNS_G3dGeGetCurrentMtx(void *out_clip_mtx, void *out_vec_mtx)
{
    u32 scratch_mtx[16];

    NNS_V4_G3dGeFlushBuffer();
    G3_REG_MTX_MODE = G3_MTXMODE_PROJECTION;
    G3_REG_MTX_PUSH = 0;
    G3_REG_MTX_IDENTITY = 0;
    if (out_clip_mtx) {
        while (NITRO_V4_G3XGetClipMtx(scratch_mtx)) {}
        NITRO_V4_MtxCopy44(scratch_mtx, out_clip_mtx);
    }
    if (out_vec_mtx)
        while (NITRO_V4_G3XGetVectorMtx(out_vec_mtx)) {}
    G3_REG_MTX_POP = 1;
    G3_REG_MTX_MODE = G3_MTXMODE_POSITION_VECTOR;
    return G3_MTXMODE_POSITION_VECTOR;
}
