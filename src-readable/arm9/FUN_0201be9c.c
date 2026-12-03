// FUN_0201be9c - readable. matched: src/arm9/FUN_0201be9c.c
/* Handle the SBC SCALE opcode by submitting uniform model position scale or its inverse to GX. */
#include <psz_sdk_arm_v2.h>

void NNSi_G3dFuncSbc_SCALE(NnsV2G3dRS *rs, s32 use_inv_scale)
{
    fx32 scale_vec[3];

    if (!(rs->flag & NNS_G3D_SBC_FLAG_OPT_SKIP_SCALE) && !(rs->flag & NNS_G3D_SBC_FLAG_OPT_SKIP_MTX)) {
        if (!use_inv_scale)
            scale_vec[0] = scale_vec[1] = scale_vec[2] = rs->pos_scale;
        else
            scale_vec[0] = scale_vec[1] = scale_vec[2] = rs->inv_pos_scale;
        NNS_G3dGeBufferOP_N(NNS_G3D_G3OP_MTX_SCALE, scale_vec, 3);
    }
    rs->cursor++;
}
