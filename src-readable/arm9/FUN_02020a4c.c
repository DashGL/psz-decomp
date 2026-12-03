// FUN_02020a4c - readable. matched: src/arm9/FUN_02020a4c.c
/* Configure the linked-list texture VRAM manager and optionally install default allocator hooks. */
#include <psz_nns_arm_v2.h>

void NNS_GfdInitLnkTexVramManager(u32 sz_byte, u32 sz_byte_4x4, u32 work_buf, u32 work_buf_size, s32 install_default)
{
    g_GfdTexVramMgr.sz_byte = sz_byte;
    g_GfdTexVramMgr.sz_byte_for_4x4 = sz_byte_4x4;
    g_GfdTexVramMgr.work_buf = work_buf;
    g_GfdTexVramMgr.work_buf_size = work_buf_size;
    NNS_GfdResetLnkTexVramState();
    if (!install_default)
        return;
    g_GfdFuncAllocTexVram = NNS_GfdAllocLnkTexVram;
    g_GfdFuncFreeTexVram = NNS_GfdFreeLnkTexVram;
}
