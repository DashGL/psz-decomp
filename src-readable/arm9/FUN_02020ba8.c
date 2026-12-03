// FUN_02020ba8 - readable. matched: src/arm9/FUN_02020ba8.c
/* Reset the NNS_Gfd linked-list texture VRAM allocator, partitioning 4x4/palette-index and normal slots. */
#include "psz_arm_tail_v1.h"

void NNS_GfdResetLnkTexVramState(void)
{
    At1GfdVramSlotTable tbl = g_GfdDefaultTexSlotTable;
    u32 sz_nrm, sz_4x4, sz_idx, slot_i, take;

    sz_4x4 = g_GfdTexVramMgr.sz_4x4;
    sz_idx = sz_4x4 >> 1;
    sz_nrm = g_GfdTexVramMgr.sz_nrm - (sz_4x4 + sz_idx);
    for (slot_i = 0; slot_i < 4; slot_i++) {
        if (slot_i == 0 || slot_i == 2) {
            if (tbl.slots[slot_i].sz_free && sz_4x4) {
                take = tbl.slots[slot_i].sz_free;
                if (take > sz_4x4)
                    take = sz_4x4;
                tbl.slots[slot_i].sz_4x4 += take;
                sz_4x4 -= take;
                tbl.slots[slot_i].sz_free -= take;
            }
        }
    }

    tbl.slots[1].sz_free -= sz_idx;

    for (slot_i = 0; slot_i < 4; slot_i++) {
        if (tbl.slots[slot_i].sz_free && sz_nrm) {
            take = tbl.slots[slot_i].sz_free;
            if (take > sz_nrm)
                take = sz_nrm;
            tbl.slots[slot_i].sz_nrm += take;
            sz_nrm -= take;
            tbl.slots[slot_i].sz_free -= take;
        }
    }

    NNSi_GfdInitLnkVramMan(&g_GfdTexVramNrmMan);
    NNSi_GfdInitLnkVramMan(&g_GfdTexVram4x4Man);
    g_GfdTexVramMgr.free_list = NNSi_GfdInitLnkFreeList(g_GfdTexVramMgr.work_head, g_GfdTexVramMgr.sz_work >> 4);

    At1_GfdInitSlot(&g_GfdTexVram4x4Man, &g_GfdTexVramFreeList, 0, tbl.slots[0].sz_4x4);
    At1_GfdInitSlot(&g_GfdTexVramNrmMan, &g_GfdTexVramFreeList, tbl.slots[0].sz_4x4, tbl.slots[0].sz_nrm);
    At1_GfdInitSlot(&g_GfdTexVram4x4Man, &g_GfdTexVramFreeList, 0x40000, tbl.slots[2].sz_4x4);
    At1_GfdInitSlot(&g_GfdTexVramNrmMan, &g_GfdTexVramFreeList, 0x40000 + tbl.slots[2].sz_4x4, tbl.slots[2].sz_nrm);
    At1_GfdInitSlot(&g_GfdTexVramNrmMan, &g_GfdTexVramFreeList, 0x60000, tbl.slots[3].sz_nrm);
    At1_GfdInitSlot(&g_GfdTexVramNrmMan, &g_GfdTexVramFreeList, 0x20000 + sz_idx, tbl.slots[1].sz_nrm);

    NNSi_GfdMergeAllFreeBlocks(&g_GfdTexVramNrmMan, &g_GfdTexVramFreeList);
    NNSi_GfdMergeAllFreeBlocks(&g_GfdTexVram4x4Man, &g_GfdTexVramFreeList);
}
