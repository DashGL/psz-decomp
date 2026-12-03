// FUN_0201c8a0 - readable. matched: src/arm9/FUN_0201c8a0.c
/* Flush buffered NitroSystem G3D geometry commands to the hardware GXFIFO after any DMA completes. */
#include <psz_sdk_arm_v2.h>

void NNS_G3dGeFlushBuffer(void)
{
    u32 *cmd_buf;

    if (g_NnsG3dGeState.dma_active)
        NNS_G3dGeWaitSendDL();
    cmd_buf = g_NnsG3dGeState.cmd_buf;
    if (cmd_buf && *cmd_buf) {
        MI_CpuSend32(cmd_buf + 1, NNS_V2_REG_GXFIFO_PTR, *cmd_buf << 2);
        *g_NnsG3dGeState.cmd_buf = 0;
    }
}
