// FUN_02020dac - readable. matched: src/arm9/FUN_02020dac.c
/* Configure the linked-list palette VRAM manager and optionally install default allocator hooks. */
#include <psz_nns_arm_v2.h>

void NNS_GfdInitLnkPlttVramManager(u32 sz_byte, u32 work_buf, u32 work_buf_size, u32 install_default)
{
    g_GfdPlttVramMgr.sz_byte = sz_byte;
    g_GfdPlttVramMgr.work_buf = work_buf;
    g_GfdPlttVramMgr.work_buf_size = work_buf_size;
    NNS_GfdResetLnkPlttVramState();
    if (!install_default)
        return;
    g_GfdFuncAllocPlttVram = NNS_GfdAllocLnkPlttVram;
    g_GfdFuncFreePlttVram = NNS_GfdFreeLnkPlttVram;
}
