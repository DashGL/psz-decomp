// FUN_0201c920 - readable. matched: src/arm9/FUN_0201c920.c
/* Submit a 3D geometry display list via CPU for small transfers or async GX FIFO DMA otherwise. */
#include <psz_sdk_arm_v3.h>

void NNS_G3dGeSendDL(u32 *src, u32 size)
{
    if (size < NNS_V3_G3D_GE_DMA_MIN_BYTES || g_NnsG3dGeDmaChannel == -1) {
        u32 word_count = (size >> 2) - 1;
        NNSi_G3dGeSendDLCpu(src[0], src + 1, word_count);
        return;
    }
    NNS_G3dGeFlushBuffer();
    g_NnsG3dGeState[1] = 1;
    if (g_NnsG3dGeState[2])
        MI_SendGXCommandAsyncFast(g_NnsG3dGeDmaChannel, src, size, NNSi_G3dGeDmaCallback, &g_NnsG3dGeDmaBusy);
    else
        MI_SendGXCommandAsync(g_NnsG3dGeDmaChannel, src, size, NNSi_G3dGeDmaCallback, &g_NnsG3dGeDmaBusy);
}
