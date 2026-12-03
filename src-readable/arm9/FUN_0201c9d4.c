// FUN_0201c9d4 - readable. matched: src/arm9/FUN_0201c9d4.c
/* Append a GE command and payload words to the active NNS_G3d GE buffer, or flush and send directly to GXFIFO. */
#include "psz_sdk_arm_v4.h"

void NNS_G3dGeBufferOP_N(u32 command, const void *payload, u32 word_count)
{
    u32 ge_buf = g_NnsV4G3dGeState[0];

    if (ge_buf) {
        if (g_NnsV4G3dGeState[1]) {
            u32 used_words = NNS_V4_G3D_GE_BUF_USED(ge_buf);
            if (used_words + 1 + word_count <= NNS_V4_G3D_GE_BUF_CAP) {
                NNS_V4_G3D_GE_BUF_USED(ge_buf) = used_words + 1;
                NNS_V4_G3D_GE_BUF_SLOT(SDK_V4_VOL_U32(g_NnsV4G3dGeState[0]), used_words) = command;
                if (word_count) {
                    ge_buf = g_NnsV4G3dGeState[0];
                    NNS_V4_MI_COPY_FAST(payload, SDK_V4_PTR(ge_buf + 4 + NNS_V4_G3D_GE_BUF_USED(ge_buf) * 4), word_count * 4);
                    NNS_V4_G3D_GE_BUF_USED(g_NnsV4G3dGeState[0]) += word_count;
                }
                return;
            }
        }
        if (NNS_V4_G3D_GE_BUF_USED(ge_buf))
            NNS_V4_G3dGeFlushBuffer();
        else if (SDK_V4_VOL_U32(g_NnsV4G3dGeState[1]))
            NNS_V4_G3dGeWaitDma();
    } else if (SDK_V4_VOL_U32(g_NnsV4G3dGeState[1]))
        NNS_V4_G3dGeWaitDma();
    G3_REG_GXFIFO = command;
    NNS_V4_MI_SEND32(payload, G3_REG_GXFIFO_ADDR, word_count * 4);
}
