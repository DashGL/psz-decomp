// FUN_0201fa6c - readable. matched: src/arm9/FUN_0201fa6c.c
/* Submit joint rotation, translation, and scale geometry commands based on non-identity flags. */
#include <psz_sdk_arm_v2.h>

void NNS_G3dSendJointSRT_Basic(const NnsV2G3dJntAnmResult *jnt_result)
{
    u32 srt_flags = jnt_result->flag;

    if (!(srt_flags & NNS_G3D_JNT_FLAG_TRANS_ZERO)) {
        if (!(srt_flags & NNS_G3D_JNT_FLAG_ROT_ZERO))
            NNS_G3dGeBufferOP_N(NNS_G3D_G3OP_MTX_MULT_4x3, &jnt_result->rot, 12);
        else
            NNS_G3dGeBufferOP_N(NNS_G3D_G3OP_MTX_TRANS, &jnt_result->trans, 3);
    } else if (!(srt_flags & NNS_G3D_JNT_FLAG_ROT_ZERO))
        NNS_G3dGeBufferOP_N(NNS_G3D_G3OP_MTX_MULT_3x3, &jnt_result->rot, 9);
    if (!(jnt_result->flag & NNS_G3D_JNT_FLAG_SCALE_ONE))
        NNS_G3dGeBufferOP_N(NNS_G3D_G3OP_MTX_SCALE, &jnt_result->scale, 3);
}
