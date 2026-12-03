// FUN_02020f10 - readable. matched: src/arm9/FUN_02020f10.c
/* Rebuild the palette VRAM free-block pool and seed the initial free region. */
#include <psz_nns_arm_v2.h>

void NNS_GfdResetLnkPlttVramState(void)
{
    g_GfdPlttVramMgr.node_pool_head = NNSi_GfdInitLnkVramBlockPool(
        NNS2_PTR(g_GfdPlttVramMgr.work_buf), g_GfdPlttVramMgr.work_buf_size >> NNS_GFD_BLOCK_SIZE_SHIFT);
    NNSi_GfdInitLnkVramMan(&g_GfdPlttFreeListSlot);
    NNSi_GfdAddNewFreeBlock(&g_GfdPlttFreeListSlot, &g_GfdPlttNodePool, 0, g_GfdPlttVramMgr.sz_byte);
    NNSi_GfdMergeAllFreeBlocks(&g_GfdPlttFreeListSlot, &g_GfdPlttNodePool);
}
